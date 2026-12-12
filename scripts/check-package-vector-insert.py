#!/usr/bin/env python3
"""Replay the archive vector's insertion, fill and move paths with their catches."""
import json
from pathlib import Path
import struct

import pefile

import linked_pe as core
from linked_logic_error_origins import digest, require
from workflow_manifest import load_manifest

UNIT = 'gpt-web-package-archive-store'
INSERT = 0x41C4D0
INSERT_N = 0x41C910


def check_insert(image, read, target_path):
    pe = pefile.PE(str(image))
    game = pefile.PE(str(target_path))
    maps = image.with_suffix('.map').read_text()
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    base = pe.OPTIONAL_HEADER.ImageBase
    source_range = base, base + pe.OPTIONAL_HEADER.SizeOfImage
    game_base = game.OPTIONAL_HEADER.ImageBase
    game_range = game_base, game_base + game.OPTIONAL_HEADER.SizeOfImage
    owner = 'i ' + image.with_suffix('.ltcg.obj').name

    def locate(name):
        addresses = {va for va, _ in symbols[name]}
        require(len(addresses) == 1, 'ambiguous archive symbol: ' + name)
        return addresses.pop()

    def symbol(prefix):
        result, = [n for n in symbols if n.startswith(prefix)]
        return result

    def source(va, size):
        rva = va - base
        section = pe.get_section_by_rva(rva)
        require(section is not None and rva + size <= section.VirtualAddress + section.SizeOfRawData,
                f'{va:#x}: archive region exceeds its backed section')
        raw = pe.get_data(rva, size)
        require(len(raw) == size, f'{va:#x}: short archive region')
        return raw

    def dword(reader, va):
        return struct.unpack('<I', reader(va, 4))[0]

    def edge(reader, site):
        op, disp = struct.unpack('<Bi', reader(site, 5))
        require(op == 0xE8, f'{site:#x}: expected CALL')
        return site + 5 + disp

    push = locate(symbol('?push_back@?$vector@V?$basic_string'))
    checked = symbol('?insert@?$vector@V?$basic_string')
    private = symbol('?_Insert_n@?$vector@V?$basic_string')
    start = locate(private)
    for name in (checked, private):
        va = locate(name)
        require(functions[va] == [(name, owner)] and
                all(base + x.address != va for x in pe.DIRECTORY_ENTRY_EXPORT.symbols),
                'insert was not emitted privately by the archive input')
    loader = locate('?load_package_archive_impl@th105@@YA_NPBD@Z')
    require(edge(source, loader + 0xD7) == push and edge(read, 0x41BB47) == 0x41C270
            and edge(source, push + 0x94) == locate(checked) and edge(source, locate(checked) + 0x6F) == start
            and edge(read, 0x41C304) == INSERT and edge(read, 0x41C53F) == INSERT_N,
            'archive insert caller chain differs')

    names = {checked: INSERT, private: INSERT_N, '__invalid_parameter_noinfo': 0x68A143,
             '??3@YAXPAX@Z': 0x6898EA, '___CxxFrameHandler3': 0x6899E7,
             '@__security_check_cookie@4': 0x689D25, '__CxxThrowException@8': 0x68A153,
             '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z': 0x4020D0,
             '??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ': 0x401E00}
    for prefix, target in [('?_Xlen@?$vector@V?$basic_string', 0x40AAF0),
                           ('?size@?$vector@V?$basic_string', 0x41C240),
                           ('??$_Allocate@V?$basic_string', 0x4103C0),
                           ('??$_Uninit_move@PAV?$basic_string', 0x41D5E0),
                           ('??$_Uninit_fill_n@PAV?$basic_string', 0x41D4F0),
                           ('??$_Destroy_range@V?$basic_string', 0x41D5A0),
                           ('??$_Umove@PAV?$basic_string', 0x41D380),
                           ('?_Ufill@?$vector@V?$basic_string', 0x41C600),
                           ('??$fill@PAV?$basic_string', 0x41D3B0),
                           ('??$_Unchecked_move_backward@PAV?$basic_string', 0x41D3E0)]:
        names[symbol(prefix)] = target
    names[symbol('?destroy@?$allocator@V?$basic_string')] = 0x4102D0
    names['??3@YAXPAX0@Z'] = 0x402810
    calls = {locate(name): (name, target) for name, target in names.items()}

    def replay(va, target, size, refs=(), *, catches=(), tail=False):
        raw = source(va, size)
        code, rels, absolute = core.canonicalize(raw, va, target, [], calls.__getitem__,
            source_range, game_range, [], internal_refs=refs, extra_entries=catches, tail=tail)
        core.validate_body_relocations(pe, va, size, absolute)
        native = read(target, size)
        if code != native:
            raise ValueError(f'{target:#010x}: {core.comparator().first_mismatch(native, code, target)}')
        return dict(address=hex(target), size=size, sha256=digest(code), rel32=rels, absolute=absolute)

    def metadata(va, target, size, fields):
        raw = bytearray(core.readonly_data(pe, va, size))
        for offset, (source_ptr, target_ptr) in fields.items():
            require(struct.unpack_from('<I', raw, offset)[0] == source_ptr, 'archive EH pointer differs')
            struct.pack_into('<I', raw, offset, target_ptr)
        require(raw == read(target, size), f'{target:#010x}: EH metadata bytes differ')
        core.validate_body_relocations(pe, va, size, [dict(field_offset=off) for off in fields])
        return dict(address=hex(target), size=size, sha256=digest(raw))

    h = '__ehhandler$' + private
    handler = locate(h)
    info = dword(source, handler + 28)
    unwind, tries = dword(source, info + 8), dword(source, info + 16)
    action = dword(source, unwind + 4)
    require(any(n.startswith('__unwindfunclet$' + private + '$') for n, _ in functions[action]),
            'archive insertion uses a foreign unwind action')
    records = [metadata(info, 0x6E4714, 36, {8: (unwind, 0x6E46A4), 16: (tries, 0x6E46EC)}),
               metadata(unwind, 0x6E46A4, 40, {4: (action, 0x6BE010)})]
    catches = []
    for ix, (target_record, target_catch) in enumerate([(0x6E46CC, 0x41CB15), (0x6E46DC, 0x41CBBD)]):
        record = dword(source, tries + 20 * ix + 16)
        catch = dword(source, record + 12)
        require(catch - start == target_catch - INSERT_N and
                any(n.startswith('__catch$' + private + '$') for n, _ in functions[catch]),
                'archive insertion uses a foreign catch or a different extent')
        records.append(metadata(tries + 20 * ix, 0x6E46EC + 20 * ix, 20,
                                {16: (record, target_record)}))
        records.append(metadata(record, target_record, 16, {12: (catch, target_catch)}))
        catches.append(catch)
    inside = {va for va in functions if start < va < start + 812}
    require(inside == set(catches), 'another owner interrupts the archive insertion extent')
    eh = [replay(action, 0x6BE010, 8, tail=True),
          replay(handler, 0x6BE018, 37,
                 [dict(source_address=info, address=0x6E4714, size=36, kind='eh_info', symbol='FuncInfo')], tail=True),
          *records]
    cookie = locate('___security_cookie')
    require(source(cookie, 4) == read(0x6F7A88, 4), 'archive insertion cookie differs')
    refs = [dict(source_address=handler, address=0x6BE018, size=37, kind='eh_handler', symbol=h),
            dict(source_address=cookie, address=0x6F7A88, size=4, kind='runtime', symbol='___security_cookie')]
    require(len(core.linked_body(pe, functions, push)) == 162, 'archive push_back extent differs')
    push_body = replay(push, 0x41C270, 162)
    checked_body = replay(locate(checked), INSERT, 177)
    inserted = replay(start, INSERT_N, 812, refs, catches=catches)
    core.decode_closed_body(read(INSERT_N, 812), INSERT_N, extra_entries=(0x41CB15, 0x41CBBD))
    require(len(checked_body['rel32']) == 5 and not checked_body['absolute'] and
            len(inserted['rel32']) == 22 and len(inserted['absolute']) == 2,
            'archive insertion relocation inventory differs')

    def padding(va, target, size):
        actual = source(va, size)
        require(actual == read(target, size) == b'\xcc' * size,
                f'{target:#010x}: archive alignment differs')
        core.validate_body_relocations(pe, va, size, [])
        return dict(address=hex(target), size=size, sha256=digest(actual))

    def private_entry(target):
        name, = [s for s, a in names.items() if a == target]
        va = locate(name)
        require(functions[va] == [(name, owner)] and
                all(base + x.address != va for x in pe.DIRECTORY_ENTRY_EXPORT.symbols),
                f'{target:#010x}: not a private archive helper')
        return va, name

    def check_construct(target, size, target_catch, target_handler, handler_size,
                        target_info, target_unwind, target_try, target_record,
                        state_count, action_specs, call_count):
        va, name = private_entry(target)
        handler_name = '__ehhandler$' + name
        h = locate(handler_name)
        cil_owner = 'CIL library: CIL module'
        require(functions[h] == [(handler_name, cil_owner)], 'archive helper handler owner differs')
        info_offset = handler_size - 9
        fi = dword(source, h + info_offset)
        um, tm = dword(source, fi + 8), dword(source, fi + 16)
        record = dword(source, tm + 16)
        catch = dword(source, record + 12)
        require(catch - va == target_catch - target and catch in functions and
                set(k for k in functions if va < k < va + size) == {catch} and
                len(functions[catch]) == 1 and functions[catch][0][0].startswith('__catch$' + name + '$') and
                functions[catch][0][1] == 'i  ' + cil_owner, 'archive construction catch owner or extent differs')
        pad = (-size) % 16
        require(min(k for k in functions if k > catch) == va + size + pad,
                'archive construction next owner differs')

        actions, fields = [], {}
        for index, native_action, action_size, tail in action_specs:
            offset = index * 8 + 4
            action = dword(source, um + offset)
            require(action in functions and len(functions[action]) == 1 and
                    functions[action][0][0].startswith('__unwindfunclet$' + name + '$') and
                    functions[action][0][1] == cil_owner, 'archive construction unwind owner differs')
            actions.append(replay(action, native_action, action_size, tail=tail))
            fields[offset] = action, native_action

        handler_info = dict(source_address=fi, address=target_info, size=36,
                            kind='eh_info', symbol='FuncInfo')
        refs = [dict(source_address=h, address=target_handler, size=handler_size,
                     kind='eh_handler', symbol=handler_name),
                dict(source_address=cookie, address=0x6F7A88, size=4, kind='runtime',
                     symbol='___security_cookie')]
        result = replay(va, target, size, refs, catches=(catch,))
        core.decode_closed_body(read(target, size), target, extra_entries=(target_catch,))
        require(len(result['rel32']) == call_count and len(result['absolute']) == 2,
                'archive construction relocation inventory differs')
        return dict(body=result, alignment=padding(va + size, target + size, pad),
                    eh=[*actions,
                        replay(h, target_handler, handler_size, [handler_info], tail=True),
                        metadata(fi, target_info, 36, {8: (um, target_unwind), 16: (tm, target_try)}),
                        metadata(um, target_unwind, state_count * 8, fields),
                        metadata(tm, target_try, 20, {16: (record, target_record)}),
                        metadata(record, target_record, 16, {12: (catch, target_catch)})],
                    eh_alignment=padding(h + handler_size, target_handler + handler_size,
                                         (-(target_handler + handler_size)) % 16))

    # The compared _Insert_n supplies both direct moves and the fill. It
    # also reaches the checked forwarding entry on both in-buffer paths.
    fill, _ = private_entry(0x41D4F0)
    move, _ = private_entry(0x41D5E0)
    umove, _ = private_entry(0x41D380)
    for offset, source_callee, native_callee in [(0x141, move, 0x41D5E0), (0x165, fill, 0x41D4F0),
                                               (0x189, move, 0x41D5E0), (0x256, umove, 0x41D380),
                                               (0x2DA, umove, 0x41D380)]:
        require(edge(source, start + offset) == source_callee and
                edge(read, INSERT_N + offset) == native_callee, 'archive construction caller differs')
    require(len(core.linked_body(pe, functions, umove)) == 39 and
            edge(source, umove + 0x1C) == move and edge(read, 0x41D39C) == 0x41D5E0,
            'archive checked move caller differs')
    delete = locate('??3@YAXPAX0@Z')
    require(functions[delete] == [('??3@YAXPAX0@Z', 'i ' + image.stem + '.coff2.obj')] and
            len(core.linked_body(pe, functions, delete)) == 1, 'placement delete must be the SDK COFF entry')
    construct = dict(
        fill=check_construct(0x41D4F0, 170, 0x41D563, 0x6BDB11, 27,
                             0x6E418C, 0x6E4150, 0x6E4178, 0x6E4168, 3, [(1, 0x6BDB00, 17, False)], 3),
        move=check_construct(0x41D5E0, 313, 0x41D6C4, 0x6BDAD9, 37,
                             0x6E412C, 0x6E40E0, 0x6E4118, 0x6E4108, 5,
                             [(0, 0x6BDAC0, 8, True), (2, 0x6BDAC8, 17, False)], 5),
        checked_move=replay(umove, 0x41D380, 39),
        checked_move_alignment=padding(umove + 39, 0x41D380 + 39, 9),
        placement_delete=replay(delete, 0x402810, 1),
        placement_delete_alignment=padding(delete + 1, 0x402811, 15))
    return dict(push_back=push_body, checked_insert=checked_body, insert_n=inserted, eh=eh,
                construction=construct)


def main():
    unit = load_manifest()['units'][UNIT]
    owner = core.compare_linked(UNIT, unit, {'0x0041B980'})
    require(len(owner) == 1 and owner[0]['result'] == 'exact', 'archive destructor is not exact')
    c = core.comparator()
    target_sha = c.verify_target()
    image = Path(unit['object'])
    print(json.dumps(dict(target_sha256=target_sha, image_sha256=digest(image.read_bytes()),
                          **check_insert(image, c.target_bytes, c.TARGET)), indent=2))


if __name__ == '__main__':
    main()
