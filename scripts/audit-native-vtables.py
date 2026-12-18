#!/usr/bin/env python3
"""Compare every RTTI vtable of the native game with the original executable.

Each original vtable slot points at a target function. Exact units and the
relocation ledger name that function; the link map gives the native address
of the same name (or of the ALTERNATENAME view bound to it). A slot is wrong
when its native pointer is not the function the original slot holds.

When neither side is named (compiler or library code), slots are compared by
sharing: two original slots that hold different functions must not collapse
onto one native function unless both originals are ledger-excluded helpers.

Exit status is 1 when a slot is wrong or an original vtable has no native
counterpart. Run it after scripts/probe-game-link.py.
"""
from __future__ import annotations

import argparse
from collections import defaultdict
import csv
import importlib.util
from pathlib import Path
import re
import struct
import tomllib

import capstone
import pefile

import link_alias_abi as abi

ROOT = Path(__file__).resolve().parents[1]
_spec = importlib.util.spec_from_file_location('th105_compare_function', ROOT / 'scripts' / 'compare-function.py')
COMPARE = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(COMPARE)
TARGET = ROOT / 'resources' / 'th105.exe'
LINK = ROOT / 'build' / 'game-link' / 'application'

# Native classes whose RTTI name differs from the target's. Keys are target
# names; values are the native RTTI names that took their place.
RENAMED = {
    'CDPP_ACK_INFO': 'NetworkAckInfoPacket40', 'CDPP_DELAY': 'NetworkDelayPacket12',
    'CDPP_INPUT': 'InputPacket24', 'CDPP_REPLAY': 'ReplayPacket28',
    'CDPP_REQ_INFO': 'NetworkRequestInfo8', 'CDPP_REQ_REPLAY': 'NetworkRequestReplay10',
    'CDPP_SCENE': 'ScenePacket0C', 'CDPP_SCENE_ACK': 'SceneAckPacket0C',
    'CDPP_TERMINATE': 'NetworkTerminatePacket8', 'CInfoManager': 'CInfoManagerNormal',
    'CRenderer': 'RenderModeManager', 'CBaseEffect': 'BattleBaseEffect',
    'CCriticalSection': 'CriticalSectionWrapper', 'CharacterFrameData': 'PatRecord88',
    'CNetworkUDP': 'NetworkWinsockState314CtorView',
    'CNetworkWinsock': 'NetworkWinsockPolymorphicBase',
    '?$CHandleManager@UNET_PACKET_UDP_BUFFER@@': 'NetworkUdpPacketHandleManager64',
    '?$CHandleManagerEx@VBgmBuffer@@': 'BgmLoadManagerView',
    'ICommandFactory@CScript': 'CCommandFactoryBase@CScript',
    'PatternData': 'EffectResourceGroup',
}


# Native symbols proven equal to a target function outside match-units.toml.
EXACT_ELSEWHERE = {
    # scripts/linked_design_vtables.py compares this override with the target
    # CSprite::render bytes in the linked CSV-loading units.
    '?render_fvf4142@CGage@@UAEXMM@Z': 0x00406BE0,
}


# Native slot functions whose source is a thin call into the exact body for the
# same target address, which LTCG then inlined away. Keyed by symbol pattern.
SOURCE_FORWARDERS = {
    r'^\?(invoke_slot_40_each|update_objects|render_group_each|invoke_slot_30_each|render_each|'
    r'replace_parent_each)@\?\$CharacterObjectManager@':
        'CharacterObjectManagerCtors.cpp calls CharacterObjectManagerRuntime::<same method> explicitly',
    r'^\?(release_all|objects)@\?\$CharacterObjectManager@':
        'CharacterObjectManagerCtors.cpp repeats the one-statement CharacterObjectManagerRuntime body',
}


