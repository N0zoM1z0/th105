"""Strict VC8 source-owned zero globals and bounded EH in real CRT images.

These witnesses grant no authored byte credit. Every code/data region is fully
compared after typed relocation replay; an unsupported form fails closed.
"""
from __future__ import annotations

import csv
import hashlib
from pathlib import Path
import re
import struct

import capstone
import linked_pe as core

ADDRESS = re.compile(r"0x[0-9A-Fa-f]{8}$")
OBJECT_FIELDS = {"symbol", "target", "size", "layout_source", "initializer", "initializer_table",
                 "atexit", "destructor_callback"}
SCHEDULER_GLOBAL = "?g_audio_scheduler_state@th105@@3UAudioSchedulerState@1@A"
SCHEDULER_THREAD = "?AudioScheduler_thread_main@th105@@YGKPAX@Z"
SCHEDULER_DESTRUCTOR = "??1AudioSchedulerState@th105@@QAE@XZ"
SCHEDULER_THREAD_HASH = "eec67e8897b41ffe61272030da24a17a0897d62a4e72d2bf827de6dcea376409"


def validate_contract(unit: dict, data_keys: set[str]) -> None:
    from workflow_manifest import repository_path, source_dependencies
    from linked_texture_lifecycle import validate as validate_texture
    validate_texture(unit, data_keys)
    runtime = unit.get("link_runtime", "import")
    objects, runtime_data = unit.get("link_objects", []), unit.get("link_runtime_data", [])
    if not isinstance(runtime, str) or runtime not in {"import", "static"} or not isinstance(objects, list):
        raise ValueError("unsupported linked runtime/global contract")
    if runtime_data not in ([], ["___security_cookie"]):
        raise ValueError("only the native static CRT security cookie has a runtime-data contract")
    if runtime != "static" and (objects or runtime_data):
        raise ValueError("source-owned global lifecycles require the real static CRT")
    functions = unit.get("functions", [])
    if not isinstance(functions, list):
        raise ValueError("linked lifecycle functions must be a list")
    names = set()
    external = {str(m).split("=", 1)[0] for m in unit.get("link_data_targets", [])}
    external_keys = {str(m).partition("=")[2] for m in unit.get("link_data_targets", [])}
    if external_keys.intersection(runtime_data):
        raise ValueError("native runtime storage cannot also have an absolute external provider")
    for obj in objects:
        if (not isinstance(obj, dict) or set(obj) not in
                (OBJECT_FIELDS, OBJECT_FIELDS | {"destructor_callback_size"})):
            raise ValueError("global lifecycle requires exact layout/startup fields")
        inline_cleanup = "destructor_callback_size" in obj
        if inline_cleanup and (type(obj["destructor_callback_size"]) is not int
                               or not 5 < obj["destructor_callback_size"] <= 4096):
            raise ValueError("inline global cleanup needs a bounded complete callback extent")
        symbol = obj["symbol"]
        if (not isinstance(symbol, str) or not core.SYMBOL.fullmatch(symbol)
                or symbol in names or symbol in external or not isinstance(obj["target"], str)
                or obj["target"] not in data_keys or obj["target"] in external_keys
                or type(obj["size"]) is not int or not 0 < obj["size"] <= 65536 or obj["size"] % 4):
            raise ValueError("invalid/duplicate source-owned global layout")
        if any(not isinstance(obj[k], str) or not ADDRESS.fullmatch(obj[k])
               for k in ("initializer", "initializer_table", "atexit", "destructor_callback")):
            raise ValueError("global startup needs exact target addresses")
        layout = obj["layout_source"]
        if (not isinstance(layout, str) or not layout.startswith("src/") or not layout.endswith(".cpp")
                or repository_path(layout) not in source_dependencies(unit)):
            raise ValueError("global native layout must come from the real included source")
        pair = [f for f in functions if isinstance(f, dict) and isinstance(f.get("private_global"), dict)
                and f["private_global"].get("object") == symbol]
        roles = {"constructor"} if inline_cleanup else {"constructor", "destructor"}
        if len(pair) != len(roles) or {f["private_global"].get("role") for f in pair} != roles:
            raise ValueError("global lifecycle needs its constructor and selected cleanup form")
        ctor = next(f.get("symbol_base") for f in pair if f["private_global"]["role"] == "constructor")
        if not isinstance(ctor, str):
            raise ValueError("global constructor needs its exact native class symbol")
        match = re.fullmatch(r"\?\?0([A-Za-z_]\w*(?:@[A-Za-z_]\w*)*)@@QAE@XZ", ctor)
        same_type = bool(match and symbol.endswith("@@3U" + match[1] + "@@A"))
        if match and len(match[1].split("@")) == 2:
            cls, namespace = match[1].split("@")
            same_type |= symbol.endswith("@" + namespace + "@@3U" + cls + "@1@A")
        if (not same_type or (not inline_cleanup
                and next(f.get("symbol_base") for f in pair if f["private_global"]["role"] == "destructor")
                != "??1" + match[1] + "@@QAE@XZ")):
            raise ValueError("global symbol and natural lifecycle class identities disagree")
        names.add(symbol)
    from linked_bitmap_callbacks import validate as validate_bitmap_callbacks
    for f in functions:
        if not isinstance(f, dict):
            continue  # The base contract diagnoses malformed function records.
        bitmap_loader = validate_bitmap_callbacks(unit, f, data_keys)
        if "eh_int_catch" in f:
            catch = f["eh_int_catch"]
            if (runtime != "static" or runtime_data != ["___security_cookie"]
                    or unit.get("enable_gs") is not True
                    or not isinstance(catch, dict)
                    or set(catch) != {"handler", "info", "catch", "resume"}
                    or any(not isinstance(v, str) or not ADDRESS.fullmatch(v) for v in catch.values())
                    or any(key in f for key in ("eh_cleanup", "private_from", "private_global",
                                               "private_texture_global", "vtable_entry", "error_tails",
                                               "alignment_sites", "switch_payload"))):
                raise ValueError("linked int catch needs an exported static-CRT GS body and exact EH addresses")
        if "eh_cleanup" in f:
            eh = f["eh_cleanup"]
            symbol = str(f.get("symbol_base", ""))
            source_method = (re.fullmatch(r"\?\?[01][A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@[QU]AE@XZ", symbol)
                             or re.fullmatch(r"\?[A-Za-z_]\w*@[^?]+@@[QU][AB]E.+", symbol))
            sdk_deque_append = re.fullmatch(r"\?push_back@\?\$deque@.+@std@@QAEXAB.+@Z", symbol)
            sound_pool_acquire = symbol == (
                "?acquire@?$CHandleManager@PAVCDSBuffer@@@@QAEPAPAVCDSBuffer@@AAUResourceHandleToken@th105@@@Z")
            sound_pool_lookup = symbol == "?lookup_token@?$CHandleManager@PAVCDSBuffer@@@@QAEPAPAVCDSBuffer@@I@Z"
            source_stdcall = re.fullmatch(r"\?[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@YG[A-Z].+@Z", symbol)
            private = f.get("private_from")
            ctor = re.fullmatch(r"\?\?0[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@QAE@XZ", symbol)
            dtor = re.fullmatch(r"\?\?1[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@QAE@XZ", symbol)
            source_only = isinstance(private, dict) and private.get("source_only_caller") is True
            through_exact = isinstance(private, dict) and (
                private.get("through_exact_caller") is True
                or set(private) == {"caller", "site", "tail"} and private["tail"] is True)
            # A namespace-scope free function behind an exact forwarding tail
            # has the same entry proof as one with a fully replayed direct caller.
            source_free = re.fullmatch(r"\?[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@Y[AGI].+@Z", symbol)
            private_ok = (private is None and (source_method or source_free or sound_pool_lookup)
                          or isinstance(private, dict) and
                          (through_exact or dtor
                           or source_only and (ctor or source_stdcall)))
            public_lifetime = (
                runtime == "static" and runtime_data == ["___security_cookie"]
                and (source_method or sound_pool_lookup
                     or (sdk_deque_append or sound_pool_acquire) and through_exact and private.get("through_exact_caller") is True
                     or source_stdcall and source_only
                     or source_free and (through_exact or private is None)) and private_ok
                and not any(k in f for k in
                            ("export_name", "private_global", "private_static_leaf", "vtable_entry")))
            if (not isinstance(eh, dict) or set(eh) != {"handler", "info"}
                    or any(not isinstance(v, str) or not ADDRESS.fullmatch(v) for v in eh.values())
                    or (not (objects or public_lifetime or bitmap_loader or f.get("private_texture_global")))):
                raise ValueError("cleanup EH requires exact handler/FuncInfo fields and either "
                                 "a global witness or a source member with static CRT cookie and export/private-lifetime-caller proof")
        if "private_global" not in f:
            continue
        witness = f["private_global"]
        scheduler_dtor = (witness == {"object": SCHEDULER_GLOBAL, "role": "destructor"}
                          and f.get("address") == "0x00419000"
                          and f.get("symbol_base") == SCHEDULER_DESTRUCTOR)
        if (not isinstance(witness, dict) or set(witness) != {"object", "role"}
                or not isinstance(witness["object"], str) or witness["object"] not in names
                or not isinstance(witness["role"], str) or witness["role"] not in {"constructor", "destructor"}
                or any(k in f for k in ("export_name", "private_from"))
                or ("eh_cleanup" not in f and not scheduler_dtor)):
            raise ValueError("private global entry requires its unique startup role and complete EH")


