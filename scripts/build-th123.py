#!/usr/bin/env python3
"""Put the stronger Sakuya and Patchouli, and Tomori, into th123 (1.10a).

    scripts/repo-python scripts/build-th123.py [compile] [link] [data]

build/th123 needs the player's own th123.exe and th123a.dat to th123c.dat. The
three fighters are compiled from src/ against headers with th123's layout, and
linked into new sections behind its last one; scripts/th123/src connects them.
Everything else, also th123's new skills, runs its original code. The result is
th123-plus.exe, th123-practice.exe (player one's health never drops) and
th123c.dat in build/th123/plus.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import importlib.util
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path[:0] = [str(ROOT / 'scripts')]
from linked_pe import pinned_tools
from th123 import data, layout, symbols
from th123.linker import Image, Linker

OUT = ROOT / 'build/th123'
TREE = OUT / 'src'
SOURCE = ROOT / 'build/game-link/local-data/th105c.dat'  # TH10.5's move data
TARGET = OUT / 'th123.exe'
TARGET_SHA256 = 'f0db93660ceb8635a1921e0ba4686fcfbd5c492311dee6ef7061b7bada16731e'
PARTS = 8
SIZES = {
    'CharacterFrameData': 0xA8,
    'AttackObjectState': 0x1F4, 'AttackObject': 0x34C, 'CharacterObject': 0x364, 'Character': 0x7D0,
    'CharacterEx': 0x890, 'SakuyaObject': 0x3AC, 'PatchouliObject': 0x3AC, 'KomachiObject': 0x3AC,
    'Sakuya': 0x894, 'Patchouli': 0x8A4,
}
SOURCES = [
    *(f'characters/{who}/{who.capitalize()}{part}.cpp' for who in ('sakuya', 'patchouli', 'tomori')
      for part in ('ActionInitialization', 'ActionState', 'InputPolicy', 'ObjectActionEntry', 'ObjectUpdate')),
    'characters/tomori/TomoriMovement.cpp', 'characters/tomori/TomoriStoryCommands.cpp',
    'characters/FighterCommandFlags.cpp',
]


def load_script(name):
    spec = importlib.util.spec_from_file_location(name.replace('-', '_'), ROOT / f'scripts/{name}.py')
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def compile_sources():
    game = load_script('probe-game-link')
    layout.copy_sources(ROOT / 'src', TREE, SIZES)
    (TREE / 'th123').mkdir(exist_ok=True)
    for path in (ROOT / 'scripts/th123/src').iterdir():
        (TREE / 'th123' / path.name).write_bytes(path.read_bytes())
    flags = []
    for line in (ROOT / 'build/game-link/application/compile.rsp').read_text().split('\n'):
        line = line.strip().strip('"')
        if line.startswith('/') and line not in ('/GL', '/GS') and not line.startswith(('/Fo', '/MP')):
            flags.append(line.replace(game.win(ROOT / 'src'), game.win(TREE)))
    objects = OUT / 'obj'
    objects.mkdir(exist_ok=True)
    compiler = pinned_tools(static=True)[0] / 'bin/cl.exe'
    files = [TREE / name for name in SOURCES] + sorted((TREE / 'th123').glob('*.cpp'))
    files.sort(key=lambda path: -path.stat().st_size)
    with ThreadPoolExecutor(PARTS) as pool:
        codes = list(pool.map(lambda part: game.run(compiler, [
            *flags, '/GS-', '/Fo' + game.win(objects) + '\\', *(game.win(path) for path in files[part::PARTS])],
            f'compile-{part}', OUT), range(min(PARTS, len(files)))))
    if any(codes):
        raise SystemExit(1)


class Externals:
    """Addresses of th123 by the decorated name the compiler wrote."""
    def __init__(self, moved):
        self.plain = {**symbols.FUNCTIONS, **symbols.GLOBALS, **{'original_' + name: address for name, address in
                      [*symbols.ORIGINALS.items(), *moved.items()]}}

    def find(self, name):
        match = re.match(r'\?(\w+)@', name)
        return symbols.RUNTIME.get(name) or (match and self.plain.get(match[1]))

    def __contains__(self, name):
        return self.find(name) is not None

    def __getitem__(self, name):
        return self.find(name)


def dword(value):
    return struct.pack('<I', value)


def jump(at, to, call=False):
    return (b'\xE8' if call else b'\xE9') + struct.pack('<i', to - at - 5)


def add_detours(image):
    """Append copies of the instructions that jumps replace; {name: its copy}."""
    at, code, moved = image.next_address(), b'', {}
    for name, (entry, size) in symbols.DETOURS.items():
        moved[name] = at + len(code)
        code += image.read(entry, size)
        code += jump(at + len(code), entry + size)
    image.append('.pjump', at, code, 0x60000020)
    return moved


def widen_select(image, linker):
    """Room for one more fighter on the character select screen."""
    for at, size in symbols.SELECT_ALLOCATIONS.items():
        image.patch(at, b'\x68' + dword(size), b'\x68' + dword(symbols.SELECT_SIZE))
        image.patch(at + 5, jump(at + 5, symbols.RUNTIME['??2@YAPAXI@Z'], call=True),
                    jump(at + 5, linker.plain('hook_allocate_select'), call=True))
    for at, (old, new) in symbols.SELECT_OFFSETS.items():
        image.patch(at, dword(old), dword(new))
    for at, (old, new) in symbols.SELECT_CODE.items():
        image.patch(at, bytes.fromhex(old), bytes.fromhex(new))
    at, old = symbols.SELECT_TABLE
    image.patch(at, dword(old), dword(linker.plain('g_select_characters')))


def link_image():
    original = TARGET.read_bytes()
    if hashlib.sha256(original).hexdigest() != TARGET_SHA256:
        raise SystemExit(f'{TARGET} is not th123.exe 1.10a')
    image = Image(original)
    moved = add_detours(image)
    linker = Linker(image.next_address(), Externals(moved))
    for path in sorted((OUT / 'obj').glob('*.obj')):
        linker.add(path)
    hooks = [name for name in linker.defined if name.startswith('?hook_')]
    sections = linker.link([*hooks, *symbols.TOMORI_SLOTS.values(),
                            *(name for name in linker.defined if re.match(r'\?g_(tomori_vtable|select_characters|practice)@', name))])
    if linker.initializers:
        raise SystemExit('th123 does not run initializers of added globals')
    for (name, content), flags in zip(sections.items(),
                                      (0x60000020, 0x40000040, 0xC0000040, 0xC0000080)):
        if content:
            image.append(name, linker.places[name], content, flags, zeroed=name == '.pbss')

    for name, (entry, size) in symbols.DETOURS.items():
        code = jump(entry, linker.plain('hook_' + name))
        image.patch(entry, image.read(entry, size), code + b'\x90' * (size - 5))
    size, start = image.rows()[1][:2]  # .rdata
    tables = image.read(image.base + start, size)
    for name, address in symbols.ORIGINALS.items():
        places = [at for at in range(0, len(tables) - 3, 4) if tables[at:at + 4] == dword(address)]
        if not places:
            raise SystemExit(f'no vtable has {name}')
        for at in places:
            image.patch(image.base + start + at, dword(address), dword(linker.plain('hook_' + name)))
    table = linker.plain('g_tomori_vtable')
    image.write(table, image.read(symbols.KOMACHI_VTABLE, 4 * 25))
    for slot, name in symbols.TOMORI_SLOTS.items():
        image.write(table + 4 * slot, dword(linker.symbol(name)))
    widen_select(image, linker)
    # The table of safe exception handlers does not list those of the added code.
    struct.pack_into('<II', image.data, image.pe + 24 + 96 + 8 * 10, 0, 0)
    (OUT / 'plus/th123-plus.exe').write_bytes(image.data)
    image.write(linker.plain('g_practice'), dword(1))
    (OUT / 'plus/th123-practice.exe').write_bytes(image.data)
    (OUT / 'th123-plus.map').write_text(''.join(
        f'{linker.address(place):08x} {name}\n' for name, place in sorted(
            linker.defined.items(), key=lambda item: linker.address(item[1]))
        if place[0].sections[place[1]].used))
    print('th123-plus.exe and th123-practice.exe in build/th123/plus:', len(hooks), 'hooks')


def build_archive():
    """th123c.dat with the changed files; the game looks there first."""
    plus = load_script('build-plus')
    codec = load_script('extract-patch-data')
    plain = lambda name: name.lower().replace(b'\\', b'/').decode('latin-1')
    entries = codec.read_archive(OUT / 'th123c.dat')
    old = {plain(name): content for name, content in codec.read_archive(SOURCE)
           if plain(name) in data.TRANSPLANTED}
    changed = {plain(name): data.strengthened(plain(name), content, old[plain(name)], plus)
               for name, content in entries if plain(name) in data.TRANSPLANTED}
    made = OUT / 'tomori'
    shutil.rmtree(made, ignore_errors=True)
    subprocess.run(['python3', str(ROOT / 'scripts/tomori/make.py'), str(SOURCE.parent), str(made), str(OUT)],
                   check=True)
    own = {path.relative_to(made).as_posix(): path.read_bytes() for path in sorted(made.rglob('*')) if path.is_file()}
    target = OUT / 'plus/th123c.dat'
    target.unlink(missing_ok=True)
    codec.write_archive(target, [
        *((name, changed.get(plain(name), content)) for name, content in entries),
        *((name.encode('cp932'), content) for name, content in data.own_character(own, plus.sequences).items())])
    print(target.relative_to(ROOT), len(changed), 'changed,', len(own), 'added')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('steps', nargs='*', default=[], metavar='STEP',
                        help='compile, link or data; all without one')
    steps = parser.parse_args().steps or ['compile', 'link', 'data']
    (OUT / 'plus').mkdir(exist_ok=True)
    if 'compile' in steps:
        compile_sources()
    if 'link' in steps:
        link_image()
    if 'data' in steps:
        build_archive()


if __name__ == '__main__':
    main()
