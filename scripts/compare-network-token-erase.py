#!/usr/bin/env python3
"""Replay the sender's checked unsigned-deque erase and its copy calls."""
import argparse
import hashlib
import json
from pathlib import Path

import pefile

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


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--replay', action='store_true', help='check the current diagnostic build without compiling')
    args = parser.parse_args()
    unit = load_manifest()['units'][UNIT]
    base = Path(unit['object']).with_suffix('.map')
    names = core.parse_map_symbols((core.ROOT / base).read_text())
    members = [symbol(names, *SPECS[address][1:]) for address in ABI]
    unit = dict(unit, object='build/network-token-erase/TokenErase.dll',
                preserve_public_members=[*unit['preserve_public_members'], *members])
    if not args.replay:
        core.build_linked(UNIT, unit)
    peers = core.compare_linked(UNIT, unit, set())
    require(all(p['result'] == 'exact' for p in peers), 'configured sender peer differs in the erase link')
    c = core.comparator()
    sha = c.verify_target()
    image = core.ROOT / unit['object']
    maps = image.with_suffix('.map')
    results = qualify(pefile.PE(str(image)), maps.read_text(), image.with_suffix('.ltcg.obj').name,
                      c.target_bytes, peers)
    print(json.dumps(dict(target_sha256=sha, image_sha256=core.sha(image), map_sha256=core.sha(maps),
                          exact_peers={p['address']: p['object_compared_sha256'] for p in peers},
                          functions=results), indent=2))


if __name__ == '__main__':
    main()
