#!/usr/bin/env python3
"""Remove LINK_ALIASES rows of scripts/probe-game-link.py whose view and owner
are the same symbol, as left after renaming an alias onto its owner."""
from pathlib import Path
import re

path = Path(__file__).resolve().parents[2] / 'scripts/probe-game-link.py'
text = path.read_text()
pattern = re.compile(r"\n    \('([^']+)',\s*\n?\s*'([^']+)'\),[^\n]*")
removed = 0


def drop(match):
    global removed
    if match.group(1) == match.group(2):
        removed += 1
        return ''
    return match.group(0)


path.write_text(pattern.sub(drop, text))
print(f'removed {removed} self-alias rows')
