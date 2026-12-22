"""The eight concrete vtables installed by CDesignBase's binary loader."""
import hashlib
import struct

from linked_lifecycle import unique_symbol
from linked_reader_vtables import inspect_table


LOADER = "?load@CDesignBase@@UAEXPBD@Z"
# Both the configured CSV link and the merged range proof use this same COFF input.
RENDER_OWNER = "ExactFirst_CsvFileLoading.coff7.obj"
EXCEPTION_OWNER = "ExactFirst_CsvFileLoading.coff0.obj"
RENDER_METHODS = {
    "?render_rectangle@CSprite@@UAEXMMMM@Z", "?render@CSprite@@UAEXMM@Z",
    "?render_fvf4142@CSprite@@UAEXMM@Z", "?render@CGage@@UAEXMM@Z",
    "?render_fvf4142@CGage@@UAEXMM@Z",
}


def color(cls):
    return [f"?set_color@{cls}@@UAEXI@Z", f"?set_vertex_colors@{cls}@@UAEXPBI@Z",
            f"?multiply_color@{cls}@@UAEXI@Z"]


def design_slots(cls, parameters):
    return [*color(cls), f"?render_offset@{cls}@@UAEXMM@Z", f"?render@{cls}@@UAEXXZ",
            f"?set_render_parameters@{parameters}@@UAEXIIM@Z"]


def sprite_slots(cls):
    return [*color("CSpriteBase"),
            "?set_texture_options@CSprite@@UAEXUDesignTextureHandle@th105@@HHHHHH@Z",
            "?set_texture@CSprite@@UAEXUDesignTextureHandle@th105@@HHHH@Z",
            "?render_rectangle@CSprite@@UAEXMMMM@Z", f"?render@{cls}@@UAEXMM@Z",
            f"?render_fvf4142@{cls}@@UAEXMM@Z"]


TABLES = {
    "CDesignObjectBase": (0x006D6A60, (0x40AE80, 0x40AE70, 0x40AE70, 0x40AE70, 0x40AE50,
                                      0x402810, 0x40AE60), design_slots("CDesignObjectBase", "CDesignObjectBase")),
    "CDesignSprite": (0x006D6A80, (0x40BA90, 0x40AF00, 0x40AF10, 0x40AF20, 0x40AF30,
                                 0x40AEA0, 0x40AEE0), design_slots("CDesignSprite", "CDesignSprite")),
    "CDesignGage": (0x006D6AA0, (0x40BAC0, 0x40AF00, 0x40AF10, 0x40AF20, 0x40AF30,
                                0x40AEA0, 0x40AE60), design_slots("CDesignGage", "CDesignObjectBase")),
    "CDesignNumber": (0x006D6AC0, (0x40BB00, 0x40AF00, 0x40AF10, 0x40AF20, 0x40AFC0,
                                  0x40AF80, 0x40AE60), design_slots("CDesignNumber", "CDesignObjectBase")),
    "CSprite": (0x006C0668, (0x40AE80, 0x40AC50, 0x40AC70, 0x40AC90, 0x406A90,
                             0x406A60, 0x4070C0, 0x406BE0, 0x406E50), sprite_slots("CSprite")),
    "CGage": (0x006D6A38, (0x40AD60, 0x40AC50, 0x40AC70, 0x40AC90, 0x406A90,
                           0x406A60, 0x4070C0, 0x41B3F0, 0x406BE0), sprite_slots("CGage")),
    "CTile": (0x006C0718, (0x40AE80, 0x40AC50, 0x40AC70, 0x40AC90), color("CSpriteBase")),
    "CNumber": (0x006C1B60, (0x40AE10, 0x40ADE0, 0x40ADF0, 0x40AE00), color("CNumber")),
}


