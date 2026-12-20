#!/usr/bin/env python3
"""Check that the native game's code and data references follow their symbols.

Position independence (PI) means objects can move inside the image at link
time and every reference still reaches its intended object or member. The
checks, run against a link variant made with
`probe-game-link.py --variant NAME --relocatable`:

1. Absolute references: every 32-bit code operand and aligned data dword that
   points into the image must carry a base relocation. An unrelocated
   in-image value is a fixed address unless it is a recognised constant.
2. Shared storage: writable data symbols with a known target address (exact
   units and reccmp-relocations.csv) must keep the target's relative offsets
   when one lies inside another's proven extent, and no target address may be
   split across separate native storage.
3. Reach: every offset exact code takes from a data symbol (relocation
   addends) must stay inside that symbol's native object.
4. Bulk writes: rep-stos/movs and memset/memcpy calls on a constant global
   destination must stay inside that destination's native object.

Exit status is 1 on an unexplained finding.
"""
from __future__ import annotations

import argparse
import bisect
from collections import Counter, defaultdict
import csv
from pathlib import Path
import re
import struct

import capstone
from capstone import x86
import pefile

import link_alias_abi as abi

ROOT = Path(__file__).resolve().parents[1]

# A fixed address the build carried over would point into the target's image
# range, whatever base the variant uses.
RETAIL_LO, RETAIL_HI = 0x00400000, 0x0075A000
# Unrelocated operands in that range that are values, not addresses.
CONSTANT_OPERANDS = {
    0x400000: 'battle frame flag 0x00400000 and the boost/libpng option bit',
    0x600000: 'libpng transformation mask', 0x600080: 'libpng transformation mask',
    0x602000: 'libpng transformation mask',
    0x564342: 'Vorbis codebook sync pattern "BCV"',
    0x627A62: 'the bytes of the scene key "bzb" stored by value',
}
# Offsets outside a symbol's object whose effective address stays inside it.
REACH_EXCEPTIONS = {
    ('?g_command_pattern_map_left@th105@@3QBEB', -0x30): "indexed by pattern[i] - '0'",
    ('?g_command_pattern_map_right@th105@@3QBEB', -0x30): "indexed by pattern[i] - '0'",
    ('?g_mt19937_state@th105@@3PAIA', -0x4): 'state[index - 1] with index >= 1',
    ('?g_indexed_event_handles@th105@@3PAIA', 0x200): 'one-past-end bound of the 128-entry walk',
}


class Image:
    def __init__(self, directory: Path):
        self.pe = pefile.PE(str(directory / 'th105-game.exe'))
        self.base = self.pe.OPTIONAL_HEADER.ImageBase
        self.size = self.pe.OPTIONAL_HEADER.SizeOfImage
        relocations = getattr(self.pe, 'DIRECTORY_ENTRY_BASERELOC', [])
        self.relocs = {e.rva + self.base for block in relocations for e in block.entries if e.type == 3}
        self.rows = sorted((int(m.group(3), 16), m.group(2), int(m.group(1), 16), m.group(4) == 'f')
                           for m in re.finditer(r'^\s*([0-9a-f]{4}):[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s+(f?)',
                                                (directory / 'th105-game.map').read_text(errors='replace'), re.M))
        self.address = {}
        self.section = {}
        for address, name, section, _ in self.rows:
            self.address.setdefault(name, address)
            self.section[name] = section
        self.data_starts = sorted({a for a, _, s, _ in self.rows if s != 1})
        self.functions = sorted({a for a, _, _, f in self.rows if f})
        self.names = {}
        for address, name, _, _ in self.rows:
            self.names.setdefault(address, name)

    def name(self, address: int) -> str:
        if not hasattr(self, '_keys'):
            self._keys = [r[0] for r in self.rows]
        i = bisect.bisect_right(self._keys, address) - 1
        return f'{self.rows[i][1]}+{address - self.rows[i][0]:#x}' if i >= 0 else hex(address)

    def extent(self, address: int) -> int:
        i = bisect.bisect_right(self.data_starts, address)
        return self.data_starts[i] - address if i < len(self.data_starts) else 1 << 20

    def text(self):
        section = next(s for s in self.pe.sections if s.Name.startswith(b'.text'))
        return self.base + section.VirtualAddress, section.get_data()

    def instructions(self):
        lo, code = self.text()
        md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
        md.detail = True
        starts = [a for a in self.functions if lo <= a < lo + len(code)]
        for i, start in enumerate(starts):
            end = starts[i + 1] if i + 1 < len(starts) else lo + len(code)
            for insn in md.disasm(code[start - lo:end - lo], start):
                yield start, end, insn


