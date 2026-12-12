#!/usr/bin/env python3
"""Verify the timeline loader's complete code, dispatch tables and provenance."""
from __future__ import annotations

import argparse
import hashlib
import importlib.util
import json
import struct

from coff_exception_rtti import Reader
from linked_pe import decode_closed_body
from linked_logic_error_origins import require
from linked_noreturn import straight_throw

from workflow_manifest import ROOT, compiler_sha256, load_manifest, unit_input_digest

UNIT = "exact-first-scene-timeline-loader"
ADDRESS = 0x004540F0
CALLABLE_SIZE = 1584
PAYLOAD_SIZE = 1676
PAYLOAD_SHA256 = "b6bb1b77c0258c4c24bf3ff0eeec71ea11409e7f1af88d4d91e0dc13fe1af973"



def check_texture_calls(reader, symbol):
    calls = [(offset, kind, name) for offset, kind, name in
             reader.refs(symbol, PAYLOAD_SIZE) if 'set_texture' in name]
    if calls != [(607, 20, '?set_texture@CSpriteEx@@QAEXIHHHH@Z'),
                 (755, 20, '?set_texture_options@CSpriteEx@@QAEXIHHHHHH@Z')]:
        raise ValueError("timeline texture calls must use actual CSpriteEx members")
    return calls