def validate(unit, function):
    if "design_object_vtables" not in function:
        return
    if (function["design_object_vtables"] is not True
            or unit.get("source") != "src/battle/scenario/ScriptFileLoading.cpp"
            or unit.get("link_runtime") != "static"
            or function.get("address") != "0x0040B000" or function.get("symbol_base") != LOADER
            or function.get("eh_cleanup") != {"handler": "0x006BE6A6", "info": "0x006E4E68"}
            or "switch_payload" not in function
            or unit.get("linked_coff_sources", [])[7:8] != ["src/ui/design/DesignRenderNativeProviders.cpp"]
            or any(k in function for k in ("private_from", "vtable_entry", "vptr_seed"))):
        raise ValueError("design vtables need their real loader, switch and cleanup")


def number_rtti(source, target, symbols, owner, vtable):
    """Replay the native CNumber graph, including its shared IColor descriptor."""
    import linked_pe as core

    col, hierarchy, bases = "??_R4CNumber@@6B@", "??_R3CNumber@@8", "??_R2CNumber@@8"
    number_base, color_base = "??_R1A@?0A@EA@CNumber@@8", "??_R1A@?0A@EA@IColor@@8"
    number_type, color_type = "??_R0?AVCNumber@@@8", "??_R0?AUIColor@@@8"
    crt_table, crt_entry = "??_7type_info@@6B@", "??_Gtype_info@@UAEPAXI@Z"
    addresses = {col: 0x6DCBEC, hierarchy: 0x6DCC00, bases: 0x6DCC10,
                 number_base: 0x6DCC1C, color_base: 0x6DCDA4,
                 number_type: 0x6FA4EC, color_type: 0x6FA560,
                 crt_table: 0x6CD238, crt_entry: 0x6898FD}
    emitted = {name: unique_symbol(symbols, name,
                  "libcmt:typinfo.obj" if name in (crt_table, crt_entry) else owner)
               for name in addresses}
    for name, a, b in zip(vtable["slot_symbols"], vtable["source_slots"], vtable["target_slots"]):
        emitted[name], addresses[name] = a, b

    def region(label, a, b, size, fields, writable=False):
        def read(pe, va):
            if not writable:
                return core.readonly_data(pe, va, size)
            raw = core.pe_data(pe, va, size)
            if not pe.get_section_by_rva(va - pe.OPTIONAL_HEADER.ImageBase).Characteristics & 0x80000000:
                raise ValueError("CNumber type descriptor needs its writable name cache")
            return raw

        raw = read(source, a)
        canonical = bytearray(raw)
        refs = []
        for offset, name in fields:
            if struct.unpack_from("<I", raw, offset)[0] != emitted[name]:
                raise ValueError(f"CNumber RTTI {label}: wrong reference to {name}")
            struct.pack_into("<I", canonical, offset, addresses[name])
            refs.append({"field_offset": offset, "symbol": name,
                         "source_address": emitted[name], "address": addresses[name]})
        core.validate_body_relocations(source, a, size, refs)
        if canonical != read(target, b):
            raise ValueError(f"CNumber RTTI {label}: canonical bytes differ at {b:#x}")
        return {"symbol": label, "address": b, "size": size,
                "canonical_sha256": hashlib.sha256(canonical).hexdigest(), "highlow": refs}

    table_fields = [(0, col), *((4 + 4 * i, name) for i, name in enumerate(vtable["slot_symbols"]))]
    result = [region(vtable["symbol"], vtable["source_address"] - 4,
                     vtable["target_address"] - 4, 20, table_fields)]
    for name, size, fields in (
        (col, 20, [(12, number_type), (16, hierarchy)]),
        (hierarchy, 16, [(12, bases)]),
        (bases, 12, [(0, number_base), (4, color_base)]),
        (number_base, 24, [(0, number_type)]),
        (color_base, 24, [(0, color_type)]),
        (number_type, 24, [(0, crt_table)]),
        (color_type, 24, [(0, crt_table)]),
        (crt_table, 4, [(0, crt_entry)]),
    ):
        result.append(region(name, emitted[name], addresses[name], size, fields,
                             writable=name in (number_type, color_type)))
    return result