def absolute_references(image: Image) -> list[str]:
    if not image.relocs:
        return ['the image has no base relocations; link it with --variant NAME --relocatable']
    lo, code = image.text()
    out, relocated = [], 0
    jump_words = set()
    for start, end, insn in image.instructions():
        relative = insn.group(capstone.CS_GRP_JUMP) or insn.group(capstone.CS_GRP_CALL)
        if insn.id == x86.X86_INS_JMP and insn.operands[0].type == x86.X86_OP_MEM:
            mem = insn.operands[0].mem
            if not mem.base and mem.index and mem.scale == 4 and insn.disp_size == 4 \
                    and insn.address + insn.disp_offset in image.relocs:
                word = mem.disp & 0xffffffff
                while start <= word <= end - 4 and word in image.relocs:
                    destination, = struct.unpack_from('<I', code, word - lo)
                    if not start <= destination < end:
                        break
                    jump_words.add(word)
                    word += 4
        for op in insn.operands:
            if op.type == x86.X86_OP_IMM and not relative and insn.imm_offset:
                at, value = insn.address + insn.imm_offset, op.imm & 0xffffffff
            elif op.type == x86.X86_OP_MEM and insn.disp_offset:
                at, value = insn.address + insn.disp_offset, op.mem.disp & 0xffffffff
            else:
                continue
            if at + 4 > end or struct.unpack_from('<I', code, at - lo)[0] != value:
                continue
            if at in image.relocs:
                relocated += 1
            elif RETAIL_LO <= value < RETAIL_HI and value not in CONSTANT_OPERANDS:
                # Linear decoding can make a fake operand straddle a verified
                # jump-table word, including a byte map just before the table.
                if any(at + delta in jump_words for delta in (-3, -2, -1, 1, 2, 3)):
                    continue
                out.append(f'code {insn.address:#x} {image.name(insn.address)}: {insn.mnemonic} {insn.op_str}')
    print(f'  code: {relocated} relocated operands, {len(out)} unexplained values in the target address range')
    data_findings = []
    for section in image.pe.sections:
        if section.Name.rstrip(b'\0') not in (b'.rdata', b'.data'):
            continue
        raw, start = section.get_data(), image.base + section.VirtualAddress
        for off in range(0, len(raw) - 3, 4):
            value = struct.unpack_from('<I', raw, off)[0]
            if not RETAIL_LO <= value < RETAIL_HI or start + off in image.relocs:
                continue
            chunk = raw[off:off + 4]
            if all(32 <= c < 127 or c in (0, 9, 10, 13) for c in chunk) and sum(32 <= c < 127 for c in chunk) >= 2:
                continue
            data_findings.append((start + off, value))
    # Values found once inside known tables or strings: zlib's fixed Huffman
    # codes, Shift-JIS text and import hint data. Report each owner once.
    owners = defaultdict(list)
    for at, value in data_findings:
        owners[image.name(at).split('+')[0]].append((at, value))
    # Unnamed tables (zlib's fixed codes) sit under whichever symbol precedes
    # them, so compare the values, not their symbol-relative positions.
    image.fixed_data = Counter(value for at, value in data_findings
                               if not image.name(at).startswith(IMPORT_TABLES))
    print(f'  data: {len(data_findings)} unrelocated dwords in the target address range under {len(owners)} symbols '
          '(listed for review with --verbose)')
    return out, owners


def addends(text: str) -> list[int]:
    """Signed relocation addends from a reccmp-relocations.csv cell."""
    values = [int(x, 0) for x in re.split(r'[;,]', text or '0') if x.strip()]
    return [v - (1 << 32) if v >= 1 << 31 else v for v in values]


def relocation_rows():
    return list(csv.DictReader((ROOT / 'config/reccmp-relocations.csv').open(newline='')))


def shared_storage(image, retail=None, rows=None) -> list[str]:
    """A target object's proven extent is its largest relocation addend + 1."""
    retail = abi.target_addresses(ROOT) if retail is None else retail
    rows = relocation_rows() if rows is None else rows
    pairs = [(n, min(r), image.address[n]) for n, r in retail.items()
             if n in image.address and image.section[n] == 3 and len(r) == 1]
    reach = {row['coff_symbol']: max(addends(row.get('addends')) + [0]) + 1 for row in rows}
    out = []
    by_target = defaultdict(set)
    for name, target, native in pairs:
        by_target[target].add(native)
    for target, natives in sorted(by_target.items()):
        if len(natives) > 1:
            out.append(f'target {target:#010x} is split across native ' + ', '.join(map(hex, sorted(natives))))
    pairs.sort(key=lambda p: p[1])
    for i, (name, target, native) in enumerate(pairs):
        for other, target2, native2 in pairs[i + 1:]:
            if target2 >= target + reach.get(name, 1):
                break
            if target2 != target and native2 - native != target2 - target \
                    and (name, target2 - target) not in REACH_EXCEPTIONS:
                out.append(f'{other} is {name}+{target2 - target:#x} in the target but '
                           f'{native2 - native:+#x} in the native image')
    print(f'  shared storage: {len(pairs)} writable symbols with target addresses, {len(out)} splits')
    return out


