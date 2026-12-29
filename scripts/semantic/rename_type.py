#!/usr/bin/env python3
"""Rename C++ types in src, the manifest, the ledgers and the link bindings.

usage: scripts/repo-python scripts/semantic/rename_type.py OLD=NEW...

In src a type is replaced as a whole word. Decorated names spell a class as
`OLD@` after letters or digits (`??0OLD@`, `PAUOLD@`), which a whole-word
rename misses, and ledger keys as `OLD_method`; both are rewritten too.
"""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[2]
pairs = [a.split('=', 1) for a in sys.argv[1:]]
sources = [p for p in (ROOT / 'src').rglob('*') if p.suffix in ('.cpp', '.hpp', '.h', '.inl', '.inc')]
for path in sources:
    text = path.read_bytes().decode('latin-1')
    new = text
    for old, name in pairs:
        new = '\n'.join(l if l.lstrip().startswith('#include') else re.sub(r'\b%s\b' % re.escape(old), name, l)
                        for l in new.split('\n'))
    if new != text:
        path.write_bytes(new.encode('latin-1'))
        print(path.relative_to(ROOT))
others = [ROOT / 'scripts/probe-game-link.py'] + sorted((ROOT / 'config').glob('*.toml')) \
    + sorted((ROOT / 'config').glob('*.csv'))
for path in others:
    text = path.read_text()
    new = text
    for old, name in pairs:
        new = re.sub(r'(?<![a-z_])%s(?=@)' % re.escape(old), name, new)        # decorated
        new = re.sub(r'\b%s(?=_[a-z~])' % re.escape(old), name, new)          # ledger Class_method
        new = re.sub(r'\b%s\b' % re.escape(old), name, new)
    if new != text:
        path.write_text(new)
        print(path.relative_to(ROOT))
