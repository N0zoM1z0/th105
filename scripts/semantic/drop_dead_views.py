#!/usr/bin/env python3
"""Delete view classes nothing uses any more, with their checks and bindings.

usage: scripts/repo-python scripts/semantic/drop_dead_views.py [--dry-run]

A view is dead when, outside its own declaration, offset/size checks and
forward declarations, no source line names it. Deleting one can leave
others dead, so the scan repeats until nothing changes. Bindings in
probe-game-link.py whose view symbol names a deleted class go too.
"""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts/semantic'))
from fold_view import class_span  # noqa: E402

CHECK = re.compile(r'offsetof\(|sizeof\(|^\s*typedef char|^\s*\w+_CHECK\w*\(|^\s*(?:class|struct)\s+\w+\s*;')


def scan(texts):
    classes = {}
    for f, t in texts.items():
        for m in re.finditer(r'^\s*(?:class|struct)\s+(\w*View\w*)\b[^;]*?\{', t, re.M):
            classes.setdefault(m.group(1), f)
    dead = []
    for c, f in classes.items():
        pattern = re.compile(r'\b%s\b' % re.escape(c))
        used = False
        for g, t in texts.items():
            span = class_span(t, c) if g == f else None
            for line_match in re.finditer(r'[^\n]*', t):
                line = line_match.group(0)
                if not pattern.search(line):
                    continue
                if span and span[0] <= line_match.start() < span[1]:
                    continue
                if CHECK.search(line):
                    continue
                used = True
                break
            if used:
                break
        if not used:
            dead.append((c, f))
    return dead


def main():
    dry = '--dry-run' in sys.argv
    files = subprocess.run(['git', 'ls-files', 'src'], capture_output=True, text=True, cwd=ROOT).stdout.split()
    texts = {f: (ROOT / f).read_text(errors='replace') for f in files if f.endswith(('.cpp', '.hpp', '.h'))}
    removed = []
    while True:
        dead = [d for d in scan(texts) if d[0] not in {r[0] for r in removed}]
        if not dead:
            break
        for c, f in dead:
            t = texts[f]
            span = class_span(t, c)
            if span:
                t = t[:span[0]] + t[span[1]:]
            t = re.sub(r'^[ \t]*typedef char[^;]*\b%s\b[^;]*;[ \t]*\n' % re.escape(c), '', t, flags=re.M)
            t = re.sub(r'^[^\n]*\b%s\b[^\n]*\n' % re.escape(c),
                       lambda m: '' if CHECK.search(m.group(0)) else m.group(0), t, flags=re.M)
            texts[f] = t
            removed.append((c, f))
    for c, f in removed:
        print('dead', c, f)
    if dry or not removed:
        return 0
    for f in {f for _, f in removed}:
        (ROOT / f).write_text(re.sub(r'\n{3,}', '\n\n', texts[f]))
    names = '|'.join(re.escape(c) for c, _ in removed)
    probe = (ROOT / 'scripts/probe-game-link.py').read_text()
    symbols = sorted(set(re.findall(r"'(\?\w+@(?:%s)@th105@@[^']*|\?\w+@th105@@Y[^']*PA[UV](?:%s)@1@@Z)'" % (names, names), probe)))
    if symbols:
        subprocess.run([sys.executable, str(ROOT / 'scripts/semantic/drop_aliases.py'), *symbols], check=True)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
