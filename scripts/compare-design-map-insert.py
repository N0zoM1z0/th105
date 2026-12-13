#!/usr/bin/env python3
"""Replay the Design loader's checked tree insertion, optionally joined with erasure."""
import argparse
import json
from pathlib import Path
import struct

import pefile

import linked_pe as core
import linked_unsigned_list_growth_origins as length
from linked_design_vtables import LOADER
from linked_lifecycle import unique_symbol
from linked_logic_error_origins import canonical_metadata, digest, named, require
from workflow_manifest import load_manifest

UNIT = 'exact-first-csv-file-loading'
INSERT = 0x40C3D0
LOADER_REL32 = (0x58A, 0x63F, 0x7BF, 0x9B1)
LITERAL = '??_C@_0BE@JONHPENG@map?1set?$DMT?$DO?5too?5long?$AA@'


def qualify(pe, game, maps, owner, read, unit):
    functions, names = core.parse_map(maps), core.parse_map_symbols(maps)
    roles = {}

    def loc(symbol, file='i ' + owner):
        return named(names, symbol, file)

    def member(prefix, target, suffix=''):
        symbol, = (s for s in names if s.startswith(prefix) and s.endswith(suffix)
                   and 'IPAVCDesignObjectBase@@' in s)
        roles[loc(symbol)] = (symbol, target)
        return symbol

    inner = member('?_Insert@?$_Tree@', INSERT)
    outer = member('?insert@?$_Tree@', 0x40C160)
    left = member('?_Lrotate@?$_Tree@', 0x40C770)
    right = member('?_Rrotate@?$_Tree@', 0x40C7C0)
    # The real Profile globals also instantiate the no-argument sentinel overload.
    node = member('?_Buynode@?$_Tree@', 0x40C820, 'ABU?$pair@$$CBIPAVCDesignObjectBase@@@2@D@Z')
    decrement = member('?_Dec@const_iterator', 0x40CB70)
    invalid = '__invalid_parameter_noinfo'
    loader = unique_symbol(names, LOADER, owner)
    loader_code = core.linked_body(pe, functions, loader)
    loader_edges = []
    for offset in LOADER_REL32:
        src, dst = loader + offset - 1, 0x40B000 + offset - 1
        for at, raw, expected in ((src, loader_code[offset - 1:offset + 4], loc(outer)),
                                  (dst, read(dst, 5), 0x40C160)):
            require(raw[:1] == b'\xe8' and at + 5 + struct.unpack_from('<i', raw, 1)[0] == expected,
                    f'Design loader map insert call differs at {dst:#x}')
        core.validate_body_relocations(pe, src, 5, [])
        loader_edges.append(dst)
    for symbol, file, target in (
        (length.STRING_ASSIGN, 'i ' + owner, 0x4021C0),
        ('??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z', 'i ' + owner, 0x401670),
        (length.STRING_DTOR, 'i ' + owner, 0x401E00),
        ('__CxxThrowException@8', 'libcmt:throw.obj', 0x68A153),
        ('??2@YAPAXI@Z', 'libcmt:new.obj', 0x689DCB),
        (invalid, 'libcmt:invarg.obj', 0x68A143),
        ('@__security_check_cookie@4', 'libcmt:secchk.obj', 0x689D25),
        ('___CxxFrameHandler3', 'libcmt:trnsctrl.obj', 0x6899E7),
    ):
        roles[loc(symbol, file)] = (symbol, target)

    def source(va, size):
        return pe.get_data(va - core.IMAGE_BASE, size)

    def word(va):
        return struct.unpack('<I', source(va, 4))[0]

    def absolute(symbol, a, t, n, kind, **extra):
        return dict(symbol=symbol, source_address=a, address=t, size=n, kind=kind, **extra)

    def replay(va, target, size, refs=(), *, tail=False, exits=None, vtables=(), padding=False):
        def resolve(destination):
            require(destination in roles, f'unexpected Design tree call from {target:#x} to {destination:#x}')
            return roles[destination]

        raw = core.linked_body(pe, functions, va)
        body, rel, fields = core.canonicalize(raw, va, target, [], resolve,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000),
            list(vtables), internal_refs=list(refs), tail=tail, external_exits=exits)
        require(body == read(target, size), f'Design tree code differs at {target:#x}')
        pad = -(target + size) % 16 if padding else 0
        if pad:
            require(source(va+size, pad) == read(target+size, pad) == b'\xcc'*pad,
                    f'Design tree alignment differs at {target+size:#x}')
        core.validate_body_relocations(pe, va, size+pad, fields)
        return dict(address=hex(target), source_address=hex(va), size=size, alignment_bytes=pad,
                    sha256=digest(body), rel32=rel, absolute=fields)

    handler_name = '__ehhandler$' + inner
    action_name = '__unwindfunclet$' + inner + '$0'
    handler = loc(handler_name, 'CIL library: CIL module')
    action = loc(action_name, 'CIL library: CIL module')
    info = word(handler + 18)
    unwind = word(info + 8)
    require(word(unwind + 4) == action, 'Design tree unwind misses its own cleanup')
    metadata = canonical_metadata(core.pe_data(pe, info, 36), read(0x6E129C, 36),
                                  core.pe_data(pe, unwind, 8), read(0x6E1294, 8))
    core.validate_body_relocations(pe, info, 36, [dict(field_offset=8)])
    core.validate_body_relocations(pe, unwind, 8, [dict(field_offset=4)])
    eh = [replay(handler, 0x6BB678, 27, [absolute('FuncInfo', info, 0x6E129C, 36, 'eh_info')], tail=True),
          replay(action, 0x6BB670, 8, tail=True)]

    throw_info, throw = length.throw_metadata(pe, game, names, owner, read)
    text = b'map/set<T> too long\0'
    literal, cookie = loc(LITERAL, owner), loc('___security_cookie', 'libcmt:gs_cookie.obj')
    require(core.readonly_data(pe, literal, len(text)) == read(0x6D6A20, len(text)) == text and
            source(cookie, 4) == read(0x6F7A88, 4), 'Design tree literal or security cookie differs')
    vtable = loc(length.LENGTH_VTABLE, Path(unit['object']).with_suffix('.coff0.obj').name)
    key = '.?AVlength_error@std@@'
    require(core.primary_type_name(pe, vtable) == core.primary_type_name(game, 0x6C0888) == key,
            'Design tree length_error RTTI differs')
    refs = [absolute(handler_name, handler, 0x6BB678, 27, 'eh_handler'),
            absolute('___security_cookie', cookie, 0x6F7A88, 4, 'runtime'),
            absolute(length.THROW_INFO, throw_info, 0x6E3BE0, 16, 'object'),
            absolute(LITERAL, literal, 0x6D6A20, len(text), 'literal',
                     literal_size=len(text), read_offset=0, allow_pointer_push=True)]
    table = dict(source_address=vtable, target_address=0x6C0888, symbol=length.LENGTH_VTABLE, target_key=key)
    body = replay(loc(inner), INSERT, 562, refs, vtables=(table,), padding=True)
    require(len(body['rel32']) == 6 and len(body['absolute']) == 5, 'Design tree field coverage differs')
    support = [replay(loc(symbol), at, size, padding=True) for symbol, at, size in (
        (outer, 0x40C160, 224), (left, 0x40C770, 78), (right, 0x40C7C0, 82), (node, 0x40C820, 56))]
    bad = loc(invalid, 'libcmt:invarg.obj')
    dec = loc(decrement)
    support.append(replay(dec, 0x40CB70, 119, exits={dec+off: bad for off in (0x1F, 0x6E)}, padding=True))
    return dict(body=body, support=support, eh=eh, eh_metadata=metadata, throw_metadata=throw,
                loader_call_sites=loader_edges)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument('--with-erase', action='store_true',
                      help='relink with the real Scenario destructor and check its Design erase chain')
    mode.add_argument('--merged-image', type=Path,
                      help='replay insertion and erasure in the merged CSV DLL with adjacent MAP')
    args = parser.parse_args()
    unit = load_manifest()['units'][UNIT]
    image = core.ROOT / unit['object']
    owner = image.with_suffix('.ltcg.obj').name
    address = {'0x0040B000'}
    if args.merged_image:
        require(args.merged_image.suffix.lower() == '.dll', 'merged image must be a linked DLL')
        image, owner = args.merged_image, 'main.ltcg.obj'
    else:
        loader, = core.compare_linked(UNIT, unit, address)
        require(tuple(r['offset'] for r in loader['replayed_rel32'] if r['target'] == 0x40C160) ==
                LOADER_REL32, 'Design loader map insert call sites differ')
    c = core.comparator()
    target = c.verify_target()
    if args.with_erase:
        from linked_design_map_erase import retain

        image = retain(image, unit)
        joined, = core.compare_linked(UNIT, unit, address, image=image)
        def contract(r):
            sw = r['validated_switch_payload']
            return (sw['canonical_payload_sha256'], [x['address'] for x in sw['replayed_jump_words']],
                    r['replayed_rel32'], [(x.get('field_offset', x.get('offset')), x['address'])
                                         for x in r['validated_data_references']],
                    [(x['target_address'], x['canonical_sha256']) for x in r['validated_cleanup_eh']])

        require(contract(joined) == contract(loader), 'retaining the Design erase chain changed its loader')
    maps = image.with_suffix('.map')
    pe, game = pefile.PE(str(image)), pefile.PE(str(c.TARGET))
    text = maps.read_text()
    report = qualify(pe, game, text, owner, c.target_bytes, unit)
    if args.with_erase or args.merged_image:
        from linked_design_map_erase import qualify as qualify_erase

        report['erase'] = qualify_erase(pe, game, text, owner, c.target_bytes, unit)
    print(json.dumps(dict(target_sha256=target, image_sha256=core.sha(image),
                         map_sha256=core.sha(maps), **report), indent=2))


if __name__ == '__main__':
    main()
