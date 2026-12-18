"""Prove CScript's native map cleanup from its genuine linked VC8 owner."""
import csv
import hashlib
import json
from pathlib import Path
import struct
import tomllib

import capstone
import pefile
import linked_pe as core
from linked_logic_error_origins import require
from linked_network_tree_erase_origins import ASSIGN, LITERAL, OUT_VTABLE, STRING_DTOR, TEXT, THROW_INFO, throw_metadata
from workflow_manifest import load_manifest, source_dependencies

ROOT = Path(__file__).resolve().parents[1]
UNIT = 'exact-first-script-lifecycle-linked'
ANCHORS = ROOT / 'config/linked-script-map-tidy-origin-anchors.toml'
TARGET = 0x405cd0
ERASE = 0x405d50
FREE = 0x6898ea
BODY_SHA = 'ebd0b50c162abec11a631e2fcfa27ecc2374d18c98d2f274bd4925910cc2d196'
ERASE_SHA = 'f8917ef2d0056ba4a11be297c130cfe53fc4435e9d4dfea8b604e703501ffedd'
OWNER_SHA = '1ed5c1a7fe28f8796a191563a9d5b6abcc2bdf7a1f047e570dd1c516b7a90e58'
OWNER = '??1CScript@@QAE@XZ'
SYMBOL = '?_Tidy@?$_Tree@V?$_Tmap_traits@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAVCCommandFactoryBase@CScript@@U?$less@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@V?$allocator@U?$pair@$$CBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@PAVCCommandFactoryBase@CScript@@@std@@@2@$0A@@std@@@std@@IAEXXZ'


def inputs(unit):
    paths = set(source_dependencies(unit))
    for source in unit.get('linked_coff_sources', []):
        paths.update(source_dependencies(dict(source=source)))
    return paths


def one(functions, predicate, expected_owner, label):
    matches = [(a, n, o) for a, names in functions.items() for n, o in names if predicate(n)]
    require(len(matches) == 1, label + ' symbol must be unique')
    address, name, owner = matches[0]
    require(owner == expected_owner and functions[address] == [(name, owner)], label + ' ownership differs')
    return address, name


def calls(body, address):
    return [i for i in core.decode_closed_body(body, address)
            if i.group(capstone.CS_GRP_CALL) and i.operands[0].type == capstone.x86.X86_OP_IMM]


def qualify(pe, functions, image_stem, rows, origins, read, symbol):
    image_owner = 'i ' + image_stem + '.ltcg.obj'
    start, _ = one(functions, lambda n: n == symbol, image_owner, 'tree tidy')
    parent, _ = one(functions, lambda n: n == OWNER, image_stem + '.ltcg.obj', 'script destructor')
    raw = core.linked_body(pe, functions, start)
    require(len(raw) == 56 and len(calls(raw, start)) == 2, 'tree tidy extent or calls differ')
    erase = calls(raw, start)[0].operands[0].imm
    erase_names = functions.get(erase, [])
    require(len(erase_names) == 1 and erase_names[0][1] == image_owner
        and erase_names[0][0].startswith('?erase@?$_Tree@')
        and 'CCommandFactoryBase@CScript' in erase_names[0][0], 'source tree erase role differs')
    erase_symbol = erase_names[0][0]
    free, _ = one(functions, lambda n: n == '??3@YAXPAX@Z', 'libcmt:delete.obj', 'delete')
    require(origins.get('0x006898EA', {}).get('evidence_id') == 'vc8-runtime-tail-aliases-106a'
        and origins['0x006898EA']['disposition'] == 'exclude', 'delete ownership differs')
    require(hashlib.sha256(read(0x405660, 95)).hexdigest() == OWNER_SHA, 'native destructor differs')
    require(hashlib.sha256(read(ERASE, 199)).hexdigest() == ERASE_SHA, 'native erase body differs')
    parent_calls = [i.address - parent for i in calls(core.linked_body(pe, functions, parent), parent)
                    if i.operands[0].imm == start]
    native_owner_calls = [i.address for i in calls(read(0x405660, 95), 0x405660)
                          if i.operands[0].imm == TARGET]
    require(parent_calls == [0x48] and native_owner_calls == [0x4056a8], 'actual owner edges differ')
    require([i.operands[0].imm for i in calls(raw, start)] == [erase, free], 'source call roles differ')
    native = read(TARGET, 56)
    require(hashlib.sha256(native).hexdigest() == BODY_SHA, 'native tidy hash differs')
    require([(i.address, i.operands[0].imm) for i in calls(native, TARGET)]
            == [(0x405cea, ERASE), (0x405cf3, FREE)], 'native call roles differ')
    core.validate_body_relocations(pe, start, len(raw), [])
    def resolve(address):
        require(address in (erase, free), 'unproved source callee')
        return (erase_symbol, ERASE) if address == erase else ('??3@YAXPAX@Z', FREE)
    def rebound(target):
        return core.canonicalize(raw, start, target, [], resolve,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000))
    body, bound_calls, refs = rebound(TARGET)
    require(body == native and not refs and [x['offset'] for x in bound_calls] == [27, 36],
            'whole tree tidy body differs')
    changed = {i for off in (27, 36) for i in range(off, off + 4)}
    require(all(a == b for i, (a, b) in enumerate(zip(raw, body)) if i not in changed),
            'non-call bytes changed')
    hits = [row['address'] for row in rows if int(row['size'], 0) == 56
            and rebound(int(row['address'], 0))[0] == read(int(row['address'], 0), 56)]
    require(hits == ['0x00405CD0'], 'tree tidy body is not inventory-unique')
    return dict(address='0x00405CD0', size=56, sha256=BODY_SHA, source_address=hex(start),
        source_owner=hex(parent), native_owner='0x00405660', source_owner_call=hex(parent + 0x48),
        native_owner_call='0x004056A8', source_erase_symbol=erase_symbol, native_erase='0x00405D50',
        native_erase_sha256=ERASE_SHA, calls=bound_calls, inventory_hits=hits, masked_bytes=0,
        unequal_bytes=0, scope='generated map cleanup; erase role bound, erase implementation not matched')


