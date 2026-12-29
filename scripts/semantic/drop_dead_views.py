#!/usr/bin/env python3
"""Delete view classes nothing uses any more, with their checks and bindings.

usage: scripts/repo-python scripts/semantic/drop_dead_views.py [--dry-run] [--any-class]

A view is dead when, outside its own declaration, offset/size checks and
forward declarations, no source line names it except from inside other
dead classes, so a cluster of views that only name each other (a
folded root's leftover receiver, owner and base views) goes together.
Bindings in probe-game-link.py whose view symbol names a deleted class go
too. --any-class considers every class, not only `*View*` ones.
"""
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'scripts/semantic'))
from fold_view import class_span  # noqa: E402

CHECK = re.compile(r'offsetof\(|sizeof\(|^\s*typedef char|^\s*\w+_CHECK\w*\(|^\s*(?:class|struct)\s+\w+\s*;')
# Outside views a sizeof can size real storage: only assertion lines count.
STRICT_CHECK = re.compile(r'^\s*typedef char|^\s*\w+_CHECK\w*\(|^\s*static_assert|^\s*(?:class|struct)\s+\w+\s*;')


def scan(texts, any_class=False):
    name = r'\w+' if any_class else r'\w*View\w*'
    classes = {}
    for f, t in texts.items():
        for m in re.finditer(r'^\s*(?:class|struct)\s+(%s)\b[^;(]*?\{' % name, t, re.M):
            span = class_span(t, m.group(1))
            # `struct X {...} variable;` declares its own use; a *Checks
            # struct exists for its assertions.
            if span and not t[t.rindex('}', 0, span[1]) + 1:span[1] - 1].strip() \
                    and not m.group(1).endswith(('Check', 'Checks')):
                classes.setdefault(m.group(1), f)
    spans = {c: class_span(texts[f], c) for c, f in classes.items()}
    uses = {}
    for c in classes:
        pattern = re.compile(r'\b%s\b' % re.escape(c))
        found = []
        for g, t in texts.items():
            if c not in t:
                continue
            for line_match in re.finditer(r'[^\n]*', t):
                line = line_match.group(0)
                if pattern.search(line) and not (STRICT_CHECK if any_class else CHECK).search(line):
                    found.append((g, line_match.start()))
        uses[c] = found
    dead = set(classes)
    changed = True
    while changed:
        changed = False
        for c in sorted(dead):
            for g, pos in uses[c]:
                inside = [d for d in dead if classes[d] == g and spans[d][0] <= pos < spans[d][1]]
                if not inside:
                    dead.discard(c)
                    changed = True
                    break
    return [(c, classes[c]) for c in sorted(dead)]


def main():
    dry = '--dry-run' in sys.argv
    any_class = '--any-class' in sys.argv
    files = subprocess.run(['git', 'ls-files', 'src'], capture_output=True, text=True, cwd=ROOT).stdout.split()
    texts = {f: (ROOT / f).read_text(errors='replace') for f in files if f.endswith(('.cpp', '.hpp', '.h'))}
    removed = []
    while True:
        dead = [d for d in scan(texts, any_class) if d[0] not in {r[0] for r in removed}]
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