def verify_entry_construction(reader, read, loader):
    """Replay the copy and allocation chain emitted by the real timeline loader."""
    def definition(prefix):
        hits = [s.name for s in reader.cf.symbols.values() if s.section_number > 0 and s.name.startswith(prefix)]
        require(len(hits) == 1, 'timeline helper must have a unique COFF definition: ' + prefix)
        return hits[0]

    copy = '??0RenderTimelineEntry@th105@@QAE@ABU01@@Z'
    construct = '??$_Construct@URenderTimelineEntry@th105@@U12@@std@@YAXPAURenderTimelineEntry@th105@@ABU12@@Z'
    deque_u = '?$deque@IV?$allocator@I@std@@@std@@'
    deque_s = '?$deque@VCSpriteEx@@V?$allocator@VCSpriteEx@@@std@@@std@@'
    list_type = '?$list@URenderTimelineEntry@th105@@V?$allocator@URenderTimelineEntry@th105@@@std@@@std@@'
    push = '?push_back@' + list_type + 'QAEXABURenderTimelineEntry@th105@@@Z'
    node = definition('?_Buynode@' + list_type)
    require([(o, k) for o, k, n in reader.refs(loader, PAYLOAD_SIZE) if n == push] == [(0x12d, 20)],
            'exact loader must witness the typed append at 0x45421c')

    throw = '__CxxThrowException@8'
    invalid = '__invalid_parameter_noinfo'
    code, eh = [], []

    def replay(sym, address, size, fields, *, executable=True, complete=True, pad=0, catch=0, tail=False,
               entries=(), alignment=()):
        section, symbol = reader.section(sym), reader.symbol(sym)
        require(bool(section.characteristics & 0x20000000) == executable and
                (not complete or section.raw_size - symbol.value == size + pad),
                f'timeline contribution extent differs at {address:#x}')
        raw = bytearray(reader.raw(sym, size + pad))
        require(reader.refs(sym, size + pad) == [(o, k, s) for o, k, s, _ in fields],
                f'timeline COFF relocation identity differs at {address:#x}')
        for offset, kind, _, destination in fields:
            require(raw[offset:offset + 4] == b'\0' * 4, 'unexpected timeline relocation addend')
            if kind == 20:
                require(raw[offset - 1] in (0xe8, 0xe9), 'timeline REL32 is not a call or jump')
                struct.pack_into('<i', raw, offset, destination - address - offset - 4)
            else:
                require(kind == 6, 'unexpected timeline COFF relocation type')
                struct.pack_into('<I', raw, offset, destination)
        require(raw == read(address, size + pad) and raw[size:] == b'\xcc' * pad,
                f'timeline canonical bytes differ at {address:#x}')
        if executable:
            if catch:
                decode_closed_body(raw[:catch], address)
                straight_throw(raw[catch:size], address + catch, 0x68a153)
            else:
                decode_closed_body(raw[:size], address, tail=tail, extra_entries=entries,
                                   alignment_sites=set(alignment))
        return dict(symbol=sym, address=hex(address), size=size, coff_padding=pad,
                    sha256=hashlib.sha256(raw[:size]).hexdigest(), relocations=fields)

    def gs_handler(sym, handler, info):
        eh.append(replay('__ehhandler$' + sym, handler, 27, [(13, 20, '@__security_check_cookie@4', 0x689d25),
                    (18, 6, '__ehfuncinfo$' + sym, info), (23, 20, '___CxxFrameHandler3', 0x6899e7)], tail=True))

    def cleanup(sym, handler, info, unwind, action=None, *, catch=None):
        h, fi, uw = (prefix + sym for prefix in ('__ehhandler$', '__ehfuncinfo$', '__unwindtable$'))
        gs_handler(sym, handler, info)
        info_refs = [(8, 6, uw, unwind)]
        unwind_refs = []
        if action:
            action_addr, size, step, target, tail = action
            action_sym = '__unwindfunclet$' + sym + '$0'
            unwind_refs.append((4, 6, action_sym, action_addr))
            require(reader.symbol(h).section_number == reader.symbol(action_sym).section_number and
                    reader.symbol(h).value - reader.symbol(action_sym).value == size == handler - action_addr,
                    'timeline unwind action must end at its handler')
            eh.append(replay(action_sym, action_addr, size, [step + (target,)], complete=False, tail=tail))
        if catch:
            body_va, offset, table, descriptor = catch
            tr, ca, cs = (prefix + sym for prefix in ('__tryblocktable$', '__catchsym$', '__catch$'))
            ca, cs = ca + '$2', cs + '$0'
            require(reader.symbol(cs).section_number == reader.symbol(sym).section_number and
                    reader.symbol(cs).value - reader.symbol(sym).value == offset, 'timeline catch root differs')
            info_refs.append((16, 6, tr, table))
            eh.append(replay(tr, table, 20, [(16, 6, ca, descriptor)], executable=False, complete=False))
            eh.append(replay(ca, descriptor, 16, [(12, 6, cs, body_va + offset)], executable=False, complete=False))
        eh.append(replay(fi, info, 36, info_refs, executable=False))
        eh.append(replay(uw, unwind, 16 if catch else 8, unwind_refs, executable=False, complete=False))

    cookie = (6, '___security_cookie', 0x6f7a88)
    for ty, element, a, h, fi, uw, tr, ca, insert, tidy in (
        (deque_u, 'I', 0x4539c0, 0x6ba700, 0x6e0214, 0x6e01f0, 0x6e0200, 0x6e01e0, 0x452da0, 0x413a90),
        (deque_s, 'VCSpriteEx', 0x453ac0, 0x6ba720, 0x6e026c, 0x6e0248, 0x6e0258, 0x6e0238, 0x452e00, 0x420af0),
    ):
        sym = '??0' + ty + 'QAE@ABV01@@Z'
        forward = definition('??$insert@V?$_Deque_const_iterator@' + element)
        code.append(replay(sym, a, 253, [(6, 6, '__ehhandler$' + sym, h), (24,) + cookie,
            (101, 20, invalid, 0x68a143), (150, 20, invalid, 0x68a143), (197, 20, invalid, 0x68a143),
            (210, 20, forward, insert), (240, 20, '?_Tidy@' + ty + 'IAEXXZ', tidy),
            (249, 20, throw, 0x68a153)], catch=0xec, pad=1))
        cleanup(sym, h, fi, uw, catch=(a, 0xec, tr, ca))
    code.append(replay(copy, 0x453ea0, 263, [(3, 6, '__ehhandler$' + copy, 0x6ba748), (18,) + cookie,
                (47, 20, '??0' + deque_u + 'QAE@ABV01@@Z', 0x4539c0),
                (67, 20, '??0' + deque_s + 'QAE@ABV01@@Z', 0x453ac0)]))
    cleanup(copy, 0x6ba748, 0x6e0298, 0x6e0290, (0x6ba740, 8, (4, 20, '??1' + deque_u + 'QAE@XZ'), 0x413770, True))
    code.append(replay(construct, 0x453fb0, 83, [(3, 6, '__ehhandler$' + construct, 0x6ba781), (16,) + cookie,
                (63, 20, copy, 0x453ea0)]))
    cleanup(construct, 0x6ba781, 0x6e02c4, 0x6e02bc, (0x6ba770, 17, (9, 20, '??3@YAXPAX0@Z'), 0x402810, False))
    code.append(replay(node, 0x454010, 148, [(6, 6, '__ehhandler$' + node, 0x6ba7a0), (24,) + cookie,
                (49, 20, '??2@YAPAXI@Z', 0x689dcb), (98, 20, construct, 0x453fb0),
                (132, 20, '??3@YAXPAX@Z', 0x6898ea), (144, 20, throw, 0x68a153)], catch=0x7f, pad=1))
    cleanup(node, 0x6ba7a0, 0x6e031c, 0x6e02f8, catch=(0x454010, 0x7f, 0x6e0308, 0x6e02e8))
    code.append(replay(push, 0x4540b0, 50, [(21, 20, node, 0x454010),
                (32, 20, '?_Incsize@' + list_type + 'IAEXI@Z', 0x451160)]))
    for elem, ty, value, forward, address, size, count, handler, info, unwind, table, catches, rethrows, align in (
        ('I', deque_u, 'I', 0x452da0, 0x451e30, 1818, 53, 0x6ba6c0, 0x6e0108, 0x6e00e8, 0x6e012c,
         ((0x278, 0x6e00d8), (0x5bf, 0x6e00c8)), (0x293, 0x5e0), ()),
        ('VCSpriteEx', deque_s, 'VCSpriteEx@@', 0x452e00, 0x452550, 1819, 57, 0x6ba6e0, 0x6e0194, 0x6e0174, 0x6e01b8,
         ((0x2a1, 0x6e0164), (0x5c7, 0x6e0154)), (0x2c0, 0x5e2), (0x4529aa,)),
    ):
        scalar = elem == 'I'
        wrapper = definition('??$insert@V?$_Deque_const_iterator@' + elem)
        insert = definition('??$_Insert@V?$_Deque_const_iterator@' + elem)
        code.append(replay(wrapper, forward, 88, [(81, 20, insert, address)]))
        roles = {
            invalid: 0x68a143, throw: 0x68a153,
            '?push_front@' + ty + 'QAEXAB' + value + '@Z': 0x451af0 if scalar else 0x451b70,
            '?push_back@' + ty + 'QAEXAB' + value + '@Z': 0x417240 if scalar else 0x451bd0,
            '?pop_front@' + ty + 'QAEXXZ': 0x417200 if scalar else 0x4505a0,
            '?pop_back@' + ty + 'QAEXXZ': 0x413df0 if scalar else 0x41eb50,
            definition('??A?$_Deque_iterator@' + elem): 0x4507b0 if scalar else 0x4509d0,
            definition('??$copy@V?$_Deque_iterator@' + elem): 0x417950 if scalar else 0x451060,
            definition('??$copy_backward@V?$_Deque_iterator@' + elem): 0x4178d0 if scalar else 0x4510e0,
            definition('??$copy@V?$_Deque_const_iterator@' + elem): 0x5ae3c0 if scalar else 0x451060,
        }
        if not scalar:
            roles.update({'?_Growmap@' + ty + 'IAEXI@Z': 0x451880,
                          '??2@YAPAXI@Z': 0x689dcb, '??0CSpriteEx@@QAE@ABV0@@Z': 0x450640})
        calls = [(o, k, s, roles[s]) for o, k, s in reader.refs(insert, size) if k == 20]
        require(len(calls) == count and tuple(o - 1 for o, _, s, _ in calls if s == throw) == rethrows,
                'timeline range insert call inventory differs')
        require(set(roles) == {s for _, _, s, _ in calls}, 'timeline range insert call roles differ')
        expected_refs = [(6, 6, '__ehhandler$' + insert, handler), (24,) + cookie, *calls]
        code.append(replay(insert, address, size, expected_refs,
                          entries=tuple(address + off for off, _ in catches), alignment=align))
        gs_handler(insert, handler, info)
        fi, uw, tr = (prefix + insert for prefix in ('__ehfuncinfo$', '__unwindtable$', '__tryblocktable$'))
        section = reader.symbol(fi).section_number
        require([(reader.symbol(sym).section_number, reader.symbol(sym).value) for sym in (uw, fi, tr)] ==
                [(section, 32), (section, 64), (section, 100)], 'timeline range EH layout differs')
        eh.append(replay(fi, info, 36, [(8, 6, uw, unwind), (16, 6, tr, table)], executable=False, complete=False))
        eh.append(replay(uw, unwind, 32, [], executable=False, complete=False))
        table_refs = []
        for i, (off, descriptor) in enumerate(catches):
            catch_sym = '__catch$' + insert + f'${2 * i}'
            catch_info = '__catchsym$' + insert + f'${i + 4}'
            require(reader.symbol(catch_sym).section_number == reader.symbol(insert).section_number and
                    reader.symbol(catch_sym).value - reader.symbol(insert).value == off and
                    reader.symbol(catch_info).section_number == section and reader.symbol(catch_info).value == (1 - i) * 16,
                    'timeline range insert catch root differs')
            table_refs.append((i * 20 + 16, 6, catch_info, descriptor))
            eh.append(replay(catch_info, descriptor, 16, [(12, 6, catch_sym, address + off)],
                             executable=False, complete=False))
        eh.append(replay(tr, table, 40, table_refs, executable=False))
    return dict(code=code, eh=eh)


