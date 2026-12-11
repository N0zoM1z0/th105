#!/usr/bin/env python3
"""Replay the gamepad vector's private LTCG growth body and two catch-all entries."""
import json
import struct

import pefile

import linked_pe as core
from linked_logic_error_origins import digest, require
from linked_noreturn import instructions, straight_throw
from workflow_manifest import load_manifest

UNIT = 'exact-first-application-bootstrap-linked'
GROWTH = 0x40E240
CALLS = {
    '?_Xlen@?$vector@URawGamepadState': 0x40AAF0,
    '?size@?$vector@URawGamepadState': 0x40DE30,
    '?_Assign_n@?$vector@URawGamepadState': 0x40DE50,
    '?allocate@?$allocator@URawGamepadState': 0x40E000,
    '?_Insert_n@?$vector@URawGamepadState': GROWTH,
    '??$unchecked_copy@PAURawGamepadState': 0x40E510,
    '??$_Umove@PAURawGamepadState': 0x40E610,
    '??$fill@PAURawGamepadState': 0x40E640,
    '??$_Uninit_fill_n@PAURawGamepadState': 0x40E670,
    '??$_Copy_backward_opt@PAURawGamepadState': 0x40E6A0,
    '??$_Uninit_copy@PAURawGamepadState': 0x40E6F0,
    '??$_Uninit_copy@PBURawGamepadState': 0x40E6F0,
    '@__security_check_cookie@4': 0x689D25,
    '___CxxFrameHandler3': 0x6899E7,
    '??3@YAXPAX@Z': 0x6898EA,
    '__invalid_parameter_noinfo': 0x68A143,
    '__CxxThrowException@8': 0x68A153,
}


def word(read, address):
    return struct.unpack('<I', read(address, 4))[0]


def region(pe, source, target, size, expected, fields):
    raw = bytearray(pe.get_data(source - core.IMAGE_BASE, size))
    refs = []
    for offset, old, new, relative in fields:
        displacement = old - source - offset - 4 if relative else old
        require(struct.unpack_from('<I', raw, offset)[0] == (displacement & 0xFFFFFFFF),
                f'wrong EH edge at {source+offset:#x}')
        value = new - target - offset - 4 if relative else new
        struct.pack_into('<I', raw, offset, value & 0xFFFFFFFF)
        if not relative:
            refs.append(dict(field_offset=offset))
    core.validate_body_relocations(pe, source, size, refs)
    require(raw == expected(target, size), f'gamepad vector region differs at {target:#x}')
    return dict(address=hex(target), size=size, sha256=digest(raw))