def native_zero_layout(data: bytes, symbol: str, size: int) -> dict:
    """Read a native COFF witness, never treating uninitialized raw_pointer=0 as bytes."""
    if len(data) < 20:
        raise ValueError("truncated native layout COFF")
    machine, count, _, symptr, nsym, optional, _ = struct.unpack_from("<HHIIIHH", data)
    strings = symptr + nsym * 18
    if (machine != 0x14c or optional or not count or 20 + count * 40 > symptr
            or strings + 4 > len(data)):
        raise ValueError("global layout needs a bounded native i386 COFF")
    string_size, = struct.unpack_from("<I", data, strings)
    if string_size < 4 or strings + string_size > len(data):
        raise ValueError("truncated native COFF string table")
    symbols = []
    i = 0
    while i < nsym:
        at = symptr + i * 18
        raw = data[at:at + 8]
        if raw[:4] == b"\0" * 4:
            offset, = struct.unpack_from("<I", raw, 4)
            end = data.find(b"\0", strings + offset, strings + string_size)
            if offset < 4 or end < 0:
                raise ValueError("invalid native COFF symbol string")
            name = data[strings + offset:end].decode("ascii")
        else:
            name = raw.rstrip(b"\0").decode("ascii")
        value, section, typ, storage, aux = struct.unpack_from("<IhHBB", data, at + 8)
        if i + 1 + aux > nsym:
            raise ValueError("invalid native COFF auxiliary count")
        symbols.append((name, value, section, typ, storage))
        i += 1 + aux
    found = [s for s in symbols if s[0] == symbol]
    if len(found) != 1 or not 0 < found[0][2] <= count or found[0][1:] != (0, found[0][2], 0, 2):
        raise ValueError("global layout symbol is not unique strong data at section offset zero")
    section = found[0][2]
    at = 20 + (section - 1) * 40
    raw_size, raw_pointer, reloc_pointer = struct.unpack_from("<III", data, at + 16)
    reloc_count, = struct.unpack_from("<H", data, at + 32)
    flags, = struct.unpack_from("<I", data, at + 36)
    # COFF section alignment constrains its start, not its exact byte extent.
    # VC8 emits the natural B4-byte BGM object in an eight-aligned BSS section.
    # Never round this size up: the trailing inter-object gap is not owned.
    peers = [s for s in symbols if s[2] == section and s[0] not in {symbol, ".bss"}]
    if (data[at:at + 8].rstrip(b"\0") != b".bss" or raw_size != size or raw_pointer
            or reloc_pointer or reloc_count or flags not in (0xc0300080, 0xc0400080)
            or size % 4 or peers):
        raise ValueError("global native witness must be its sole compiler-aligned zero .bss object")
    return {"symbol": symbol, "size": size, "alignment": 4 if flags == 0xc0300080 else 8, "section": ".bss", "flags": flags}


