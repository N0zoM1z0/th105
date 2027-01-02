#!/usr/bin/env python3
"""Build the stronger Sakuya and Patchouli, and Tomori: executable, th105c.dat and launcher.

    scripts/repo-python scripts/build-plus.py [--changed] [--data-only | --practice-only]

Writes build/plus/. The default build (scripts/probe-game-link.py) must
exist and come from main; only the sources that differ from main are compiled
again and new ones added, so that build stays as it is. The archive is the output
of extract-patch-data.py with the .pat files of PLANS changed and the files that
scripts/tomori/make.py (system python3 with PIL and numpy) writes added.
th105-practice.exe is scripts/windows/practice-launcher.cpp for the executable
just linked; each link needs a new one.
"""
import argparse
from concurrent.futures import ProcessPoolExecutor, ThreadPoolExecutor
from dataclasses import dataclass, field
import hashlib
import importlib.util
from pathlib import Path
import re
import shutil
import struct
import subprocess

import pefile

from linked_pe import pinned_tools

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / 'build/plus'
PARTS = 6  # compilers at a time

# State flags of a frame (battle/animation/PatResourceContracts.hpp).
STANDING, ARMORED, GRAZING, PROJECTILE_IMMUNE = 0x1, 0x80, 0x400, 0x4000
REVERSAL_WINDOW_A, REVERSAL_WINDOW_PROJECTILE = 0x8000, 0x40000


@dataclass
class Plan:
    """Changes to one fighter's .pat. The default clash value is 10 or 20 for
    shots and skills and mostly 30 for spells, so a shot of 30 cuts through the
    former and trades with the latter."""
    clash: dict  # value: object actions; raises their sequences with a hitbox
    frames: dict  # (action, sequence): durations of the first frames, added flags
    template: int  # action whose frames the new actions copy
    parts: tuple  # its sequences for the new start-up and recovery
    added: dict  # new action: (start-up durations, recovery durations)
    added_flags: int = STANDING
    counters: tuple = ()  # their counter frames also take projectiles
    faster: dict = field(default_factory=dict)  # action: (duration factor, added flags)


SAKUYA = Plan(
    clash={
        30: (800, 801, 802, 803, 811, 812, 815, 816, 817, 818),  # shots and skills
        40: (850, 853, 856, 857, 858),                           # spell cards
    },
    frames={
        (505, 0): ((1, 1, 1, 2, 1, 2, 1, 2), 0),  # Propelling Silver B, 17 -> 11
        (506, 0): ((2, 2, 2, 2, 2, 2, 2, 2), 0),  # Propelling Silver C, 22 -> 16
        (815, 0): ((6,), 0),                      # its knives hit and block, 31 -> 7
        (540, 0): ((2, 3, 3, 3, 3, 3, 2), 0),     # Magic Star Sword B, 24 -> 19
        (541, 0): ((2, 3, 3, 3, 3, 3, 2), 0),     # Magic Star Sword C
        (560, 0): ((1, 1, 1, 1, 2, 2), GRAZING),  # Vanishing Everything B, 18 -> 8
        (561, 0): ((1, 1, 1, 1, 2, 2), GRAZING),  # Vanishing Everything C
        (560, 3): ((), PROJECTILE_IMMUNE),        # the fall after it
        (561, 3): ((), PROJECTILE_IMMUNE),
        (565, 0): ((2, 2, 2, 1), 0),              # Perfect Maid B, 13 -> 7
        (566, 0): ((2, 2, 2, 1), 0),              # Perfect Maid C
    },
    counters=(565, 566),
    template=601,  # Private Square, for characters/sakuya/SakuyaPlus.hpp
    parts=((0, 2), (3, 5)),
    added={
        580: ((2,) * 3 + (1,) * 10, (2,) * 4 + (3,) * 4),  # active after 16 frames
        581: ((3,) * 3 + (2,) * 10, (2,) * 4 + (3,) * 4),  # active after 29
    },
)
PATCHOULI = Plan(
    clash={
        30: (800, 801, 810, 815, 816, 820, 821, 825, 826, 827, 830, 831, 855),
        40: (850, 851, 854, 856, 857),
    },
    frames={(603, 0): ((2, 2, 2, 6, 2, 2), ARMORED)},  # Royal Flare, 33 -> 16
    faster={
        **dict.fromkeys((400, 401, 402, 404, 405, 406, 407, 409, 410, 411, 412, 413, 414, 415, 416),
                        (0.6, 0)),
        **dict.fromkeys((500, 501, 502, 503, 505, 506, 520, 521, 525, 526, 545, 546, 560, 561, 565,
                         566, 567, 568, 580, 581, 585, 586), (0.6, ARMORED)),
        540: (1, ARMORED), 541: (1, ARMORED),
    },
    template=605,  # Philosopher's Stone, for characters/patchouli/PatchouliPlus.hpp
    parts=((0,), (2,)),
    added={
        595: ((2, 2, 2, 2, 2, 2), (3,) * 5),  # active after 12 frames
        596: ((2, 3, 3, 3, 4, 3), (3,) * 5),  # active after 18
    },
    added_flags=STANDING | ARMORED,
)
PLANS = {
    b'data/character/sakuya/sakuya.pat': SAKUYA,
    b'data/character/patchouli/patchouli.pat': PATCHOULI,
}


