#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p BuildLocal
flags=(-O2)
if [[ "${SANITIZE:-}" == 1 ]]; then flags=(-g -O1 -fsanitize=address,undefined -fno-omit-frame-pointer); fi
"${CXX:-c++}" -std=c++20 -Wall -Wextra -Werror "${flags[@]}" -ISource/DreamRail/Core Source/DreamRail/Core/*.cpp Tests/RailTests.cpp -o BuildLocal/tests
BuildLocal/tests