def layout_specs(unit: dict) -> list[dict]:
    from linked_texture_lifecycle import layout_specs as texture_layout_specs
    return list(unit.get("link_objects", [])) + texture_layout_specs(unit)


def layout_inputs(unit: dict, image: Path) -> list[dict]:
    from workflow_manifest import repository_path
    result = []
    for i, obj in enumerate(layout_specs(unit)):
        path = image.with_suffix(f".layout{i}.obj")
        result.append({"source": obj["layout_source"], "source_sha256": core.sha(repository_path(obj["layout_source"])),
                       "object": path.name, "object_sha256": core.sha(path),
                       "layout": native_zero_layout(path.read_bytes(), obj["symbol"], obj["size"])})
    return result


def unique_symbol(symbols: dict, name: str, owner: str) -> int:
    found = symbols.get(name, [])
    if len(found) != 1 or found[0][1].split()[-1:] != [owner]:
        raise ValueError("global/runtime data has no unique native linker owner: " + name)
    return found[0][0]


def private_entry(functions: dict, exports: dict, name: str, cil_owner: str, *, compiler=False) -> int:
    found = [(address, owner) for address, aliases in functions.items() for n, owner in aliases if n == name]
    if (len(found) != 1 or len(functions[found[0][0]]) != 1 or found[0][0] in exports.values()
            or not (found[0][1].split()[-1:] == [cil_owner]
                    or compiler and found[0][1] == "CIL library: CIL module")):
        raise ValueError("lifecycle/compiler entry is not unique private CIL code: " + name)
    return found[0][0]


def writable_zero(pe, address: int, size: int) -> None:
    rva = address - pe.OPTIONAL_HEADER.ImageBase
    section = pe.get_section_by_rva(rva)
    if (address % 4 or section is None or section.Characteristics & 0x20000000
            or section.Characteristics & 0xc0000000 != 0xc0000000
            or not section.VirtualAddress <= rva < rva + size <= section.VirtualAddress + section.Misc_VirtualSize):
        raise ValueError("global object escapes aligned writable nonexecutable mapped storage")
    # PE virtual zero fill is a loader property, not a copied data payload.
    offset = rva - section.VirtualAddress
    available = max(0, min(size, section.SizeOfRawData - offset))
    raw = pe.get_data(rva, available)
    if len(raw) != available or any(raw):
        raise ValueError("global mapped storage is not initially zero")


def require_equal(source: bytes, target: bytes, label: str) -> dict:
    if source != target:
        raise ValueError("full lifecycle/EH region differs: " + label)
    return {"kind": label, "size": len(source), "canonical_sha256": hashlib.sha256(source).hexdigest(),
            "target_sha256": hashlib.sha256(target).hexdigest()}


def rebase_data(pe, start: int, raw: bytes, replacements: dict[int, tuple[int, int]]) -> bytes:
    refs, out = [], bytearray(raw)
    for offset, (expected, target) in replacements.items():
        if offset % 4 or offset < 0 or offset + 4 > len(raw) or struct.unpack_from("<I", raw, offset)[0] != expected:
            raise ValueError("invalid typed lifecycle metadata pointer field")
        struct.pack_into("<I", out, offset, target)
        refs.append({"field_offset": offset})
    core.validate_body_relocations(pe, start, len(raw), refs)
    return bytes(out)


def validate_static_entry(pe, functions: dict) -> None:
    start = pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.AddressOfEntryPoint
    if functions.get(start) != [("__DllMainCRTStartup@12", "libcmt:dllcrt0.obj")]:
        raise ValueError("static lifecycle image needs the real pinned DLL CRT entry")


def validate_static_runtime_initializers(pe, functions: dict, symbols: dict, *,
                                         allow_pinned_stdio: bool = False,
                                         source_initializers: dict | None = None) -> list[dict]:
    """Check complete CRT tables, rejecting unqualified source initialization.

    The default permits only pinned CRT C callbacks. The global-lifecycle proof
    may additionally supply exact private initializers it has fully witnessed.
    """
    allowed = {
        "___onexitinit": "libcmt:onexit.obj",
        "__sse2_mathfcns_init": "libcmt:mathfcns.obj",
        "___sse2_available_init": "libcmt:cpu_disp.obj",
        "___initmbctable": "libcmt:mbctype.obj",
    }
    if allow_pinned_stdio:
        allowed["___initstdio"] = "libcmt:_file.obj"
    reports, seen, seen_cpp = [], set(), set()
    source_initializers = source_initializers or {}
    for family, lower, upper in (("C", "___xi_a", "___xi_z"),
                                 ("C++", "___xc_a", "___xc_z")):
        lo = unique_symbol(symbols, lower, "libcmt:crt0init.obj")
        hi = unique_symbol(symbols, upper, "libcmt:crt0init.obj")
        if lo % 4 or hi <= lo or (hi - lo) % 4 or hi - lo > 4096:
            raise ValueError("invalid real CRT runtime initializer table bounds")
        raw = core.readonly_data(pe, lo, hi - lo + 4)
        if raw[:4] != bytes(4) or raw[-4:] != bytes(4):
            raise ValueError("CRT runtime initializer sentinels are not zero")
        fields = []
        for offset in range(4, len(raw) - 4, 4):
            entry, = struct.unpack_from("<I", raw, offset)
            if not entry:
                continue
            aliases = functions.get(entry, [])
            section = pe.get_section_by_rva(entry - pe.OPTIONAL_HEADER.ImageBase)
            qualified_cpp = (family == "C++" and entry in source_initializers
                             and aliases == [source_initializers[entry]] and entry not in seen_cpp)
            qualified_c = (family == "C" and len(aliases) == 1
                           and allowed.get(aliases[0][0]) == aliases[0][1]
                           and aliases[0][0] not in seen)
            if (not (qualified_cpp or qualified_c)
                    or section is None or not section.Characteristics & 0x20000000):
                raise ValueError("runtime-only static image has an unqualified source initializer")
            if qualified_cpp:
                seen_cpp.add(entry)
            else:
                seen.add(aliases[0][0])
            fields.append({"field_offset": offset})
            reports.append({"table": family, "slot": lo + offset, "entry": entry,
                            "symbol": aliases[0][0], "owner": aliases[0][1]})
        core.validate_body_relocations(pe, lo, len(raw), fields)
    if seen_cpp != set(source_initializers):
        raise ValueError("a source global initializer is absent from the complete CRT table")
    return reports


