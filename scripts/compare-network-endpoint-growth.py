#!/usr/bin/env python3
"""Replay the checked endpoint-vector growth and its two catches in the receive link."""
import json
import struct

import pefile

import linked_pe as core
from linked_logic_error_origins import digest, named, require
from workflow_manifest import load_manifest

UNIT = 'exact-first-network-rejection'
TYPE = 'NetworkReceiveAddress16@th105@@'
VECTOR = '@?$vector@U' + TYPE
GROWTH = 0x4165F0
SIZE = 567


def qualify(pe, maps, read):
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    owners = {'i ExactFirst_NetworkRejection.ltcg.obj', 'i ExactFirst_NetworkRejection.cil1.obj'}
    roles = {}

    def member(prefix, target):
        hits = [(name, va, owner) for va, aliases in functions.items()
                for name, owner in aliases if name.startswith(prefix)]
        require(len(hits) == 1 and hits[0][2] in owners, 'unexpected endpoint symbol: ' + prefix)
        name, va, _ = hits[0]
        roles[va] = (name, target)
        return name, va

    def source(a, n):
        data = pe.get_data(a - core.IMAGE_BASE, n)
        require(len(data) == n, f'endpoint extent outside the linked image at {a:#x}')
        return data

    def word(a):
        return struct.unpack('<I', source(a, 4))[0]

    def absolute(name, a, t, n, kind):
        return dict(symbol=name, source_address=a, address=t, size=n, kind=kind)

    def compare(a, t, n, *, refs=(), entries=(), tail=False):
        canonical, calls, fields = core.canonicalize(source(a, n), a, t, [], roles.__getitem__,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage),
            (0x400000, 0x706000), internal_refs=list(refs), extra_entries=entries, tail=tail)
        require(canonical == read(t, n), f'endpoint code differs at {t:#x}')
        core.validate_body_relocations(pe, a, n, fields)
        return dict(address=hex(t), source_address=hex(a), size=n, sha256=digest(canonical),
                    calls=calls, absolute=fields)

    def metadata(a, t, n, fields=()):
        data = bytearray(core.pe_data(pe, a, n))
        for off, native in fields:
            struct.pack_into('<I', data, off, native)
        core.validate_body_relocations(pe, a, n, [dict(field_offset=off) for off, _ in fields])
        require(data == read(t, n), f'endpoint EH table differs at {t:#x}')
        return dict(address=hex(t), size=n, sha256=digest(data))

    for name, owner, target in (
        ('??3@YAXPAX@Z', 'libcmt:delete.obj', 0x6898EA),
        ('__CxxThrowException@8', 'libcmt:throw.obj', 0x68A153),
        ('__invalid_parameter_noinfo', 'libcmt:invarg.obj', 0x68A143),
        ('@__security_check_cookie@4', 'libcmt:secchk.obj', 0x689D25),
        ('___CxxFrameHandler3', 'libcmt:trnsctrl.obj', 0x6899E7),
    ):
        roles[named(symbols, name, owner)] = (name, target)
    cookie = named(symbols, '___security_cookie', 'libcmt:gs_cookie.obj')
    require(source(cookie, 4) == read(0x6F7A88, 4), 'endpoint security cookie differs')
    member('?_Xlen' + VECTOR, 0x40AAF0)
    member('?allocate@?$allocator@U' + TYPE, 0x413CC0)
    name, start = member('?_Insert_n' + VECTOR, GROWTH)
    handler_name = '__ehhandler$' + name
    handler = named(symbols, handler_name, 'CIL library: CIL module')
    support = []
    for prefix, t, n in (
        ('?push_back' + VECTOR, 0x416160, 127),
        ('?insert' + VECTOR, 0x416290, 137),
        ('?erase' + VECTOR, 0x416320, 125),
        ('??$_Umove@PAU' + TYPE, 0x416870, 34),
        ('??$fill@PAU' + TYPE, 0x4168A0, 47),
        ('??$_Unchecked_move_backward@PAU' + TYPE, 0x4168D0, 59),
        ('??$_Uninit_fill_n@PAU' + TYPE, 0x416910, 54),
        ('??$_Uninit_copy@PAU' + TYPE, 0x416950, 54),
        ('??$_Uninit_copy@PBU' + TYPE, 0x416950, 54),
    ):
        _, a = member(prefix, t)
        support.append((a, t, n))

    info = word(handler + 28)
    unwind, tries = word(info + 8), word(info + 16)
    eh = [compare(handler, 0x6BE0F0, 37, tail=True,
                  refs=[absolute('FuncInfo', info, 0x6E4834, 36, 'eh_info')]),
          metadata(info, 0x6E4834, 36, [(8, 0x6E47CC), (16, 0x6E480C)]),
          metadata(unwind, 0x6E47CC, 32)]
    catches = []
    for i, (entry, native_catch) in enumerate(((0x416771, 0x6E47EC), (0x41677D, 0x6E47FC))):
        row = tries + 20*i
        catch = word(row + 16)
        a = word(catch + 12)
        require(a - start == entry - GROWTH and any(s.startswith('__catch$' + name + '$')
                for s, _ in functions.get(a, [])), 'endpoint catch has wrong owner or offset')
        catches.append(a)
        eh += [metadata(row, 0x6E480C + 20*i, 20, [(16, native_catch)]),
               metadata(catch, native_catch, 16, [(12, entry)])]
    body = compare(start, GROWTH, SIZE, entries=tuple(catches), refs=[
        absolute(handler_name, handler, 0x6BE0F0, 37, 'eh_handler'),
        absolute('___security_cookie', cookie, 0x6F7A88, 4, 'runtime')])
    require(len(body['calls']) == 14 and
            min(a for a in functions if a > start and a not in catches) == start + 576,
            'endpoint growth extent or call inventory differs')
    require(source(start+SIZE, 9) == read(GROWTH+SIZE, 9) == b'\xcc'*9,
            'endpoint growth alignment differs')
    core.validate_body_relocations(pe, start+SIZE, 9, [])
    leaves = []
    for a, t, n in support:
        require(core.linked_body(pe, functions, a) == source(a, n),
                f'endpoint caller/support extent differs at {t:#x}')
        leaf = compare(a, t, n)
        padding = -(t+n) % 16
        require(source(a+n, padding) == read(t+n, padding) == b'\xcc'*padding,
                f'endpoint caller/support alignment differs at {t+n:#x}')
        core.validate_body_relocations(pe, a+n, padding, [])
        leaf['alignment_bytes'] = padding
        leaves.append(leaf)
    return dict(body=body, alignment_bytes=9, eh=eh, callers_and_support=leaves)


def main():
    unit = load_manifest()['units'][UNIT]
    # The normal comparator attests the linked PE, MAP, compilation inputs and
    # the five authored peers before the origin-only body is checked.
    peers = core.compare_linked(UNIT, unit, set())
    require(peers and all(p['result'] == 'exact' for p in peers),
            'an accepted receive unit peer differs')
    image = core.ROOT / unit['object']
    comp = core.comparator()
    target = comp.verify_target()
    proof = qualify(pefile.PE(str(image)), image.with_suffix('.map').read_text(), comp.target_bytes)
    proof.update(unit=UNIT, target_sha256=target, image_sha256=core.sha(image),
                 map_sha256=core.sha(image.with_suffix('.map')), peers=peers)
    print(json.dumps(proof, indent=2))


if __name__ == '__main__':
    main()
