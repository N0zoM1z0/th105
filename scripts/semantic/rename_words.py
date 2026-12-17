#!/usr/bin/env python3
"""Rename distinctive identifiers as whole words in src and the ledgers.

usage: scripts/repo-python scripts/semantic/rename_words.py OLD=NEW... [--src-only]

Use it only for names unique across the repository. Every whole-word
occurrence outside #include lines is replaced in src/, and in
config/match-units.toml, config/*.csv and the link bindings of
scripts/probe-game-link.py; decorated names delimit identifiers with `?` and
`@`, so the replacement is exact there. Renaming one name onto another that
has the same type (an alias onto its owner) leaves `X=X` binding rows; drop
them from LINK_ALIASES with drop_self_aliases.py.
"""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
pairs = [a.split('=', 1) for a in sys.argv[1:] if '=' in a]
mapping = dict(pairs)
pattern = re.compile(r'\b(%s)\b' % '|'.join(sorted(map(re.escape, mapping), key=len, reverse=True)))
files = [p for p in (ROOT / 'src').rglob('*') if p.suffix in ('.cpp', '.hpp', '.h', '.inc', '.inl')]
if '--src-only' not in sys.argv:
    files += [ROOT / 'config/match-units.toml', ROOT / 'scripts/probe-game-link.py']
    files += sorted((ROOT / 'config').glob('*.csv'))
for path in files:
    text = path.read_text()
    lines = text.split('\n')
    updated = '\n'.join(line if line.lstrip().startswith('#include')
                        else pattern.sub(lambda m: mapping[m.group(1)], line) for line in lines)
    if updated != text:
        path.write_text(updated)
        print(path.relative_to(ROOT))
