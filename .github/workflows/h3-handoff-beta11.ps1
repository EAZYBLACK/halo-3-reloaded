# Exercise the installed launchers on a fresh, disposable Windows runner.
$ErrorActionPreference = "Stop"
if ($env:RUNNER_ENVIRONMENT -ne 'github-hosted' -or $env:RUNNER_OS -ne 'Windows') {
    throw "A hosted Windows runner is required"
}
$root = Join-Path $env:RUNNER_TEMP 'h3verify\portable\upgrade'
$entry = Join-Path $root 'Halo3.exe'
$library = Join-Path $env:LOCALAPPDATA 'Halo Reloaded\library.json'
$installed = Join-Path $env:LOCALAPPDATA 'Programs\Halo Reloaded\launcher\HaloReloaded.exe'
if ((Test-Path -LiteralPath $library) -or (Test-Path -LiteralPath $installed) -or
    (Get-Process -Name HaloReloaded -ErrorAction SilentlyContinue)) {
    throw 'This test needs an empty runner profile'
}
if ((Get-Content -LiteralPath (Join-Path $root 'VERSION') -Raw).Trim() -ne 'v1.0.0-beta.11') {
    throw 'Wrong standalone version'
}
$data = Join-Path $root 'data'
[void][IO.Directory]::CreateDirectory($data)
[IO.File]::WriteAllText((Join-Path $data 'launcher.ini'), "profile=BetaEleven" + [char]10 + "channel=beta" + [char]10)
Add-Type -TypeDefinition @'
using System;
using System.Text;
using System.Runtime.InteropServices;
public static class HandoffWindow {
    private delegate bool Callback(IntPtr hwnd, IntPtr extra);
    [DllImport("user32.dll")] static extern bool EnumWindows(Callback cb, IntPtr arg);
    [DllImport("user32.dll")] static extern bool IsWindowVisible(IntPtr hwnd);
    [DllImport("user32.dll")] static extern uint GetWindowThreadProcessId(IntPtr hwnd, out uint id);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetClassName(IntPtr hwnd, StringBuilder name, int n);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern int GetWindowText(IntPtr hwnd, StringBuilder text, int n);
    [DllImport("user32.dll", CharSet=CharSet.Unicode)] static extern bool PostMessage(IntPtr hwnd, int msg, IntPtr wp, IntPtr lp);
    public static int Match(uint pid, string cls, string title, int command) {
        int found = 0;
        EnumWindows((hwnd, _) => {
            uint owner;
            GetWindowThreadProcessId(hwnd, out owner);
            if (owner != pid || !IsWindowVisible(hwnd)) return true;
            var buf = new StringBuilder(256);
            GetClassName(hwnd, buf, 256);
            if (!String.IsNullOrEmpty(cls) && buf.ToString() != cls) return true;
            GetWindowText(hwnd, buf, 256);
            if (!buf.ToString().StartsWith(title, StringComparison.Ordinal)) return true;
            if (command == 0 || PostMessage(hwnd, 0x111, (IntPtr)command, IntPtr.Zero)) found++;
            return true;
        }, IntPtr.Zero);
        return found;
    }
}
'@
$standalone = Start-Process -FilePath $entry -WorkingDirectory $root -ArgumentList '--setup' -PassThru
$deadline = [DateTime]::UtcNow.AddSeconds(75)
$confirmed = $false
while (-not $standalone.HasExited -and [DateTime]::UtcNow -lt $deadline) {
    # Wait out the automatic update lookup, which disables the upgrade button.
    if ([HandoffWindow]::Match($standalone.Id, 'Halo3SetupWindow', 'Halo 3 Reloaded', 1024) -eq 1) {
        foreach ($i in 1..10) {
            Start-Sleep -Milliseconds 150
            if ([HandoffWindow]::Match($standalone.Id, '#32770', 'Upgrade to Halo Reloaded', 6) -eq 1) {
                $confirmed = $true
                break
            }
        }
        if ($confirmed) { break }
    }
    Start-Sleep -Milliseconds 500
}
if (-not $confirmed) { throw 'No upgrade confirmation in the beta.11 standalone window' }
Write-Host 'Confirmed the upgrade in the standalone window'
if (-not $standalone.WaitForExit(115000) -or $standalone.ExitCode -ne 0) {
    Write-Host "Standalone exited" $standalone.HasExited "library exists" (Test-Path -LiteralPath $library) "installed" (Test-Path -LiteralPath $installed)
    if (Test-Path -LiteralPath $library) {
        $observed = Get-Content -LiteralPath $library -Raw | ConvertFrom-Json
        Write-Host "Game" $observed.Selected "version" $observed.Halo3.Install.Version "profile carried" ($observed.Profile -eq 'BetaEleven')
    }
    throw 'Standalone did not close cleanly after the upgrade'
}
$deadline = [DateTime]::UtcNow.AddSeconds(45)
do {
    Start-Sleep -Seconds 1
    $launchers = @(Get-Process -Name HaloReloaded -ErrorAction SilentlyContinue)
    if ($launchers.Count -eq 1 -and $launchers[0].Path -eq $installed -and
        [HandoffWindow]::Match($launchers[0].Id, $null, 'Halo Reloaded', 0) -eq 1) { break }
} while ([DateTime]::UtcNow -lt $deadline)
Start-Sleep -Seconds 4
$launchers = @(Get-Process -Name HaloReloaded -ErrorAction SilentlyContinue)
if ($launchers.Count -ne 1 -or $launchers[0].Path -ne $installed -or
    [HandoffWindow]::Match($launchers[0].Id, $null, 'Halo Reloaded', 0) -ne 1) {
    throw 'Expected one open Halo Reloaded window'
}
$state = Get-Content -LiteralPath $library -Raw | ConvertFrom-Json
if ($state.Selected -ne 0 -or $state.Profile -ne 'BetaEleven' -or
    $state.Halo3.Install.Entry -ne $entry -or $state.Halo3.Install.Version -ne 'v1.0.0-beta.11') {
    throw 'Selected game, installed revision, path or profile did not survive the upgrade'
}
Write-Host 'Standalone closed. One Halo Reloaded window remained open with Halo 3 beta.11 and BetaEleven selected.'
Get-FileHash -Algorithm SHA256 -LiteralPath $installed | Select-Object Hash