def object_witnesses(unit: dict, pe, target, functions: dict, symbols: dict, exports: dict,
                     cil_owner: str, known: dict, read_target, *, layout_alignments: dict | None = None,
                     bindings=(), vtables=(), imports=None, sdk_imports=None) -> tuple[list[dict], dict]:
    """Attest complete source storage and real initializer/table/atexit reachability."""
    refs, witnesses = [], {}
    with (core.ROOT / "config/functions.csv").open(newline="") as f:
        ledger = {int(r["address"], 0): r for r in csv.DictReader(f)}
    with (core.ROOT / "config/function-origins.csv").open(newline="") as f:
        origins = {int(r["address"], 0): r for r in csv.DictReader(f)}
    occupied = []
    for obj in unit.get("link_objects", []):
        symbol, size = obj["symbol"], obj["size"]
        base = unique_symbol(symbols, symbol, cil_owner)
        dst, raw, addends, validation = known[obj["target"]]
        if validation != "address" or raw != bytes(4) or any(a < 0 or a % 4 or a + 4 > size for a in addends):
            raise ValueError("global object field ledger exceeds its native zero layout")
        alignment = 4 if layout_alignments is None else layout_alignments.get(symbol)
        if alignment not in (4, 8) or base % alignment or dst % alignment:
            raise ValueError("source/target global storage violates its native COFF alignment")
        writable_zero(pe, base, size)
        writable_zero(target, dst, size)
        for start, end, target_start, target_end in occupied:
            if max(base, start) < min(base + size, end) or max(dst, target_start) < min(dst + size, target_end):
                raise ValueError("source-owned global ranges overlap")
        occupied.append((base, base + size, dst, dst + size))
        if any(base <= at < base + size for name, items in symbols.items() if name != symbol
               for at, _ in items):
            raise ValueError("source-owned global aliases another mapped symbol")
        # The inline-cleanup form uses the complete compiler-owned zero object,
        # including byte members. Each operand must fit the proved BSS extent;
        # this is not an absolute-address waiver or an extension past the object.
        inline_cleanup = "destructor_callback_size" in obj
        if inline_cleanup and layout_alignments is None:
            raise ValueError("inline cleanup requires the native COFF layout witness")
        for off in (range(size) if inline_cleanup else addends):
            refs.append({"kind": "object", "source_address": base + off, "address": dst + off,
                         "size": size - off if inline_cleanup else 4, "symbol": symbol, "addend": off})
        pair = {f["private_global"]["role"]: f for f in unit["functions"]
                if f.get("private_global", {}).get("object") == symbol}
        ctor = private_entry(functions, exports, pair["constructor"]["symbol_base"], cil_owner)
        dtor = (None if inline_cleanup else
                private_entry(functions, exports, pair["destructor"]["symbol_base"], cil_owner))
        stem = symbol[1:].split("@@", 1)[0] + "@@YAXXZ"
        init = private_entry(functions, exports, "??__E" + stem, cil_owner, compiler=True)
        callback = private_entry(functions, exports, "??__F" + stem, cil_owner, compiler=True)
        atexit = unique_symbol(symbols, "_atexit", "libcmt:onexit.obj")
        target_atexit = int(obj["atexit"], 0)
        if (ledger.get(target_atexit, {}).get("current_name") != "_atexit"
                or (origins.get(target_atexit, {}).get("origin"), origins.get(target_atexit, {}).get("disposition"))
                != ("vc8_runtime", "exclude")):
            raise ValueError("atexit target lacks positive runtime ownership evidence")
        core.decode_closed_body(read_target(target_atexit, int(ledger[target_atexit]["size"])), target_atexit)
        # Exact compiler-generated helper forms, not manufactured caller stubs.
        def initializer(at, ctor_at, callback_at, atexit_at):
            return (b"\xe8" + struct.pack("<i", ctor_at - at - 5) + b"\x68" + struct.pack("<I", callback_at)
                    + b"\xe8" + struct.pack("<i", atexit_at - at - 15) + b"\x59\xc3")
        source_init = core.linked_body(pe, functions, init)
        if source_init != initializer(init, ctor, callback, atexit):
            raise ValueError("source global initializer is not its complete native ctor/atexit body")
        core.decode_closed_body(source_init, init)
        core.validate_body_relocations(pe, init, len(source_init), [{"field_offset": 6}])
        target_init = int(obj["initializer"], 0)
        target_callback = int(obj["destructor_callback"], 0)
        init_report = require_equal(initializer(target_init, int(pair["constructor"]["address"], 0),
                                               target_callback, target_atexit), read_target(target_init, 17), "initializer")
        callback_report = None
        if not inline_cleanup:
            source_callback = core.linked_body(pe, functions, callback)
            if source_callback != b"\xe9" + struct.pack("<i", dtor - callback - 5):
                raise ValueError("source atexit callback is not its full native destructor tail")
            core.decode_closed_body(source_callback, callback, tail=True)
            core.validate_body_relocations(pe, callback, len(source_callback), [])
            callback_report = require_equal(b"\xe9" + struct.pack("<i", int(pair["destructor"]["address"], 0) - target_callback - 5),
                                            read_target(target_callback, 5), "atexit callback")
        lo = unique_symbol(symbols, "___xc_a", "libcmt:crt0init.obj")
        hi = unique_symbol(symbols, "___xc_z", "libcmt:crt0init.obj")
        if lo % 4 or hi <= lo or (hi - lo) % 4 or hi - lo > 65536:
            raise ValueError("invalid real CRT C++ initialization table bounds")
        table = core.readonly_data(pe, lo, hi - lo + 4)
        slots = [lo + i for i in range(0, len(table), 4) if struct.unpack_from("<I", table, i)[0] == init]
        if table[:4] != bytes(4) or table[-4:] != bytes(4) or len(slots) != 1:
            raise ValueError("global initializer is not uniquely retained between real CRT sentinels")
        source_slot = slots[0]
        target_slot = int(obj["initializer_table"], 0)
        require_equal(rebase_data(pe, source_slot, struct.pack("<I", init), {0: (init, target_init)}),
                      core.readonly_data(target, target_slot, 4), "C++ initializer table slot")
        witnesses[symbol] = {"symbol": symbol, "source_address": base, "target_address": dst, "size": size,
            "source_initializer": init, "target_initializer": target_init,
            "source_initializer_slot": source_slot, "target_initializer_slot": target_slot,
            "source_callback": callback, "target_callback": target_callback,
            "regions": [init_report] + ([callback_report] if callback_report else [])}
    for symbol in unit.get("link_runtime_data", []):
        base = unique_symbol(symbols, symbol, "libcmt:gs_cookie.obj")
        dst, raw, addends, validation = known[symbol]
        if raw != b"\x4e\xe6\x40\xbb" or addends != frozenset({0}) or validation != "address":
            raise ValueError("target runtime cookie ledger identity differs")
        for image, address in ((pe, base), (target, dst)):
            if core.pe_data(image, address, 4) != raw:
                raise ValueError("native runtime cookie initial value differs")
            section = image.get_section_by_rva(address - image.OPTIONAL_HEADER.ImageBase)
            if address % 4 or not section.Characteristics & 0x80000000:
                raise ValueError("native runtime cookie is not aligned writable data")
        refs.append({"kind": "runtime", "source_address": base, "address": dst, "size": 4, "symbol": symbol})
    inline_objects = [obj for obj in unit.get("link_objects", []) if "destructor_callback_size" in obj]
    for obj in inline_objects:
        witness = witnesses[obj["symbol"]]
        parent = next(f for f in unit["functions"]
                      if f.get("private_global", {}).get("object") == obj["symbol"])
        witness["regions"].append(inline_cleanup_callback(
            obj, parent, witness, pe, functions, refs, bindings, vtables,
            imports or {}, sdk_imports, ledger, read_target,
            (target.OPTIONAL_HEADER.ImageBase,
             target.OPTIONAL_HEADER.ImageBase + target.OPTIONAL_HEADER.SizeOfImage)))
    if inline_objects:
        qualified = {w["source_initializer"]: functions[w["source_initializer"]][0]
                     for w in witnesses.values()}
        checked = validate_static_runtime_initializers(
            pe, functions, symbols, source_initializers=qualified,
            allow_pinned_stdio=(unit.get("link_xiph_sdk") is True or unit.get("link_png_sdk") is True))
        for obj in inline_objects:
            witnesses[obj["symbol"]]["validated_initializers"] = checked
    return refs, witnesses


