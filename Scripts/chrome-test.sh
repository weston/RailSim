#!/bin/bash
# macOS Chrome helpers can inherit Playwright's output pipes and keep
# browser.close() waiting long after the temporary profile has exited.
set -eu
root="$(cd "$(dirname "$0")/.." && pwd)"
mkdir -p "$root/BuildLocal"
exec "/Applications/Google Chrome.app/Contents/MacOS/Google Chrome" "$@" >>"$root/BuildLocal/chrome-test.log" 2>&1
