#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
binary="BuildLocal/DreamRail.app/Contents/MacOS/DreamRail"
if [[ ! -x "$binary" ]] || [[ -n "$(find Mac Source/DreamRail/Core Art Scripts/mac.sh -type f -newer "$binary" -print -quit)" ]]; then
    Scripts/mac.sh
fi
open BuildLocal/DreamRail.app
