"""Build a private Windows debug launcher against a Halo Reloaded source tree."""

import argparse
import os
from pathlib import Path
import shutil
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path, help="folder containing HaloReloaded.csproj")
    parser.add_argument("play", type=Path, help="Windows .cmd that builds, runs and waits for the dev game")
    parser.add_argument("--check", action="store_true", help="exercise Play with a temporary library and dummy command")
    args = parser.parse_args()
    play = args.play.resolve()
    if not play.is_file() or play.suffix.lower() != ".cmd":
        parser.error("Expected an existing .cmd file")

    here = Path(__file__).resolve().parent
    out = here.parent / "out"
    out.mkdir(exist_ok=True)
    # Only stage the launcher sources and artwork. Never patch a launcher checkout
    # or use the installed launcher's output, installer or update mechanism.
    with tempfile.TemporaryDirectory(dir=out) as tmp:
        stage = Path(tmp)
        for file in [*args.source.glob("*.cs"), args.source / "HaloReloaded.csproj",
                     args.source / "global.json", args.source / "LICENSE", here / "DevGame.cs"]:
            shutil.copyfile(file, stage / file.name)
        shutil.copytree(args.source / "Art", stage / "Art")
        subprocess.run(["git", "-c", "core.autocrlf=false", "apply", here / "launcher.patch"],
                       cwd=stage, env=dict(os.environ, GIT_CEILING_DIRECTORIES=str(out)), check=True)
        project = stage / "HaloReloaded.csproj"
        if args.check:
            tests = stage / "Tests"
            tests.mkdir()
            project = tests / "HaloReloaded.Tests.csproj"
            shutil.copyfile(args.source / "Tests" / project.name, project)
            shutil.copyfile(here / "Check.cs", tests / "Check.cs")

        # Keep the Avalonia build collector out of the disposable source folder.
        subprocess.run(["dotnet", "build", project, "-c", "Debug", "-r", "win-x64",
                        "--no-self-contained", "-m:1", "--disable-build-servers",
                        "-p:BuildInParallel=false", "-p:UsedAvaloniaProducts=",
                        "-p:IncludeSourceRevisionInInformationalVersion=false"],
                       cwd=out, env=dict(os.environ, DOTNET_PROCESSOR_COUNT="1"), check=True)
        binaries = Path("bin/Debug/net8.0/win-x64")
        if args.check:
            subprocess.run([tests / binaries / "HaloReloaded.Tests.exe"], cwd=out, check=True)

        dest = out / "dev"
        shutil.copytree(stage / binaries, dest, dirs_exist_ok=True)
        (dest / "dev-command.txt").write_text(str(play), encoding="utf-8")
        exe = dest / "HaloReloaded.exe"
        subprocess.run([exe, "--check-dev"], cwd=dest, check=True)
        print(exe)


if __name__ == "__main__":
    main()
