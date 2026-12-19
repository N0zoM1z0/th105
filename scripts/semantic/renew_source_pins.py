#!/usr/bin/env python3
"""Refresh source pins that a semantic edit made stale.

usage: scripts/repo-python scripts/semantic/renew_source_pins.py BASE

config/*anchor*.toml pins source files by SHA-256. A pin that matched the
file at commit BASE and differs now was invalidated by an edit since BASE
and is refreshed. A pin that was already stale at BASE is left alone.
"""
from pathlib import Path
import hashlib
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
BASE = sys.argv[1]
renamed = {}
for line in subprocess.run(['git', 'diff', '--name-status', '-M', BASE, '--', 'src'],
                           capture_output=True, text=True, cwd=ROOT).stdout.splitlines():
    fields = line.split('\t')
    if fields[0].startswith('R'):
        renamed[fields[2]] = fields[1]


def old_bytes(path):
    r = subprocess.run(['git', 'show', f'{BASE}:{renamed.get(path, path)}'], capture_output=True, cwd=ROOT)
    return r.stdout if r.returncode == 0 else None


fixed = kept = 0
for anchor in sorted((ROOT / 'config').glob('*anchor*.toml')):
    s = anchor.read_text()
    t = s
    for m in re.finditer(r'("?(src/[^"\s]+)"?\s*=\s*")([0-9a-f]{64})"', s):
        path, digest = m.group(2), m.group(3)
        if not (ROOT / path).exists():
            continue
        current = hashlib.sha256((ROOT / path).read_bytes()).hexdigest()
        old = old_bytes(path)
        if current != digest and old is not None and hashlib.sha256(old).hexdigest() == digest:
            t = t.replace(m.group(0), m.group(1) + current + '"')
            fixed += 1
        elif current != digest:
            kept += 1
    for m in re.finditer(r'(path = "(src/[^"]+)"\nnormalized_sha256 = ")([0-9a-f]{64})"', s):
        path, digest = m.group(2), m.group(3)
        if not (ROOT / path).exists():
            continue
        current = hashlib.sha256((ROOT / path).read_text().encode('utf-8')).hexdigest()
        old = old_bytes(path)
        old_normalized = (hashlib.sha256(old.decode('utf-8').replace('\r\n', '\n').encode()).hexdigest()
                          if old is not None else None)
        if current != digest and old_normalized == digest:
            t = t.replace(m.group(0), m.group(1) + current + '"')
            fixed += 1
        elif current != digest:
            kept += 1
    if t != s:
        anchor.write_text(t)
print('fixed', fixed, 'left stale', kept)
