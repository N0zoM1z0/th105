#!/usr/bin/env python3
"""Replay the sender's checked unsigned-deque erase and its copy calls."""
import argparse
import hashlib
import json
from pathlib import Path

import pefile

import linked_bad_alloc_origins as bad
import linked_pe as core
from linked_logic_error_origins import named, require
from workflow_manifest import load_manifest

UNIT = 'cross-v106a-network-winsock-send-client'
DEQUE = '?$deque@IV?$allocator@I@std@@@std@@'
ITER = 'V?$_Deque_iterator@IV?$allocator@I@std@@$00@'
UNCHECKED = 'V?$_Deque_iterator@IV?$allocator@I@std@@$0A@'
PACKET = '?$deque@UNetworkUdpPacketBuffer41C@th105@@'
ERASE = f'?erase@{DEQUE}QAE?A{ITER}2@V32@'
SPECS = {
    0x4172c0: (106, ERASE + '@Z', ''),
    0x417330: (456, ERASE + '0@Z', ''),
    0x4178d0: (115, '??$copy_backward@' + ITER, ''),
    0x417950: (115, '??$copy@' + ITER, ''),
    0x417c50: (187, '??$_Copy_backward_opt@' + UNCHECKED, '@Urandom_access_iterator_tag@'),
    0x417d10: (183, '??$_Copy_opt@' + UNCHECKED, '@Urandom_access_iterator_tag@'),
    0x417e20: (201, '??$_Copy_backward_opt@' + UNCHECKED, '@Uforward_iterator_tag@'),
    0x417ef0: (190, '??$_Copy_opt@' + UNCHECKED, '@Uforward_iterator_tag@'),
    0x417af0: (347, '?_Growmap@' + PACKET, ''),
}
ABI = (0x4178d0, 0x417950, 0x417c50, 0x417d10)
PUSH = 0x417a30
ALLOCATE = 0x417dd0
PACKET_TYPE = 'typedef th105::NetworkUdpPacketBuffer41C Packet;\n'


def symbol(symbols, prefix, tag=''):
    hits = [s for s in symbols if s.startswith(prefix) and tag in s]
    require(len(hits) == 1 and len(symbols[hits[0]]) == 1, f'ambiguous or missing symbol: {prefix}')
    return hits[0]


def qualify(pe, maps, owner, read, peers):
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    exports = {core.IMAGE_BASE + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    roles, starts = {}, {}
    for address, (size, prefix, tag) in SPECS.items():
        sym = symbol(symbols, prefix, tag)
        r = named(symbols, sym, 'i ' + owner)
        require(functions[r] == [(sym, 'i ' + owner)] and (r in exports) == (address in ABI),
                f'wrong source ownership or visibility at {address:#x}')
        roles[r] = sym, address
        starts[address] = r, size
    for prefix, contributor, address in (
        ('__invalid_parameter_noinfo', 'libcmt:invarg.obj', 0x68a143),
        ('?_Xlen@' + PACKET, 'i ' + owner, 0x4054e0),
        ('?allocate@?$allocator@PAUNetworkUdpPacketBuffer41C', 'i ' + owner, 0x410130),
        ('_memmove_s', 'libcmt:memmove_s.obj', 0x689eb0),
        ('??3@YAXPAX@Z', 'libcmt:delete.obj', 0x6898ea),
    ):
        name = prefix if prefix in symbols else symbol(symbols, prefix)
        roles[named(symbols, name, contributor)] = name, address

    def resolve(destination):
        require(destination in roles, f'unqualified token-deque call: {destination:#x}')
        return roles[destination]

    for address, site in (('0x00416990', 0x416b1d), ('0x00416B60', 0x416d41)):
        parent, = (p for p in peers if p['address'] == address and p['result'] == 'exact')
        expected = dict(symbol=roles[starts[0x4172c0][0]][0], target=0x4172c0, offset=site - int(address, 0) + 1)
        require(expected in parent['replayed_rel32'], f'exact sender does not witness erase at {site:#x}')

    results = []
    for address, (at, size) in starts.items():
        raw = core.linked_body(pe, functions, at)
        require(len(raw) == size, f'incomplete token-deque contribution at {address:#x}')
        native = read(address, size)
        core.decode_closed_body(native, address)
        canon, calls, refs = core.canonicalize(raw, at, address, [], resolve,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000))
        require(canon == native and not refs, f'token-deque canonical bytes differ at {address:#x}')
        pad = -(address + size) % 16
        section = pe.get_section_by_rva(at - core.IMAGE_BASE)
        require(section == pe.get_section_by_rva(at + size + pad - 1 - core.IMAGE_BASE) and
                pe.get_data(at + size - core.IMAGE_BASE, pad) == read(address + size, pad) == b'\xcc' * pad,
                f'token-deque alignment differs at {address + size:#x}')
        core.validate_body_relocations(pe, at, size + pad, [])
        results.append(dict(address=hex(address), size=size, alignment=pad, symbol=roles[at][0],
                            sha256=hashlib.sha256(canon).hexdigest(), calls=calls))
    return results


