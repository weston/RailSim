#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
app=BuildLocal/DreamRail.app
mkdir -p "$app/Contents/"{MacOS,Resources}
cp Mac/Info.plist "$app/Contents"
ditto Art "$app/Contents/Resources/Art"
clang++ -std=c++20 -O2 -Wall -Wextra -fobjc-arc -Wno-deprecated-declarations \
    -ISource/DreamRail/Core Source/DreamRail/Core/*.cpp Mac/*.mm \
    -framework AppKit -framework SceneKit -framework Metal -framework QuartzCore -framework GameController \
    -framework AVFoundation -o "$app/Contents/MacOS/DreamRail"
codesign --force -s - "$app"
case "${1:-}" in
  cards) RAIL_CARDS=1 RAIL_FLEET=1 "$app/Contents/MacOS/DreamRail" --capture "Art/Fleet";;
  fleet) RAIL_FLEET=1 "$app/Contents/MacOS/DreamRail" --capture "${2:-BuildLocal/Fleet}";;
  capture) "$app/Contents/MacOS/DreamRail" --capture "${2:-BuildLocal/Shots}";;
  smoke)
    RAIL_SMOKE=1 "$app/Contents/MacOS/DreamRail"
    RAIL_SMOKE=1 RAIL_VERIFY_COMPANY=1 "$app/Contents/MacOS/DreamRail";;
  profile) "$app/Contents/MacOS/DreamRail" --profile;;
  models) open "$app" --args --models;;
  run) open "$app";;
esac
