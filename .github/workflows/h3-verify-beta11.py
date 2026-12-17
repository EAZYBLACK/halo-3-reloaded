"""Release-only checks on disposable hosted runners. Launchers exit at --version."""
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import zipfile

BEFORE = "v1.0.0-beta.10"
AFTER = "v1.0.0-beta.11"
COMMIT = "eabae1bd72e2a1c1261219a785a3ef647fdd7e12"
ROOT = Path(os.environ["RUNNER_TEMP"]) / "h3verify"
PRIOR = {
    "Halo3-Setup.exe": "044fef217075dcbe1ae879cfadfde62fae8c05930f21b611e9f0dc73192f7685",
    "Halo3-Windows-Portable.zip": "d60c5bfe7e31be2378ebbba8584313e63ebfa9bb5301b82052d542fe9563edaa",
    "Halo3-v1.0.0-beta.10-Linux-x86_64.tar.gz": "6410391ccd0a787216bd91e568f83e459e8ebdf5cb1946620a7933c69028a2ee",
    "Halo3-x86_64.AppImage": "c38a79e69f9719928c1f4de1b42106826cd70888e036b34d72f97584a6ba437e",
}


def sha(path):
    digest = hashlib.sha256()
    with path.open("rb") as data:
        for part in iter(lambda: data.read(262144), b""):
            digest.update(part)
    return digest.hexdigest()


def package(name, version):
    if version == BEFORE:
        path = Path("prior") / name
        expected = PRIOR[name]
    else:
        path = Path("downloads") / name
        expected, target = Path(str(path) + ".sha256").read_text().split()
        assert target.lstrip("*") == name
    assert sha(path) == expected, path
    print(version, name, expected, flush=True)
    return path.resolve()


def launcher(version, executable, *args):
    output = subprocess.check_output([str(executable), *args, "--version"],
                                     cwd=executable.parent, text=True, timeout=60)
    print(output.strip(), flush=True)
    assert f"Halo 3 Reloaded {version} " in output and "unknown" not in output, output


def windows(directory, kind, version):
    portable = kind == "portable"
    if portable:
        with zipfile.ZipFile(package("Halo3-Windows-Portable.zip", version)) as z:
            z.extractall(directory)
    else:
        setup = package("Halo3-Setup.exe", version)
        # NSIS requires the absolute destination last, without quotes.
        subprocess.run(f'"{setup}" /S /D={directory}', executable=str(setup),
                       check=True, timeout=120)
        assert (directory / "Uninstall.exe").is_file()
    assert (directory / "portable.txt").is_file() == portable
    assert (directory / "VERSION").read_text().strip() == version
    json.loads((directory / "recomplauncher.json").read_bytes())
    manifest = (directory / "bin/files.sha256").read_text().splitlines()
    assert manifest[-1] == "END" and len(manifest) > 10
    for row in manifest[:-1]:
        expected, name = row.split("  ", 1)
        assert sha(directory / name) == expected, name
    if version == AFTER:
        assert manifest[:-1] == Path("downloads/Halo3-Windows-files.sha256").read_text().splitlines()
        build = (directory / "BUILD_MANIFEST.txt").read_bytes()
        assert build == Path("downloads/Halo3-Windows-build.txt").read_bytes()
        assert f"commit={COMMIT}" in build.decode().splitlines()
    launcher(version, directory / "Halo3.exe")


def linux(directory, kind, version):
    if kind == "appimage":
        source = package("Halo3-x86_64.AppImage", version)
        dest = directory / source.name
        shutil.copyfile(source, dest)
        dest.chmod(0o755)
        assert sha(dest) == sha(source)
        launcher(version, dest, "--appimage-extract-and-run")
    else:
        source = package(f"Halo3-{version}-Linux-x86_64.tar.gz", version)
        subprocess.run(["tar", "-xzf", str(source), "-C", str(directory)], check=True)
        assert (directory / "usr/share/halo3/VERSION").read_text().strip() == version
        json.loads((directory / "recomplauncher.json").read_bytes())
        launcher(version, directory / "AppRun")


def contents(directory):
    entries = {}
    for path in directory.rglob("*"):
        if path.is_symlink():
            value = ("link", os.readlink(path))
        elif path.is_file():
            value = (path.stat().st_mode, sha(path))
        else:
            continue
        entries[path.relative_to(directory)] = value
    return entries


def test(install, kind):
    clean = ROOT / kind / "clean"
    upgraded = ROOT / kind / "upgrade"
    clean.mkdir(parents=True)
    upgraded.mkdir()
    install(clean, kind, AFTER)
    print(kind, "fresh installation passed", flush=True)
    install(upgraded, kind, BEFORE)
    marker = upgraded / "player" / "test-save.dat"
    marker.parent.mkdir()
    marker.write_bytes(b"player content")
    install(upgraded, kind, AFTER)
    assert marker.read_bytes() == b"player content"
    expected = contents(clean)
    result = contents(upgraded)
    result.pop(marker.relative_to(upgraded))
    assert expected == result, sorted(str(k) for k in set(expected) | set(result)
                                      if expected.get(k) != result.get(k))
    print(kind, "upgrade passed,", len(expected), "files, player marker preserved", flush=True)


if __name__ == "__main__":
    if os.name == "nt":
        test(windows, "installer")
        test(windows, "portable")
    else:
        test(linux, "appimage")
        test(linux, "archive")
