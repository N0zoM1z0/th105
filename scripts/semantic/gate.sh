#!/bin/bash
# Pre-commit gate for a semantic batch; every check must pass.
#   scripts/semantic/gate.sh
# Runs tracking validation, the binding audit (no warnings allowed), the
# vtable audit (0 wrong, 0 unpaired) and basic CI.
set -eo pipefail
cd "$(dirname "$0")/../.."
scripts/repo-python scripts/validate-tracking.py | tail -1
a=$(scripts/repo-python scripts/audit-link-aliases.py | grep bindings)
echo "$a"
echo "$a" | python3 -c "import re,sys; m=re.match(r'(\d+) bindings \((\d+) without', sys.stdin.read()); sys.exit(0 if m and m.group(1)==m.group(2) else 1)"
v=$(scripts/repo-python scripts/audit-native-vtables.py | tail -1); echo "$v"
echo "$v" | grep -q " 0 wrong, 0 unpaired"
python3 scripts/ci.py | tail -1