def qualify_range_erase(image, read):
    pe = pefile.PE(str(image))
    functions = core.parse_map(image.with_suffix('.map').read_text())
    owner = 'i ' + image.with_suffix('.ltcg.obj').name

    def member(prefix, suffix=''):
        return one(functions, lambda n: n.startswith(prefix) and n.endswith(suffix)
                   and 'CCommandFactoryBase@CScript' in n, owner, prefix)

    tidy = member('?_Tidy@?$_Tree@')
    erase = member('?erase@?$_Tree@', 'V312@0@Z')
    single = member('?erase@?$_Tree@', 'V312@@Z')
    subtree = member('?_Erase@?$_Tree@')
    inc = one(functions, lambda n: n.startswith('?_Inc@const_iterator')
              and 'CCommandFactoryBase@CScript' in n, 'i ' + image.with_suffix('.cil0.obj').name,
              'const iterator increment')
    invalid = one(functions, lambda n: n == '__invalid_parameter_noinfo',
                  'libcmt:invarg.obj', 'invalid parameter')
    free = one(functions, lambda n: n == '??3@YAXPAX@Z', 'libcmt:delete.obj', 'delete')
    bindings = {source: (symbol, target) for (source, symbol), target in
                [(erase, ERASE), (single, 0x405EB0), (subtree, 0x405C70),
                 (inc, 0x4061F0), (invalid, 0x68A143), (free, FREE)]}
    base = pe.OPTIONAL_HEADER.ImageBase

    def replay(entry, target, size, expected, *, exits=None, padding=()):
        source, name = entry
        raw = core.linked_body(pe, functions, source)
        require(len(raw) == size, f'{name}: callable extent differs')
        entries = ()
        if entry == erase:
            # VC8 leaves a short jump just after the first return, then loop alignment.
            require(raw[0x7B:0x80] == bytes.fromhex('eb038d4900'), 'range loop entry differs')
            entries = (source + 0x7B,)
        body, rel, refs = core.canonicalize(raw, source, target, [], bindings.__getitem__,
            (base, base + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000),
            external_exits=exits, alignment_sites={source + p for p in padding}, extra_entries=entries)
        require(not refs and [x['offset'] for x in rel] == expected and body == read(target, size),
                f'{target:#010x}: body or call fields differ')
        core.validate_body_relocations(pe, source, len(raw), refs)
        return dict(address=hex(target), size=size, symbol=name,
                    sha256=hashlib.sha256(body).hexdigest(), rel32=rel)

    return {
        'tidy': replay(tidy, TARGET, 56, [0x1B, 0x24]),
        'range_erase': replay(erase, ERASE, 199, [0x18, 0x34, 0x48, 0x8B, 0x9A, 0xA7], padding=(0x7D,)),
        'subtree_erase': replay(subtree, 0x405C70, 86, [0x1A, 0x2B, 0x41]),
        'increment': replay(inc, 0x4061F0, 97, [6, 0x14], exits={inc[0] + 0x13: invalid[0]}),
        'single_erase_call': dict(target='0x00405EB0', symbol=single[1],
                                  linked_size=len(core.linked_body(pe, functions, single[0]))),
    }


