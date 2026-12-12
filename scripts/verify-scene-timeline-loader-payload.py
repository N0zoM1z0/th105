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

    def replay(sym, address, size, fields, *, executable=True, complete=True, pad=0, catch=0, tail=False):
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
                decode_closed_body(raw[:size], address, tail=tail)
        return dict(symbol=sym, address=hex(address), size=size, coff_padding=pad,
                    sha256=hashlib.sha256(raw[:size]).hexdigest(), relocations=fields)

    def cleanup(sym, handler, info, unwind, action=None, *, catch=None):
        h, fi, uw = (prefix + sym for prefix in ('__ehhandler$', '__ehfuncinfo$', '__unwindtable$'))
        eh.append(replay(h, handler, 27, [(13, 20, '@__security_check_cookie@4', 0x689d25),
                    (18, 6, fi, info), (23, 20, '___CxxFrameHandler3', 0x6899e7)], tail=True))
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
