# Register the private worker for the current Windows user's logon. No elevation or restart policy.
[CmdletBinding(SupportsShouldProcess)]
param(
    [Parameter(Mandatory)][string]$Server,
    [Parameter(Mandatory)][string]$Key,
    [Parameter(Mandatory)][string]$Exe,
    [Parameter(Mandatory)][string]$Folder
)
$ErrorActionPreference = 'Stop'
$task = 'Halo 3 Bot League'
if ($Server -notmatch '^[a-zA-Z0-9_][a-zA-Z0-9._@-]*$') { throw 'Invalid SSH destination' }
$exePath = (Resolve-Path -LiteralPath $Exe).Path
$keyPath = (Resolve-Path -LiteralPath $Key).Path
$root = [IO.Path]::GetFullPath($Folder)
$python = (& python -c 'import sys; print(sys.executable)').Trim()
if (-not (Test-Path -LiteralPath $python -PathType Leaf)) { throw 'Python 3 is required' }
if ($root -eq (Split-Path -Parent $exePath) -or $root -eq (Join-Path $env:LOCALAPPDATA 'halo3')) {
    throw 'Use a dedicated folder for league matches'
}
if ($PSCmdlet.ShouldProcess($root, 'Install Windows bot league worker and register its logon task')) {
    New-Item -ItemType Directory -Path $root -Force | Out-Null
    $worker = Join-Path $root 'league.py'
    Copy-Item -LiteralPath (Join-Path $PSScriptRoot 'league.py') -Destination $worker
    $arguments = '-B "{0}" --host "{1}" --key "{2}" --exe "{3}" --folder "{4}"' -f $worker,$Server,$keyPath,$exePath,$root
    $user = [Security.Principal.WindowsIdentity]::GetCurrent().Name
    $trigger = New-ScheduledTaskTrigger -AtLogOn -User $user
    $principal = New-ScheduledTaskPrincipal -UserId $user -LogonType Interactive -RunLevel Limited
    $settings = New-ScheduledTaskSettingsSet -MultipleInstances IgnoreNew -ExecutionTimeLimit ([TimeSpan]::Zero)
    $action = New-ScheduledTaskAction -Execute $python -Argument $arguments -WorkingDirectory $root
    Register-ScheduledTask -TaskName $task -Trigger $trigger -Action $action -Settings $settings -Principal $principal -Force
}
