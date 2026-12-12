#!/usr/bin/env python3
"""Replay markup's actual SDK deque growth and its complete length-error exit."""
import argparse
import json
from pathlib import Path
import struct

import capstone
import pefile

import linked_bad_alloc_origins as bad
import linked_noreturn as nr
import linked_pe as core
import linked_unsigned_list_growth_origins as length
from linked_logic_error_origins import canonical_metadata, digest, named, require
from workflow_manifest import load_manifest

UNIT = 'exact-first-text-font-renderer'
GROW = 0x40FE30
XLEN = 0x4101F0


def qualify(pe, game, maps, owner, parser, read, *, merged=False):
    functions, names = core.parse_map(maps), core.parse_map_symbols(maps)
    base = core.IMAGE_BASE

    def source(at, size):
        data = pe.get_data(at - base, size)
        require(len(data) == size, f'truncated deque source at {at:#x}')
        return data

    def word(at):
        return struct.unpack('<I', source(at, 4))[0]

    def direct(reader, site):
        op, delta = struct.unpack('<Bi', reader(site, 5))
        require(op == 0xE8, f'deque edge is not a direct call at {site:#x}')
        return site + 5 + delta

    def member(prefix, file):
        name, = (name for name in names if name.startswith(prefix))
        return name, named(names, name, file)

    cil = 'i ' + owner
    push_owner = 'i O2-construct-export.obj' if merged else cil
    alloc_owner = push_owner if merged else cil.replace('.ltcg.obj', '.coff4.obj')
    assign_owner = cil if merged else cil.replace('.ltcg.obj', '.coff1.obj')
    growth_name, growth = member('?_Growmap@?$deque@V?$basic_string@D', push_owner)
    xlen_name, xlen = member('?_Xlen@?$deque@V?$basic_string@D', push_owner)
    alloc_name, alloc = member('??$_Allocate@PAV?$basic_string@D', alloc_owner)
    require(direct(source, parser+0x12F) == growth and direct(read, 0x4120CF) == GROW,
            'parser does not call the typed deque growth')
    require(direct(source, growth+27) == xlen and direct(read, GROW+27) == XLEN,
            'growth does not call its typed length check')
    require(all(base+e.address != xlen for e in pe.DIRECTORY_ENTRY_EXPORT.symbols),
            '_Xlen should remain an internal SDK callee')
    roles = {xlen: (xlen_name, XLEN), alloc: (alloc_name, 0x40E5B0)}
    for name, file, target in (
        ('_memmove_s', 'libcmt:memmove_s.obj', 0x689EB0),
        ('??3@YAXPAX@Z', 'libcmt:delete.obj', 0x6898EA),
        ('??2@YAPAXI@Z', 'libcmt:new.obj', 0x689DCB),
        ('??0exception@std@@QAE@ABQBD@Z', 'libcmt:stdexcpt.obj', 0x689F1C),
        ('@__security_check_cookie@4', 'libcmt:secchk.obj', 0x689D25),
        ('___CxxFrameHandler3', 'libcmt:trnsctrl.obj', 0x6899E7),
        (length.STRING_DTOR, cil, 0x401E00),
        (length.STRING_ASSIGN, assign_owner, 0x4021C0),
        ('??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z', cil, 0x401670),
        (bad.THROW, 'libcmt:throw.obj', nr.THROW),
    ):
        roles[named(names, name, file)] = (name, target)

    def replay(at, target, size, *, tail=False, refs=()):
        raw = core.linked_body(pe, functions, at)
        require(len(raw) == size, f'deque provider extent differs at {target:#x}')
        body, rel, fields = core.canonicalize(raw, at, target, [], roles.__getitem__,
            (base, base + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000),
            internal_refs=list(refs), tail=tail)
        require(body == read(target, size), f'deque provider bytes differ at {target:#x}')
        core.validate_body_relocations(pe, at, size, fields)
        return dict(address=hex(target), size=size, sha256=digest(body), calls=rel, absolute=fields)

    def alignment(at, target, size):
        pad = -(target+size) % 16
        require(source(at+size, pad) == read(target+size, pad) == b'\xcc'*pad,
                f'deque alignment differs after {target:#x}')
        core.validate_body_relocations(pe, at+size, pad, [])
        return pad

    grow = replay(growth, GROW, 341)
    grow['alignment_bytes'] = alignment(growth, GROW, grow['size'])
    require(len(grow['calls']) == 7 and not grow['absolute'] and
            direct(source, growth+75) == alloc and direct(read, GROW+75) == 0x40E5B0,
            'deque growth call/allocator inventory differs')
    _, tidy = member('?_Tidy@?$deque@V?$basic_string@D', cil)
    tidy_body = replay(tidy, 0x40FF90, 152)
    tidy_body['alignment_bytes'] = alignment(tidy, 0x40FF90, 152)
    sites = (0x235, 0x2B2, 0x4B7, 0x4F0, 0x529, 0x644, 0x678, 0x69F)
    require(all(direct(source, parser+off) == tidy and direct(read, 0x411FA0+off) == 0x40FF90
                for off in sites), 'parser does not call the proved deque cleanup')
    tidy_body['parser_calls'] = [0x411FA0+off for off in sites]
    handler = named(names, '__ehhandler$' + xlen_name, 'CIL library: CIL module')
    action = named(names, '__unwindfunclet$' + xlen_name + '$0', 'CIL library: CIL module')
    info = word(handler+18)
    unwind = word(info+8)
    require(word(unwind+4) == action, 'deque length unwind misses its string cleanup')
    metadata = canonical_metadata(core.pe_data(pe, info, 36), read(0x6E4644, 36),
                                  core.pe_data(pe, unwind, 8), read(0x6E463C, 8))
    core.validate_body_relocations(pe, info, 36, [dict(field_offset=8)])
    core.validate_body_relocations(pe, unwind, 8, [dict(field_offset=4)])
    eh = [replay(action, 0x6BDFA0, 8, tail=True),
          replay(handler, 0x6BDFA8, 27, tail=True, refs=[dict(kind='eh_info', symbol='FuncInfo',
                 source_address=info, address=0x6E4644, size=36)])]

    throw = named(names, bad.THROW, 'libcmt:throw.obj')
    throw_routine = bad.throw_witness(pe, game, functions, names, read)
    throw_info, throw_data = length.throw_metadata(pe, game, names, owner, read)
    literal = named(names, '??_C@_0BC@KBDMBKEH@deque?$DMT?$DO?5too?5long?$AA@', owner)
    message = b'deque<T> too long\0'
    require(core.readonly_data(pe, literal, len(message)) == read(0x6D697C, len(message)) == message,
            'deque length error message differs')
    cookie = named(names, '___security_cookie', 'libcmt:gs_cookie.obj')
    exception_coff = 'ExactFirst_CsvFileLoading.coff0.obj'
    vt = named(names, length.LENGTH_VTABLE, exception_coff if merged else 'libcpmt:string.obj')
    require(source(cookie, 4) == read(0x6F7A88, 4) and
            core.primary_type_name(pe, vt) == core.primary_type_name(game, 0x6C0888) == '.?AVlength_error@std@@',
            'deque length error cookie or RTTI differs')
    raw = core.linked_body(pe, functions, xlen)
    require(len(raw) == 123, 'deque _Xlen extent differs')
    instructions = nr.straight_throw(raw, xlen, throw)

    def replay_throw(at, target, raw, instructions, call_offsets, fields):
        body = bytearray(raw)
        calls = []
        for i in instructions:
            if i.group(capstone.CS_GRP_CALL):
                off = i.address-at+1
                symbol, dest = roles[i.operands[0].imm]
                calls.append(dict(offset=off, symbol=symbol, target=dest))
                struct.pack_into('<i', body, off, dest-target-off-4)
        for off, bound, canonical in fields:
            require(word(at+off) == bound, f'deque absolute field {off} differs at {target:#x}')
            struct.pack_into('<I', body, off, canonical)
        require([c['offset'] for c in calls] == call_offsets and body == read(target, len(raw)),
                f'deque complete throw path differs at {target:#x}')
        core.validate_body_relocations(pe, at, len(raw), [dict(field_offset=off) for off, _, _ in fields])
        return dict(address=hex(target), size=len(raw), sha256=digest(body), calls=calls)

    xlen_body = replay_throw(xlen, XLEN, raw, instructions, [74, 96, 119], [
        (9, handler, 0x6BDFA8), (24, cookie, 0x6F7A88), (44, literal, 0x6D697C),
        (101, throw_info, 0x6E3BE0), (114, vt, 0x6C0888)])
    xlen_body.update(alignment_bytes=alignment(xlen, XLEN, 123), eh=eh, metadata=metadata, throw_data=throw_data)

    bad_info, bad_data = bad.throw_metadata(pe, game, names, read, source_owner=owner)
    bad_vt = named(names, bad.VTABLE, exception_coff if merged else owner.replace('.ltcg.obj', '.coff1.obj'))
    require(core.primary_type_name(pe, bad_vt) == core.primary_type_name(game, 0x6C05A0) == '.?AVbad_alloc@std@@',
            'deque allocation error RTTI differs')
    allocation = core.linked_body(pe, functions, alloc)
    offsets = [22, 63, 86]
    allocation_cfg = bad.allocator_cfg(allocation, alloc, throw, offsets, body_size=90)
    allocator = replay_throw(alloc, 0x40E5B0, allocation, allocation_cfg, offsets,
                             [(68, bad_info, 0x6E3C18), (81, bad_vt, 0x6C05A0)])
    allocator['throw_data'] = bad_data
    return dict(growth=grow, length_error=xlen_body, allocator=allocator, tidy=tidy_body,
                throw_routine=throw_routine)


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument('--merged-image', type=Path, help='replay on the merged CSV DLL and its MAP')
    args = cli.parse_args()
    unit = load_manifest()['units'][UNIT]
    build = core.ROOT / unit['object']
    image = args.merged_image or build
    map_path = image.with_suffix('.map')
    text = map_path.read_text()
    if args.merged_image:
        from linked_lifecycle import unique_symbol

        spec, = [f for f in unit['functions'] if f['address'] == '0x00411FA0']
        parser = unique_symbol(core.parse_map_symbols(text), spec['symbol_base'], build.with_suffix('.ltcg.obj').name)
        owner = 'main.ltcg.obj'
    else:
        root, = core.compare_linked(UNIT, unit, {'0x00411FA0'})
        parser, owner = int(root['linked_function_va'], 0), build.with_suffix('.ltcg.obj').name
    c = core.comparator()
    target = c.verify_target()
    report = qualify(pefile.PE(str(image)), pefile.PE(str(c.TARGET)), text, owner, parser, c.target_bytes,
                     merged=bool(args.merged_image))
    print(json.dumps(dict(unit=UNIT, target_sha256=target, image_sha256=core.sha(image),
                          map_sha256=core.sha(map_path), **report), indent=2))


if __name__ == '__main__':
    main()