def load_script(name):
    spec = importlib.util.spec_from_file_location(name.replace('-', '_'), ROOT / f'scripts/{name}.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def sequences(data):
    """Yield (action, sequence, clash value offset, frames); a frame is its
    (duration offset, state flag offset, has a hitbox, hurtbox range, range).
    Version 3 is TH10.5's; th123's version 5 has longer frames."""
    blend, tail = (16, 30) if data[0] == 5 else (14, 0)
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
            at += 19 + (blend if data[at + 18] == 2 else 0)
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
            at += tail
            frames.append((duration, flags, boxes > 0, hurt, (start, at)))
        yield action, index, head, frames
    if at != len(data):
        raise SystemExit('a .pat file does not parse')


def added_entries(data, plan):
    template = {index: frames for action, index, _, frames in sequences(data) if action == plan.template}
    low, high = template[0][-1][3]
    hurtboxes = data[low:high]  # an invulnerable frame has none of its own
    if set(plan.added) & {action for action, *_ in sequences(data)}:
        raise SystemExit('an added action already exists')
    entries = []
    for action, timings in plan.added.items():
        for key, durations, parts in zip((action, -2), timings, plan.parts, strict=True):  # -2 continues
            frames = [frame for part in parts for frame in template[part]]
            entries.append(struct.pack('<ihhBi', key, 50, 100, 0, len(frames)))
            for (at, flags, _, hurt, (start, end)), duration in zip(frames, durations, strict=True):
                entries[-1] += b''.join((
                    data[start:at], struct.pack('<H', duration), data[at + 2:flags],
                    struct.pack('<I', plan.added_flags), data[flags + 4:hurt[0]], hurtboxes,
                    data[hurt[1]:end]))
    return entries


def strengthen(source, plan):
    data = bytearray(source)
    values = {action: value for value, actions in plan.clash.items() for action in actions}
    pending = set(plan.frames) | set(values) | set(plan.counters) | set(plan.faster)

    def add_flags(at, flags):
        struct.pack_into('<I', data, at, struct.unpack_from('<I', data, at)[0] | flags)

    for action, index, head, frames in sequences(source):
        if action in values and any(frame[2] for frame in frames):
            value, = struct.unpack_from('<h', data, head)
            struct.pack_into('<h', data, head, max(value, values[action]))
            pending.discard(action)
        factor, flags = plan.faster.get(action, (1, 0))
        durations = [max(1, int(struct.unpack_from('<H', data, at)[0] * factor + 0.5)) for at, *_ in frames]
        if action in plan.faster:
            pending.discard(action)
        first, more = plan.frames.get((action, index), ((), 0))
        durations[:len(first)] = first
        if factor != 1 or first:
            for (at, *_), duration in zip(frames, durations, strict=True):
                struct.pack_into('<H', data, at, duration)
        for _, at, *_ in frames:
            add_flags(at, flags | more)
            if action in plan.counters and data[at + 1] & (REVERSAL_WINDOW_A >> 8):
                add_flags(at, REVERSAL_WINDOW_PROJECTILE)
                pending.discard(action)
        pending.discard((action, index))
    if pending:
        raise SystemExit(f'not in the .pat file: {sorted(map(str, pending))}')
    # The stored count exceeds the entries, so leave the end of the file alone.
    at = 3 + 128 * struct.unpack_from('<h', data, 1)[0]
    added = added_entries(source, plan)
    count, = struct.unpack_from('<i', data, at)
    return bytes(data[:at]) + struct.pack('<i', count + len(added)) + b''.join(added) + bytes(data[at + 4:])


def build_archive(source):
    patch = load_script('extract-patch-data')
    entries, plans = [], dict(PLANS)
    for name, content in patch.read_archive(source):
        key = name.lower().replace(b'\\', b'/')
        if key.startswith(patch.KEPT):
            plan = plans.pop(key, None)
            entries.append((name, strengthen(content, plan) if plan else content))
    if plans:
        raise SystemExit(f'not in the archive: {sorted(plans)}')
    made = OUT / 'tomori'
    shutil.rmtree(made, ignore_errors=True)
    subprocess.run(['python3', str(ROOT / 'scripts/tomori/make.py'), str(source.parent), str(made)], check=True)
    files = {str(path.relative_to(made)).encode('cp932'): path.read_bytes()
             for path in sorted(made.rglob('*')) if path.is_file()}
    entries = [entry for entry in entries if entry[0].lower().replace(b'\\', b'/') not in files]
    entries += files.items()
    target = OUT / 'th105c.dat'
    target.unlink(missing_ok=True)
    patch.write_archive(target, entries)
    print(target.relative_to(ROOT))


def build_executable(only_changed=False):
    game = load_script('probe-game-link')
    base = ROOT / 'build/game-link/application'
    sources = lambda kind: [ROOT / name for name in subprocess.run(
        ['git', 'diff', '--name-only', f'--diff-filter={kind}', 'main', '--', 'src'], cwd=ROOT, check=True,
        capture_output=True, text=True).stdout.split()]
    changed, added = sources('a'), [path for path in sources('A') if path.suffix == '.cpp']
    if any(path.suffix != '.cpp' for path in changed):
        raise SystemExit('a header differs from main: this script only rebuilds sources')
    objects = OUT / 'obj'
    objects.mkdir(exist_ok=True)
    flags = [line.strip('"') for line in (base / 'compile.rsp').read_text().split('\n')
             if line.startswith(('/', '"/')) and not line.startswith('/Fo')]
    compiler = pinned_tools(static=True)[0] / 'bin/cl.exe'
    everything = sorted(changed + added, key=lambda path: -path.stat().st_size)
    if only_changed:  # a new header counts as a change of every source that names its folder
        age = lambda path: path.stat().st_mtime if path.exists() else 0
        headers = {path.parent.name: 0 for path in sources('A') if path.suffix == '.hpp'}
        for path in sources('A'):
            if path.suffix == '.hpp':
                headers[path.parent.name] = max(headers[path.parent.name], age(path))
        everything = [path for path in everything if age(objects / f'{path.stem}.obj') < max(
            [age(path), *(when for name, when in headers.items() if f'{name}/' in path.read_text())])]
    with ThreadPoolExecutor(PARTS) as pool:
        codes = list(pool.map(lambda part: game.run(compiler, [
            *(flag.strip() for flag in flags), '/Fo' + game.win(objects) + '\\',
            *(game.win(path) for path in everything[part::PARTS])], f'compile-{part}', OUT),
            range(min(PARTS, len(everything)))))
    if any(codes):
        return 1
    image = OUT / 'th105-plus.exe'
    arguments = (base / 'link.rsp').read_text()
    for path in changed:
        old = game.win(base / 'obj' / f'{path.stem}.obj')
        if arguments.count(old) != 1:
            raise SystemExit(f'{path.stem}.obj is not in the default link')
        arguments = arguments.replace(old, game.win(objects / f'{path.stem}.obj'))
    arguments += ''.join(f'\n{game.win(objects / path.stem)}.obj' for path in added)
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
    image = OUT / 'th105-plus.exe'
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
    parser.add_argument('--changed', action='store_true', help='reuse what an earlier run compiled')
    args = parser.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    if args.practice_only:
        return build_practice()
    made = OUT / 'th105c.dat'
    if args.changed and made.exists() and made.stat().st_mtime > max(
            path.stat().st_mtime for path in [*(ROOT / 'scripts/tomori').glob('*.py'), args.source]):
        return build_executable(True) or build_practice()
    with ProcessPoolExecutor(1) as worker:
        archive = worker.submit(build_archive, args.source)
        code = 0 if args.data_only else build_executable(args.changed) or build_practice()
        archive.result()
    return code


if __name__ == '__main__':
    raise SystemExit(main())