def packet_control(unit):
    work = core.ROOT / 'build/udp-packet-joined-allocation'
    work.mkdir(exist_ok=True)
    sender = work / 'SendClientPacketProvider.cpp'
    sender.write_text('#include "network/transport/NetworkWinsockSendClient.hpp"\n' + PACKET_TYPE +
        'extern template Packet *std::_Allocate(unsigned int, Packet *);\n'
        '#include "network/transport/NetworkWinsockSendClient.cpp"\n')
    provider = work / 'PacketAllocationProvider.cpp'
    provider.write_text('#include "network/transport/NetworkUdpPacketPool.hpp"\n' + PACKET_TYPE + '''
// The native private caller passes one. The public hint overload still
// accepts zero, so the compiler must keep a real runtime count here.
template<>
__declspec(noinline) Packet *std::_Allocate(unsigned int count, Packet *)
{
    if (((unsigned int)-1 / count) < sizeof(Packet))
        _THROW_NCEE(std::bad_alloc, NULL);
    return static_cast<Packet *>(::operator new(count * sizeof(Packet)));
}

template<>
__declspec(dllexport) Packet *std::allocator<Packet>::allocate(unsigned int count, const void *)
{
    if (count == 0)
        return static_cast<Packet *>(::operator new(0));
    return std::_Allocate(count, static_cast<Packet *>(0));
}
''')
    relative = lambda p: str(p.relative_to(core.ROOT))
    return dict(unit, source=relative(sender), object=relative(work / 'PacketAllocation.dll'),
                include_dirs=[*unit.get('include_dirs', []), 'src/network'],
                linked_cil_sources=[*unit['linked_cil_sources'],
                                    dict(source=relative(provider), inline_mode='default')])


