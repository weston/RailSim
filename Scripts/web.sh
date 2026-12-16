#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
out="$PWD/BuildLocal/Web"
sdk="$PWD/BuildLocal/emsdk"
mkdir -p "$out"
mode="${1:-build}"
case "$mode" in
    build|run|serve|profile|test|test-rides|test-mobile|test-pwa|package|test-offline) ;;
    *) echo "Usage: $0 [build|run|serve|profile|test|test-rides|test-mobile|test-pwa|package|test-offline]" >&2; exit 2 ;;
esac

setup() {
    if [[ ! -e "$sdk/emsdk" ]]; then
        git clone --depth 1 --branch 4.0.23 https://github.com/emscripten-core/emsdk.git "$sdk"
    fi
    if [[ ! -e "$sdk/.emscripten" ]]; then
        (cd "$sdk" && ./emsdk install 4.0.23 && ./emsdk activate 4.0.23)
    fi
    export EMSDK_QUIET=1
    source "$sdk/emsdk_env.sh"
    if [[ ! -e Web/node_modules/.ready || Web/package-lock.json -nt Web/node_modules/.ready || Web/package.json -nt Web/node_modules/.ready ]]; then
        (cd Web && npm ci --ignore-scripts --no-audit --no-fund && touch node_modules/.ready)
    fi
}

if [[ "$mode" == package || "$mode" == profile || "$mode" == test* || "$mode" == build || ! -e "$out/.built" ]] ||
    [[ ! -f "$out/index.html" || ! -f "$out/core.wasm" || ! -f "$out/core.mjs" ]] ||
    [[ -n "$(find Source/kaitrain2/Core Art Web Scripts/web.sh -name node_modules -prune -o -type f -newer "$out/.built" -print -quit )" ]]; then
    setup
    if [[ "$mode" == build || ! -f "$out/core.wasm" || ! -f "$out/core.mjs" ]] ||
        [[ -n "$(find Source/kaitrain2/Core Web/Bridge.cpp Scripts/web.sh -newer "$out/core.wasm" -print -quit)" ]]; then
        em++ -std=c++20 -O3 -Wall -Wextra -Werror -ISource/kaitrain2/Core \
            Source/kaitrain2/Core/*.cpp Web/Bridge.cpp -lembind -sMODULARIZE -sEXPORT_ES6 \
            -sALLOW_MEMORY_GROWTH -sINITIAL_MEMORY=32MB -sSTACK_SIZE=1MB \
            -sENVIRONMENT=web -sFILESYSTEM=0 -o "$out/core.mjs"
    fi
    mkdir -p "$out/Art/Fleet" "$out/Art/Spots" "$out/Art/Sound" "$out/vendor"
    cp Art/{*.png,Commuters.bin,Outfits.bin,Travellers.bin,Highlands.bin,Seto.bin,Canopy.webp,Tea.webp,Outfits.jpg,*_diff_1k.jpg,*_alpha_1k.jpg,*_rough_1k.jpg,*_nor_gl_1k.jpg,Japan.jpg,sky.hdr,SOURCES.md} "$out/Art/"
    for view in Art/Spots/*.webp; do
        rm -f "$out/${view%.webp}.jpg"
    done
    cp Art/Spots/*.{jpg,webp} "$out/Art/Spots/"
    cp Art/Sound/*.mp3 "$out/Art/Sound/"
    # Only the baked foliage atlas and live canvas instruments are used on web.
    rm -f "$out"/Art/tree_small_02_leaves_*.jpg "$out/Art/Panel.png"
    cp Art/Fleet/*.jpg "$out/Art/Fleet/"
    three=Web/node_modules/three
    cp "$three"/build/three.{module,core}.min.js "$out/vendor/"
    cp Web/node_modules/fflate/LICENSE "$out/vendor/FFLATE-LICENSE.txt"
    cp "$three"/LICENSE "$out/vendor/THREE-LICENSE.txt"
    rm -f "$out/shonan.js"
    cp Web/*.js Web/*.css Web/index.html Web/*.webmanifest Web/icon-*.png "$out/"
    node Web/assets-build.mjs
    # Publish only the verified packed versions and remove the former web loader.
    rm -f "$out"/Art/{Commuters.bin,Outfits.bin,sky.hdr} "$out/vendor/HDRLoader.js"
    node Web/client-build.mjs
    node Web/offline-build.mjs
    touch "$out/.built"
fi
if [[ "$mode" == test-pwa || "$mode" == test-mobile || "$mode" == test-rides || "$mode" == test-offline || ( ( "$mode" == test || "$mode" == profile ) && "${BROWSER:-}" == webkit ) ]]; then
    export PLAYWRIGHT_BROWSERS_PATH="$PWD/BuildLocal/playwright"
    node Web/node_modules/playwright-core/cli.js install webkit
fi
if [[ "$mode" == profile ]]; then
    case "${VIEW:-}" in
        map) exec node Web/map-profile.mjs ;;
        loading) exec node Web/loading-profile.mjs ;;
        fleet) exec node Web/fleet-profile.mjs ;;
    esac
fi
case "$mode" in
    test-offline) node Web/package.mjs && node Web/offline-test.mjs ;;
    build) echo "Browser files in $out" ;;
    test) node Web/test.mjs ;;
    test-rides)
        node Web/route-checks.mjs
        node Web/route-release-checks.mjs
        node Web/route-shader-checks.mjs
        BROWSER=webkit DEVICE=phone node Web/route-shader-checks.mjs
        node Web/journeys-test.mjs
        ;;
    profile) if [[ "${VIEW:-}" == rides ]]; then node Web/ride-profile.mjs; else node Web/profile.mjs; fi ;;
    test-mobile) node Web/mobile-test.mjs ;;
    test-pwa) node Web/pwa-test.mjs ;;
    package) node Web/package.mjs ;;
    run|serve) exec python3 Scripts/web_server.py "$mode" ;;
esac
