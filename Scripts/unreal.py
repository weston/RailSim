"""Build the editor module, generate the PBR library, then play or open the project."""
import argparse
import os
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
project = root / "DreamRail.uproject"
windows = sys.platform == "win32"
platform = "Win64" if windows else "Mac"
default = Path("C:/Program Files/Epic Games/UE_5.8" if windows else "/Users/Shared/Epic Games/UE_5.8")
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("action", choices=["doctor", "build", "editor", "play"], nargs="?", default="play")
parser.add_argument("--engine", type=Path, default=os.environ.get("UE_ROOT", default))
args = parser.parse_args()
engine = args.engine / "Engine"
build = engine / "Build/BatchFiles" / ("Build.bat" if windows else "Mac/Build.sh")
bin_dir = engine / "Binaries" / platform
editor = bin_dir / ("UnrealEditor.exe" if windows else "UnrealEditor.app/Contents/MacOS/UnrealEditor")
cmd = bin_dir / "UnrealEditor-Cmd.exe" if windows else editor
errors = []
if sys.platform not in ("darwin", "win32"):
    errors.append("The launcher supports macOS and Windows.")
if not windows and sys.platform == "darwin":
    if subprocess.run(["xcodebuild", "-version"], capture_output=True).returncode:
        errors.append("Select full Xcode with Metal tools. Command Line Tools alone cannot build Unreal.")
for path in (build, editor, cmd if windows else project, root / "Art/sky.hdr"):
    if not path.is_file():
        errors.append(f"Missing {path}")
if errors:
    sys.exit("\n".join(errors) + "\nSee README.md for UE 5.8 prerequisites or supply --engine.")
if args.action == "doctor":
    print("Engine entry points found. Run build to verify the toolchain.")
    sys.exit(0)


def run(*arguments):
    subprocess.run([str(x) for x in arguments], check=True, cwd=root)


run(build, "DreamRailEditor", platform, "Development", f"-Project={project}", "-WaitMutex")
run(cmd, project, "-run=pythonscript", f"-script={root / 'Scripts/materials.py'}", "-unattended", "-nop4")
for name in ("Rail", "Glass", "Aobane", "Midori", "Hinode", "Panel", "Fixtures", "Needles", "Meadow", "Crown", "concrete_pavement_02", "concrete_floor_02", "grass_path_2", "gravel_floor_02", "asphalt_02"):
    if not (root / "Content/RailMaterials" / f"M_{name}.uasset").exists():
        sys.exit(f"Material M_{name} was not saved. Check Saved/Logs/DreamRail.log.")
if args.action == "editor":
    run(editor, project, "-log")
elif args.action == "play":
    run(editor, project, "-game", "-windowed", "-ResX=1600", "-ResY=900", "-log")
