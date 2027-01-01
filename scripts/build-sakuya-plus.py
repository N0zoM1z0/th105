#!/usr/bin/env python3
"""Build the stronger Sakuya: a changed executable, its th105c.dat and launcher.

    scripts/repo-python scripts/build-sakuya-plus.py [--data-only | --practice-only]

Writes build/sakuya-plus/. The default build (scripts/probe-game-link.py) must
exist and come from main; only the sources that differ from main are compiled
again, so that build stays as it is. The archive is the output of
extract-patch-data.py with data/character/sakuya/sakuya.pat changed by CHANGES.
th105-practice.exe is scripts/windows/practice-launcher.cpp for the executable
just linked; each link needs a new one.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor
import hashlib
import importlib.util
from pathlib import Path
import re
import struct
import subprocess

import pefile

from linked_pe import pinned_tools

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build/sakuya-plus'
PAT = b'data/character/sakuya/sakuya.pat'

# State flags of a frame (battle/animation/PatResourceContracts.hpp).
STANDING, GRAZING, PROJECTILE_IMMUNE = 0x1, 0x400, 0x4000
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
# New actions (sakuya/SakuyaPlus.hpp) made from Private Square's frames:
# durations of the start-up (its sequences 0 and 2) and recovery (3 and 5).
PRIVATE_SQUARE = 601
TIME_ACTIONS = {
    580: ((2,) * 3 + (1,) * 10, (2,) * 4 + (3,) * 4),  # active after 16 frames
    581: ((3,) * 3 + (2,) * 10, (2,) * 4 + (3,) * 4),  # active after 29
}


def load_script(name):
    spec = importlib.util.spec_from_file_location(name.replace('-', '_'), ROOT / f'scripts/{name}.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def sequences(data):
    """Yield (action, sequence, clash value offset, frames); a frame is its
    (duration offset, state flag offset, has a hitbox, hurtbox range, range)."""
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
            start = at
            duration = at + 16
            at += 19 + (14 if data[at + 18] == 2 else 0)
            flags = at + 41
            at += 49
            at += 1 + (16 if data[at] else 0)
            hurt = at
            at += 1 + 16 * data[at]
            hurt = hurt, at
            boxes = data[at]
            at += 1
            for _ in range(boxes):
                at += 17 + (16 if data[at + 16] else 0)
            frames.append((duration, flags, boxes > 0, hurt, (start, at)))
        yield action, index, head, frames
    if at != len(data):
        raise SystemExit('sakuya.pat does not parse')


def time_action_entries(data):
    square = {index: frames for action, index, _, frames in sequences(data) if action == PRIVATE_SQUARE}
    low, high = square[0][-1][3]
    hurtboxes = data[low:high]  # the later frames are invulnerable and have none
    entries = []
    for action, timings in TIME_ACTIONS.items():
        for durations, parts in zip(timings, ((0, 2), (3, 5)), strict=True):
            frames = [frame for part in parts for frame in square[part]]
            key = action if parts[0] == 0 else -2  # -2 continues the action
            entries.append(struct.pack('<ihhBi', key, 50, 100, 0, len(frames)))
            for (at, flags, _, hurt, (start, end)), duration in zip(frames, durations, strict=True):
                entries[-1] += b''.join((
                    data[start:at], struct.pack('<H', duration), data[at + 2:flags],
                    struct.pack('<I', STANDING), data[flags + 4:hurt[0]], hurtboxes, data[hurt[1]:end]))
    return entries


def strengthen(source):
    data = bytearray(source)
    values = {action: value for value, actions in CLASH_VALUES.items() for action in actions}
    pending = set(CHANGES) | set(values) | set(PROJECTILE_COUNTERS)

    def add_flags(at, flags):
        struct.pack_into('<I', data, at, struct.unpack_from('<I', data, at)[0] | flags)

    for action, index, head, frames in sequences(source):
        if action in values and any(frame[2] for frame in frames):
            struct.pack_into('<h', data, head, values[action])
            pending.discard(action)
        durations, flags = CHANGES.get((action, index), ((), 0))
        for (at, *_), duration in zip(frames, durations, strict=False):
            struct.pack_into('<H', data, at, duration)
        for _, at, *_ in frames:
            add_flags(at, flags)
            if action in PROJECTILE_COUNTERS and data[at + 1] & (REVERSAL_WINDOW_A >> 8):
                add_flags(at, REVERSAL_WINDOW_PROJECTILE)
                pending.discard(action)
        pending.discard((action, index))
    if pending:
        raise SystemExit(f'not in sakuya.pat: {sorted(map(str, pending))}')
    # The stored count exceeds the entries, so leave the end of the file alone.
    at = 3 + 128 * struct.unpack_from('<h', data, 1)[0]
    added = time_action_entries(source)
    count, = struct.unpack_from('<i', data, at)
    return bytes(data[:at]) + struct.pack('<i', count + len(added)) + b''.join(added) + bytes(data[at + 4:])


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
        ['git', 'diff', '--name-only', '--diff-filter=a', 'main', '--', 'src'], cwd=ROOT, check=True,
        capture_output=True, text=True).stdout.split()]  # a new header is only in changed sources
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


def map_symbols(path):
    """(address, name, object) of every symbol in a linker map, by address."""
    return sorted((int(row[2], 16), row[1], row[3]) for row in re.finditer(
        r'^ [0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s.*?(\S+)\s*$',
        path.read_text(errors='replace'), re.M))


def build_practice():
    """Move the launcher's addresses from the default build to this one."""
    game = load_script('probe-game-link')
    base = ROOT / 'build/game-link/application/th105-game.exe'
    image = OUT / 'th105-sakuya-plus.exe'
    source = (ROOT / 'scripts/windows/practice-launcher.cpp').read_text()
    old_hash, new_hash = (hashlib.sha256(path.read_bytes()).hexdigest() for path in (base, image))
    if source.count(old_hash) != 1:
        raise SystemExit('practice-launcher.cpp is for another default build')
    before, after = (map_symbols(path.with_suffix('.map')) for path in (base, image))
    old, new = (pefile.PE(str(path), fast_load=True) for path in (base, image))

    def moved(address):
        start, *symbol = max(row for row in before if row[0] <= address)
        places = {row[0] for row in after if list(row[1:]) == symbol}
        if len(places) != 1:
            raise SystemExit(f'{address:#x}: no single {symbol[0]} in the new map')
        return places.pop() + address - start

    def code(pe, address, size):
        return pe.get_data(address - pe.OPTIONAL_HEADER.ImageBase, size)

    def call_target(pe, address):
        return address + 5 + struct.unpack('<i', code(pe, address + 1, 4))[0]

    def byte_list(data):
        return ', '.join(f'0x{value:02X}' for value in data)

    for site, text in re.findall(r'\{(0x00[0-9A-F]{6}), \{([^}]*)\}\}', source):
        expected = bytes(int(value, 16) for value in text.split(','))
        if code(new, moved(int(site, 16)), len(expected)) != expected:
            raise SystemExit(f'{site}: the health write changed')
    for site, text in re.findall(r'Call = (0x00[0-9A-F]{6});\nconst BYTE \w+\[\] = \{([^}]*)\}', source):
        address = int(site, 16)
        call = code(new, moved(address), 5)
        if call[0] != 0xE8 or call_target(new, moved(address)) != moved(call_target(old, address)):
            raise SystemExit(f'{site}: the call changed')
        source = source.replace(text, byte_list(call))
    source = re.sub(r'0x00[4-7][0-9A-F]{5}\b', lambda m: f'0x{moved(int(m[0], 16)):08X}', source)
    source = source.replace(old_hash, new_hash).replace('th105-reconstructed.exe', image.name)
    generated = OUT / 'practice-launcher.cpp'
    generated.write_text(source)
    tools = pinned_tools(static=True)[0]
    module = OUT / 'obj/practice-launcher.obj'
    return game.run(tools / 'bin/cl.exe', [
        '/nologo', '/c', '/MT', '/O1', '/EHsc', '/D_CRT_SECURE_NO_WARNINGS',
        *('/I' + game.win(tools / name) for name in ('include', 'PlatformSDK/Include')),
        '/Fo' + game.win(module), game.win(generated)], 'practice-compile', OUT) or game.run(
            tools / 'bin/link.exe', [
                '/NOLOGO', '/MANIFEST:NO',
                *('/LIBPATH:' + game.win(tools / name) for name in ('lib', 'PlatformSDK/Lib')),
                game.win(module), 'AdvAPI32.Lib',
                '/OUT:' + game.win(OUT / 'th105-practice.exe')], 'practice-link', OUT)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--source', type=Path, default=ROOT / 'build/game-link/local-data/th105c.dat')
    only = parser.add_mutually_exclusive_group()
    only.add_argument('--data-only', action='store_true', help='write only the archive')
    only.add_argument('--practice-only', action='store_true',
                      help='write only the launcher for the executable already built')
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    if args.practice_only:
        return build_practice()
    with ProcessPoolExecutor(1) as worker:
        archive = worker.submit(build_archive, args.source)
        code = 0 if args.data_only else build_executable() or build_practice()
        archive.result()
    return code


if __name__ == '__main__':
    raise SystemExit(main())
