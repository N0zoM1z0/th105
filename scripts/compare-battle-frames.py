#!/usr/bin/env python3
"""Compare battle frame traces from scripts/trace-battle-frames.py.

Frames are keyed by the local phase counter and the number of counter resets
observed in the trace. The diagnostic's "round" label counts these resets,
which can occur at phase transitions within a round. Shared frames must agree;
frames missing from one trace are not differences. By default, the comparison
exits 1 when a common frame differs or there are no common frames.
With --min-common-frames, inconclusive comparisons exit 2 if no compared run
has a confirmed difference.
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
    parser.add_argument('--min-common-frames', type=int,
                        help='require identical named fields, complete rows and at least this many shared frames')
    args = parser.parse_args()
    minimum = args.min_common_frames
    if minimum is not None and minimum < 1:
        parser.error('--min-common-frames must be positive')
    fields, reference = load(args.reference)
    failed = inconclusive = False
    for path in args.runs:
        run_fields, run = load(path)
        common = sorted(set(reference) & set(run))
        if minimum is not None:
            if not fields or run_fields != fields:
                print(f'{path}: inconclusive: missing or different field names')
                inconclusive = True
                continue
            if any(len(row) != len(fields) for trace in (reference, run) for row in trace.values()):
                print(f'{path}: inconclusive: a row does not match the field count')
                inconclusive = True
                continue
            if len(common) < minimum:
                print(f'{path}: inconclusive: only {len(common)} common frames ({minimum} required; '
                      f'{len(reference)} reference, {len(run)} run)')
                inconclusive = True
                continue
        differing = [key for key in common if reference[key] != run[key]]
        width = len(next(iter(reference.values()), []))
        print(f'{path}: {len(common)} common frames ({len(reference)} reference, {len(run)} run), '
              f'{len(common) * width} values, {len(differing)} frames differ')
        for key in differing[:5]:
            names = [fields[i] if i < len(fields) else str(i)
                     for i, (a, b) in enumerate(zip(reference[key], run[key])) if a != b]
            print(f'  round {key[0]} frame {key[1]}: {", ".join(names[:8])}')
        failed |= bool(differing) or not common
    return 1 if failed else 2 if inconclusive else 0


if __name__ == '__main__':
    raise SystemExit(main())