def vtables(pe: pefile.PE, is_function) -> dict[tuple[str, int], tuple[int, list[int]]]:
    """(RTTI name, object offset) -> (vtable address, function pointers)."""
    base = pe.OPTIONAL_HEADER.ImageBase
    mem = pe.get_memory_mapped_image()
    sections = {s.Name.rstrip(b'\0').decode(): s for s in pe.sections}
    text, rdata = sections['.text'], sections['.rdata']
    tlo, thi = base + text.VirtualAddress, base + text.VirtualAddress + text.Misc_VirtualSize
    rlo, rhi = base + rdata.VirtualAddress, base + rdata.VirtualAddress + rdata.Misc_VirtualSize

    def dword(va):
        return struct.unpack_from('<I', mem, va - base)[0]

    out = {}
    for va in range(rlo, rhi - 8, 4):
        col = dword(va)
        if not rlo <= col < rhi - 20 or dword(col) != 0:
            continue
        td = dword(col + 12)
        if not base <= td + 8 < base + len(mem) - 4:
            continue
        name = bytes(mem[td + 8 - base:td + 8 - base + 512]).split(b'\0')[0]
        if not name.startswith((b'.?AV', b'.?AU')):
            continue
        slots, slot = [], va + 4
        while slot < rhi and tlo <= dword(slot) < thi and is_function(dword(slot)):
            slots.append(dword(slot))
            slot += 4
        out[(name.decode(), dword(col + 4))] = (va + 4, slots)
    return out


def normalize(name: str) -> str:
    """Drop the class/struct tag and the native th105 namespace."""
    core = name[4:].removesuffix('@@')
    core = re.sub(r'@th105(?=@|$)', '', core)
    return RENAMED.get(core, core)


def link_symbols(path: Path) -> tuple[dict[str, int], dict[int, list[str]], dict[str, list[str]]]:
    """Map symbols by name and address, plus the names each object file defines."""
    by_name, by_address, by_object = {}, defaultdict(list), defaultdict(list)
    for m in re.finditer(r'^\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})(?:\s+f)?(?:\s+i)?\s+(\S+\.obj)?',
                         path.read_text(errors='replace'), re.M):
        address = int(m.group(2), 16)
        by_name.setdefault(m.group(1), address)
        by_address[address].append(m.group(1))
        if m.group(3):
            by_object[m.group(3).removesuffix('.obj')].append(m.group(1))
    return by_name, by_address, by_object


def source_stems(source: Path) -> set[str]:
    """Stems of the .cpp files a unit source compiles, following #include."""
    seen, stack = set(), [source]
    while stack:
        path = stack.pop().resolve()
        if path in seen or not path.is_file():
            continue
        seen.add(path)
        for name in re.findall(r'^\s*#\s*include\s*"([^"]+\.cpp)"', path.read_text(errors='replace'), re.M):
            for base in (path.parent, ROOT / 'src', ROOT / 'src' / 'ui'):
                if (base / name).is_file():
                    stack.append(base / name)
                    break
    return {p.stem for p in seen}


def unit_functions():
    """(object stems, symbol_base, target address) for every exact-unit function."""
    units = tomllib.loads((ROOT / 'config' / 'match-units.toml').read_text())['units']
    for unit in units.values():
        sources = [unit.get('source')]
        for key in ('linked_coff_sources', 'linked_cil_sources'):
            sources += [s['source'] if isinstance(s, dict) else s for s in unit.get(key, [])]
        stems = set()
        for source in filter(None, sources):
            stems |= source_stems(ROOT / source)
        for function in unit.get('functions', []):
            if function.get('symbol_base'):
                yield stems, function['symbol_base'], int(function['address'], 16)