def inline_cleanup_callback(obj, parent, witness, pe, functions, refs, bindings,
                            vtables, imports, sdk_imports, ledger, read_target, game_range):
    """Compare the full generated no-EH callback, never an invented destructor."""
    start, dst = witness["source_callback"], witness["target_callback"]
    raw = core.linked_body(pe, functions, start)
    size = obj["destructor_callback_size"]
    if len(raw) != size:
        raise ValueError("inline cleanup callback does not own its full configured extent")
    expected = read_target(dst, size)
    for data, at in ((raw, start), (expected, dst)):
        instructions = core.decode_closed_body(data, at, tail=True)
        if any((i.group(capstone.CS_GRP_RET) and i.op_str)
               or any(o.type == capstone.x86.X86_OP_MEM
                      and o.mem.segment in {capstone.x86.X86_REG_FS, capstone.x86.X86_REG_GS}
                      for o in i.operands) for i in instructions):
            raise ValueError("inline global callback is not a no-EH cdecl cleanup body")
    mappings = parent.get("rel32_targets", [])
    if not isinstance(mappings, list):
        raise ValueError("inline cleanup callees must be an explicit symbol/address list")
    targets = {}
    for binding in mappings:
        name, separator, address = binding.partition("=") if isinstance(binding, str) else ("", "", "")
        if (not separator or not core.SYMBOL.fullmatch(name) or not ADDRESS.fullmatch(address)
                or name in targets or int(address, 0) not in ledger):
            raise ValueError("inline cleanup callee mapping is duplicate or outside the target candidate ledger")
        targets[name] = int(address, 0)
    def resolve(address):
        return core.resolve_linked_call(address, pe, functions, imports, targets, sdk_imports)
    canonical, calls, data = core.canonicalize(
        raw, start, dst, bindings, resolve,
        (pe.OPTIONAL_HEADER.ImageBase, pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.SizeOfImage),
        game_range, vtables, internal_refs=refs, tail=True)
    core.validate_body_relocations(pe, start, len(raw), data)
    return {**require_equal(canonical, expected, "inline atexit cleanup callback"),
            "source_address": start, "target_address": dst,
            "replayed_rel32": calls, "data_references": data}


