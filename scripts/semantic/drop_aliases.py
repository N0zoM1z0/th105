#!/usr/bin/env python3
"""Remove link bindings from probe-game-link.py by view symbol.

usage: scripts/repo-python scripts/semantic/drop_aliases.py SYMBOL...

Handles the two literal forms: a `('?view',\n '?owner'),` pair and a
`'?view',` line in a grouped list. Bindings generated from a table (one row
for several fighters) are reported and left for a manual edit.
"""
from pathlib import Path
import re
import sys

PATH = Path(__file__).resolve().parents[2] / 'scripts/probe-game-link.py'
text = PATH.read_text()
for symbol in sys.argv[1:]:
    q = re.escape(symbol)
    pair = re.compile(r"\n    \('%s',\s*\n\s*'[^']+'\),[^\n]*" % q)
    item = re.compile(r"\n        '%s',[^\n]*" % q)
    new, count = pair.subn('', text)
    if not count:
        new, count = item.subn('', text)
    if count:
        text = new
        print('dropped', symbol)
    else:
        print('not literal:', symbol)
PATH.write_text(text)