class Code:
    """Instruction text of native functions, bounded by the next map symbol."""

    def __init__(self, pe: pefile.PE, by_address: dict[int, list[str]], demangled: dict[str, str]):
        self.pe, self.base = pe, pe.OPTIONAL_HEADER.ImageBase
        self.by_address, self.demangled = by_address, demangled
        self.starts = sorted(by_address)
        self.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        self.md.detail = True

    def key(self, address: int) -> str | None:
        """A symbol name that ignores template arguments and per-function EH data."""
        names = self.by_address.get(address)
        if not names:
            return None
        name = names[0]
        eh = re.match(r'(__ehhandler|__unwindfunclet|__ehfuncinfo|__catchsym|__unwindtable|__tryblocktable)\$', name)
        if eh:
            return eh.group(1)
        text = self.demangled.get(name, name)
        while True:
            stripped = re.sub(r'<[^<>]*>', '', text)
            if stripped == text:
                return stripped
            text = stripped

    def shape(self, start: int) -> list[str]:
        """The body with symbol operands replaced by their keys."""
        out = []
        for line in self.body(start):
            out.append(re.sub(r'0x[0-9a-f]{6,8}', lambda m: self.key(int(m.group(0), 16)) or m.group(0), line))
        return out

    def body(self, start: int) -> list[str]:
        index = self.starts.index(start) if start in self.starts else None
        end = self.starts[index + 1] if index is not None and index + 1 < len(self.starts) else start + 0x400
        code = self.pe.get_data(start - self.base, min(end - start, 0x4000))
        out = []
        for insn in self.md.disasm(code, start):
            text = insn.op_str
            if insn.group(capstone.CS_GRP_JUMP) and re.fullmatch(r'0x[0-9a-f]+', text):
                target = int(text, 16)
                if start <= target < end:
                    text = f'+{target - start:#x}'
            out.append(f'{insn.mnemonic} {text}')
        while out and out[-1].startswith(('int3', 'nop')):
            out.pop()
        return out

    def same(self, a: int, b: int) -> bool:
        return a == b or self.shape(a) == self.shape(b)

    def forwards(self, start: int, targets: set[int]) -> bool:
        """A short adjustor or wrapper whose only call or jump reaches a target."""
        body = self.body(start)
        if len(body) > 24:
            return False
        reached = {int(t.split()[1], 16) for t in body
                   if t.split()[0] in ('call', 'jmp') and re.fullmatch(r'\w+ 0x[0-9a-f]+', t)}
        return bool(reached) and reached <= targets


def function_starts() -> set[int]:
    with (ROOT / 'config' / 'functions.csv').open(newline='') as handle:
        return {int(r['address'], 16) for r in csv.DictReader(handle)}


def excluded_addresses() -> set[int]:
    with (ROOT / 'config' / 'function-origins.csv').open(newline='') as handle:
        return {int(r['address'], 16) for r in csv.DictReader(handle) if r['disposition'] == 'exclude'}


