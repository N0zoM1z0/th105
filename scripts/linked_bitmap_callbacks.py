"""Exact CBitmapData constructor/destructor pointers in the texture loader."""
import hashlib
import struct


LOADER = "?load@TextureFileLoading@th105@@SIJPAIPBDPAPAUDdsTexture9@2@0@Z"
PRIVATE_LOADER = "?load@TextureFileLoading@th105@@SGJPAPAUDdsTexture9@2@PBDPAI2@Z"
PRIVATE_CALLER = {"caller": "0x00404C90", "site": "0x00404CBC", "through_exact_caller": True}
VTABLE = "??_7CBitmapData@@6B@"
CALLBACKS = {
    "??0CBitmapData@@QAE@XZ": (0x00419F80, 23),
    "??1CBitmapData@@UAE@XZ": (0x00419FD0, 21),
}
SLOTS = {
    "??_GCBitmapData@@UAEPAXI@Z": 0x00419FA0,
    "?load_bitmap@CBitmapData@@UAE_NPBD@Z": 0x00419FF0,
    "?load_png@CBitmapData@@UAE_NPBD@Z": 0x0041A910,
    "?load_from_file@CBitmapData@@UAE_NPBD@Z": 0x0041ACA0,
    "?copy_from@CBitmapData@@UAEXPBUCBitmapSourceView@th105@@@Z": 0x0041ABD0,
}


def private_dds_parent(function, parent):
    # The loader is not exact. Anchor it in the exact Title caller, then
    # verify the DDS edge from its complete source and native bodies.
    return (parent.get("address") == "0x00409080"
            and parent.get("symbol_base") == PRIVATE_LOADER
            and parent.get("bitmap_array_callbacks") is True
            and parent.get("private_from") == PRIVATE_CALLER
            and function.get("address") == "0x004094E0"
            and function.get("symbol_base") == "?load_dds_texture@th105@@YGJPAPAUDdsTexture9@1@PBDPAI2@Z"
            and function.get("eh_cleanup") == {"handler": "0x006BD98B", "info": "0x006E3FE4"}
            and function.get("private_from") == {"caller": "0x00409080", "site": "0x004090D8",
                                                 "source_only_caller": True})


def validate(unit, function, data_keys):
    if "bitmap_array_callbacks" not in function:
        return False
    loader_ok = ((function.get("symbol_base") == LOADER and "private_from" not in function)
                 or (function.get("symbol_base") == PRIVATE_LOADER
                     and function.get("private_from") == PRIVATE_CALLER))
    if (function["bitmap_array_callbacks"] is not True
            or unit.get("source") != "src/battle/scenario/ScriptFileLoading.cpp"
            or unit.get("link_runtime") != "static"
            or unit.get("link_runtime_data") != ["___security_cookie"]
            or unit.get("enable_gs") is not True
            or function.get("address") != "0x00409080"
            or not loader_ok
            or function.get("eh_cleanup") != {"handler": "0x006BD9C6", "info": "0x006E4010"}
            or VTABLE not in data_keys
            or any(k in function for k in ("eh_int_catch", "private_global",
                                           "private_texture_global", "vtable_entry", "export_name"))):
        raise ValueError("bitmap callbacks need their real loader and array cleanup")
    return True


def typed_push_allowed(ref):
    identity = CALLBACKS.get(ref.get("symbol"))
    return (identity == (ref.get("address"), ref.get("size"))
            and ref.get("callback_exact") is True)