def target_handler(read_target, start: int) -> bytes:
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    raw = read_target(start, 128)
    for instruction in decoder.disasm(raw, start):
        if core.is_branch(instruction):
            if instruction.size != 5 or instruction.bytes[0] != 0xe9:
                raise ValueError("unsupported cleanup handler terminal")
            result = raw[:instruction.address + instruction.size - start]
            core.decode_closed_body(result, start, tail=True)
            return result
        if instruction.group(capstone.CS_GRP_RET):
            break
    raise ValueError("cleanup handler has no bounded full terminal jump")


def scheduler_thread_witness(unit, proof, pe, functions, exports, cil_owner, imports,
                             bindings, refs, game_range, read_target):
    """The scheduler constructor passes its exact local stdcall body to CreateThread."""
    if proof is None:
        return []
    from workflow_manifest import ROOT, source_dependencies
    if (proof["target_address"], proof["size"], proof["target_initializer"],
            proof["target_initializer_slot"], proof["target_callback"]) != (0x703864, 60, 0x6BE8A0, 0x6C0390, 0x6BEED0):
        raise ValueError("scheduler callback lacks the native startup witness")
    if ROOT / "src/audio/AudioSchedulerThread.cpp" not in source_dependencies(unit):
        raise ValueError("scheduler callback needs its real source")
    thread, = [f for f in unit["functions"] if (f["address"], f["symbol_base"]) == ("0x00419100", SCHEDULER_THREAD)]
    ctor, = [f for f in unit["functions"] if f.get("private_global") == {"object": SCHEDULER_GLOBAL, "role": "constructor"}]
    if (ctor["address"] != "0x00418F00" or any(name == "__ehhandler$" + SCHEDULER_DESTRUCTOR
            for entries in functions.values() for name, _ in entries)):
        raise ValueError("scheduler lifecycle requires its native ctor and no-EH destructor")
    start = core.source_function_start(thread, functions, exports, cil_owner)
    ctor_va = core.source_function_start(ctor, functions, exports, cil_owner)
    raw = core.linked_body(pe, functions, start)
    target = read_target(0x419100, 591)
    def resolve(destination):
        return core.resolve_linked_call(destination, pe, functions, imports,
                                        {"__invalid_parameter_noinfo": 0x68A143})
    image = (pe.OPTIONAL_HEADER.ImageBase, pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.SizeOfImage)
    code, calls, data = core.canonicalize(raw, start, 0x419100, bindings, resolve,
                                         image, game_range, internal_refs=refs)
    core.validate_body_relocations(pe, start, len(raw), data)
    if code != target or hashlib.sha256(target).hexdigest() != SCHEDULER_THREAD_HASH:
        raise ValueError("complete scheduler thread callback differs")
    for body, base, callback in ((core.linked_body(pe, functions, ctor_va), ctor_va, start),
                                 (read_target(0x418F00, 249), 0x418F00, 0x419100)):
        ins = {i.address - base: i for i in core.decode_closed_body(body, base)}
        push = ins.get(0xC7)
        call = ins.get(0xCE)
        if (push is None or push.bytes != b"\x68" + struct.pack("<I", callback)
                or call is None or call.bytes != b"\xff\x15\x38\x01\x6c\x00"):
            raise ValueError("scheduler constructor does not pass its real callback to CreateThread")
    return [{"kind": "scheduler_thread_callback", "symbol": SCHEDULER_THREAD,
             "source_address": start, "source_site": ctor_va + 0xC7, "address": 0x419100,
             "size": 591, "callback_exact": True, "canonical_sha256": SCHEDULER_THREAD_HASH,
             "target_sha256": SCHEDULER_THREAD_HASH, "replayed_rel32": calls, "data_references": data}]


