#!/usr/bin/env python3
"""Replay the receive request's checked multimap fixup and length-error path."""
import json
import struct

import pefile

import linked_pe as core
import linked_logic_error_origins as logic
import linked_unsigned_list_growth_origins as length
from workflow_manifest import load_manifest

UNIT = 'exact-first-network-rejection'
INSERT = 0x4163A0
LITERAL = '??_C@_0BE@JONHPENG@map?1set?$DMT?$DO?5too?5long?$AA@'
CIL = 'CIL library: CIL module'


def qualify(pe, game, maps, owner, read):
    functions, names = core.parse_map(maps), core.parse_map_symbols(maps)
    roles = {}

    def loc(symbol, file='i ' + owner):
        return logic.named(names, symbol, file)

    def member(prefix, target):
        name, = (s for s in names if s.startswith(prefix) and 'IPAUNetworkReceivePeer20@th105@@' in s)
        a = loc(name)
        logic.require(functions[a] == [(name, 'i ' + owner)] and
                      all(core.IMAGE_BASE + e.address != a for e in pe.DIRECTORY_ENTRY_EXPORT.symbols),
                      'receive tree method is not private')
        roles[a] = name, target
        return name, a

    inner, start = member('?_Insert@?$_Tree@', INSERT)
    _, outer = member('?insert@?$_Tree@', 0x416220)
    _, rotate = member('?_Rrotate@?$_Tree@', 0x413940)
    member('?_Buynode@?$_Tree@', 0x416830)
    for name, file, target in (
        (length.STRING_ASSIGN, 'i ' + owner, 0x4021C0),
        (logic.STRING, 'i ' + owner, 0x401670),
        (length.STRING_DTOR, 'i ' + owner, 0x401E00),
        ('__CxxThrowException@8', 'libcmt:throw.obj', 0x68A153),
        ('@__security_check_cookie@4', 'libcmt:secchk.obj', 0x689D25),
        ('___CxxFrameHandler3', 'libcmt:trnsctrl.obj', 0x6899E7),
    ):
        roles[loc(name, file)] = name, target

    def source(a, n):
        return core.pe_data(pe, a, n)

    def text_bytes(a, n):
        rva = a - core.IMAGE_BASE
        section = pe.get_section_by_rva(rva)
        logic.require(section is not None and section.Name.rstrip(b'\0') == b'.text' and
                      n <= section.SizeOfRawData + section.VirtualAddress - rva,
                      'receive tree code escapes backed .text')
        return pe.get_data(rva, n)

    def word(a, reader=source):
        return struct.unpack('<I', reader(a, 4))[0]

    def absolute(name, a, t, n, kind, **extra):
        return dict(symbol=name, source_address=a, address=t, size=n, kind=kind, **extra)

    def replay(a, t, n, *, refs=(), vtables=(), tail=False, align=False):
        raw = core.linked_body(pe, functions, a)
        logic.require(len(raw) == n, f'receive tree extent differs at {t:#x}')
        code, calls, fields = core.canonicalize(raw, a, t, [], roles.__getitem__,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000),
            list(vtables), internal_refs=list(refs), tail=tail)
        native = read(t, n)
        if code != native:
            raise ValueError(f'{t:#x}: {core.comparator().first_mismatch(native, code, t)}')
        pad = -(t + n) % 16 if align else 0
        if pad:
            logic.require(text_bytes(a + n, pad) == read(t + n, pad) == b'\xcc' * pad,
                          f'receive tree alignment differs at {t+n:#x}')
        core.validate_body_relocations(pe, a, n + pad, fields)
        return dict(address=hex(t), source_address=hex(a), size=n, alignment_bytes=pad,
                    sha256=logic.digest(code), rel32=calls, absolute=fields)

    def call(reader, site, dst):
        op, rel = struct.unpack('<Bi', reader(site, 5))
        return op == 0xE8 and site + 5 + rel == dst

    request, = (s for s in names if s.startswith('?network_udp_receive_request@th105@@'))
    request_va = loc(request, owner)
    edges = ((request_va + 0x3E6, 0x415946, outer, 0x416220),
             (outer + 0x4C, 0x41626C, start, INSERT))
    for src_site, dst_site, src_callee, dst_callee in edges:
        logic.require(call(text_bytes, src_site, src_callee) and call(read, dst_site, dst_callee),
                      'receive tree caller edge differs')

    hname = '__ehhandler$' + inner
    handler = loc(hname, CIL)
    info = word(handler + 18, text_bytes)
    unwind = word(info + 8)
    clean = loc('__unwindfunclet$' + inner + '$0', CIL)
    logic.require(word(unwind + 4) == clean and struct.unpack('<I', read(0x6E1298, 4))[0] == 0x6BB670,
                  'receive tree unwind action differs')
    metadata = logic.canonical_metadata(source(info, 36), read(0x6E129C, 36),
                                        source(unwind, 8), read(0x6E1294, 8))
    core.validate_body_relocations(pe, info, 36, [dict(field_offset=8)])
    core.validate_body_relocations(pe, unwind, 8, [dict(field_offset=4)])
    eh = [replay(clean, 0x6BB670, 8, tail=True),
          replay(handler, 0x6BB678, 27, refs=[absolute('FuncInfo', info, 0x6E129C, 36, 'eh_info')],
                 tail=True, align=True)]

    throw_info, throw = length.throw_metadata(pe, game, names, owner, read)
    text = b'map/set<T> too long\0'
    literal, cookie = loc(LITERAL, owner), loc('___security_cookie', 'libcmt:gs_cookie.obj')
    logic.require(core.readonly_data(pe, literal, len(text)) == read(0x6D6A20, len(text)) == text and
                  source(cookie, 4) == read(0x6F7A88, 4), 'receive tree literal or cookie differs')
    vtable = loc(length.LENGTH_VTABLE, 'libcpmt:string.obj')
    key = '.?AVlength_error@std@@'
    logic.require(core.primary_type_name(pe, vtable) == core.primary_type_name(game, 0x6C0888) == key,
                  'receive tree length_error RTTI differs')
    refs = [absolute(hname, handler, 0x6BB678, 27, 'eh_handler'),
            absolute('___security_cookie', cookie, 0x6F7A88, 4, 'runtime'),
            absolute(length.THROW_INFO, throw_info, 0x6E3BE0, 16, 'object'),
            absolute(LITERAL, literal, 0x6D6A20, len(text), 'literal',
                     literal_size=len(text), read_offset=0, allow_pointer_push=True)]
    vtables = [dict(source_address=vtable, target_address=0x6C0888, symbol=length.LENGTH_VTABLE, target_key=key)]
    body = replay(start, INSERT, 580, refs=refs, vtables=vtables, align=True)
    logic.require(len(body['rel32']) == 5 and len(body['absolute']) == 5,
                  'receive tree relocation inventory differs')
    insert = replay(outer, 0x416220, 106, align=True)
    rotation = replay(rotate, 0x413940, 80)
    return dict(body=body, insert=insert, rotation=rotation, eh=eh, eh_metadata=metadata, throw_metadata=throw,
                caller_edges=[dict(source_site=hex(src), site=hex(dst), target=hex(callee))
                              for src, dst, _, callee in edges])


def main():
    unit = load_manifest()['units'][UNIT]
    peers = core.compare_linked(UNIT, unit, set())
    logic.require(peers and all(p['result'] == 'exact' for p in peers), 'receive peer differs')
    c = core.comparator()
    sha = c.verify_target()
    image = core.ROOT / unit['object']
    maps = image.with_suffix('.map')
    proof = qualify(pefile.PE(str(image)), pefile.PE(str(c.TARGET)), maps.read_text(),
                    image.with_suffix('.ltcg.obj').name, c.target_bytes)
    print(json.dumps(dict(target_sha256=sha, image_sha256=core.sha(image), map_sha256=core.sha(maps),
                          **proof), indent=2))


if __name__ == '__main__':
    main()
