#!/usr/bin/env python3
"""Compare battle frame traces from scripts/trace-battle-frames.py.

Frames are keyed by round and frame counter (the counter restarts each
round). Every frame both traces captured must hold identical values; a run
that skipped a frame the reference caught is not a difference. Exit status
is 1 when any common frame differs or the traces share no frames.
"""
import argparse
from pathlib import Path


def load(path: Path) -> tuple[list[str], dict]:
    fields, frames, round_index, last = [], {}, 0, -1
    for line in path.read_text().splitlines():
        if line.startswith('# frame '):
            fields = line.split()[2:]
        if not line or line.startswith('#'):
            continue
        parts = line.split()
        counter = int(parts[0])
        if counter < last:
            round_index += 1
        last = counter
        frames[(round_index, counter)] = parts[1:]
    return fields, frames


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('reference', type=Path)
    parser.add_argument('runs', type=Path, nargs='+')
    args = parser.parse_args()
    fields, reference = load(args.reference)
    failed = False
    for path in args.runs:
        _, run = load(path)
        common = sorted(set(reference) & set(run))
        differing = [key for key in common if reference[key] != run[key]]
        width = len(next(iter(reference.values()), []))
        print(f'{path}: {len(common)} common frames ({len(reference)} reference, {len(run)} run), '
              f'{len(common) * width} values, {len(differing)} frames differ')
        for key in differing[:5]:
            names = [fields[i] if i < len(fields) else str(i)
                     for i, (a, b) in enumerate(zip(reference[key], run[key])) if a != b]
            print(f'  round {key[0]} frame {key[1]}: {", ".join(names[:8])}')
        failed |= bool(differing) or not common
    return 1 if failed else 0


if __name__ == '__main__':
    raise SystemExit(main())
