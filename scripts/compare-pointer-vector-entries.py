#!/usr/bin/env python3
"""Compare the private checked pointer-vector entries in the real sender link."""
import json

import pefile

import linked_pe as core
from linked_logic_error_origins import digest, named, require
from workflow_manifest import load_manifest


UNIT = 'cross-v106a-network-winsock-send-client'
FAMILY = '@?$vector@PAUNetworkUdpPacketBuffer41C@th105@@'


def qualify(pe, maps, read, owner):
    functions, symbols = core.parse_map(maps), core.parse_map_symbols(maps)

    def member(prefix, module):
        hits = [s for s in symbols if s.startswith(prefix)]
        require(len(hits) == 1, f'expected one pointer-vector entry for {prefix}')
        return hits[0], named(symbols, hits[0], module)

    def entry(prefix, address, size):
        name, va = member(prefix, 'i ' + owner)
        require(functions[va] == [(name, 'i ' + owner)], f'ambiguous pointer-vector entry {name}')
        return name, va, address, size

    append = entry('?push_back' + FAMILY, 0x404400, 100)
    insert = entry('?insert' + FAMILY, 0x404470, 133)
    fill = entry('?_Ufill' + FAMILY, 0x404500, 35)
    move = entry('??$_Umove@PAPAUNetworkUdpPacketBuffer41C@th105@@' + FAMILY, 0x4027E0, 40)
    growth, growth_va, growth_target, growth_size = entry('?_Insert_n' + FAMILY, 0x404530, 502)
    entries = (append, insert, fill, move)
    exports = {core.IMAGE_BASE + e.address for e in pe.DIRECTORY_ENTRY_EXPORT.symbols}
    require(growth_va not in exports and not any(va in exports for _, va, _, _ in entries),
            'pointer-vector entries are not private to the sender link')
    invalid = '__invalid_parameter_noinfo'
    roles = {named(symbols, invalid, 'libcmt:invarg.obj'): (invalid, 0x68A143),
             named(symbols, '_memmove_s', 'libcmt:memmove_s.obj'): ('_memmove_s', 0x689EB0),
             insert[1]: (insert[0], insert[2]), growth_va: (growth, growth_target)}

    def resolve(va):
        require(va in roles, f'unrecognized pointer-vector callee {va:#x}')
        return roles[va]

    _, va = member('?acquire@NetworkUdpPacketHandleManager64@', owner)
    native_acquire = 0x417660

    def sites(raw, start, callee, alignment=None):
        return [i.address for i in core.decode_closed_body(raw, start, alignment_sites=alignment)
                if i.bytes[:1] == b'\xe8' and i.op_str == hex(callee)]

    src_sites = sites(core.linked_body(pe, functions, va), va, append[1])
    require(len(src_sites) == 1 and sites(read(native_acquire, 410), native_acquire, append[2]) == [0x417717],
            'the real packet acquisition does not call this pointer-vector append')

    growth_body = core.linked_body(pe, functions, growth_va)
    move_sites = sites(growth_body, growth_va, move[1])
    native_moves = sites(read(growth_target, growth_size), growth_target, move[2], {0x4046BD, 0x40470A})
    require(len(move_sites) == 2 and native_moves == [0x40468C, 0x4046DB],
            'the pointer-vector growth does not call the identified move helper twice')

    results = []
    for name, va, address, size in entries:
        body = core.linked_body(pe, functions, va)
        require(len(body) == size, f'pointer-vector extent differs at {address:#x}')
        canonical, calls, fields = core.canonicalize(
            body, va, address, [], resolve,
            (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), (0x400000, 0x706000))
        require(not fields and canonical == read(address, size), f'pointer-vector body differs at {address:#x}')
        padding = -(address + size) % 16
        pad = pe.get_data(va + size - core.IMAGE_BASE, padding)
        require(va % 16 == 0 and pad == read(address + size, padding) == b'\xcc' * padding,
                f'pointer-vector alignment differs at {address + size:#x}')
        core.validate_body_relocations(pe, va, size + padding, [])
        results.append(dict(address=hex(address), source_address=hex(va), size=size, symbol=name,
                            alignment_bytes=padding, calls=calls, sha256=digest(canonical)))
    return dict(entries=results, native_acquire_call='0x00417717', source_acquire_call=hex(src_sites[0]),
                unaccepted_growth=dict(address=hex(growth_target), source_address=hex(growth_va),
                                       source_size=len(growth_body), source_move_calls=list(map(hex, move_sites))))


def main():
    unit = load_manifest()['units'][UNIT]
    peer = core.compare_linked(UNIT, unit, {'0x00405200'})
    require(len(peer) == 1 and peer[0]['result'] == 'exact', 'accepted token release differs')
    image = core.ROOT / unit['object']
    comp = core.comparator()
    sha = comp.verify_target()
    maps = image.with_suffix('.map')
    proof = qualify(pefile.PE(str(image)), maps.read_text(), comp.target_bytes, image.with_suffix('.ltcg.obj').name)
    proof.update(unit=UNIT, target_sha256=sha, image_sha256=core.sha(image), map_sha256=core.sha(maps), peer=peer[0])
    print(json.dumps(proof, indent=2))


if __name__ == '__main__':
    main()
