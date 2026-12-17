"""Exercise the same native-process inheritance path as the Windows standalone app."""
import hashlib, os, subprocess, sys
from pathlib import Path
assert os.environ.get("RUNNER_ENVIRONMENT") == "github-hosted" and os.name == "nt"
testfile = Path("downloads/Halo3-Windows-build.txt")
expected = hashlib.sha256(testfile.read_bytes()).hexdigest()
probe = r"""
$ErrorActionPreference='Stop'
try {
  $command = Get-Command Get-FileHash -ErrorAction Stop
  Write-Output ('Windows PowerShell ' + $PSVersionTable.PSVersion + ' module ' + $command.ModuleName + ' ' + $command.Version)
  Write-Output (Get-FileHash -LiteralPath 'downloads/Halo3-Windows-build.txt' -Algorithm SHA256).Hash
} catch {
  Write-Output $_.Exception.Message
  exit 1
}
"""
result = subprocess.run(["powershell.exe","-NoProfile","-NonInteractive","-Command",probe],
                        text=True,capture_output=True,timeout=30)
print(result.stdout[:700].strip(), result.stderr[:180].strip())
matched = result.returncode == 0 and expected in result.stdout.lower()
print("Native child of",sys.argv[1],"can verify the exact file:",matched,flush=True)
if sys.argv[1] == "WindowsPowerShell":
    assert matched
