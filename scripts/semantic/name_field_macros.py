#!/usr/bin/env python3
"""Replace offset macros on `this` with the owner's member at that offset.

usage: scripts/repo-python scripts/semantic/name_field_macros.py OWNER FILE... [--cast] [--dry-run]

Many fighter sources read their fields through local macros such as
`#define S(offset) FIELD(short, offset)` and `S(0x13C)`. For every such use
with a literal offset, the owner's member at that offset is taken from the
compiler's layout report (`attack_state` and `previous_input` expanded) and
its declared type from the class headers. A use is replaced only when the
member starts at that offset and has the macro's exact type (width and
signedness), or is an array of that element type (`skill_levels[5]`).
With --cast, a member of the same width but the other signedness is used
too: a read becomes `static_cast<MACRO_TYPE>(member)`, which keeps the
comparison the target compiles, and a write (assignment, compound
assignment, increment) uses the member itself. Everything else is left and
listed. Compile and replay afterwards.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
from fold_view import owner_members  # noqa: E402

HEADERS = ['src/characters/Character.hpp', 'src/characters/CharacterEx.hpp',
           'src/battle/animation/AttackObject.hpp', 'src/battle/fighter/FighterInputSnapshot.hpp',
           'src/characters/RosterFighters.hpp']
INTEGRAL = {'char', 'signed char', 'unsigned char', 'short', 'unsigned short', 'int', 'unsigned'}
SIZES = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'bool': 1, 'short': 2, 'unsigned short': 2,
         'int': 4, 'unsigned': 4, 'float': 4, 'double': 8}
CANON = {'unsigned int': 'unsigned', 'signed short': 'short', 'signed int': 'int', 'short int': 'short',
         'long': 'int', 'unsigned long': 'unsigned'}


def canon(t: str) -> str:
    t = re.sub(r'\s+', ' ', t.strip())
    return CANON.get(t, t)


def declared_types(owner: str):
    texts = []
    for h in HEADERS:
        texts.append((ROOT / h).read_text(errors='replace'))
    for p in (ROOT / 'src/characters').glob('*/%s.hpp' % owner):
        texts.append(p.read_text(errors='replace'))
    text = '\n'.join(texts)
    decl = {}
    pattern = re.compile(r'^\s*((?:unsigned|signed)\s+(?:char|short|int)|unsigned|short|int|float|double|char|bool)'
                         r'\s+(\w+)\s*((?:\[[^\]]+\])*)\s*;', re.M)
    for m in pattern.finditer(text):
        dims = [int(d, 0) for d in re.findall(r'\[([^\]]+)\]', m.group(3)) if re.match(r'^(0x)?[0-9a-fA-F]+$', d)]
        decl.setdefault(m.group(2), (canon(m.group(1)), dims))
    return decl


def main() -> int:
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    dry = '--dry-run' in sys.argv
    cast = '--cast' in sys.argv
    owner, files = args[0], args[1:]
    members, _ = owner_members(owner)
    decl = declared_types(owner)
    starts = {}
    for off, _typ, name in members:
        starts.setdefault(off, name)
    by_offset = sorted(starts.items())
    leftovers = 0
    for f in files:
        path = ROOT / f
        text = path.read_bytes().decode('latin-1')
        macros = {m.group(1): canon(m.group(2)) for m in re.finditer(
            r'^#define\s+([A-Z])\(\w+\)\s+FIELD\(\s*([\w ]+?)\s*,\s*\w+\s*\)', text, re.M)}

        def member_at(offset: int, typ: str):
            size = SIZES.get(typ)
            if size is None:
                return None
            best = None
            for start, name in by_offset:
                if start <= offset:
                    best = (start, name)
                else:
                    break
            if not best:
                return None
            start, name = best
            leaf = name.split('.')[-1]
            mtyp, dims = decl.get(leaf, (None, []))
            if mtyp != typ and not (cast and mtyp in INTEGRAL and typ in INTEGRAL
                                    and SIZES[mtyp] == size):
                return None
            if offset == start and not dims:
                return name, mtyp
            if dims and (offset - start) % size == 0:
                index = (offset - start) // size
                if index < dims[0]:
                    return '%s[%d]' % (name, index), mtyp
            return None

        def replace(m):
            nonlocal leftovers
            typ = macros.get(m.group(1)) if m.group(1) else canon(m.group(2))
            offset = int(m.group(3), 16)
            found = member_at(offset, typ) if typ else None
            if found is None:
                leftovers += 1
                print('%s: keep %s' % (f, m.group(0)))
                return m.group(0)
            name, mtyp = found
            if mtyp == typ:
                return name
            after = text[m.end():m.end() + 3].lstrip()
            before = text[max(0, m.start() - 3):m.start()].rstrip()
            write = (re.match(r'(=(?!=)|[-+*/|&^]=|\+\+|--)', after) or before.endswith(('++', '--')))
            if before.endswith('&') and not before.endswith('&&'):
                leftovers += 1
                print('%s: keep %s (address taken)' % (f, m.group(0)))
                return m.group(0)
            return name if write else 'static_cast<%s>(%s)' % (typ, name)

        letters = ''.join(macros) or '\\Z'
        pattern = re.compile(r'\b(?:([%s])\(|FIELD\(\s*([\w ]+?)\s*,)\s*(0x[0-9A-Fa-f]+)\s*\)' % letters)
        before = leftovers
        new = pattern.sub(replace, text)
        if new != text and not dry:
            path.write_bytes(new.encode('latin-1'))
        print('%s: %d replaced, %d kept' % (f, len(pattern.findall(text)) - (leftovers - before), leftovers - before))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
