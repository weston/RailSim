#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
binary="BuildLocal/kaitrain2.app/Contents/MacOS/kaitrain2"
if [[ ! -x "$binary" ]] || [[ -n "$(find Mac Source/kaitrain2/Core Art Scripts/mac.sh -type f -newer "$binary" -print -quit)" ]]; then
    Scripts/mac.sh
fi
open BuildLocal/kaitrain2.app
