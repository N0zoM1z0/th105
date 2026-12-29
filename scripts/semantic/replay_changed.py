#!/usr/bin/env python3
"""Replay only the exact units a working-tree change can affect.

A unit is affected when its source closure (#include, following .cpp files)
contains a changed source, when its manifest block changed, or when it
references a symbol whose reccmp-relocations.csv row changed. The list goes
to verify-exact-units.py --units with parallel jobs. After a rename batch has
passed compare_game_code.py, --outside-game leaves out the units whose sources
the game link compiles. Use `--list` to inspect the proposed scope before a
focused replay. Ordinary checkpoints do not require a cold corpus replay.

usage: scripts/repo-python scripts/semantic/replay_changed.py [--base REV] [--jobs N] [--list]
"""
from __future__ import annotations

import argparse
import importlib.util
from pathlib import Path
import re
import subprocess
import sys
import tomllib

ROOT = Path(__file__).resolve().parents[2]
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def changed_files(base: str) -> list[str]:
    out = subprocess.run(['git', 'diff', '--name-only', base, '--'], cwd=ROOT,
                         capture_output=True, text=True, check=True).stdout.split()
    untracked = subprocess.run(['git', 'ls-files', '--others', '--exclude-standard', 'src'], cwd=ROOT,
                               capture_output=True, text=True, check=True).stdout.split()
    return out + untracked


def unit_sources(unit: dict) -> list[str]:
    sources = [unit.get('source')]
    for key in ('linked_coff_sources', 'linked_cil_sources'):
        sources += [s['source'] if isinstance(s, dict) else s for s in unit.get(key, [])]
    return [s for s in sources if s]


_BY_NAME: dict = {}


def by_name() -> dict:
    """Every header under src by file name, for includes resolved through include_dirs."""
    if not _BY_NAME:
        for path in (ROOT / 'src').rglob('*'):
            if path.suffix in ('.h', '.hpp', '.inc', '.inl'):
                _BY_NAME.setdefault(path.name, []).append(path)
    return _BY_NAME


def closure(sources: list[str], cache: dict) -> set[Path]:
    seen, stack = set(), [ROOT / s for s in sources]
    while stack:
        path = stack.pop().resolve()
        if path in seen or not path.is_file():
            continue
        seen.add(path)
        if path not in cache:
            cache[path] = INCLUDE.findall(path.read_text(errors='replace'))
        for name in cache[path]:
            for base in (path.parent, ROOT / 'src'):
                if (base / name).is_file():
                    stack.append(base / name)
                    break
            else:
                stack.extend(by_name().get(Path(name).name, []))
    return seen


def changed_relocation_symbols(base: str) -> set[str]:
    diff = subprocess.run(['git', 'diff', '-U0', base, '--', 'config/reccmp-relocations.csv'], cwd=ROOT,
                          capture_output=True, text=True, check=True).stdout
    return {line[1:].split(',', 1)[0] for line in diff.splitlines()
            if line[:1] in '+-' and not line.startswith(('+++', '---'))}


def changed_manifest_units(base: str, units: dict) -> set[str]:
    try:
        old = tomllib.loads(subprocess.run(['git', 'show', f'{base}:config/match-units.toml'], cwd=ROOT,
                                           capture_output=True, text=True, check=True).stdout)['units']
    except subprocess.CalledProcessError:
        return set(units)
    return {name for name, unit in units.items() if old.get(name) != unit}


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--base', default='HEAD', help='revision to diff against (default HEAD)')
    parser.add_argument('--jobs', type=int, default=12)
    parser.add_argument('--list', action='store_true', help='print the affected units and stop')
    parser.add_argument('--outside-game', action='store_true',
                        help='after compare_game_code.py passed: keep only units with a changed manifest block '
                             'or a source the game link does not compile')
    args = parser.parse_args()
    units = tomllib.loads((ROOT / 'config/match-units.toml').read_text())['units']
    files = changed_files(args.base)
    sources = {(ROOT / f).resolve() for f in files if f.startswith('src/')}
    symbols = changed_relocation_symbols(args.base) if 'config/reccmp-relocations.csv' in files else set()
    plain = {re.sub(r'^[?_@]|@.*$', '', s) for s in symbols if s}
    affected = changed_manifest_units(args.base, units) if 'config/match-units.toml' in files else set()
    game = set()
    if args.outside_game:
        sys.path.insert(0, str(ROOT / 'scripts'))
        spec = importlib.util.spec_from_file_location('probe_game_link', ROOT / 'scripts/probe-game-link.py')
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        game = {(ROOT / 'src' / source).resolve() for source in module.SOURCES}
    cache: dict = {}
    for name, unit in units.items():
        if unit.get('kind') not in ('probe', 'linked_candidate') or name in affected:
            continue
        if game and all((ROOT / source).resolve() in game for source in unit_sources(unit)):
            continue
        paths = closure(unit_sources(unit), cache)
        if paths & sources:
            affected.add(name)
        elif plain and any(re.search(r'\b(%s)\b' % '|'.join(map(re.escape, plain)), p.read_text(errors='replace'))
                           for p in paths):
            affected.add(name)
    affected = sorted(n for n in affected if n in units)
    print(f'{len(files)} changed files, {len(affected)} affected units', file=sys.stderr)
    if args.list or not affected:
        print('\n'.join(affected))
        return 0
    listing = ROOT / 'build/semantic-affected-units.txt'
    listing.parent.mkdir(exist_ok=True)
    listing.write_text('\n'.join(affected) + '\n')
    return subprocess.run([sys.executable, str(ROOT / 'scripts/verify-exact-units.py'), '--units', str(listing),
                           '--jobs', str(args.jobs)], cwd=ROOT).returncode


if __name__ == '__main__':
    raise SystemExit(main())
