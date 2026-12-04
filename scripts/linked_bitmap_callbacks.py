"""Exact CBitmapData constructor/destructor pointers in the texture loader."""
import hashlib
import struct


LOADER = "?load@TextureFileLoading@th105@@SIJPAIPBDPAPAUDdsTexture9@2@0@Z"
VTABLE = "??_7CBitmapData@th105@@6B@"
CALLBACKS = {
    "??0CBitmapData@th105@@QAE@XZ": (0x00419F80, 23),
    "??1CBitmapData@th105@@UAE@XZ": (0x00419FD0, 21),
}
SLOTS = {
    "??_GCBitmapData@th105@@UAEPAXI@Z": 0x00419FA0,
    "?load_bitmap@CBitmapData@th105@@UAE_NPBD@Z": 0x00419FF0,
    "?load_png@CBitmapData@th105@@UAE_NPBD@Z": 0x0041A910,
    "?load_from_file@CBitmapData@th105@@UAE_NPBD@Z": 0x0041ACA0,
    "?copy_from@CBitmapData@th105@@UAEXPBUCBitmapSourceView@2@@Z": 0x0041ABD0,
}


def validate(unit, function, data_keys):
    if "bitmap_array_callbacks" not in function:
        return False
    if (function["bitmap_array_callbacks"] is not True
            or unit.get("source") != "src/battle/ScriptFileLoading.cpp"
            or unit.get("link_runtime") != "static"
            or unit.get("link_runtime_data") != ["___security_cookie"]
            or unit.get("enable_gs") is not True
            or function.get("address") != "0x00409080"
            or function.get("symbol_base") != LOADER
            or function.get("eh_cleanup") != {"handler": "0x006BD9C6", "info": "0x006E4010"}
            or VTABLE not in data_keys
            or any(k in function for k in ("eh_int_catch", "private_from", "private_global",
                                           "private_texture_global", "vtable_entry", "export_name"))):
        raise ValueError("bitmap callbacks need their real loader and array cleanup")
    return True


def typed_push_allowed(ref):
    identity = CALLBACKS.get(ref.get("symbol"))
    return (identity == (ref.get("address"), ref.get("size"))
            and ref.get("callback_exact") is True)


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
            allowed.add("??_ECBitmapData@th105@@UAEPAXI@Z")
        if symbol not in aliases or aliases - allowed:
            raise ValueError("bitmap vtable slot has an unrelated alias")
    inspect_table(pe, source_table, source_slots, ".?AVCBitmapData@th105@@")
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
    return result