def main():
    unit = load_manifest()['units'][UNIT]
    parent, = core.compare_linked(UNIT, unit, {'0x0040D620'})
    require(parent['result'] == 'exact', 'gamepad initializer does not match')
    image = core.ROOT / unit['object']
    pe = pefile.PE(str(image))
    c = core.comparator()
    target_sha = c.verify_target()
    read = c.target_bytes
    source = lambda va, size: pe.get_data(va - core.IMAGE_BASE, size)
    text = image.with_suffix('.map').read_text()
    functions = core.parse_map(text)
    symbols = core.parse_map_symbols(text)
    roles, linked = {}, {}
    for prefix, target in CALLS.items():
        hits = [(a, n) for a, aliases in functions.items() for n, _ in aliases if n.startswith(prefix)]
        require(len(hits) == 1, f'missing or ambiguous gamepad vector symbol: {prefix}')
        a, name = hits[0]
        linked[prefix] = a
        roles[a] = (name, target)

    def role(target):
        a, = [a for a, (_, va) in roles.items() if va == target]
        return a

    growth = role(GROWTH)
    xlen = role(0x40AAF0)
    require(functions[xlen][0][1] == 'i ' + image.with_suffix('.coff0.obj').name,
            'length failure must use its COFF boundary')
    throw = role(0x68A153)
    bound = min(a for a in functions if a > xlen)
    last, = [i for i in instructions(source(xlen, bound - xlen), xlen)
             if i.mnemonic == 'call' and i.op_str == hex(throw)]
    straight_throw(source(xlen, last.address + last.size - xlen), xlen, throw)
    straight_throw(read(0x40AAF0, 123), 0x40AAF0, 0x68A153)
    require(any(r['target'] == 0x40DE50 and r['symbol'] == roles[role(0x40DE50)][0]
                for r in parent['replayed_rel32']), 'initializer no longer reaches vector assignment')
    cookie, = symbols['___security_cookie']
    require(source(cookie[0], 4) == read(0x6F7A88, 4), 'wrong security cookie owner')
    cookie_ref = dict(source_address=cookie[0], address=0x6F7A88, symbol='___security_cookie', kind='runtime', size=4)
    handler = word(source, growth + 6)
    handler_name = '__ehhandler$' + roles[growth][0]
    require(any(n == handler_name for n, _ in functions[handler]), 'wrong private growth handler')
    info = word(source, handler + 28)
    target_info = 0x6E4BCC
    unwind, tries = word(source, info + 8), word(source, info + 16)
    native_unwind, native_tries = word(read, target_info + 8), word(read, target_info + 16)
    check = lambda a, t, n, fields=(): region(pe, a, t, n, read, fields)
    eh = [check(handler, 0x6BE3B0, 37, [(13, role(0x689D25), 0x689D25, True),
          (23, role(0x689D25), 0x689D25, True), (28, info, target_info, False),
          (33, role(0x6899E7), 0x6899E7, True)]),
          check(info, target_info, 36, [(8, unwind, native_unwind, False), (16, tries, native_tries, False)]),
          check(unwind, native_unwind, 32)]
    entries = []
    for i, native_entry in enumerate((0x40E403, 0x40E40F)):
        row, native_row = tries + i * 20, native_tries + i * 20
        catch, native_catch = word(source, row + 16), word(read, native_row + 16)
        entry = word(source, catch + 12)
        require(entry - growth == native_entry - GROWTH, 'gamepad catch entry moved')
        require(any(n.startswith('__catch$' + roles[growth][0] + '$') for n, _ in functions[entry]),
                'gamepad catch is not owned by growth')
        eh += [check(row, native_row, 20, [(16, catch, native_catch, False)]),
               check(catch, native_catch, 16, [(12, entry, native_entry, False)])]
        entries.append(entry)

    def compare(a, target, size, refs=(), alignment=(), entries=()):
        address_range = (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage)
        code, rel, absolute = core.canonicalize(source(a, size), a, target, [], roles.__getitem__,
            address_range, (0x400000, 0x706000), internal_refs=list(refs),
            alignment_sites={a + pad - target for pad in alignment}, extra_entries=tuple(entries))
        core.validate_body_relocations(pe, a, size, absolute)
        require(code == read(target, size), f'gamepad vector body differs at {target:#x}')
        if not entries:
            require(core.linked_body(pe, functions, a) == source(a, size), f'wrong support extent at {target:#x}')
        return dict(address=hex(target), size=size, sha256=digest(code), rel32=rel, absolute=absolute)

    handler_ref = dict(source_address=handler, address=0x6BE3B0, symbol=handler_name, kind='eh_handler', size=37)
    result = compare(growth, GROWTH, 715, (handler_ref, cookie_ref), entries=entries)
    require(min(a for a in functions if a > growth and a not in entries) == growth + 720,
            'unexpected entry or alignment after growth')
    padding = check(growth + 715, GROWTH + 715, 5)
    support = [compare(role(a), a, size, refs, pad) for a, size, refs, pad in (
        (0x40DE30, 31, (), ()), (0x40DE50, 132, (cookie_ref,), ()), (0x40E510, 75, (), ()),
        (0x40E610, 34, (), ()), (0x40E640, 38, (), (0x40E64D,)), (0x40E670, 45, (), (0x40E67D,)),
        (0x40E6A0, 79, (), ()))]
    for prefix in ('??$_Uninit_copy@PAURawGamepadState', '??$_Uninit_copy@PBURawGamepadState'):
        support.append(compare(linked[prefix], 0x40E6F0, 45, alignment=(0x40E6FD,)))
    print(json.dumps(dict(target_sha256=target_sha, image_sha256=core.sha(image),
        growth=result, padding=padding, eh=eh, support=support), indent=2))


if __name__ == '__main__':
    main()
