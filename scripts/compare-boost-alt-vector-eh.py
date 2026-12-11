#!/usr/bin/env python3
"""Compare the checked Boost parser's long-vector growth catch-all and EH tables."""
import json
from pathlib import Path
import struct
import sys

from coff_exception_rtti import Reader
from linked_logic_error_origins import digest, require
from linked_pe import comparator, decode_closed_body
from workflow_manifest import load_manifest


def main(report_path):
    unit = load_manifest()['units']['boost-regex-checked-set-builders']
    obj = Path(unit['object'])
    grow = next(f for f in unit['functions'] if f['address'] == '0x006A6160')
    member = grow['symbol_base']
    c = comparator()
    sha = c.verify_target()
    read = c.target_bytes
    report = json.loads(Path(report_path).read_text())
    require(report['result'] == 'ok' and report['build']['target_sha256'] == sha
            and report['build']['object_sha256'] == digest(obj.read_bytes()), 'checked Boost report is stale')
    proof, = [p for p in report['comparisons'] if p['address'] == grow['address']]
    require(proof['result'] == 'exact' and proof['symbol_base'] == member
            and proof['target_size'] == proof['object_section_tail_size'] == 560
            and proof['object_compared_sha256'] == digest(read(0x6A6160, 560)), 'long-vector body is not exact')
    r = Reader(obj)
    word = lambda a: struct.unpack('<I', read(a, 4))[0]
    handler = '__ehhandler$' + member
    info = '__ehfuncinfo$' + member
    unwind = '__unwindtable$' + member
    tries = '__tryblocktable$' + member
    catch_type = r.pointer(tries, 16)
    catch = r.pointer(catch_type, 12)
    require(catch.startswith('__catch$' + member + '$') and catch_type.startswith('__catchsym$' + member + '$'),
            'catch descriptor is not owned by long-vector growth')
    require(r.symbol(catch).section_number == r.symbol(member).section_number
            and r.symbol(catch).value - r.symbol(member).value == 347, 'catch offset differs')
    require(word(0x6A6166) == 0x6BC890 and word(0x6BC8A2) == 0x6E29FC
            and word(0x6E2A04) == 0x6E29DC and word(0x6E2A0C) == 0x6E29C8
            and word(0x6E29D8) == 0x6E29B8 and word(0x6E29C4) == 0x6A62BB, 'native EH edges differ')
    decode_closed_body(read(0x6A6160, 560), 0x6A6160, extra_entries=(0x6A62BB,))

    absolute = {info: 0x6E29FC, unwind: 0x6E29DC, tries: 0x6E29C8, catch_type: 0x6E29B8, catch: 0x6A62BB}
    calls = {'@__security_check_cookie@4': 0x689D25, '___CxxFrameHandler3': 0x6899E7}
    results, owned = [], {}
    for symbol, address, size, fields in [
        (handler, 0x6BC890, 27, [(13, 20), (18, 6), (23, 20)]),
        (info, 0x6E29FC, 36, [(8, 6), (16, 6)]),
        (unwind, 0x6E29DC, 32, []),
        (tries, 0x6E29C8, 20, [(16, 6)]),
        (catch_type, 0x6E29B8, 16, [(12, 6)]),
    ]:
        s = r.symbol(symbol)
        owned.setdefault(s.section_number, []).append((s.value, s.value + size))
        raw = bytearray(r.raw(symbol, size))
        relocations = r.refs(symbol, size)
        require([(offset, kind) for offset, kind, _ in relocations] == fields, 'long-vector EH relocations differ')
        for offset, kind, target in relocations:
            require(raw[offset:offset+4] == bytes(4), 'unexpected EH relocation addend')
            if kind == 6:
                struct.pack_into('<I', raw, offset, absolute[target])
            else:
                struct.pack_into('<i', raw, offset, calls[target] - address - offset - 4)
        require(raw == read(address, size), f'long-vector EH bytes differ at {address:#x}')
        results.append(dict(address=hex(address), size=size, sha256=digest(raw)))
    for section, regions in owned.items():
        cursor = 0
        for start, end in sorted(regions):
            require(start == cursor, 'long-vector EH section has a gap or overlap')
            cursor = end
        require(cursor == r.cf.sections[section - 1].raw_size, 'long-vector EH section has an unowned tail')
    print(json.dumps(dict(target_sha256=sha, object_sha256=report['build']['object_sha256'],
                          catch='0x006A62BB', eh=results), indent=2))


if __name__ == '__main__':
    if len(sys.argv) != 2:
        raise SystemExit('usage: compare-boost-alt-vector-eh.py FORMAL_REPORT.json')
    main(sys.argv[1])