def render_replay(source, target, symbols, functions, owner, ledger):
    """Replay the substantial native render bodies installed by this loader."""
    import linked_pe as core
    from linked_numeric_literals import witnesses as numbers
    from workflow_manifest import load_manifest

    unit = load_manifest()["units"]["exact-first-csv-file-loading"]
    bindings = core.target_bindings(unit)
    refs = numbers(unit, source, target, symbols, core.comparator().known_data_targets())
    calls = {unique_symbol(symbols, name, owner): (name, va) for name, va in (
        ("?lookup_orientation_cosine_quantized_abs@th105@@YAMM@Z", 0x4063D0),
        ("?lookup_orientation_sine_quantized_abs@th105@@YAMM@Z", 0x406360),
        ("?lookup_token@TextureHandleManager@th105@@QAEPAPAXI@Z", 0x417800),
        ("?bind_texture@TitleResourceManager@th105@@QAEXUDesignTextureHandle@2@H@Z", 0x404DF0),
    )}
    def span(pe):
        base = pe.OPTIONAL_HEADER.ImageBase
        return base, base + pe.OPTIONAL_HEADER.SizeOfImage

    sr, tr = span(source), span(target)

    def replay(name, start, address):
        size = int(ledger[f"0x{address:08X}"]["size"])
        body = core.linked_body(source, functions, start)
        canonical, relative, absolute = core.canonicalize(body, start, address, bindings,
            calls.__getitem__, sr, tr, [], internal_refs=refs)
        pad = -(address + size) % 16
        if (canonical != target.get_data(address - tr[0], size)
                or source.get_data(start + size - sr[0], pad) != b"\xcc" * pad
                or target.get_data(address + size - tr[0], pad) != b"\xcc" * pad):
            raise ValueError("Design render body or alignment differs: " + name)
        core.validate_body_relocations(source, start, size + pad, absolute)
        return {"symbol": name, "address": address, "source_address": start, "size": size,
                "int3": pad, "canonical_sha256": hashlib.sha256(canonical).hexdigest(),
                "replayed_rel32": relative, "absolute": absolute}

    return replay


POINTER_AT = "?at@?$vector@PAPAUIDirect3DTexture9@@V?$allocator@PAPAUIDirect3DTexture9@@@std@@@std@@QAEAAPAPAUIDirect3DTexture9@@I@Z"
POINTER_XRAN = "?_Xran@?$vector@PAPAUIDirect3DTexture9@@V?$allocator@PAPAUIDirect3DTexture9@@@std@@@std@@KAXXZ"
DESIGN_RANGE_EDGES = {
    f"?_Xran@?$vector@UDesignTexture{element}@th105@@V?$allocator@UDesignTexture{element}@th105@@@std@@@std@@KAXXZ": site
    for element, site in (("Handle", 0x40B3D5), ("Rectangle", 0x40B3DA))
}


