#!/usr/bin/env python3
"""Replay the package map's checked erase and insert from the built archive unit."""
import json
import struct

import pefile

import linked_pe as core
import linked_unsigned_list_growth_origins as length
from linked_logic_error_origins import canonical_metadata, digest, require
from linked_network_tree_erase_origins import LITERAL, TEXT, THROW_INFO, throw_metadata
from linked_package_map_tidy_origins import SYMBOL as TIDY, UNIT
from workflow_manifest import load_manifest

TARGET = 0x41CE40
SIZE = 786


def check_erase(image, read, target_path):
    pe = pefile.PE(str(image))
    game = pefile.PE(str(target_path))
    maps = image.with_suffix('.map').read_text()
    functions, names = core.parse_map(maps), core.parse_map_symbols(maps)
    owner = image.with_suffix('.ltcg.obj').name
    base = pe.OPTIONAL_HEADER.ImageBase
    source_range = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    game_base = game.OPTIONAL_HEADER.ImageBase
    game_range = (game_base, game_base + game.OPTIONAL_HEADER.SizeOfImage)

    def loc(symbol):
        addresses = {va for va, _ in names[symbol]}
        require(len(addresses) == 1, f'ambiguous symbol: {symbol}')
        return addresses.pop()

    def member(prefix, suffix=''):
        symbol, = [n for n in names if n.startswith(prefix) and n.endswith(suffix)
                   and 'IUPackageFileIndexNode' in n]
        return symbol

    erase = member('?erase@?$_Tree@', 'V312@@Z')
    erase_range = member('?erase@?$_Tree@', 'V312@0@Z')
    inc = member('?_Inc@const_iterator')
    children = [(member('?_Lrotate@'), 0x41CD10, 76), (member('?_Rrotate@'), 0x41CD60, 80),
                (member('?_Max@'), 0x41D290, 28), (inc, 0x41D2B0, 97),
                ('??1PackageFileIndexNode@th105@@QAE@XZ', 0x41B850, 43)]
    start = loc(erase)
    require(functions[start] == [(erase, 'i ' + owner)]
            and all(base + x.address != start for x in pe.DIRECTORY_ENTRY_EXPORT.symbols),
            'iterator erase is not owned by the archive CIL input')

    bindings = {
        '?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@PBDI@Z': 0x4021C0,
        '??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z': 0x401670,
        '??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ': 0x401E00,
        '__CxxThrowException@8': 0x68A153, '__invalid_parameter_noinfo': 0x68A143,
        '??_V@YAXPAX@Z': 0x68AA26, '??3@YAXPAX@Z': 0x6898EA,
        '??_U@YAPAXI@Z': 0x665B8A, '_strcpy_s': 0x68AD95,
        '___CxxFrameHandler3': 0x6899E7, '@__security_check_cookie@4': 0x689D25,
        **{symbol: address for symbol, address, _ in children},
    }
    calls = {loc(symbol): (symbol, address) for symbol, address in bindings.items()}
    tables = []

    def source(va, size):
        return pe.get_data(va - base, size)

    def dword(va):
        return struct.unpack('<I', source(va, 4))[0]

    def replay(symbol, target, size, refs=(), *, tail=False, exits=None, padding=0):
        va = loc(symbol)
        raw = core.linked_body(pe, functions, va)
        code, rels, absolute = core.canonicalize(raw, va, target, [], calls.__getitem__,
            source_range, game_range, tables, internal_refs=refs, tail=tail, external_exits=exits)
        native = read(target, size)
        if code != native:
            raise ValueError(f'{target:#010x}: {core.comparator().first_mismatch(native, code, target)}')
        if padding:
            require(source(va+size, padding) == read(target+size, padding) == b'\xcc'*padding,
                    f'{target:#010x}: package map alignment differs')
        core.validate_body_relocations(pe, va, size+padding, absolute)
        return dict(address=hex(target), symbol=symbol, size=size, sha256=digest(code),
                    alignment_bytes=padding, rel32=rels, absolute=absolute)

    def call_dest(reader, site):
        op, displacement = struct.unpack('<Bi', reader(site, 5))
        require(op == 0xE8, f'{site:#010x}: expected a direct call')
        return site + 5 + displacement

    require(call_dest(read, 0x41C8EA) == 0x41CC40 and call_dest(read, 0x41CCE6) == TARGET
            and call_dest(source, loc(TIDY) + 0x1A) == loc(erase_range)
            and call_dest(source, loc(erase_range) + 0xF5) == start, 'erase caller chain differs')

    handler, action = '__ehhandler$' + erase, '__unwindfunclet$' + erase + '$0'
    info = dword(loc(handler) + 18)
    unwind = dword(info + 8)
    require(dword(unwind + 4) == loc(action), 'erase unwind misses its own cleanup')
    native_info, native_unwind = read(0x6E129C, 36), read(0x6E1294, 8)
    for va, offset, target, native in [(info, 8, 0x6E1294, native_info), (unwind, 4, 0x6BB670, native_unwind)]:
        raw = bytearray(source(va, len(native)))
        struct.pack_into('<I', raw, offset, target)
        require(raw == native, 'erase FuncInfo or unwind bytes differ')
        core.validate_body_relocations(pe, va, len(native), [dict(field_offset=offset)])
    eh = [replay(handler, 0x6BB678, 27, [dict(kind='eh_info', source_address=info,
              address=0x6E129C, size=36, symbol='FuncInfo')], tail=True),
          replay(action, 0x6BB670, 8, tail=True)]

    throw, metadata = throw_metadata(pe, game, names, owner, read)
    table_name = '??_7out_of_range@std@@6B@'
    vtable = loc(table_name)
    type_name = '.?AVout_of_range@std@@'
    require(core.primary_type_name(pe, vtable) == core.primary_type_name(game, 0x6C05DC) == type_name,
            'erase exception vtable type differs')
    tables.append(dict(source_address=vtable, target_address=0x6C05DC, symbol=table_name, target_key=type_name))
    literal, cookie = loc(LITERAL), loc('___security_cookie')
    require(core.readonly_data(pe, literal, len(TEXT)) == core.readonly_data(game, 0x6D69B4, len(TEXT)) == TEXT,
            'erase error literal differs')
    require(source(cookie, 4) == read(0x6F7A88, 4), 'erase security cookie differs')
    refs = [dict(symbol=handler, source_address=loc(handler), address=0x6BB678, kind='eh_handler', size=27),
            dict(symbol='___security_cookie', source_address=cookie, address=0x6F7A88, kind='runtime', size=4),
            dict(symbol=THROW_INFO, source_address=throw, address=0x6E3BA4, kind='object', size=16),
            dict(symbol=LITERAL, source_address=literal, address=0x6D69B4, kind='literal', size=len(TEXT),
                 literal_size=len(TEXT), read_offset=0, allow_pointer_push=True)]
    root = replay(erase, TARGET, SIZE, refs)
    require(len(root['rel32']) == 15 and len(root['absolute']) == 5, 'erase relocation coverage differs')
    support = [replay(symbol, target, size, exits={loc(inc) + 0x13: loc('__invalid_parameter_noinfo')}
                      if symbol == inc else None) for symbol, target, size in children]
    register = '?register_package_file_entry@th105@@YGXPBDIII@Z'
    unique_insert = member('?insert@?$_Tree@')
    node_insert = member('?_Insert@?$_Tree@')
    dec = member('?_Dec@const_iterator')
    insert_va = loc(unique_insert)
    require(functions[insert_va] == [(unique_insert, 'i ' + owner)]
            and all(base + x.address != insert_va for x in pe.DIRECTORY_ENTRY_EXPORT.symbols),
            'unique-key insert is not a private source member')
    caller_va = loc(register)
    caller = core.decode_closed_body(core.linked_body(pe, functions, caller_va), caller_va)
    callers = [i.address for i in caller if i.mnemonic == 'call' and i.op_str == hex(insert_va)]
    require(len(callers) == 1 and call_dest(read, 0x41BE0E) == 0x41C360,
            'unique-key insert caller edge differs')
    calls[loc(node_insert)] = (node_insert, 0x41C690)
    calls[loc(dec)] = (dec, 0x41D1A0)
    unique_proof = replay(unique_insert, 0x41C360, 230)
    require([r['offset'] for r in unique_proof['rel32']] == [0x66, 0x8A, 0xAD]
            and not unique_proof['absolute'], 'unique-key insert field coverage differs')
    support.append(replay(dec, 0x41D1A0, 119, exits={loc(dec) + off: loc('__invalid_parameter_noinfo')
                                                   for off in (0x1F, 0x6E)}))
    node_allocator = member('?_Buynode@?$_Tree@', 'D@Z')
    constructor = member('??0_Node@')
    allocator_va = loc(node_allocator)
    normal_allocator = core.linked_body(pe, functions, allocator_va)
    require(functions[allocator_va] == [(node_allocator, 'i ' + owner)] and
            call_dest(source, loc(node_insert)+0x87) == allocator_va and
            call_dest(read, 0x41C717) == 0x41CDB0 and
            any(i.mnemonic == 'call' and i.op_str == hex(loc(constructor))
                for i in core.decode_closed_body(normal_allocator, allocator_va)) and
            call_dest(read, 0x41CE0C) == 0x41D220,
            'package value-node allocator/constructor call chain differs')
    calls[allocator_va] = (node_allocator, 0x41CDB0)
    support.append(replay(constructor, 0x41D220, 99, padding=13))

    insert_handler = '__ehhandler$' + node_insert
    insert_action = '__unwindfunclet$' + node_insert + '$0'
    insert_info = dword(loc(insert_handler) + 18)
    insert_unwind = dword(insert_info + 8)
    require(dword(insert_unwind + 4) == loc(insert_action), 'insert unwind misses its string cleanup')
    insert_metadata = canonical_metadata(core.pe_data(pe, insert_info, 36), read(0x6E41B8, 36),
                                         core.pe_data(pe, insert_unwind, 8), read(0x6E41B0, 8))
    core.validate_body_relocations(pe, insert_info, 36, [dict(field_offset=8)])
    core.validate_body_relocations(pe, insert_unwind, 8, [dict(field_offset=4)])
    insert_eh = [replay(insert_handler, 0x6BDB38, 27, [dict(kind='eh_info', source_address=insert_info,
                     address=0x6E41B8, size=36, symbol='FuncInfo')], tail=True),
                 replay(insert_action, 0x6BDB30, 8, tail=True)]
    length_literal = '??_C@_0BE@JONHPENG@map?1set?$DMT?$DO?5too?5long?$AA@'
    text = b'map/set<T> too long\0'
    text_va, length_vtable = loc(length_literal), loc(length.LENGTH_VTABLE)
    length_throw, length_metadata = length.throw_metadata(pe, game, names, owner, read)
    key = '.?AVlength_error@std@@'
    require(core.readonly_data(pe, text_va, len(text)) == read(0x6D6A20, len(text)) == text and
            core.primary_type_name(pe, length_vtable) == core.primary_type_name(game, 0x6C0888) == key,
            'insert length_error literal or RTTI differs')
    tables.append(dict(source_address=length_vtable, target_address=0x6C0888,
                       symbol=length.LENGTH_VTABLE, target_key=key))
    inner_proof = replay(node_insert, 0x41C690, 576, [
        dict(kind='eh_handler', source_address=loc(insert_handler), address=0x6BDB38, size=27, symbol=insert_handler),
        dict(kind='runtime', source_address=cookie, address=0x6F7A88, size=4, symbol='___security_cookie'),
        dict(kind='object', source_address=length_throw, address=0x6E3BE0, size=16, symbol=length.THROW_INFO),
        dict(kind='literal', source_address=text_va, address=0x6D6A20, size=len(text), symbol=length_literal,
             literal_size=len(text), read_offset=0, allow_pointer_push=True)])
    require(len(inner_proof['rel32']) == len(inner_proof['absolute']) == 5, 'insert field coverage differs')
    return dict(body=root, eh=eh, funcinfo_sha256=digest(native_info), unwind_sha256=digest(native_unwind),
                throw_metadata=metadata, support=support, unique_insert=unique_proof,
                node_insert=inner_proof, insert_eh=insert_eh, insert_eh_metadata=insert_metadata,
                insert_throw_metadata=length_metadata, source_insert_caller=hex(callers[0]))


def main():
    unit = load_manifest()['units'][UNIT]
    owner = core.compare_linked(UNIT, unit, {'0x0041B980'})
    require(len(owner) == 1 and owner[0]['result'] == 'exact', 'archive destructor is not exact')
    c = core.comparator()
    target_sha = c.verify_target()
    image = core.ROOT / unit['object']
    report = check_erase(image, c.target_bytes, c.TARGET)
    print(json.dumps(dict(target_sha256=target_sha, image_sha256=core.sha(image),
                         map_sha256=core.sha(image.with_suffix('.map')), **report), indent=2))


if __name__ == '__main__':
    main()
