#!/bin/bash
# Build the game, relink it relocatable and check that every function body is
# unchanged against build/semantic/base.exe. With --accept, a passing build
# becomes the new base.
set -eo pipefail
cd "$(dirname "$0")/../.."
base=build/semantic/base.exe
[ -f "$base" ] || { echo "missing $base: copy a relocatable relink there first" >&2; exit 2; }
rm -f build/game-link/application/th105-game.exe build/game-link/variants/reloc/th105-game.exe
scripts/repo-python scripts/probe-game-link.py | tail -2
scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable | tail -1
new=build/game-link/variants/reloc/th105-game
scripts/repo-python scripts/semantic/compare_game_code.py "$base" "$new.exe" "$new.map"
if [ "$1" = --accept ]; then cp "$new.exe" "$base"; echo "accepted as new base"; fi
