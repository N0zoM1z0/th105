#!/usr/bin/env python3
"""Replay collation tree erase and pair destruction's COFF exception data."""
import json
from pathlib import Path
import struct
import sys

import pefile

from coff_exception_rtti import Reader, RttiGraph
from linked_logic_error_origins import digest, require
from linked_pe import ROOT, comparator
from workflow_manifest import load_manifest

UNIT = 'boost-collate-tree-release'


def qualify(r, member, string_dtor, read, entry, code_at, table_at):
    action = '__unwindfunclet$' + member + '$0'
    handler = '__ehhandler$' + member
    unwind = '__unwindtable$' + member
    info = '__ehfuncinfo$' + member
    code, tables = r.section(action), r.section(unwind)
    require(r.section(handler) is code and r.section(info) is tables
            and (r.symbol(action).value, r.symbol(handler).value, code.raw_size) == (0, 8, 35)
            and (r.symbol(unwind).value, r.symbol(info).value, tables.raw_size) == (0, 8, 44),
            f'collation EH sections differ in extent or ownership at {entry:#x}')
    require(r.pointer(member, 3) == handler and r.pointer(handler, 18) == info
            and r.pointer(info, 8) == unwind and r.pointer(unwind, 4) == action,
            f'collation EH pointers differ at {entry:#x}')
    word = lambda a: struct.unpack('<I', read(a, 4))[0]
    require((word(entry+3), word(code_at+26), word(table_at+16), word(table_at+4)) ==
            (code_at+8, table_at+8, table_at, code_at), 'native collation EH pointers differ')
    regions = []
    for symbol, address, size, fields in (
        (action, code_at, 35, [(4, 20, string_dtor, 0x401E00),
            (21, 20, '@__security_check_cookie@4', 0x689D25), (26, 6, info, table_at+8),
            (31, 20, '___CxxFrameHandler3', 0x6899E7)]),
        (unwind, table_at, 44, [(4, 6, action, code_at), (16, 6, unwind, table_at)]),
    ):
        raw = bytearray(r.raw(symbol, size))
        require(r.refs(symbol, size) == [f[:3] for f in fields], 'collation EH relocation inventory differs')
        for offset, kind, _, target in fields:
            require(raw[offset:offset+4] == bytes(4), 'collation EH relocation addend differs')
            if kind == 20:
                struct.pack_into('<i', raw, offset, target-address-offset-4)
            else:
                struct.pack_into('<I', raw, offset, target)
        require(raw == read(address, size), f'collation EH bytes differ at {address:#x}')
        regions.append(dict(address=hex(address), size=size, sha256=digest(raw)))
    return regions


def erase_exception(r, game, read, member):
    names = ('.?AVout_of_range@std@@', '.?AVlogic_error@std@@', '.?AVexception@std@@')
    vtable = '??_7out_of_range@std@@6B@'
    throw = '__TI3?AVout_of_range@std@@'
    literal = '??_C@_0BM@PAPJHAGI@invalid?5map?1set?$DMT?$DO?5iterator?$AA@'
    require([r.pointer(member, off) for off in (0x38, 0x69, 0x76)] == [literal, throw, vtable],
            'collation erase throw operands differ')
    msg = b'invalid map/set<T> iterator\0'
    require(r.raw(literal, len(msg)) == read(0x6D69B4, len(msg)) == msg
            and not r.refs(literal, len(msg)), 'collation erase error message differs')
    graph = RttiGraph(r, game, read, names)
    graph.table(vtable, 0x6C05DC, 0, names[0])
    require((r.pointer(vtable, 0), r.pointer(vtable, 4)) ==
            ('??_Eout_of_range@std@@UAEPAXI@Z', '?what@logic_error@std@@UBEPBDXZ'),
            'collation erase exception virtual methods differ')
    graph.record(vtable, 8, 0x6C05DC, {0: 0x4016F0, 4: 0x4016E0})

    require(r.pointer(throw, 4) == '??1out_of_range@std@@UAE@XZ', 'collation erase throw destructor differs')
    array = r.pointer(throw, 12)
    targets = [0x6E3B5C, 0x6E3B78, 0x6E3B40]
    copies = [('??0out_of_range@std@@QAE@ABV01@@Z', 0x401780),
              ('??0logic_error@std@@QAE@ABV01@@Z', 0x4017A0),
              ('??0exception@std@@QAE@ABV01@@Z', 0x689F82)]
    for i, (target, key, (copy, canonical_copy)) in enumerate(zip(targets, names, copies)):
        item = r.pointer(array, 4+4*i)
        require(r.pointer(item, 24) == copy, 'collation erase catchable copy differs')
        native_desc = struct.unpack('<I', read(target+4, 4))[0]
        graph.descriptor(r.pointer(item, 4), native_desc, key)
        graph.record(item, 28, target, {4: native_desc, 24: canonical_copy}, readonly=False)
    graph.record(array, 16, 0x6E3B94, {4+4*i: a for i, a in enumerate(targets)}, readonly=False)
    graph.record(throw, 16, 0x6E3BA4, {4: 0x401740, 12: 0x6E3B94}, readonly=False)
    return graph.records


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
    r = Reader(obj)
    destructor = comparisons['0x00401E00']['symbol_base']
    pair = comparisons['0x006A49C0']['symbol_base']
    erase = comparisons['0x006AA6F0']['symbol_base']
    pair_eh = qualify(r, pair, destructor, c.target_bytes, 0x6A49C0, 0x6BC740, 0x6E2824)
    erase_eh = qualify(r, erase, destructor, c.target_bytes, 0x6AA6F0, 0x6B8C30, 0x6DEC6C)
    exception = erase_exception(r, pefile.PE(str(c.TARGET)), c.target_bytes, erase)
    print(json.dumps(dict(target_sha256=sha, object_sha256=obj_hash, pair_eh=pair_eh,
                         erase_eh=erase_eh, exception=exception), indent=2))


if __name__ == '__main__':
    main(sys.argv[1])