def range_failure(source, target, symbols, functions, symbol, owner, exception_owner, read):
    """The two native /GS vector range frames, both ending at the CRT throw."""
    import linked_pe as core
    from linked_bad_alloc_origins import throw_witness
    from linked_lifecycle import private_entry, rebase_data
    from linked_logic_error_origins import require
    from linked_network_tree_erase_origins import ASSIGN, OUT_VTABLE, STRING_DTOR, throw_metadata
    from linked_noreturn import (BYTE_HELPER, BYTE_HELPER_SIZE, BYTE_HELPER_SHA, BYTE_SYMBOL,
                                 HELPER, HELPER_SIZE, HELPER_SHA, MESSAGE, THROW, straight_throw)

    aligned = symbol in DESIGN_RANGE_EDGES
    require(aligned or symbol in (POINTER_XRAN, BYTE_SYMBOL), "unexpected typed vector range-failure owner")
    if aligned:
        address, size, digest = HELPER, HELPER_SIZE, HELPER_SHA
        target_handler, target_action, target_info, target_unwind = 0x6BDFA8, 0x6BDFA0, 0x6E4644, 0x6E463C
    else:
        address, size, digest = BYTE_HELPER, BYTE_HELPER_SIZE, BYTE_HELPER_SHA
        target_handler, target_action, target_info, target_unwind = 0x6BDEC8, 0x6BDEC0, 0x6E453C, 0x6E4534
    native = read(address, size)
    require(hashlib.sha256(native).hexdigest() == digest, "native vector range-failure bytes changed")
    sb, tb = source.OPTIONAL_HEADER.ImageBase, target.OPTIONAL_HEADER.ImageBase
    sr = (sb, sb + source.OPTIONAL_HEADER.SizeOfImage)
    tr = (tb, tb + target.OPTIONAL_HEADER.SizeOfImage)
    exports = {e.name.decode(): sb + e.address for e in source.DIRECTORY_ENTRY_EXPORT.symbols}
    if aligned:
        # In the merged proof only, exporting the SDK entries gives each its
        # own frame alignment. Check its real source owner and loader edge.
        start = unique_symbol(symbols, symbol, owner)
        require(exports.get(symbol) == start and len(functions[start]) == 1,
                "missing unique aligned Design range entry")
    else:
        start = private_entry(functions, exports, symbol, owner)
    handler = private_entry(functions, exports, "__ehhandler$" + symbol, owner, compiler=True)
    action = private_entry(functions, exports, "__unwindfunclet$" + symbol + "$0", owner, compiler=True)
    raw = core.linked_body(source, functions, start)
    hb = core.linked_body(source, functions, handler)
    ab = core.linked_body(source, functions, action)
    require((len(raw), len(hb), len(ab)) == (size, 27, 8), "vector range-failure extent differs")
    word = lambda b, i: struct.unpack_from("<I", b, i)[0]
    info = word(hb, 18)
    fi = core.readonly_data(source, info, 36)
    unwind = word(fi, 8)
    uw = core.readonly_data(source, unwind, 8)
    require(word(uw, 4) == action, "vector range-failure cleanup owner differs")
    if not hasattr(target, "DIRECTORY_ENTRY_IMPORT"):
        target.parse_data_directories(directories=[core.pefile.DIRECTORY_ENTRY["IMAGE_DIRECTORY_ENTRY_IMPORT"]])
    throw = throw_witness(source, target, functions, symbols, read)
    throw_site = int(throw["source_va"], 0)
    throw_info, exception = throw_metadata(source, target, symbols, exception_owner, read)
    vt = unique_symbol(symbols, OUT_VTABLE, EXCEPTION_OWNER)
    require(core.primary_type_name(source, vt) == core.primary_type_name(target, 0x6C05DC)
            == ".?AVout_of_range@std@@", "vector range-failure exception vtable mismatch")
    cookie = unique_symbol(symbols, "___security_cookie", "libcmt:gs_cookie.obj")
    literal = unique_symbol(symbols, "??_C@_0BM@NMJKDPPO@invalid?5vector?$DMT?$DO?5subscript?$AA@",
                            exception_owner)
    require(core.pe_data(source, cookie, 4) == read(0x6F7A88, 4)
            and core.readonly_data(source, literal, len(MESSAGE)) == read(0x6D694C, len(MESSAGE)) == MESSAGE,
            "vector range-failure cookie or message differs")

    delta = size - BYTE_HELPER_SIZE
    fields = {o + delta: pair for o, pair in {
        3: (handler, target_handler), 18: (cookie, 0x6F7A88), 0x26: (literal, 0x6D694C),
        0x5F: (throw_info, 0x6E3BA4), 0x6C: (vt, 0x6C05DC),
    }.items()}
    rows = straight_throw(raw, start, throw_site)
    straight_throw(native, address, THROW)
    require(set(fields) <= {i.address - start + offset for i in rows
               for offset, width in ((i.imm_offset, i.imm_size), (i.disp_offset, i.disp_size)) if width == 4},
            "vector range-failure relocation is not an instruction operand")
    canonical = bytearray(raw)
    for offset, (src, dst) in fields.items():
        require(word(raw, offset) == src, "vector range-failure source address role differs")
        struct.pack_into("<I", canonical, offset, dst)
    calls = {unique_symbol(symbols, name, exception_owner): (name, at) for name, at in (
        (ASSIGN, 0x4021C0),
        ("??0logic_error@std@@QAE@ABV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@@Z", 0x401670),
    )}
    calls[throw_site] = ("__CxxThrowException@8", THROW)
    relative = []
    for i in rows:
        if i.bytes[0] == 0xE8:
            name, dst = calls[i.operands[0].imm]
            offset = i.address - start + 1
            struct.pack_into("<i", canonical, offset, dst - (address + offset + 4))
            relative.append({"offset": offset, "symbol": name, "target": dst})
    require(canonical == native and [r["offset"] - delta for r in relative] == [0x44, 0x5A, 0x71],
            "complete vector range-failure body differs")
    pad = -(address + size) % 16
    require(source.get_data(start + size - sb, pad) == read(address + size, pad) == b"\xcc" * pad,
            "vector range-failure alignment differs")
    core.validate_body_relocations(source, start, size + pad, [{"field_offset": o} for o in fields])

    eh = []
    for name, file, dst in (("@__security_check_cookie@4", "libcmt:secchk.obj", 0x689D25),
                            ("___CxxFrameHandler3", "libcmt:trnsctrl.obj", 0x6899E7),
                            (STRING_DTOR, exception_owner, 0x401E00)):
        calls[unique_symbol(symbols, name, file)] = (name, dst)
    info_refs = [{"kind": "eh_info", "symbol": "FuncInfo", "source_address": info, "address": target_info}]
    for va, at, body, refs in ((handler, target_handler, hb, info_refs), (action, target_action, ab, [])):
        can, rel, absolute = core.canonicalize(body, va, at, [], calls.__getitem__, sr, tr, [],
                                               tail=True, internal_refs=refs)
        require(can == read(at, len(body)), "vector range-failure cleanup code differs")
        core.validate_body_relocations(source, va, len(body), absolute)
        eh.append({"address": at, "size": len(body), "sha256": hashlib.sha256(can).hexdigest(), "rel32": rel})
    for va, at, body, fixes in ((info, target_info, fi, {8: (unwind, target_unwind)}),
                                (unwind, target_unwind, uw, {4: (action, target_action)})):
        can = rebase_data(source, va, body, fixes)
        require(can == read(at, len(body)), "vector range-failure EH record differs")
        eh.append({"address": at, "size": len(body), "sha256": hashlib.sha256(can).hexdigest()})
    return {"symbol": symbol, "address": address, "source_address": start, "size": size,
            "int3": pad, "canonical_sha256": digest, "replayed_rel32": relative,
            "absolute": [{"field_offset": o, "source_address": src, "address": dst}
                         for o, (src, dst) in fields.items()],
            "cleanup_eh": eh, "exception": exception, "throw": throw}


