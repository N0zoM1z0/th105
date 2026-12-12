#!/usr/bin/env python3
"""Compare the complete COFF EH code and tables of the collation pair destructor."""
import json
from pathlib import Path
import struct
import sys

from coff_exception_rtti import Reader
from linked_logic_error_origins import digest, require
from linked_pe import ROOT, comparator
from workflow_manifest import load_manifest

UNIT = 'boost-collate-tree-release'


def qualify(obj, member, string_dtor, read):
    r = Reader(obj)
    action = '__unwindfunclet$' + member + '$0'
    handler = '__ehhandler$' + member
    unwind = '__unwindtable$' + member
    info = '__ehfuncinfo$' + member
    code, tables = r.section(action), r.section(unwind)
    require(r.section(handler) is code and r.section(info) is tables
            and (r.symbol(action).value, r.symbol(handler).value, code.raw_size) == (0, 8, 35)
            and (r.symbol(unwind).value, r.symbol(info).value, tables.raw_size) == (0, 8, 44),
            'collation pair EH sections differ in extent or ownership')
    require(r.pointer(member, 3) == handler and r.pointer(handler, 18) == info
            and r.pointer(info, 8) == unwind and r.pointer(unwind, 4) == action,
            'collation pair EH pointers differ')
    word = lambda a: struct.unpack('<I', read(a, 4))[0]
    require((word(0x6A49C3), word(0x6BC75A), word(0x6E2834), word(0x6E2828)) ==
            (0x6BC748, 0x6E282C, 0x6E2824, 0x6BC740), 'native collation pair EH pointers differ')
    regions = []
    for symbol, address, size, fields in (
        (action, 0x6BC740, 35, [(4, 20, string_dtor, 0x401E00),
            (21, 20, '@__security_check_cookie@4', 0x689D25), (26, 6, info, 0x6E282C),
            (31, 20, '___CxxFrameHandler3', 0x6899E7)]),
        (unwind, 0x6E2824, 44, [(4, 6, action, 0x6BC740), (16, 6, unwind, 0x6E2824)]),
    ):
        raw = bytearray(r.raw(symbol, size))
        require(r.refs(symbol, size) == [f[:3] for f in fields], 'collation pair EH relocation inventory differs')
        for offset, kind, _, target in fields:
            require(raw[offset:offset+4] == bytes(4), 'collation pair EH relocation addend differs')
            if kind == 20:
                struct.pack_into('<i', raw, offset, target-address-offset-4)
            else:
                struct.pack_into('<I', raw, offset, target)
        require(raw == read(address, size), f'collation pair EH bytes differ at {address:#x}')
        regions.append(dict(address=hex(address), size=size, sha256=digest(raw)))
    return regions


def main(report_path):
    unit = load_manifest()['units'][UNIT]
    obj = ROOT / unit['object']
    c = comparator()
    sha = c.verify_target()
    report = json.loads(Path(report_path).read_text())
    obj_hash = digest(obj.read_bytes())
    require(report['result'] == 'ok' and report['build']['unit'] == UNIT
            and report['build']['target_sha256'] == sha and report['build']['object_sha256'] == obj_hash,
            'collation release report is stale')
    comparisons = {r['address']: r for r in report['comparisons']}
    for entry in unit['functions']:
        slot = comparisons[entry['address']]
        native = c.target_bytes(int(entry['address'], 16), slot['target_size'])
        require(slot['result'] == 'exact' and slot['symbol_base'] == entry['symbol_base']
                and slot['object_compared_sha256'] == digest(native), 'collation release body differs')
    regions = qualify(obj, comparisons['0x006A49C0']['symbol_base'],
                      comparisons['0x00401E00']['symbol_base'], c.target_bytes)
    print(json.dumps(dict(target_sha256=sha, object_sha256=obj_hash, regions=regions), indent=2))


if __name__ == '__main__':
    main(sys.argv[1])
