#!/usr/bin/env python3
"""Replay both complete COFF EH sections for the Design object's node erase."""
import importlib.util
import json
from pathlib import Path
import struct
import sys

from coff_exception_rtti import Reader
from linked_logic_error_origins import require
from linked_pe import comparator, sha
from workflow_manifest import load_manifest

UNIT = 'cross-v106a-design-base-lifetime'
ADDRESS = '0x00420D90'


def audit(obj, member):
    c = comparator()
    target_sha = c.verify_target()
    read = c.target_bytes
    r = Reader(obj)
    action = '__unwindfunclet$' + member + '$0'
    handler = '__ehhandler$' + member
    unwind = '__unwindtable$' + member
    info = '__ehfuncinfo$' + member
    code_at, data_at = 0x6B8C30, 0x6DEC6C
    string_dtor = '??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ'
    calls = {string_dtor: 0x401E00, '@__security_check_cookie@4': 0x689D25, '___CxxFrameHandler3': 0x6899E7}
    code, data = r.section(action), r.section(unwind)
    require(r.section(handler) is code and r.section(info) is data
            and (r.symbol(action).value, r.symbol(handler).value, code.raw_size) == (0, 8, 35)
            and (r.symbol(unwind).value, r.symbol(info).value, data.raw_size) == (0, 8, 44),
            'Design map erase EH extent or ownership differs')
    require(r.pointer(member, 3) == handler and r.pointer(handler, 18) == info
            and r.pointer(info, 8) == unwind and r.pointer(unwind, 4) == action,
            'Design map erase COFF EH graph differs')
    require(struct.unpack('<I', read(int(ADDRESS, 0) + 3, 4))[0] == code_at + 8,
            'native Design map erase does not install the handler')
    require(r.refs(action, 35) == [(4, 20, string_dtor), (21, 20, '@__security_check_cookie@4'),
                                   (26, 6, info), (31, 20, '___CxxFrameHandler3')]
            and r.refs(unwind, 44) == [(4, 6, action), (16, 6, unwind)],
            'Design map erase EH relocations differ')
    data_targets = {name: (at, read(at, size), frozenset({0}), 'address')
                    for name, at, size in [(action, code_at, 8), (unwind, data_at, 8), (info, data_at + 8, 36)]}
    spec = importlib.util.spec_from_file_location('design_map_eh', Path(__file__).with_name('audit-select-constructor.py'))
    eh = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(eh)
    regions = {}
    for name, section, at in [('handler_and_cleanup', code, code_at), ('unwind_and_funcinfo', data, data_at)]:
        actual = eh.replay_section(r.cf, section, at, calls, data_targets, read)
        regions[name] = eh.region_result(actual, read(at, section.raw_size), at)
    return dict(result='exact' if all(x['exact'] for x in regions.values()) else 'mismatch',
                target_sha256=target_sha, object_sha256=sha(obj), regions=regions)


if __name__ == '__main__':
    unit = load_manifest()['units'][UNIT]
    obj = Path(sys.argv[1]) if len(sys.argv) == 2 else Path(unit['object'])
    member = next(f['symbol_base'] for f in unit['functions'] if f['address'] == ADDRESS)
    try:
        result = audit(obj, member)
        print(json.dumps(result, indent=2))
        raise SystemExit(result['result'] != 'exact')
    except (OSError, KeyError, ValueError) as exc:
        raise SystemExit(str(exc))