def token_lookup(source, target, symbols, functions, owner, read):
    """The native renderer's checked lookup retains the ordinary unwind receiver."""
    import linked_pe as core
    from linked_lifecycle import cleanup_eh
    from workflow_manifest import load_manifest

    lookup = "?lookup_token@TextureHandleManager@th105@@QAEPAPAXI@Z"
    release = "??1ScopedTextureManagerLock@th105@@QAE@XZ"
    calls = {unique_symbol(symbols, name, file): (name, address) for name, file, address in (
        (release, owner, 0x401870),
        (POINTER_AT, owner, 0x417A90),
        (POINTER_XRAN, owner, 0x40A8A0),
        ("__invalid_parameter_noinfo", "libcmt:invarg.obj", 0x68A143),
        ("@__security_check_cookie@4", "libcmt:secchk.obj", 0x689D25),
        ("___CxxFrameHandler3", "libcmt:trnsctrl.obj", 0x6899E7),
    )}
    unit = load_manifest()["units"]["exact-first-csv-file-loading"]
    bindings = core.target_bindings(unit)
    sb, tb = source.OPTIONAL_HEADER.ImageBase, target.OPTIONAL_HEADER.ImageBase
    sr = (sb, sb + source.OPTIONAL_HEADER.SizeOfImage)
    tr = (tb, tb + target.OPTIONAL_HEADER.SizeOfImage)
    exports = {e.name.decode(): sb + e.address for e in source.DIRECTORY_ENTRY_EXPORT.symbols}
    cookie = unique_symbol(symbols, "___security_cookie", "libcmt:gs_cookie.obj")
    if core.pe_data(source, cookie, 4) != read(0x6F7A88, 4):
        raise ValueError("Design texture lookup security cookie differs")
    refs = [{"kind": "runtime", "symbol": "___security_cookie", "source_address": cookie,
             "address": 0x6F7A88, "size": 4}]
    result = []
    for name, address, size in ((lookup, 0x417800, 196), (release, 0x401870, 13),
                                (POINTER_AT, 0x417A90, 95)):
        start = unique_symbol(symbols, name, owner)
        body = core.linked_body(source, functions, start)
        eh = []
        if name == lookup:
            spec = {"symbol_base": lookup, "address": "0x00417800",
                    "eh_cleanup": {"handler": "0x006BDD98", "info": "0x006E43E8"}}
            refs, eh = cleanup_eh(spec, source, target, functions, exports, owner, start, body,
                                  read(address, size), refs, bindings, [], calls.__getitem__, tr, read)
        canonical, relative, absolute = core.canonicalize(body, start, address, bindings,
            calls.__getitem__, sr, tr, [], internal_refs=refs)
        pad = -(address + size) % 16
        if (canonical != read(address, size)
                or not source.get_data(start + size - sb, pad) == read(address + size, pad) == b"\xcc" * pad):
            raise ValueError("Design texture lookup body or alignment differs: " + name)
        core.validate_body_relocations(source, start, size + pad, absolute)
        result.append({"symbol": name, "address": address, "source_address": start, "size": size,
                       "canonical_sha256": hashlib.sha256(canonical).hexdigest(), "int3": pad,
                       "replayed_rel32": relative, "absolute": absolute, "cleanup_eh": eh})
    result.append(range_failure(source, target, symbols, functions, POINTER_XRAN, owner, owner, read))
    return result


