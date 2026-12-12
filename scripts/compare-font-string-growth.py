#!/usr/bin/env python3
"""Compare the renderer's checked string growth, including retry and rethrow."""
import argparse
import json
from pathlib import Path
import struct

import pefile

import linked_bad_alloc_origins as bad
import linked_pe as core
from linked_logic_error_origins import digest, named, require
from workflow_manifest import load_manifest


UNIT = 'exact-first-text-font-renderer'
STRING = '@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@'
COPY = 0x402430
ALLOC = 0x402590
HANDLER = 0x6BD900


def qualify(pe, game, maps, owner, parser, read, *, merged=False):
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    base = core.IMAGE_BASE
    allocator_owner = owner if merged else owner.replace('.ltcg.obj', '.coff1.obj')
    vtable_owner = 'ExactFirst_CsvFileLoading.coff0.obj' if merged else allocator_owner

    def source(a, n):
        data = pe.get_data(a - base, n)
        require(len(data) == n, f'truncated string provider at {a:#x}')
        return data

    def word(a):
        return struct.unpack('<I', source(a, 4))[0]

    roles = {}

    def bind(name, file, target):
        at = named(symbols, name, file)
        roles[at] = (name, target)
        return at

    def edge(code, site):
        opcode, disp = struct.unpack('<Bi', code)
        require(opcode == 0xE8, f'expected direct call at {site:#x}')
        return site+5+disp

    def resolve(va):
        require(va in roles, f'unrecognized string provider callee {va:#x}')
        return roles[va]

    xlen, xran = ('?_Xlen@_String_base@std@@SAXXZ', '?_Xran@_String_base@std@@SAXXZ')
    for name, file, target in (
        (xlen, 'libcpmt:string.obj', 0x665AF4), (xran, 'libcpmt:string.obj', 0x665B33),
        ('_memcpy_s', 'libcmt:memcpy_s.obj', 0x689E35), ('_memmove_s', 'libcmt:memmove_s.obj', 0x689EB0),
        ('@__security_check_cookie@4', 'libcmt:secchk.obj', 0x689D25),
        ('___CxxFrameHandler3', 'libcmt:trnsctrl.obj', 0x6899E7),
    ):
        bind(name, file, target)
    for name, (target, file, _) in bad.CALLEES.items():
        bind(name, file, target)

    copy_name = '?_Copy' + STRING + 'IAEXII@Z'
    start = bind(copy_name, 'i ' + owner, COPY)
    alloc = bind(bad.BYTE, 'i ' + allocator_owner, ALLOC)
    exports = {base + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    require(not ({start, alloc} & exports), 'string growth or allocator has become a public export')
    handler = named(symbols, '__ehhandler$' + copy_name, 'CIL library: CIL module')
    info = word(handler+18)
    unwind, tries = word(info+8), word(info+16)
    cookie = named(symbols, '___security_cookie', 'libcmt:gs_cookie.obj')
    require(source(cookie, 4) == read(0x6F7A88, 4), 'string growth cookie differs')

    def ref(symbol, a, target, size, kind):
        return dict(symbol=symbol, source_address=a, address=target, size=size, kind=kind)

    def replay(a, target, n, *, refs=(), entries=(), tail=False, vtables=()):
        body, calls, fields = core.canonicalize(source(a, n), a, target, [], resolve,
            (base, base + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000),
            internal_refs=list(refs), extra_entries=entries, tail=tail, vtables=vtables)
        require(body == read(target, n), f'string body differs at {target:#x}')
        core.validate_body_relocations(pe, a, n, fields)
        return dict(address=hex(target), size=n, sha256=digest(body), calls=calls, absolute=fields)

    def alignment(a, target, n):
        pad = -(target+n) % 16
        require(source(a+n, pad) == read(target+n, pad) == b'\xcc'*pad,
                f'string alignment differs at {target+n:#x}')
        core.validate_body_relocations(pe, a+n, pad, [])
        return pad

    def metadata(a, target, n, fields=()):
        data = bytearray(core.pe_data(pe, a, n))
        for off, to in fields:
            struct.pack_into('<I', data, off, to)
        require(data == read(target, n), f'string EH metadata differs at {target:#x}')
        core.validate_body_relocations(pe, a, n, [dict(field_offset=off) for off, _ in fields])
        return dict(address=hex(target), size=n, sha256=digest(data))

    first, second = start+0x7A, start+0x10B
    handler_body = replay(handler, HANDLER, 27, tail=True,
                          refs=[ref('FuncInfo', info, 0x6E3F60, 36, 'eh_info')])
    handler_body['alignment_bytes'] = alignment(handler, HANDLER, 27)
    eh = [handler_body, metadata(info, 0x6E3F60, 36, [(8, 0x6E3EF8), (16, 0x6E3F38)]),
          metadata(unwind, 0x6E3EF8, 32)]
    for i, (entry, record, dest) in enumerate(((second, 0x6E3F18, COPY+0x10B), (first, 0x6E3F28, COPY+0x7A))):
        row = tries+20*i
        catch = word(row+16)
        require(word(catch+12) == entry and any(s.startswith('__catch$' + copy_name + '$')
                for s, _ in functions.get(entry, [])), 'string catch handler entry differs')
        eh += [metadata(row, 0x6E3F38+20*i, 20, [(16, record)]), metadata(catch, record, 16, [(12, dest)])]

    require(min(a for a in functions if a > start and a not in {first, second}) == start+320,
            'string growth does not end at its complete two-catch boundary')
    core.decode_closed_body(read(COPY, 0x10B), COPY, extra_entries=(COPY+0x7A, COPY+0x9C))
    require(word(start+5+1) == handler and word(start+0x97) == start+0x9C,
            'string handler or retry continuation target differs')
    body = replay(start, COPY, 0x10B, entries=(first, start+0x9C), refs=[
        ref('__ehhandler$' + copy_name, handler, HANDLER, 27, 'eh_handler'),
        ref('___security_cookie', cookie, 0x6F7A88, 4, 'runtime'),
        ref('retry continuation', start+0x9C, COPY+0x9C, 1, 'eh_resume')])
    require([c['target'] for c in body['calls']] == [ALLOC, ALLOC, 0x689E35, 0x6898EA]
            and len(body['absolute']) == 3, 'string growth allocation/copy inventory differs')
    # The final catch has one internal conditional edge and two calls. Its
    # terminal call rethrows at the proved noncontinuable CRT entry.
    throw = bad.throw_witness(pe, game, functions, symbols, read)
    rethrow = bytearray(source(second, 48))
    calls = []
    for off, target in ((13, 0x6898EA), (43, 0x68A153)):
        site = second+off
        symbol, to = resolve(edge(rethrow[off:off+5], site))
        require(to == target, 'wrong string rethrow/cleanup callee')
        struct.pack_into('<i', rethrow, off+1, to-(COPY+0x10B+off+5))
        calls.append(dict(offset=off+1, target=to, symbol=symbol))
    require(rethrow == read(COPY+0x10B, 48), 'string final catch differs')
    core.validate_body_relocations(pe, second, 48, [])
    body.update(total_size=315, complete_sha256=digest(read(COPY, 315)),
                alignment_bytes=alignment(start, COPY, 315),
                final_catch=dict(address=hex(COPY+0x10B), size=48, sha256=digest(rethrow), calls=calls))

    sv = named(symbols, bad.VTABLE, vtable_owner)
    require(core.primary_type_name(pe, sv) == core.primary_type_name(game, 0x6C05A0) == '.?AVbad_alloc@std@@',
            'string allocator bad_alloc vtable differs')
    si, throw_info = bad.throw_metadata(pe, game, symbols, read, source_owner=owner)
    allocated, calls, fields = bad.allocator_canonical(source(alloc, 85), alloc, ALLOC, bad.BYTE, roles, si, sv)
    require(allocated == read(ALLOC, 85), 'ordinary string allocator differs')
    core.validate_body_relocations(pe, alloc, 85, fields)
    allocator = dict(address=hex(ALLOC), size=85, sha256=digest(allocated), calls=calls, absolute=fields,
                     alignment_bytes=alignment(alloc, ALLOC, 85))
    table = dict(source_address=sv, target_address=0x6C05A0, symbol=bad.VTABLE, target_key='native-bad-alloc')
    lifetime = []
    for name, target, n, tail in ((bad.DTOR, 0x401630, 11, True), (bad.COPY, 0x402680, 25, False)):
        a = named(symbols, name, 'i ' + owner)
        require(len(core.linked_body(pe, functions, a)) == n, 'bad_alloc support extent differs')
        result = replay(a, target, n, tail=tail, vtables=[table])
        result['alignment_bytes'] = alignment(a, target, n)
        lifetime.append(result)

    entries = [('?assign' + STRING + 'QAEAAV12@ABV12@II@Z', owner, 0x4020D0, 218),
               ('?assign' + STRING + 'QAEAAV12@PBDI@Z', allocator_owner, 0x4021C0, 193),
               ('?erase' + STRING + 'QAEAAV12@II@Z', owner, 0x402290, 131)]
    witnesses = [(bind(name, 'i ' + file, target), target, n) for name, file, target, n in entries]
    callers = []
    for a, target, n in witnesses:
        require(len(core.linked_body(pe, functions, a)) == n, 'string assignment/erase extent differs')
        result = replay(a, target, n)
        result['alignment_bytes'] = alignment(a, target, n)
        callers.append(result)
    for off, child in ((0x111, 1), (0x195, 0), (0x2A2, 0)):
        native, site = 0x411FA0+off, parser+off
        at, target, _ = witnesses[child]
        require(edge(read(native, 5), native) == target and edge(source(site, 5), site) == at,
                'tokenizer or Ruby reading does not call the proved string assignment')
    return dict(growth=body, eh=eh, allocator=allocator, throw_routine=throw,
                throw_info=throw_info, bad_alloc_lifetime=lifetime, callers_and_erase=callers)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--merged-image', type=Path, help='replay on the merged CSV DLL and its MAP')
    args = cli.parse_args()
    unit = load_manifest()['units'][UNIT]
    build = core.ROOT / unit['object']
    image = args.merged_image or build
    maps = image.with_suffix('.map')
    text = maps.read_text()
    if args.merged_image:
        from linked_lifecycle import unique_symbol

        spec, = [f for f in unit['functions'] if f['address'] == '0x00411FA0']
        parser = unique_symbol(core.parse_map_symbols(text), spec['symbol_base'], build.with_suffix('.ltcg.obj').name)
        owner = 'main.ltcg.obj'
    else:
        entries = core.compare_linked(UNIT, unit, set())
        root, = [x for x in entries if x['address'] == '0x00411FA0']
        require(len(entries) == 4 and all(x['result'] == 'exact' for x in entries if x is not root),
                'an accepted font renderer peer differs')
        parser, owner = int(root['linked_function_va'], 0), build.with_suffix('.ltcg.obj').name
    comp = core.comparator()
    target = comp.verify_target()
    report = qualify(pefile.PE(str(image)), pefile.PE(str(comp.TARGET)), text, owner, parser,
                     comp.target_bytes, merged=bool(args.merged_image))
    print(json.dumps(dict(unit=UNIT, target_sha256=target, image_sha256=core.sha(image),
                          map_sha256=core.sha(maps), **report), indent=2))


if __name__ == '__main__':
    main()