def readonly_copies(image, retail=None) -> list[str]:
    """Read-only data may be duplicated (one string literal emitted by two
    translation units); every native copy of one target address must hold
    the same bytes, compared up to the shortest copy and, for text, its NUL."""
    retail = abi.target_addresses(ROOT) if retail is None else retail
    image.name(0)
    copies = defaultdict(set)
    for name, addresses in retail.items():
        if name in image.address and image.section.get(name) == 2 and len(addresses) == 1:
            copies[min(addresses)].add(image.address[name])
    out, shared = [], 0
    for target, natives in sorted(copies.items()):
        if len(natives) < 2:
            continue
        shared += 1
        natives = sorted(natives)
        size = min(min(image.extent(a), 0x400) for a in natives)
        blobs = []
        for address in natives:
            raw = bytearray(image.pe.get_data(address - image.base, size))
            for k in range(size - 3):
                if address + k in image.relocs:
                    raw[k:k + 4] = image.name(int.from_bytes(raw[k:k + 4], 'little')).encode()[:4].ljust(4)
            blobs.append(bytes(raw))
        if b'\0' in blobs[0]:
            end = blobs[0].index(b'\0') + 1
            if all(b[:end] == blobs[0][:end] for b in blobs):
                continue
        if any(b != blobs[0] for b in blobs[1:]):
            out.append(f'target {target:#010x} has differing read-only copies at '
                       + ', '.join(f'{a:#x}' for a in natives))
    print(f'  read-only copies: {shared} target addresses emitted more than once, {len(out)} differ')
    return out


def reach_check(image, rows=None) -> list[str]:
    out, checked = [], 0
    for row in relocation_rows() if rows is None else rows:
        name = row['coff_symbol']
        if name not in image.address or image.section[name] == 1:
            continue
        checked += 1
        extent = image.extent(image.address[name])
        for offset in addends(row.get('addends')):
            if (offset < 0 or offset >= extent) and (name, offset) not in REACH_EXCEPTIONS:
                out.append(f'{name} is reached at {offset:+#x}; its native object spans {extent:#x}')
    print(f'  reach: {checked} data symbols, {len(out)} offsets outside their native object')
    return out


def bulk_writes(image: Image) -> list[str]:
    memory = {a for a, n, _, _ in image.rows if n in ('_memset', '_memcpy', '_memmove')}
    out, seen = [], 0
    window = []
    for _, _, insn in image.instructions():
        window = (window + [insn])[-8:]
        target = size = None
        if insn.mnemonic.startswith('rep ') and ('stos' in insn.mnemonic or 'movs' in insn.mnemonic):
            for w in window[:-1]:
                if w.mnemonic in ('mov', 'lea') and len(w.operands) == 2 \
                        and w.operands[0].type == x86.X86_OP_REG:
                    register, source = w.reg_name(w.operands[0].reg), w.operands[1]
                    value = source.imm if source.type == x86.X86_OP_IMM else \
                        source.mem.disp if source.type == x86.X86_OP_MEM and source.mem.base == 0 else None
                    if value is not None and register == 'edi':
                        target = value & 0xffffffff
                    if value is not None and register == 'ecx' and w.mnemonic == 'mov':
                        size = value * (4 if insn.mnemonic.endswith('d') else 1)
        elif insn.mnemonic == 'call' and insn.operands[0].type == x86.X86_OP_IMM \
                and insn.operands[0].imm in memory:
            pushes = [w for w in window[:-1] if w.mnemonic == 'push'][-3:]
            if len(pushes) == 3 and all(p.operands[0].type == x86.X86_OP_IMM for p in pushes):
                size, _, target = (p.operands[0].imm & 0xffffffff for p in pushes)
        if target is None or size is None or not image.data_starts or target < image.data_starts[0]:
            continue
        seen += 1
        i = bisect.bisect_right(image.data_starts, target) - 1
        start = image.data_starts[i]
        if target + size > start + image.extent(start):
            out.append(f'{insn.address:#x} {image.name(insn.address)} writes [{target:#x}, +{size:#x}) '
                       f'past {image.names[start]}')
    print(f'  bulk writes: {seen} with a constant global destination, {len(out)} cross an object')
    return out


IMPORT_TABLES = ('__IMPORT_DESCRIPTOR_', '__NULL_IMPORT_DESCRIPTOR', '__imp_', '\x7f')


