#!/usr/bin/env python3
"""Write a th105c.dat holding only the fighter, effect and sound data of another one.

    python3 scripts/extract-patch-data.py SOURCE/th105c.dat OUTPUT/th105c.dat

The 1.06a executable needs the animation sequences and effects added after 1.00.
A translated th105c.dat carries them next to translated text and menus. This
keeps data/character, data/effect and data/se, so text and menus still come from
th105a.dat and th105b.dat.
"""
import argparse
from pathlib import Path
import random
import struct

KEPT = (b'data/character/', b'data/effect/', b'data/se/')
XOR = [bytes(value ^ key for value in range(256)) for key in range(256)]


def index_cipher(data):
    """The archive index cipher, which is its own inverse."""
    state = [len(data) + 6]
    for i in range(1, 624):
        state.append((1812433253 * (state[-1] ^ (state[-1] >> 30)) + i) & 0xFFFFFFFF)
    twister = random.Random()
    twister.setstate((3, (*state, 624), None))
    key, step, out = 0xC5, 0x83, bytearray()
    for value in data:
        out.append(value ^ (twister.getrandbits(32) & 0xFF) ^ key)
        key, step = (key + step) & 0xFF, (step + 0x53) & 0xFF
    return bytes(out)


def file_cipher(data, offset):
    return data.translate(XOR[((offset >> 1) | 0x23) & 0xFF])


def read_archive(path):
    data = path.read_bytes()
    count, size = struct.unpack_from('<HI', data)
    index = index_cipher(data[6:6 + size])
    entries, at = [], 0
    for _ in range(count):
        offset, length, name_length = struct.unpack_from('<IIB', index, at)
        at += 9 + name_length
        entries.append((index[at - name_length:at], file_cipher(data[offset:offset + length], offset)))
    return entries


def write_archive(path, entries):
    size = sum(9 + len(name) for name, _ in entries)
    offset, index, body = 6 + size, b'', []
    for name, content in entries:
        index += struct.pack('<IIB', offset, len(content), len(name)) + name
        body.append(file_cipher(content, offset))
        offset += len(content)
    with path.open('xb') as out:
        out.write(struct.pack('<HI', len(entries), size) + index_cipher(index) + b''.join(body))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path, help='must not exist yet')
    args = parser.parse_args()
    kept = [entry for entry in read_archive(args.source)
            if entry[0].lower().replace(b'\\', b'/').startswith(KEPT)]
    if not any(name.lower().endswith(b'.pat') for name, _ in kept):
        parser.error(f'{args.source} has no fighter data')
    write_archive(args.output, kept)
    if read_archive(args.output) != kept:
        raise SystemExit('the written archive does not read back')
    print(f'{len(kept)} files, {args.output.stat().st_size} bytes')


if __name__ == '__main__':
    main()
