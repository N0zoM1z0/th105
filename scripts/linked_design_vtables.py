"""The eight concrete vtables installed by CDesignBase's binary loader."""
import hashlib
import struct

from linked_lifecycle import unique_symbol
from linked_reader_vtables import inspect_table


LOADER = "?load@CDesignBase@th105@@UAEXPBD@Z"
# Both the configured CSV link and the merged range proof use this same COFF input.
RENDER_OWNER = "ExactFirst_CsvFileLoading.coff7.obj"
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
            or unit.get("source") != "src/battle/ScriptFileLoading.cpp"
            or unit.get("link_runtime") != "static"
            or function.get("address") != "0x0040B000" or function.get("symbol_base") != LOADER
            or function.get("eh_cleanup") != {"handler": "0x006BE6A6", "info": "0x006E4E68"}
            or "switch_payload" not in function
            or unit.get("linked_coff_sources", [])[7:8] != ["src/ui/DesignRenderNativeProviders.cpp"]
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
        ("?lookup_token@CHandleManager4@th105@@QAEPAPAXI@Z", 0x417800),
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


def token_lookup(source, target, symbols, functions, owner, read):
    """The native renderer's checked lookup retains the ordinary unwind receiver."""
    import linked_pe as core
    from linked_lifecycle import cleanup_eh
    from workflow_manifest import load_manifest

    lookup = "?lookup_token@CHandleManager4@th105@@QAEPAPAXI@Z"
    release = "??1ScopedTextureTokenLock@th105@@QAE@XZ"
    calls = {unique_symbol(symbols, name, file): (name, address) for name, file, address in (
        (release, owner, 0x401870),
        ("?at@?$vector@PAPAXV?$allocator@PAPAX@std@@@std@@QAEAAPAPAXI@Z", owner, 0x417A90),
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
    for name, address, size in ((lookup, 0x417800, 196), (release, 0x401870, 13)):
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