def initialized_data(image: Image, other: Image) -> list[str]:
    """Initialized objects keep their contents when the layout changes.

    Initialized bytes do not depend on link order, so the work is in the
    pointers: each relocated dword must reach the same symbol and offset (or,
    for unnamed library data, the same masked bytes). The map gives no object
    sizes, so an object's extent runs to the next symbol; comparison stops at
    a next vtable's RTTI pointer or where both images end a value (a zero or
    pointer byte) before differing, and that tail is not reported."""
    def target(img, value):
        rva = value - img.base
        section = img.pe.get_section_by_rva(rva)
        i = bisect.bisect_right(img._keys, value) - 1
        if section is not None and i >= 0:
            symbol_address, symbol, symbol_section, _ = img.rows[i]
            if symbol_section == img.pe.sections.index(section) + 1 and value - symbol_address < 0x1000:
                return f'{symbol}+{value - symbol_address:#x}'
        raw = bytearray(img.pe.get_data(rva, 16)) if section is not None else bytearray()
        for k in range(0, len(raw) - 3):
            if value + k in img.relocs:
                raw[k:k + 4] = b'RRRR'
        return 'data:' + raw.hex()

    def content(img, name):
        start = img.address[name]
        size = img.extent(start)
        if size > 0x10000:
            return None
        raw = img.pe.get_data(start - img.base, size)
        words = {}
        for at in range(start, start + size - 3):
            if at in img.relocs:
                words[at - start] = target(img, int.from_bytes(raw[at - start:at - start + 4], 'little'))
        return raw, words

    image.name(0)
    other.name(0)
    out, compared, tails = [], 0, 0
    for name, section in image.section.items():
        if section == 1 or other.section.get(name) != section or name.startswith(IMPORT_TABLES):
            continue
        if image.pe.get_section_by_rva(image.address[name] - image.base) is None:
            continue
        a, b = content(image, name), content(other, name)
        if a is None or b is None:
            continue
        compared += 1
        size = min(len(a[0]), len(b[0]))
        for words in (a[1], b[1]):
            for offset, reached in words.items():
                if reached.startswith('??_R4'):
                    size = min(size, offset)
        covered = {o + k for words in (a[1], b[1]) for o in words for k in range(4)}
        for offset in range(size):
            pa, pb = a[1].get(offset), b[1].get(offset)
            if pa is None and pb is None:
                if offset in covered or a[0][offset] == b[0][offset]:
                    continue
            elif pa == pb:
                continue
            boundary = offset > 0 and (offset - 1 in covered or (a[0][offset - 1] == 0 and b[0][offset - 1] == 0))
            if boundary:
                tails += 1
            elif pa is not None or pb is not None:
                out.append(f'{name}+{offset:#x}: reaches {pa} vs {pb}')
            else:
                out.append(f'{name}+{offset:#x}: byte {a[0][offset]:#04x} vs {b[0][offset]:#04x}')
            break
    print(f'  initialized data: {compared} objects compared, {len(out)} differ '
          f'({tails} stop at an unsized tail)')
    return out


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('variant', nargs='?', default='reloc',
                        help='link variant under build/game-link/variants/ (default: reloc)')
    parser.add_argument('--verbose', action='store_true', help='also list unrelocated data dwords')
    parser.add_argument('--against', metavar='VARIANT',
                        help='also compare initialized data with another relocatable variant')
    args = parser.parse_args()
    directory = ROOT / 'build/game-link/variants' / args.variant
    if not (directory / 'th105-game.exe').is_file():
        parser.error(f'missing {directory.relative_to(ROOT)}; run '
                     f'scripts/probe-game-link.py --variant {args.variant} --relocatable')
    image = Image(directory)
    print(f'{directory.relative_to(ROOT)}: base {image.base:#x}, {len(image.relocs)} base relocations')
    code, data_owners = absolute_references(image)
    findings = code + shared_storage(image) + readonly_copies(image) + reach_check(image) + bulk_writes(image)
    if args.against:
        other = Image(ROOT / 'build/game-link/variants' / args.against)
        moved = sum(1 for n, a in image.address.items() if other.address.get(n, a) != a)
        print(f'  against {args.against}: {moved} of {len(image.address)} symbols at a different address')
        findings += initialized_data(image, other)
        absolute_references(other)
        changed = (image.fixed_data - other.fixed_data) + (other.fixed_data - image.fixed_data)
        print(f'  fixed data values: {sum(image.fixed_data.values())} outside import tables, '
              f'{sum(changed.values())} differ between the layouts')
        findings += [f'unrelocated value {value:#x} appears in only one layout' for value in sorted(changed)]
    if args.verbose:
        for owner, items in sorted(data_owners.items(), key=lambda kv: -len(kv[1])):
            print(f'  data {len(items):4} under {owner[:80]}: '
                  + ' '.join(f'{a:#x}->{v:#x}' for a, v in items[:3]))
    for finding in findings:
        print('FINDING', finding)
    return 1 if findings else 0


if __name__ == '__main__':
    raise SystemExit(main())