def verify(*, entry_construction=False) -> dict:
    unit = load_manifest()["units"][UNIT]
    function = unit["functions"][0]
    if int(function["address"], 0) != ADDRESS:
        raise ValueError("timeline unit entry changed")
    obj = ROOT / unit["object"]
    reader = Reader(obj)
    check_texture_calls(reader, function["symbol_base"])
    provenance = json.loads(obj.with_suffix(obj.suffix + ".provenance.json").read_text())
    digest, _ = unit_input_digest(UNIT, unit)
    if (provenance.get("unit") != UNIT or provenance.get("input_digest") != digest
            or provenance.get("compiler_sha256") != compiler_sha256()
            or provenance.get("profile") != unit["profile"]
            or provenance.get("enable_gs") != unit["enable_gs"]
            or provenance.get("object_sha256") != hashlib.sha256(obj.read_bytes()).hexdigest()):
        raise ValueError("fresh focused build provenance is required")
    spec = importlib.util.spec_from_file_location("canonical_compare", ROOT / "scripts/compare-function.py")
    compare = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(compare)
    target_sha = compare.verify_target()
    targets = compare.known_targets()
    for mapping in function.get("rel32_targets", []):
        symbol, address = mapping.rsplit("=", 1)
        targets[symbol] = int(address, 0)
    overrides = dict(mapping.rsplit("=", 1) for mapping in function.get("dir32_targets", []))
    expected = compare.target_bytes(ADDRESS, PAYLOAD_SIZE)
    if hashlib.sha256(expected).hexdigest() != PAYLOAD_SHA256:
        raise ValueError("reviewed native payload changed")
    actual = compare.coff_symbol_bytes(obj, function["symbol_base"], ADDRESS,
                                      PAYLOAD_SIZE, targets, compare.known_data_targets(), overrides)
    if len(actual) != PAYLOAD_SIZE or actual != expected:
        raise ValueError("complete timeline payload mismatch: " + str(
            compare.first_mismatch(expected, actual, ADDRESS)))
    result = {"result": "exact", "unit": UNIT, "address": f"0x{ADDRESS:08X}",
              "callable_bytes": CALLABLE_SIZE, "payload_bytes": PAYLOAD_SIZE,
              "payload_sha256": PAYLOAD_SHA256, "target_sha256": target_sha,
              "build_provenance_verified": True}
    if entry_construction:
        result['object_sha256'] = provenance['object_sha256']
        result['entry_construction'] = verify_entry_construction(reader, compare.target_bytes, function['symbol_base'])
    return result


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--entry-construction', action='store_true',
                        help='also replay the timeline list append and entry copy chain')
    args = parser.parse_args()
    try:
        print(json.dumps(verify(entry_construction=args.entry_construction), indent=2))
    except (OSError, ValueError, KeyError, RuntimeError) as exc:
        raise SystemExit(str(exc))