def bitmap_rtti(pe, game, symbols, owner, source_table, source_slots):
    import linked_pe as core
    from linked_lifecycle import rebase_data, require_equal, unique_symbol

    col = "??_R4CBitmapData@@6B@"
    hierarchy = "??_R3CBitmapData@@8"
    bases = "??_R2CBitmapData@@8"
    base = "??_R1A@?0A@EA@CBitmapData@@8"
    descriptor = "??_R0?AVCBitmapData@@@8"
    type_info = "??_7type_info@@6B@"
    delete_type_info = "??_Gtype_info@@UAEPAXI@Z"
    native = {VTABLE: 0x6D6E10, col: 0x6DCFB0, hierarchy: 0x6DCFC4, bases: 0x6DCFD4,
              base: 0x6DCFDC, descriptor: 0x6FA678, type_info: 0x6CD238, delete_type_info: 0x6898FD,
              **SLOTS}
    emitted = {name: unique_symbol(symbols, name, owner) for name in (col, hierarchy, bases, base, descriptor)}
    emitted[VTABLE] = source_table
    emitted.update(zip(SLOTS, source_slots, strict=True))
    for name in (type_info, delete_type_info):
        emitted[name] = unique_symbol(symbols, name, "libcmt:typinfo.obj")
    for image, addresses in ((pe, emitted), (game, native)):
        if core.readonly_data(image, addresses[type_info], 4) != struct.pack("<I", addresses[delete_type_info]):
            raise ValueError("CBitmapData type descriptor needs the VC8 type_info vtable")
        section = image.get_section_by_rva(addresses[descriptor] - image.OPTIONAL_HEADER.ImageBase)
        if section is None or not section.Characteristics & 0x80000000:
            raise ValueError("CBitmapData type descriptor lacks its writable cache")
    records = (
        ("CBitmapData vtable and locator pointer", VTABLE, -4, 24, list(enumerate((col, *SLOTS)))),
        ("CBitmapData complete object locator", col, 0, 20, [(3, descriptor), (4, hierarchy)]),
        ("CBitmapData class hierarchy", hierarchy, 0, 16, [(3, bases)]),
        ("CBitmapData base class array", bases, 0, 4, [(0, base)]),
        ("CBitmapData base class descriptor", base, 0, 24, [(0, descriptor)]),
        ("CBitmapData type descriptor", descriptor, 0, 28, [(0, type_info)]),
    )
    result = []
    for label, name, addend, size, fields in records:
        src, dst = emitted[name] + addend, native[name] + addend
        read = core.pe_data if name == descriptor else core.readonly_data
        refs = {4 * i: (emitted[key], native[key]) for i, key in fields}
        body = rebase_data(pe, src, read(pe, src, size), refs)
        result.append({**require_equal(body, read(game, dst, size), label), "address": dst,
                       "source_address": src, "highlow": [dict(offset=4*i, symbol=k, target=native[k])
                                                             for i, k in fields]})
    return result


def witnesses(pe, game, functions, symbols, exports, owner, imports, sdk_imports,
              ledger, known, read_target):
    import linked_pe as core
    from linked_lifecycle import private_entry, unique_symbol
    from linked_reader_vtables import inspect_table

    table, anchor, offsets, kind = known[VTABLE]
    if (table != 0x006D6E10 or anchor != struct.pack("<I", next(iter(SLOTS.values())))
            or offsets != frozenset({0}) or kind != "address"):
        raise ValueError("bitmap vtable target identity disagrees")
    candidates = {int(a, 0) for a in ledger}
    inspect_table(game, table, list(SLOTS.values()), ".?AVCBitmapData@@", candidates)
    found = symbols.get(VTABLE, [])
    if len(found) != 1 or found[0][1].split()[-1:] != [owner]:
        raise ValueError("bitmap vtable lacks unique source CIL ownership")
    source_table = found[0][0]
    source_slots = [unique_symbol(symbols, s, owner) for s in SLOTS]
    for symbol, entry in zip(SLOTS, source_slots):
        aliases = {name for name, _ in functions.get(entry, [])}
        allowed = {symbol}
        if symbol.startswith("??_G"):
            allowed.add("??_ECBitmapData@@UAEPAXI@Z")
        if symbol not in aliases or aliases - allowed:
            raise ValueError("bitmap vtable slot has an unrelated alias")
    inspect_table(pe, source_table, source_slots, ".?AVCBitmapData@@")
    rtti = bitmap_rtti(pe, game, symbols, owner, source_table, source_slots)
    vptr = {"symbol": VTABLE, "target_key": VTABLE, "source_address": source_table,
            "target_address": table}
    targets = {"??_V@YAXPAX@Z": 0x0068AA26}

    def resolve(a):
        return core.resolve_linked_call(a, pe, functions, imports, targets, sdk_imports)

    def image_range(image):
        base = image.OPTIONAL_HEADER.ImageBase
        return base, base + image.OPTIONAL_HEADER.SizeOfImage

    result = []
    for symbol, (target, size) in CALLBACKS.items():
        row = ledger.get(f"0x{target:08X}", {})
        if (row.get("status"), row.get("size"), row.get("source_file")) != (
                "matching", str(size), "src/assets/CBitmapDataRuntime.cpp"):
            raise ValueError("bitmap callback lacks its exact source record")
        start = private_entry(functions, exports, symbol, owner)
        raw = core.linked_body(pe, functions, start)
        canonical, calls, refs = core.canonicalize(raw, start, target, [], resolve,
            image_range(pe), image_range(game), [vptr])
        core.validate_body_relocations(pe, start, len(raw), refs)
        if len(refs) != 1 or canonical != read_target(target, size):
            raise ValueError("complete bitmap array callback bytes differ")
        result.append({"kind": "bitmap_array_callback", "symbol": symbol,
            "source_address": start, "address": target, "size": size, "callback_exact": True,
            "canonical_sha256": hashlib.sha256(canonical).hexdigest(),
            "data_references": refs, "replayed_rel32": calls})
    result[0]["validated_rtti"] = rtti
    return result
