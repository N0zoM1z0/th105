#!/usr/bin/env python3
"""Build the stronger Sakuya: a changed executable and its th105c.dat.

    scripts/repo-python scripts/build-sakuya-plus.py [--data-only]

Writes build/sakuya-plus/. The default build (scripts/probe-game-link.py) must
exist and come from main; only the sources that differ from main are compiled
again, so that build stays as it is. The archive is the output of
extract-patch-data.py with data/character/sakuya/sakuya.pat changed by CHANGES.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
import importlib.util
from pathlib import Path
import struct
import subprocess

from linked_pe import pinned_tools

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build/sakuya-plus'
PAT = b'data/character/sakuya/sakuya.pat'

# State flags of a frame (battle/animation/PatResourceContracts.hpp).
GRAZING, PROJECTILE_IMMUNE = 0x400, 0x4000
REVERSAL_WINDOW_A, REVERSAL_WINDOW_PROJECTILE = 0x8000, 0x40000

# Clash value of the sequences that carry a hitbox. Other fighters' shots and
# skills have 10 or 20 and most of their spells 30, so these cut through the
# former and trade with the latter.
CLASH_VALUES = {
    30: (800, 801, 802, 803, 811, 812, 815, 816, 817, 818),  # shots and skills
    40: (850, 853, 856, 857, 858),                           # spell cards
}
# (action, sequence): durations of the first frames, flags added to all frames.
CHANGES = {
    (505, 0): ((1, 1, 1, 2, 1, 2, 1, 2), 0),              # Propelling Silver B, 17 -> 11
    (506, 0): ((2, 2, 2, 2, 2, 2, 2, 2), 0),              # Propelling Silver C, 22 -> 16
    (815, 0): ((6,), 0),                                  # its knives hit and block, 31 -> 7
    (540, 0): ((2, 3, 3, 3, 3, 3, 2), 0),                 # Magic Star Sword B, 24 -> 19
    (541, 0): ((2, 3, 3, 3, 3, 3, 2), 0),                 # Magic Star Sword C
    (560, 0): ((1, 1, 1, 1, 2, 2), GRAZING),              # Vanishing Everything B, 18 -> 8
    (561, 0): ((1, 1, 1, 1, 2, 2), GRAZING),              # Vanishing Everything C
    (560, 3): ((), PROJECTILE_IMMUNE),                    # the fall after it
    (561, 3): ((), PROJECTILE_IMMUNE),
    (565, 0): ((2, 2, 2, 1), 0),                          # Perfect Maid B, 13 -> 7
    (566, 0): ((2, 2, 2, 1), 0),                          # Perfect Maid C
}
PROJECTILE_COUNTERS = (565, 566)  # their counter frames also take projectiles


def load_script(name):
    spec = importlib.util.spec_from_file_location(name.replace('-', '_'), ROOT / f'scripts/{name}.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def sequences(data):
    """Yield (action, sequence, clash value offset, frames); a frame is its
    (duration offset, state flag offset, has a hitbox)."""
    at = 3 + 128 * struct.unpack_from('<h', data, 1)[0] + 4
    action = index = None
    while at < len(data):
        key, = struct.unpack_from('<i', data, at)
        at += 4
        if key == -1:  # alias
            at += 8
            continue
        action, index = (action, index + 1) if key == -2 else (key, 0)
        head, count = at, struct.unpack_from('<i', data, at + 5)[0]
        at += 9
        frames = []
        for _ in range(count):
            duration = at + 16
            at += 19 + (14 if data[at + 18] == 2 else 0)
            flags = at + 41
            at += 49
            at += 1 + (16 if data[at] else 0)
            at += 1 + 16 * data[at]
            boxes = data[at]
            at += 1
            for _ in range(boxes):
                at += 17 + (16 if data[at + 16] else 0)
            frames.append((duration, flags, boxes > 0))
        yield action, index, head, frames
    if at != len(data):
        raise SystemExit('sakuya.pat does not parse')


def strengthen(source):
    data = bytearray(source)
    values = {action: value for value, actions in CLASH_VALUES.items() for action in actions}
    pending = set(CHANGES) | set(values) | set(PROJECTILE_COUNTERS)

    def add_flags(at, flags):
        struct.pack_into('<I', data, at, struct.unpack_from('<I', data, at)[0] | flags)

    for action, index, head, frames in sequences(source):
        if action in values and any(hits for _, _, hits in frames):
            struct.pack_into('<h', data, head, values[action])
            pending.discard(action)
        durations, flags = CHANGES.get((action, index), ((), 0))
        for (at, _, _), duration in zip(frames, durations, strict=False):
            struct.pack_into('<H', data, at, duration)
        for _, at, _ in frames:
            add_flags(at, flags)
            if action in PROJECTILE_COUNTERS and data[at + 1] & (REVERSAL_WINDOW_A >> 8):
                add_flags(at, REVERSAL_WINDOW_PROJECTILE)
                pending.discard(action)
        pending.discard((action, index))
    if pending:
        raise SystemExit(f'not in sakuya.pat: {sorted(map(str, pending))}')
    return bytes(data)


def build_archive(source):
    patch = load_script('extract-patch-data')
    entries = [(name, strengthen(content) if name.lower().replace(b'\\', b'/') == PAT else content)
               for name, content in patch.read_archive(source)
               if name.lower().replace(b'\\', b'/').startswith(patch.KEPT)]
    target = OUT / 'th105c.dat'
    target.unlink(missing_ok=True)
    patch.write_archive(target, entries)
    print(target.relative_to(ROOT))


def build_executable():
    game = load_script('probe-game-link')
    base = ROOT / 'build/game-link/application'
    changed = [ROOT / name for name in subprocess.run(
        ['git', 'diff', '--name-only', 'main', '--', 'src'], cwd=ROOT, check=True,
        capture_output=True, text=True).stdout.split()]
    if any(path.suffix != '.cpp' for path in changed):
        raise SystemExit('a header differs from main: this script only rebuilds sources')
    objects = OUT / 'obj'
    objects.mkdir(exist_ok=True)
    flags = [line.strip('"') for line in (base / 'compile.rsp').read_text().split('\n')
             if line.startswith(('/', '"/')) and not line.startswith('/Fo')]
    code = game.run(pinned_tools(static=True)[0] / 'bin/cl.exe', [
        *(flag.strip() for flag in flags), '/Fo' + game.win(objects) + '\\',
        *(game.win(path) for path in changed)], 'compile', OUT)
    if code:
        return code
    image = OUT / 'th105-sakuya-plus.exe'
    arguments = (base / 'link.rsp').read_text()
    for path in changed:
        old = game.win(base / 'obj' / f'{path.stem}.obj')
        if arguments.count(old) != 1:
            raise SystemExit(f'{path.stem}.obj is not in the default link')
        arguments = arguments.replace(old, game.win(objects / f'{path.stem}.obj'))
    for suffix in ('.exe', '.map'):
        arguments = arguments.replace(':' + game.win(base / f'th105-game{suffix}'),
                                      ':' + game.win(image.with_suffix(suffix)))
    return game.run(pinned_tools(static=True)[0] / 'bin/link.exe',
                    [line.strip().strip('"') for line in arguments.split('\n') if line.strip()], 'link', OUT)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--source', type=Path, default=ROOT / 'build/game-link/local-data/th105c.dat')
    parser.add_argument('--data-only', action='store_true', help='write only the archive')
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    with ProcessPoolExecutor(1) as worker:
        archive = worker.submit(build_archive, args.source)
        code = 0 if args.data_only else build_executable()
        archive.result()
    return code


if __name__ == '__main__':
    raise SystemExit(main())