def qualify_single_erase(image, target_path, read):
    pe, game = pefile.PE(str(image)), pefile.PE(str(target_path))
    map_text = image.with_suffix('.map').read_text()
    functions, symbols = core.parse_map(map_text), core.parse_map_symbols(map_text)
    owner = image.with_suffix('.ltcg.obj').name
    base = pe.OPTIONAL_HEADER.ImageBase
    image_range = (base, base + pe.OPTIONAL_HEADER.SizeOfImage)
    game_base = game.OPTIONAL_HEADER.ImageBase
    game_range = (game_base, game_base + game.OPTIONAL_HEADER.SizeOfImage)

    def loc(name):
        addresses = {va for va, _ in symbols[name]}
        require(len(addresses) == 1, f'ambiguous symbol: {name}')
        return addresses.pop()

    def member(prefix, file, suffix=''):
        return one(functions, lambda n: n.startswith(prefix) and n.endswith(suffix)
                   and 'CCommandFactoryBase@CScript' in n, 'i ' + file, prefix)[1]

    erase = member('?erase@?$_Tree@', owner, 'V312@@Z')
    support = [(member(prefix, image.with_suffix('.' + file + '.obj').name), target, size)
               for prefix, file, target, size in [('?_Max@?$_Tree@', 'cil1', 0x4062B0, 28),
                   ('?_Lrotate@?$_Tree@', 'coff0', 0x406260, 78),
                   ('?_Rrotate@?$_Tree@', 'coff0', 0x4062D0, 82)]]
    increment = member('?_Inc@const_iterator', image.with_suffix('.cil0.obj').name)
    exports = {base + x.address for x in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    require(loc(erase) not in exports and loc(support[0][0]) in exports, 'tree erase ABI witness differs')
    addresses = {ASSIGN: 0x4021C0, '??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z': 0x401670,
                 STRING_DTOR: 0x401E00, '__CxxThrowException@8': 0x68A153,
                 '??3@YAXPAX@Z': FREE, increment: 0x4061F0,
                 '@__security_check_cookie@4': 0x689D25, '___CxxFrameHandler3': 0x6899E7,
                 **{name: target for name, target, _ in support}}
    bindings = {loc(name): (name, target) for name, target in addresses.items()}
    tables = []

    def replay(name, target, size, refs=(), tail=False):
        va = loc(name)
        raw = core.linked_body(pe, functions, va)
        body, rel, absolute = core.canonicalize(raw, va, target, [], bindings.__getitem__,
            image_range, game_range, tables, internal_refs=refs, tail=tail)
        require(body == read(target, size), f'{target:#010x}: tree erase body differs')
        core.validate_body_relocations(pe, va, len(raw), absolute)
        return dict(address=hex(target), size=size, sha256=hashlib.sha256(body).hexdigest(),
                    rel32=rel, absolute=absolute)

    def source(va, size):
        raw = pe.get_data(va - base, size)
        require(len(raw) == size, f'{va:#010x}: short tree erase region')
        return raw

    handler, action = '__ehhandler$' + erase, '__unwindfunclet$' + erase + '$0'
    info, = struct.unpack('<I', source(loc(handler) + 18, 4))
    unwind, = struct.unpack('<I', source(info + 8, 4))
    require(source(unwind + 4, 4) == struct.pack('<I', loc(action)), 'tree erase unwind action differs')
    for va, size, offset, target, ref in [(info, 36, 8, 0x6E129C, 0x6E1294),
                                           (unwind, 8, 4, 0x6E1294, 0x6BB670)]:
        raw = bytearray(source(va, size))
        struct.pack_into('<I', raw, offset, ref)
        require(raw == read(target, size), 'tree erase FuncInfo or unwind map differs')
        core.validate_body_relocations(pe, va, size, [dict(field_offset=offset)])
    eh = [replay(handler, 0x6BB678, 27, [dict(symbol='FuncInfo', kind='eh_info', source_address=info,
                 address=0x6E129C, size=36)], tail=True), replay(action, 0x6BB670, 8, tail=True)]
    throw, metadata = throw_metadata(pe, game, symbols, owner, read)
    type_name, vtable = '.?AVout_of_range@std@@', loc(OUT_VTABLE)
    require(core.primary_type_name(pe, vtable) == core.primary_type_name(game, 0x6C05DC) == type_name,
            'tree erase exception vtable type differs')
    tables.append(dict(source_address=vtable, target_address=0x6C05DC, symbol=OUT_VTABLE, target_key=type_name))
    literal, cookie = loc(LITERAL), loc('___security_cookie')
    require(core.readonly_data(pe, literal, len(TEXT)) == core.readonly_data(game, 0x6D69B4, len(TEXT)) == TEXT
            and source(cookie, 4) == read(0x6F7A88, 4), 'tree erase literal or cookie differs')
    refs = [dict(symbol=handler, kind='eh_handler', source_address=loc(handler), address=0x6BB678, size=27),
            dict(symbol='___security_cookie', kind='runtime', source_address=cookie, address=0x6F7A88, size=4),
            dict(symbol=THROW_INFO, kind='object', source_address=throw, address=0x6E3BA4, size=16),
            dict(symbol=LITERAL, kind='literal', source_address=literal, address=0x6D69B4, size=len(TEXT),
                 literal_size=len(TEXT), read_offset=0, allow_pointer_push=True)]
    body = replay(erase, 0x405EB0, 756, refs)
    require(len(body['rel32']) == 13 and len(body['absolute']) == 5, 'tree erase field coverage differs')
    return dict(body=body, eh=eh, funcinfo_size=36, unwind_size=8, throw_metadata=metadata,
                support=[replay(name, va, size) for name, va, size in support])


def validate_spec(spec, selected, unit, target_sha):
    require(set(spec) == {'schema_version', 'target_sha256', 'unit', 'source_pins', 'anchors'}
        and spec['schema_version'] == 1 and spec['target_sha256'] == target_sha and spec['unit'] == UNIT,
        'anchor schema, target or unit differs')
    require(len(selected) == len(spec['anchors']) == 1 and selected[0]['address'] == '0x00405CD0'
        and int(selected[0]['size'], 0) == 56, 'selected target differs')
    a = spec['anchors'][0]
    require(a == dict(address='0x00405CD0', size=56, symbol=SYMBOL, sha256=BODY_SHA),
        'anchor body or symbol differs')
    require(unit.get('kind') == 'linked_candidate' and unit.get('profile') == core.PROFILE
        and unit.get('enable_gs') is True and unit.get('link_runtime') == 'static'
        and unit.get('source') == 'src/battle/scenario/ScriptLifecycleLinked.cpp'
        and {f['address'] for f in unit['functions']} == {'0x00405660', '0x004056C0', '0x00405770'},
        'owner build context differs')
    pins = spec['source_pins']; expected = {str(p.relative_to(ROOT)) for p in inputs(unit)}
    require(set(pins) == expected and all(isinstance(h, str) and len(h) == 64 and all(x in '0123456789abcdef' for x in h) for h in pins.values()),
        'source dependency closure differs')
    return a


def validate(rule, selected, rows, read, target_sha):
    try:
        import build
        require(ROOT / str(rule['linked_script_map_tidy_anchor_file']) == ANCHORS, 'anchor path differs')
        unit = load_manifest()['units'][UNIT]
        spec = tomllib.loads(ANCHORS.read_text())
        a = validate_spec(spec, selected, unit, target_sha)
        require(all(core.sha(ROOT / p) == h for p, h in spec['source_pins'].items()), 'source pin differs')
        require(next(r for r in rows if r['address'] == '0x00405660')['status'] == 'matching',
            'native destructor not accepted')
        build.build_unit(UNIT, unit, False, target_sha)
        accepted = [f for f in unit['functions'] if f['address'] in ('0x00405660', '0x00405770')]
        require(len(accepted) == 2, 'accepted owner selection differs')
        rc, comparisons = build.compare_unit(dict(unit, functions=accepted), True)
        require(rc == 0 and all(x['result'] == 'exact' for x in comparisons), 'accepted roots differ')
        image = ROOT / unit['object']; pe = pefile.PE(str(image))
        functions = core.parse_map(image.with_suffix('.map').read_text())
        origins = {r['address']: r for r in csv.DictReader((ROOT / 'config/function-origins.csv').open())}
        proof = qualify(pe, functions, image.stem, rows, origins, read, a['symbol'])
        output = ROOT / 'build/origin-anchors/linked-script-map-tidy'; output.mkdir(parents=True, exist_ok=True)
        (output / 'proof.json').write_text(json.dumps(proof, indent=2) + '\n')
        return []
    except (OSError, ValueError, KeyError, TypeError, RuntimeError, struct.error, pefile.PEFormatError) as exc:
        return [str(rule['id']) + ': ' + str(exc)]


if __name__ == '__main__':
    unit = load_manifest()['units'][UNIT]
    owner = core.compare_linked(UNIT, unit, {'0x00405660'})
    require(len(owner) == 1 and owner[0]['result'] == 'exact', 'script destructor is not exact')
    c = core.comparator()
    target_sha = c.verify_target()
    image = ROOT / unit['object']
    print(json.dumps(dict(target_sha256=target_sha, image_sha256=core.sha(image),
                         **qualify_range_erase(image, c.target_bytes),
                         single_erase=qualify_single_erase(image, c.TARGET, c.target_bytes)), indent=2))
