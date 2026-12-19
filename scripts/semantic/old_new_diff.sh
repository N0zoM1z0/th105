#!/bin/bash
# Diff one function as HEAD's source and as the working source compile it.
#   scripts/semantic/old_new_diff.sh SOURCE OLD_SYMBOL NEW_SYMBOL [LINES]
# HEAD's copy of SOURCE (and of its namesake header) is compiled beside the
# working copy with scripts/compile-unit.sh; the disassembly of OLD_SYMBOL
# and NEW_SYMBOL is normalised (no addresses) and diffed. Use it when a fold
# compiles but its exact unit fails: HEAD's view version was exact.
cd "$(dirname "$0")/../.."
T=build/semantic/tmp; mkdir -p $T
src=$1; dir=$(dirname "$src"); base=$(basename "$src" .cpp)
git show "HEAD:$src" > "$dir/_old.cpp"
if git cat-file -e "HEAD:$dir/$base.hpp" 2>/dev/null; then
    git show "HEAD:$dir/$base.hpp" > "$dir/_old.hpp"
    sed -i -E "s#\#include \"([a-z/]*/)?$base.hpp\"#\#include \"_old.hpp\"#" "$dir/_old.cpp"
fi
scripts/compile-unit.sh "$dir/_old.cpp" $T/old.obj 2>&1 | grep -m3 error
scripts/compile-unit.sh "$src" $T/new.obj 2>&1 | grep -m3 error
rm -f "$dir/_old.cpp" "$dir/_old.hpp"
nd() { objdump -d -M intel --no-show-raw-insn --disassemble="$2" "$1" \
    | sed -E 's/^ *[0-9a-f]+:\s*//; s/<[^>]*>//g; s/^(j[a-z]+|call) +[0-9a-f]+ *$/\1/' \
    | grep -v "^$\|Disassembly\|file format"; }
nd $T/old.obj "$2" > $T/old.s; nd $T/new.obj "$3" > $T/new.s
wc -l < $T/old.s; diff $T/old.s $T/new.s | head -"${4:-30}"
