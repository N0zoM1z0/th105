#!/usr/bin/env python3
"""Check that two relocatable game links contain the same machine code.

usage: scripts/repo-python scripts/semantic/compare_game_code.py OLD.exe NEW.exe NEW.map

A rename must not change code, but it can change the order in which the linker
lays functions out. Each function of NEW is therefore searched in OLD's .text
with its relocated operands and the branches that leave it masked out. Every
function must occur; the ones that do not are printed. Covers the sources that
no exact unit compiles. Masked operands mean this does not see a reference
that moved to another symbol: the link audits cover that.
"""
import bisect
import re
import struct
import sys
from pathlib import Path

import capstone


def load(path):
    data = Path(path).read_bytes()
    pe = struct.unpack_from('<I', data, 60)[0]
    count, optional = struct.unpack_from('<H', data, pe + 6)[0], struct.unpack_from('<H', data, pe + 20)[0]
    base = struct.unpack_from('<I', data, pe + 24 + 28)[0]
    sections = {}
    for i in range(count):
        name, size, rva, raw_size, raw = struct.unpack_from('<8sIIII', data, pe + 24 + optional + 40 * i)
        sections.setdefault(name.rstrip(b'\0').decode(), (rva, data[raw:raw + min(size, raw_size)]))
    relocs, (rva, blob), at = set(), sections['.reloc'], 0
    while at + 8 <= len(blob):
        page, size = struct.unpack_from('<II', blob, at)
        if not size:
            break
        for (entry,) in struct.iter_unpack('<H', blob[at + 8:at + size]):
            if entry >> 12 == 3:
                relocs.add(page + (entry & 0xfff))
        at += size
    return base, sections['.text'], relocs


def main() -> int:
    _, (old_rva, old), old_relocs = load(sys.argv[1])
    base, (new_rva, new), relocs = load(sys.argv[2])
    names = {}
    for line in Path(sys.argv[3]).read_text(errors='replace').splitlines():
        m = re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{8})\s', line)
        if m and new_rva <= int(m.group(2), 16) - base < new_rva + len(new):
            names.setdefault(int(m.group(2), 16) - base, m.group(1))
    starts = sorted(names) + [new_rva + len(new)]
    function_starts = set(names)
    # Relocated dwords are zeroed on both sides, so they compare equal only to each other.
    def zeroed(text, rva, where):
        out = bytearray(text)
        for r in where:
            if rva <= r <= rva + len(text) - 4:
                out[r - rva:r - rva + 4] = bytes(4)
        return bytes(out)
    old, new = zeroed(old, old_rva, old_relocs), zeroed(new, new_rva, relocs)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    missing, checked = [], 0
    for start, end in zip(starts, starts[1:]):
        body = new[start - new_rva:end - new_rva].rstrip(b'\xcc')
        if not body:
            continue
        checked += 1
        # Alignment padding (two or more int3) can separate a named function
        # from unnamed code the map does not list; compare the pieces apart.
        pieces, piece, run = [], [], []
        for address, size, mnemonic, operands in md.disasm_lite(body, start):
            if mnemonic == 'int3':
                run.append((address, size, mnemonic, operands))
                continue
            if len(run) >= 2 and piece:
                pieces.append(piece)
                piece = []
            elif run:
                piece.extend(run)
            run = []
            piece.append((address, size, mnemonic, operands))
        if piece:
            pieces.append(piece)
        for piece in pieces:
            first = piece[0][0]
            last_end = piece[-1][0] + piece[-1][1]
            chunk = body[first - start:last_end - start]
            if last_end - start < len(body) and piece is pieces[-1]:
                chunk = body[first - start:]   # undecoded tail (data, tables) stays literal
            pattern, cursor = b'', 0
            for address, size, mnemonic, operands in piece:
                if size >= 5 and (mnemonic == 'call' or mnemonic[0] == 'j') and re.fullmatch(r'0x[0-9a-f]+', operands):
                    if not start <= int(operands, 16) < start + len(body):
                        hole = address - first + size - 4
                        pattern += re.escape(chunk[cursor:hole]) + b'.{4}'
                        cursor = hole + 4
            tail = chunk[cursor:]
            if piece is pieces[-1] and last_end - start < len(body):
                # Code after an embedded table is not decoded: mask rel32
                # calls and jumps whose target is a function start.
                decoded = last_end - first - cursor
                at = max(decoded, 0)
                while at + 5 <= len(tail):
                    if tail[at] in (0xe8, 0xe9):
                        target = first + cursor + at + 5 + struct.unpack_from('<i', tail, at + 1)[0]
                        if target in function_starts:
                            pattern += re.escape(tail[:at + 1]) + b'.{4}'
                            tail = tail[at + 5:]
                            at = 0
                            continue
                    at += 1
            pattern += re.escape(tail)
            if not re.search(pattern, old, re.S):
                missing.append((names[start], len(body)))
                break
    for name, size in missing:
        print(f'{size:7} {name}')
    print(f'{checked} functions, {len(missing)} without an identical body in {sys.argv[1]}')
    return 1 if missing else 0


if __name__ == '__main__':
    raise SystemExit(main())