def cleanup_eh(function: dict, pe, target, functions: dict, exports: dict, cil_owner: str,
               start: int, raw: bytes, target_raw: bytes, refs: list[dict], bindings: list,
               vtables: list, resolve, game_range: tuple, read_target, *,
               source_switches=None, target_switches=None,
               source_alignment=None, target_alignment=None) -> tuple[list[dict], list[dict]]:
    """Compare all cleanup funclets, the complete handler and both EH data records."""
    config, symbol = function["eh_cleanup"], function["symbol_base"]
    handler = private_entry(functions, exports, "__ehhandler$" + symbol, cil_owner, compiler=True)
    dst_handler, dst_info = int(config["handler"], 0), int(config["info"], 0)
    for body, at, expected, switches, alignment in ((raw, start, handler, source_switches, source_alignment),
            (target_raw, int(function["address"], 0), dst_handler, target_switches, target_alignment)):
        hits = [i for i in core.decode_closed_body(body, at, switches=switches, alignment_sites=alignment) if i.mnemonic == "push"
                and i.operands[0].type == capstone.x86.X86_OP_IMM and i.operands[0].imm == expected]
        if len(hits) != 1 or hits[0].size != 5:
            raise ValueError("parent does not install its unique cleanup handler")
    source_handler = core.linked_body(pe, functions, handler)
    target_code = target_handler(read_target, dst_handler)
    source_ins = core.decode_closed_body(source_handler, handler, tail=True)
    target_ins = core.decode_closed_body(target_code, dst_handler, tail=True)
    def info_pointer(instructions):
        hits = [i.operands[1].imm for i in instructions if i.mnemonic == "mov" and len(i.operands) == 2
                and i.operands[0].type == capstone.x86.X86_OP_REG
                and i.operands[0].reg == capstone.x86.X86_REG_EAX
                and i.operands[1].type == capstone.x86.X86_OP_IMM and i.imm_size == 4]
        if len(hits) != 1:
            raise ValueError("cleanup handler does not select one complete FuncInfo")
        return hits[0]
    info = info_pointer(source_ins)
    if info_pointer(target_ins) != dst_info:
        raise ValueError("target cleanup handler/FuncInfo identity disagrees")
    s_info = core.readonly_data(pe, info, 36)
    t_info = core.readonly_data(target, dst_info, 36)
    sv, tv = struct.unpack("<9I", s_info), struct.unpack("<9I", t_info)
    if (sv[0] != 0x19930522 or tv[0] != sv[0] or not 1 <= sv[1] <= 64 or tv[1] != sv[1]
            or sv[3:] != (0, 0, 0, 0, 0, 1) or tv[3:] != sv[3:]):
        raise ValueError("unsupported cleanup-only VC8 FuncInfo states/flags/catch metadata")
    states = sv[1]
    s_map = core.readonly_data(pe, sv[2], states * 8)
    t_map = core.readonly_data(target, tv[2], states * 8)
    prefix = "__unwindfunclet$" + symbol + "$"
    private_stdcall = (function.get("private_from", {}).get("source_only_caller") is True
                       and re.fullmatch(r"\?[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@YG[A-Z].+@Z", symbol))
    first_action = 0
    private_actions = set()
    if private_stdcall and source_switches is None and states > 1:
        # VC8 can swap funclet ordinals without changing state or address order.
        # Require the entire compiler-owned set; use the native table to pair bodies.
        names = [prefix + str(i) for i in range(states)]
        private_actions = {private_entry(functions, exports, name, cil_owner, compiler=True)
                           for name in names}
        listed = [name for aliases in functions.values() for name, _ in aliases if name.startswith(prefix)]
        if len(private_actions) != states or set(listed) != set(names):
            raise ValueError("private stdcall cleanup needs its complete distinct compiler actions")
    if source_switches is not None and states > 1:
        # A removed nonthrowing case can leave the first action ordinal
        # unused. The unwind map still indexes the surviving states from zero.
        names = sorted(name for aliases in functions.values() for name, _ in aliases
                       if name.startswith(prefix))
        for bias in (0, 1):
            if names == sorted(prefix + str(i + bias) for i in range(states)):
                first_action = bias
                break
        else:
            raise ValueError("switch cleanup needs a complete sequence of compiler actions")
    source_funcs, target_funcs = [], []
    for i in range(states):
        state, fn = struct.unpack_from("<iI", s_map, i * 8)
        target_state, target_fn = struct.unpack_from("<iI", t_map, i * 8)
        if state != target_state or not -1 <= state < i:
            raise ValueError("cleanup unwind state transition differs or is cyclic")
        action = prefix + str(i + first_action)
        if states == 1 and private_stdcall:
            # Inlining the string constructor can number the surviving cleanup
            # $1 even though the optimized unwind map has just state zero.
            names = [name for aliases in functions.values() for name, _ in aliases
                     if name.startswith(prefix)]
            if len(names) != 1 or names[0] not in {action, prefix + "1"}:
                raise ValueError("one-state stdcall cleanup needs its unique compiler action")
            action = names[0]
        allowed = private_actions or {private_entry(functions, exports, action, cil_owner, compiler=True)}
        if fn not in allowed:
            raise ValueError("cleanup table does not reference its actual native funclet")
        source_funcs.append(fn)
        target_funcs.append(target_fn)
    if (source_funcs != sorted(set(source_funcs)) or target_funcs != sorted(set(target_funcs))
            or source_funcs[-1] >= handler or target_funcs[-1] >= dst_handler):
        raise ValueError("cleanup extents are not distinct bounded regions before their handler")
    image_range = (pe.OPTIONAL_HEADER.ImageBase, pe.OPTIONAL_HEADER.ImageBase + pe.OPTIONAL_HEADER.SizeOfImage)
    handler_ref = {"kind": "eh_handler", "source_address": handler, "address": dst_handler,
                   "symbol": "__ehhandler$" + symbol}
    info_ref = {"kind": "eh_info", "source_address": info, "address": dst_info, "symbol": "FuncInfo:" + symbol}
    all_refs = [*refs, info_ref]
    reports = []
    regions = [(handler, dst_handler, source_handler, target_code, "cleanup handler")]
    for i, (fn, dst) in enumerate(zip(source_funcs, target_funcs)):
        end = (target_funcs + [dst_handler])[i + 1]
        if not 0 < end - dst <= 256:
            raise ValueError("target cleanup exceeds its independently bounded extent")
        body = read_target(dst, end - dst).rstrip(b"\xcc")
        core.decode_closed_body(body, dst, tail=True)
        regions.append((fn, dst, core.linked_body(pe, functions, fn), body, "cleanup funclet " + str(i)))
    for at, dst, body, target_body, label in regions:
        canonical, calls, data = core.canonicalize(body, at, dst, bindings, resolve, image_range,
                                                 game_range, vtables, internal_refs=all_refs, tail=True)
        core.validate_body_relocations(pe, at, len(body), data)
        reports.append({**require_equal(canonical, target_body, label), "source_address": at,
                        "target_address": dst, "replayed_rel32": calls, "data_references": data})
    reports.append({**require_equal(rebase_data(pe, info, s_info, {8: (sv[2], tv[2])}), t_info, "FuncInfo"),
                    "source_address": info, "target_address": dst_info})
    replacements = {4 + i * 8: (source_funcs[i], target_funcs[i]) for i in range(states)}
    reports.append({**require_equal(rebase_data(pe, sv[2], s_map, replacements), t_map, "unwind map"),
                    "source_address": sv[2], "target_address": tv[2]})
    return [*refs, handler_ref], reports


def int_catch_entry(functions, exports, symbol, cil_owner, adjacent):
    # VC8 can name the same catch role with a different ordinal in another link.
    pattern = re.escape("__catch$" + symbol + "$") + r"[0-9]+"
    names = [name for name, _ in functions.get(adjacent, ()) if re.fullmatch(pattern, name)]
    if len(names) != 1:
        raise ValueError("int catch needs one compiler-named entry adjacent to its parent")
    name = names[0]
    return private_entry(functions, exports, name, cil_owner, compiler=True), name