def audit(target_pe, native_pe, native_map):
    named = abi.target_addresses(ROOT)
    for symbol, address in EXACT_ELSEWHERE.items():
        named[symbol].add(address)
    by_name, by_address, by_object = link_symbols(native_map)
    native_of: dict[int, set[int]] = defaultdict(set)
    for symbol, addresses in named.items():
        if symbol in by_name:
            for address in addresses:
                native_of[address].add(by_name[symbol])
    # Resolve each unit function inside the native objects built from the same
    # source text, in either #include direction; some units name functions by
    # pattern, not by decoration.
    sources_by_stem = defaultdict(list)
    for path in (ROOT / 'src').rglob('*.cpp'):
        sources_by_stem[path.stem].append(path)
    object_closure = {stem: set().union(*(source_stems(p) for p in sources_by_stem.get(stem, [])))
                      for stem in by_object}
    for stems, base, address in unit_functions():
        objects = [stem for stem in by_object if stem in stems or object_closure[stem] & stems]
        for stem in objects:
            for symbol in by_object[stem]:
                if COMPARE.is_function_symbol(symbol, base):
                    native_of[address].add(by_name[symbol])
    excluded = excluded_addresses()
    starts = function_starts()
    original = vtables(target_pe, starts.__contains__)
    native = vtables(native_pe, by_address.__contains__)
    tool = abi.find_undname()
    code = Code(native_pe, by_address, abi.demangle_all(list(by_name), tool) if tool else {})
    native_by_key = {(normalize(n), off): key for key, (_, _) in native.items() for n, off in [key]}
    problems, missing, pairs, equivalent = [], [], [], []
    # An abstract slot must stay abstract: the original's _purecall slots hold
    # the native _purecall, not an inherited or invented body.
    purecall_target = next((int(row.split(',')[0], 16) for row in
                            (ROOT / 'config/functions.csv').read_text().splitlines()
                            if row.split(',')[3:4] == ['__purecall']), None)
    purecall_native = by_name.get('__purecall')
    for key, (vt, slots) in sorted(original.items()):
        nkey = native_by_key.get((normalize(key[0]), key[1]))
        if nkey is None:
            missing.append(key)
            continue
        pairs.append((key, nkey))
        nvt, nslots = native[nkey]
        if len(nslots) < len(slots):
            # A trailing original slot past the native table matters only for
            # an abstract base whose derived tables are compared separately.
            problems.append(('short', key, len(nslots), slots[len(nslots):], None))
        for index, (orig, new) in enumerate(zip(slots, nslots)):
            if orig == purecall_target and purecall_native is not None:
                if new != purecall_native:
                    problems.append(('slot', key, index * 4, orig, new, {purecall_native}))
                continue
            expected = native_of.get(orig)
            forwarder = next((reason for pattern, reason in SOURCE_FORWARDERS.items()
                              if any(re.match(pattern, n) for n in by_address.get(new, ()))), None)
            if forwarder and not (expected and new in expected):
                equivalent.append(('source', key, index * 4, new, expected or set()))
                continue
            if not expected:
                if orig not in excluded:
                    # Authored target code with no native counterpart in this slot.
                    problems.append(('unlinked', key, index * 4, orig, new, None))
                continue
            if new in expected:
                continue
            if any(code.same(new, e) for e in expected):
                equivalent.append(('identical', key, index * 4, new, expected))
            elif code.forwards(new, expected):
                equivalent.append(('forwarder', key, index * 4, new, expected))
            else:
                problems.append(('slot', key, index * 4, orig, new, expected))
    # Sharing: original slots holding different functions must stay different.
    holder: dict[int, set[int]] = defaultdict(set)
    for key, nkey in pairs:
        for orig, new in zip(original[key][1], native[nkey][1]):
            holder[new].add(orig)
    for new, origs in sorted(holder.items()):
        distinct = {o for o in origs if o not in excluded}
        if len(distinct) < 2:
            continue
        expected = set().union(*(native_of.get(o, set()) for o in distinct))
        if all(new in native_of.get(o, {new}) or any(code.same(new, e) for e in native_of.get(o, ()))
               for o in distinct):
            continue
        problems.append(('merged', None, new, sorted(distinct), expected))
    return problems, missing, pairs, equivalent, by_address, original, native


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--image', type=Path, default=LINK / 'th105-game.exe')
    parser.add_argument('--map', type=Path, default=LINK / 'th105-game.map')
    parser.add_argument('--verbose', action='store_true', help='also list slots accepted by code equivalence')
    args = parser.parse_args()
    problems, missing, pairs, equivalent, by_address, original, native = audit(
        pefile.PE(str(TARGET), fast_load=True), pefile.PE(str(args.image), fast_load=True), args.map)

    def name(address):
        return by_address.get(address, [f'{address:#010x}'])[0]

    failed = False
    for problem in problems:
        kind = problem[0]
        if kind == 'unlinked':
            _, key, offset, orig, new, _ = problem
            failed = True
            print(f'UNLINKED {key[0]}+{key[1]:#x} slot {offset:#x}: target {orig:#010x} has no native '
                  f'symbol; the native slot holds {name(new)}')
        elif kind == 'slot':
            _, key, offset, orig, new, expected = problem
            failed = True
            print(f'SLOT   {key[0]}+{key[1]:#x} slot {offset:#x}: target {orig:#010x} is native '
                  + ', '.join(name(e) for e in sorted(expected)) + f'; the native slot holds {name(new)}')
        elif kind == 'merged':
            _, _, new, origs, _ = problem
            failed = True
            print(f'MERGED native {name(new)} fills slots that hold '
                  + ', '.join(f'{o:#010x}' for o in origs) + ' in the target')
        elif kind == 'short':
            _, key, count, extra, _ = problem
            print(f'short  {key[0]}+{key[1]:#x}: native table has {count} slots; target continues with '
                  + ', '.join(f'{o:#010x}' for o in extra))
    for key in missing:
        failed = True
        print(f'MISSING {key[0]}+{key[1]:#x}: no native vtable with this RTTI name')
    if args.verbose:
        for kind, key, offset, new, expected in equivalent:
            print(f'{kind:9} {key[0]}+{key[1]:#x} slot {offset:#x}: {name(new)} for '
                  + ', '.join(name(e) for e in sorted(expected)))
    slots = sum(len(original[k][1]) for k, _ in pairs)
    print(f'{len(original)} target vtables, {len(pairs)} paired, {slots} slots compared, '
          f'{len(equivalent)} equivalent by code, '
          f'{sum(p[0] in ("slot", "merged", "unlinked") for p in problems)} wrong, {len(missing)} unpaired')
    return 1 if failed else 0


if __name__ == '__main__':
    raise SystemExit(main())
