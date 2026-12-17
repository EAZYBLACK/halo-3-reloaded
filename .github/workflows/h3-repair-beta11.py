"""Exercise actual release repair bytes in a throwaway, empty game installation."""
import hashlib
import os
from pathlib import Path
import subprocess
import zipfile

assert os.environ.get("RUNNER_ENVIRONMENT") == "github-hosted" and os.name == "nt"
dest = Path(os.environ["RUNNER_TEMP"]) / "h3verify" / "repair" / "portable copy"
dest.mkdir(parents=True)
with zipfile.ZipFile("downloads/Halo3-Windows-Portable.zip") as z:
    z.extractall(dest)
launcher = (dest/"Halo3.exe").read_bytes()
updater = dest/"bin/update.ps1"
script = dest/".halo3-repair-fixture.ps1"
original = updater.read_bytes()
assert original in launcher
script.write_bytes(original)
tag = dest/"VERSION"
version = tag.read_bytes()
assert version == b"v1.0.0-beta.11\n"
assert version.strip() in launcher
sentinel = dest/"player.txt"
sentinel.write_bytes(b"preserve")
tag.unlink()
updater.write_bytes(b"exit 0")
env = dict(os.environ, HALO3_UPDATE_API_URL="http://127.0.0.1:1/stable", HALO3_UPDATE_BETA_API_URL="http://127.0.0.1:1/list",
           HALO3_UPDATE_WEB_URL="", RECOMPLAUNCHER="0", HALO3_NO_UPDATE="1")
for code in [10, 21]:
    result = subprocess.run(["powershell.exe", "-NoProfile", "-NonInteractive", "-ExecutionPolicy", "Bypass",
                             "-File", str(script), "-InstallDir", str(dest), "-CurrentVersion", version.decode().strip(),
                             "-Force", "-Report", "-Repair", "-Channel", "beta"], env=env, text=True, capture_output=True, timeout=60)
    print("Packaged repair:", result.returncode, result.stdout, result.stderr, flush=True)
    assert result.returncode == code
    assert updater.read_bytes() == original and tag.read_bytes() == version
    assert sentinel.read_bytes() == b"preserve"
    for row in (dest / "bin/files.sha256").read_text().splitlines()[:-1]:
        checksum, name = row.split("  ", 1)
        assert hashlib.sha256((dest/name).read_bytes()).hexdigest() == checksum, name
print("beta.11 repaired VERSION and the updater from embedded bytes, validated every hash and preserved player file.")
