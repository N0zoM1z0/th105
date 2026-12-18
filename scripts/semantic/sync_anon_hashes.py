#!/usr/bin/env python3
"""Copy each object's anonymous-namespace hash into its units' manifest entries.

usage: scripts/repo-python scripts/semantic/sync_anon_hashes.py

MSVC names a translation unit's anonymous namespace `?A0x` plus a hash of the
source path, so moving a source changes the decorated names of its TU-local
symbols. For every unit whose rebuilt object holds exactly one such hash and
whose manifest entry names another, that hash is replaced in the manifest,
the ledgers, the other config files and the game link's bindings.
Ported from TH20's tool of the same name.
"""
from pathlib import Path
import re

ROOT = Path(__file__).resolve().parents[2]
manifest = ROOT / 'config/match-units.toml'
mapping = {}
for block in re.split(r'(?m)^(?=\[units\.)', manifest.read_text()):
    m = re.search(r'(?m)^object = "([^"]+)"', block)
    if not m or '?A0x' not in block:
        continue
    obj = ROOT / m.group(1)
    if not obj.is_file():
        continue
    found = set(re.findall(rb'\?A0x[0-9a-f]{8}', obj.read_bytes()))
    if len(found) != 1:
        continue
    new = found.pop().decode()
    for old in set(re.findall(r'\?A0x[0-9a-f]{8}', block)) - {new}:
        mapping.setdefault(old, set()).add(new)
mapping = {old: news.pop() for old, news in mapping.items() if len(news) == 1}
targets = sorted((ROOT / 'config').glob('*.toml')) + sorted((ROOT / 'config').glob('*.csv'))
targets.append(ROOT / 'scripts/probe-game-link.py')
for path in targets:
    text = path.read_text()
    new = re.sub(r'\?A0x[0-9a-f]{8}', lambda m: mapping.get(m.group(0), m.group(0)), text)
    if new != text:
        path.write_text(new)
print(f'{len(mapping)} anonymous-namespace hashes replaced: {mapping}')
