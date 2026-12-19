#!/bin/bash
# Fold one view into its owner and replay the unit of the folded source.
#   scripts/semantic/fold_one.sh OWNER VIEW [SOURCE]
# Prints the tool's stop reasons, "NOT FOLDED" when the view's methods are
# still defined, and the first replay errors. A failed fold leaves the tree
# edited: restore with `git checkout -- src config scripts/probe-game-link.py`
# (stage earlier good folds first so checkout restores to them).
cd "$(dirname "$0")/../.."
f=${3:-$(grep -rlE "\b$2::" src | head -1)}
timeout 900 scripts/repo-python scripts/semantic/fold_view.py "$f" "$2" "$1" 2>&1 | grep -E "stopped|rror|declares|helper|peer|member" | head -5
grep -q "\b$2::" "$f" && echo "NOT FOLDED"
mkdir -p build/semantic/tmp
grep -n "source = \"$f\"" -B2 config/match-units.toml | grep "units\." | sed 's/.*\[units\.\(.*\)\]/\1/' > build/semantic/tmp/units.txt
scripts/repo-python scripts/verify-exact-units.py --units build/semantic/tmp/units.txt --jobs 1 2>&1 \
    | grep -E "FAILED|OK|error C" | sed 's/^.*\\src\\//' | sort -u | head -6 | cut -c1-220