def int_catch_eh(function, pe, target, functions, symbols, exports, cil_owner, start, raw,
                 target_raw, refs, bindings, resolve, game_range, read_target):
    """One unwound-state-free VC8 catch(int), with an in-body catch and resume."""
    spec, symbol = function["eh_int_catch"], function["symbol_base"]
    dst = int(function["address"], 0)
    dst_handler, dst_info, dst_catch, dst_resume = (int(spec[k], 0) for k in ("handler", "info", "catch", "resume"))
    catch, catch_symbol = int_catch_entry(functions, exports, symbol, cil_owner, start + len(raw))
    handler = private_entry(functions, exports, "__ehhandler$" + symbol, cil_owner, compiler=True)
    if (catch - start != dst_catch - dst
            or not dst < dst_catch < dst_resume < dst + len(target_raw)):
        raise ValueError("int catch must immediately follow its bounded main fragment")
    raw += core.linked_body(pe, functions, catch)
    resume = catch + dst_resume - dst_catch
    if len(raw) != len(target_raw):
        raise ValueError("int catch and resume must lie in the complete native-sized body")

    def mov_eax(body, at, tail=False):
        rows = core.decode_closed_body(body, at, tail=tail)
        hits = [i.operands[1].imm for i in rows if i.bytes[0] == 0xb8 and i.size == 5]
        if len(hits) != 1 or not tail and (rows[-2].bytes[0] != 0xb8 or rows[-1].bytes != b"\xc3"):
            raise ValueError("int catch/handler needs its single exact EAX address return")
        return hits[0]

    source_handler = core.linked_body(pe, functions, handler)
    native_handler = target_handler(read_target, dst_handler)
    info = mov_eax(source_handler, handler, tail=True)
    if mov_eax(native_handler, dst_handler, tail=True) != dst_info:
        raise ValueError("int catch handler selects another FuncInfo")
    for body, at, h, entry, resume_at in ((raw, start, handler, catch, resume),
            (target_raw, dst, dst_handler, dst_catch, dst_resume)):
        if mov_eax(body[entry-at:resume_at-at], entry) != resume_at:
            raise ValueError("int catch returns the wrong continuation")
        rows = core.decode_closed_body(body, at, extra_entries=(entry, resume_at))
        pushes = [i for i in rows if i.bytes[0] == 0x68 and i.size == 5 and i.operands[0].imm == h]
        if len(pushes) != 1 or pushes[0].address >= entry:
            raise ValueError("int catch parent does not install its unique handler")

    def records(image, address, expected_catch):
        fi = core.readonly_data(image, address, 36)
        v = struct.unpack("<9I", fi)
        if (v[:2] != (0x19930522, 2) or v[3] != 1 or v[5:] != (0, 0, 0, 1)):
            raise ValueError("int catch requires precisely two states and one try block")
        unwind, tries = v[2], v[4]
        uw = core.readonly_data(image, unwind, 16)
        tr = core.readonly_data(image, tries, 20)
        lo, hi, last, count, catches = struct.unpack("<5I", tr)
        if uw != struct.pack("<iIiI", -1, 0, -1, 0) or (lo, hi, last, count) != (0, 0, 1, 1):
            raise ValueError("int catch unwind/try states differ")
        ct = core.readonly_data(image, catches, 16)
        adjectives, desc, slot, entry = struct.unpack("<4I", ct)
        if (adjectives, slot, entry) != (0, 0, expected_catch):
            raise ValueError("int catch descriptor has a different role or catch entry")
        section = image.get_section_by_rva(desc - image.OPTIONAL_HEADER.ImageBase)
        if section is None or section.Characteristics & 0x20000000:
            raise ValueError("int catch type descriptor is not in data")
        td = core.pe_data(image, desc, 11)
        vt, = struct.unpack_from("<I", td)
        if td[4:] != b"\0\0\0\0.H\0" or core.primary_type_name(image, vt) != ".?AVtype_info@@":
            raise ValueError("int catch requires the whole native .H TypeDescriptor")
        return [(address, fi, {8: unwind, 16: tries}), (unwind, uw, {}), (tries, tr, {16: catches}),
                (catches, ct, {4: desc, 12: entry}), (desc, td, {0: vt})]

    source_records, native_records = records(pe, info, catch), records(target, dst_info, dst_catch)
    if source_records[-1][0] != unique_symbol(symbols, "??_R0H@8", cil_owner):
        raise ValueError("int catch lacks its source-owned VC8 .H symbol")
    reports = []
    for (a, data, ptrs), (b, native, dest), label in zip(source_records, native_records,
            ("FuncInfo", "unwind map", "try block", "catch descriptor", "int type descriptor")):
        rebased = rebase_data(pe, a, data, {off: (value, dest[off]) for off, value in ptrs.items()})
        reports.append({**require_equal(rebased, native, label), "source_address": a, "target_address": b})
    info_ref = dict(kind="eh_info", source_address=info, address=dst_info, symbol="FuncInfo:" + symbol)
    code, calls, fields = core.canonicalize(source_handler, handler, dst_handler, bindings, resolve,
        (core.IMAGE_BASE, core.IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), game_range,
        internal_refs=[*refs, info_ref], tail=True)
    core.validate_body_relocations(pe, handler, len(code), fields)
    reports.append({**require_equal(code, native_handler, "int catch GS handler"),
        "source_address": handler, "target_address": dst_handler, "replayed_rel32": calls,
        "data_references": fields})
    return raw, (catch, resume), [*refs,
        dict(kind="eh_handler", source_address=handler, address=dst_handler, symbol="__ehhandler$" + symbol),
        dict(kind="eh_resume", source_address=resume, address=dst_resume, symbol=catch_symbol)], reports