def witnesses(source, target, symbols, functions, owner, ledger):
    candidates = {int(a, 0) for a in ledger}
    render = render_replay(source, target, symbols, functions, owner, ledger)
    result = []
    for cls, (destination, target_slots, methods) in TABLES.items():
        key = f"??_7{cls}@@6B@"
        start = unique_symbol(symbols, key, owner)
        normal = f"??_G{cls}@@UAEPAXI@Z"
        deleting_alias = f"??_E{cls}@@UAEPAXI@Z"
        names = [normal, *methods]
        slots = [unique_symbol(symbols, name, RENDER_OWNER if name in RENDER_METHODS else owner)
                 for name in names]
        for name, entry in zip(names, slots):
            allowed = {name, deleting_alias} if name == normal else {name}
            aliases = {label for label, _ in functions.get(entry, [])}
            if name not in aliases or aliases - allowed:
                raise ValueError("design vtable slot has an unrelated source alias: " + name)
        target_type = ".?AV" + cls.split("@")[0] + "@@"
        native = inspect_table(target, destination, list(target_slots), target_type, candidates)
        inspect_table(source, start, slots, f".?AV{cls}@@")
        result.append({"kind": "design-object-vtable", "symbol": key, "target_key": key,
                       "source_address": start, "target_address": destination,
                       "target_type_name": target_type, "slot_symbols": names,
                       "source_slots": slots, "target_slots": list(target_slots),
                       "target_bytes": native.hex()})
        if cls == "CNumber":
            result[-1]["validated_rtti"] = number_rtti(source, target, symbols, owner, result[-1])
        if cls in ("CSprite", "CGage"):
            result[-1]["validated_renderers"] = [render(name, va, at)
                for name, va, at in zip(names, slots, target_slots) if name in RENDER_METHODS]
        if cls == "CSprite":
            base = target.OPTIONAL_HEADER.ImageBase
            result[-1]["validated_token_lookup"] = token_lookup(source, target, symbols, functions,
                owner, lambda at, size: target.get_data(at - base, size))
    if len({v["source_address"] for v in result}) != len(TABLES):
        raise ValueError("design vtables alias")
    return result
