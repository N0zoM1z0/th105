#!/usr/bin/env python3
"""Rename or move source files and every reference to them.

usage: scripts/repo-python scripts/semantic/rename_file.py OLD=NEW... [--dry-run]

Paths are relative to src/ (`battle/BG02Phase10.cpp=battle/BG02RenderBack.cpp`).
The file is moved with `git mv`; `#include` lines in src and every mention of
the path in config, docs, scripts and tests are rewritten. An include is matched by the path it resolves to, so
`"X.hpp"` from the same directory and `"battle/X.hpp"` both follow the move.
"""
from __future__ import annotations

from pathlib import Path
import os
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
SRC = ROOT / 'src'
INCLUDE = re.compile(r'^(\s*#\s*include\s*")([^"]+)(")', re.M)


def resolve(including: Path, name: str) -> Path | None:
    for base in (including.parent, SRC, SRC / 'ui'):
        candidate = (base / name).resolve()
        if candidate.is_file():
            return candidate
    return None


def spelled(including: Path, target: Path, old_spelling: str) -> str:
    """Keep the include style: same-directory names stay short when possible."""
    if '/' not in old_spelling and target.parent == including.parent.resolve():
        return target.name
    if '/' not in old_spelling and target.parent != including.parent.resolve():
        return target.relative_to(SRC).as_posix()
    return target.relative_to(SRC).as_posix() if not old_spelling.startswith('.') else \
        os.path.relpath(target, including.parent.resolve()).replace(os.sep, '/')


def main() -> int:
    dry = '--dry-run' in sys.argv
    moves = {}
    for arg in sys.argv[1:]:
        if '=' not in arg:
            continue
        old, new = arg.split('=', 1)
        moves[(SRC / old).resolve()] = (SRC / new).resolve()
    for old, new in moves.items():
        if not old.is_file():
            sys.exit(f'missing {old}')
        if new.exists():
            sys.exit(f'exists {new}')
    sources = [p for p in SRC.rglob('*') if p.suffix in ('.cpp', '.hpp', '.h', '.inl', '.inc', '.ipp')]
    edits = {}
    for path in sources:
        text = path.read_text(errors='replace')
        def fix(m):
            target = resolve(path, m.group(2))
            if target in moves:
                destination_dir = moves.get(path.resolve(), path.resolve()).parent
                new_target = moves[target]
                style_path = moves.get(path.resolve(), path.resolve())
                return m.group(1) + spelled(style_path, new_target, m.group(2)) + m.group(3)
            if path.resolve() in moves and target is not None:
                # a moved file's include of a file that stays: keep it resolvable
                # from the new directory or src (units do not search src/ui)
                new_dir = moves[path.resolve()].parent
                name = m.group(2)
                if (new_dir / name).resolve() != target and (SRC / name).resolve() != target:
                    return m.group(1) + target.relative_to(SRC).as_posix() + m.group(3)
            return m.group(0)
        new_text = INCLUDE.sub(fix, text)
        if new_text != text:
            edits[path] = new_text
    pairs = [(o.relative_to(SRC).as_posix(), n.relative_to(SRC).as_posix()) for o, n in moves.items()]
    others = sorted((ROOT / 'config').glob('*.toml')) + sorted((ROOT / 'config').glob('*.csv'))
    others += sorted((ROOT / 'docs').rglob('*.md')) + sorted((ROOT / 'tests').rglob('*.py'))
    others += sorted(p for p in (ROOT / 'scripts').rglob('*.py') if p.name != 'rename_file.py')
    others += sorted((ROOT / 'scripts').rglob('*.sh'))
    others += [ROOT / 'README.md']
    for path in others:
        if not path.is_file():
            continue
        text = edits.get(path, path.read_text(errors='replace'))
        new_text = text
        for old, new in pairs:
            new_text = re.sub(r'(?<![\w/.])((?:\.\./)?src/|)%s(?![\w])' % re.escape(old),
                              lambda m: m.group(1) + new, new_text)
            if path.suffix == '.py':
                new_text = re.sub(r"(?<![\w/])%s(?![\w])" % re.escape(old), new, new_text)
        if new_text != text:
            edits[path] = new_text
    for path in sorted(edits):
        print(('would edit ' if dry else 'edit ') + str(path.relative_to(ROOT)))
    if dry:
        return 0
    for old, new in moves.items():
        new.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run(['git', 'mv', str(old), str(new)], cwd=ROOT, check=True)
    for path, text in edits.items():
        path = moves.get(path.resolve(), path)
        path.write_text(text)
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