def qualify_packet_allocation(pe, game, maps, owner, read, peers, deque_proof, provider):
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)
    exports = {core.IMAGE_BASE + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    roles = {}

    def role(prefix, file, target):
        name = prefix if prefix in symbols else symbol(symbols, prefix)
        at = named(symbols, name, file)
        require(functions[at] == [(name, file)], f'wrong packet call ownership: {name}')
        roles[at] = name, target
        return at

    push = role('?push_back@' + PACKET, 'i ' + owner, PUSH)
    alloc = role('??$_Allocate@UNetworkUdpPacketBuffer41C', provider, ALLOCATE)
    role('?_Growmap@' + PACKET, 'i ' + owner, 0x417af0)
    require(not {push, alloc} & exports and any(r['address'] == '0x417af0' for r in deque_proof),
            'packet push needs its private entry and complete growth body')
    parent, = (p for p in peers if p['address'] == '0x00417660' and p['result'] == 'exact')
    require(dict(symbol=roles[push][0], target=PUSH, offset=0xa2) in parent['replayed_rel32'],
            'exact acquire does not witness the packet push')
    require(read(0x417a60, 5) == b'\xb9\x01\0\0\0', 'native packet allocator count differs')
    for sym, at in ((bad.THROW, 0x68a153), ('??2@YAPAXI@Z', 0x689dcb),
                    ('??0exception@std@@QAE@ABQBD@Z', 0x689f1c),
                    ('??1exception@std@@UAE@XZ', 0x689fda),
                    ('??0exception@std@@QAE@ABV01@@Z', 0x689f82)):
        role(sym, bad.CALLEES[sym][1], at)
    dtor = role(bad.DTOR, 'i ' + owner, 0x401630)
    copy = role(bad.COPY, 'i ' + owner, 0x402680)
    info, types = bad.throw_metadata(pe, game, symbols, read, source_owner=owner)
    throw = bad.throw_witness(pe, game, functions, symbols, read)
    vptr = named(symbols, bad.VTABLE, owner.replace('.ltcg.obj', '.coff0.obj'))
    key = '.?AVbad_alloc@std@@'
    require(core.primary_type_name(pe, vptr) == core.primary_type_name(game, 0x6c05a0) == key,
            'packet allocator bad_alloc vtable differs')
    vt = [dict(source_address=vptr, target_address=0x6c05a0, symbol=bad.VTABLE, target_key=key)]
    refs = [dict(symbol=bad.INFO, kind='object', source_address=info, address=0x6e3c18, size=16)]

    def replay(at, target, size, *, refs=(), tail=False, pad=0):
        raw = core.linked_body(pe, functions, at)
        require(len(raw) == size, f'wrong packet helper extent at {target:#x}')
        canonical, calls, fields = core.canonicalize(raw, at, target, [], roles.__getitem__,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000),
            vt, internal_refs=list(refs), tail=tail)
        require(canonical == read(target, size), f'packet helper canonical bytes differ at {target:#x}')
        if pad:
            require(pe.get_data(at - core.IMAGE_BASE + size, pad) == read(target + size, pad) == b'\xcc' * pad,
                    f'packet helper alignment differs at {target + size:#x}')
        core.validate_body_relocations(pe, at, size + pad, fields)
        return dict(address=hex(target), symbol=roles[at][0], size=size, alignment=pad, calls=calls,
                    absolute=fields, sha256=hashlib.sha256(canonical).hexdigest())

    push_result = replay(push, PUSH, 95, pad=1)
    require([(r['offset'], r['target']) for r in push_result['calls']] == [(0x14, 0x417af0), (0x36, ALLOCATE)],
            'packet push does not call growth and the positive-count allocator')
    return dict(push=push_result, allocator=replay(alloc, ALLOCATE, 80, refs=refs),
                throw=throw, types=types,
                bad_alloc_lifetime=[replay(dtor, 0x401630, 11, tail=True), replay(copy, 0x402680, 25)])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--replay', action='store_true', help='check the current diagnostic build without compiling')
    parser.add_argument('--packet-allocation', action='store_true',
                        help='also prove the private packet deque push and positive-count allocator')
    args = parser.parse_args()
    unit = load_manifest()['units'][UNIT]
    base = Path(unit['object']).with_suffix('.map')
    names = core.parse_map_symbols((core.ROOT / base).read_text())
    members = [symbol(names, *SPECS[address][1:]) for address in ABI]
    unit = dict(unit, object='build/network-token-erase/TokenErase.dll',
                preserve_public_members=[*unit['preserve_public_members'], *members])
    if args.packet_allocation:
        unit = packet_control(unit)
    if not args.replay:
        core.build_linked(UNIT, unit)
    peers = core.compare_linked(UNIT, unit, set())
    require(all(p['result'] == 'exact' for p in peers), 'configured sender peer differs in the erase link')
    c = core.comparator()
    sha = c.verify_target()
    image = core.ROOT / unit['object']
    maps = image.with_suffix('.map')
    pe, text, owner = pefile.PE(str(image)), maps.read_text(), image.with_suffix('.ltcg.obj').name
    results = qualify(pe, text, owner, c.target_bytes, peers)
    proof = dict(target_sha256=sha, image_sha256=core.sha(image), map_sha256=core.sha(maps),
                 exact_peers={p['address']: p['object_compared_sha256'] for p in peers}, functions=results)
    if args.packet_allocation:
        provider = image.with_suffix(f'.cil{len(unit["linked_cil_sources"]) - 1}.obj').name
        proof['packet_allocation'] = qualify_packet_allocation(pe, pefile.PE(str(c.TARGET)), text, owner,
                                                              c.target_bytes, peers, results, provider)
    print(json.dumps(proof, indent=2))


if __name__ == '__main__':
    main()
