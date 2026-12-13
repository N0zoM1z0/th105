"""Pinned VC8 LTCG images with symbol-backed, fail-closed function comparison.

Images bind only existing game data/IAT cells. External code references are resolved
by the actual pinned VC8/SDK import libraries, never synthetic function implementations.
The result is a comparison artifact, not a standalone application.
"""
from __future__ import annotations

import csv
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
import tomllib
from functools import lru_cache

import capstone
import pefile

from linked_bitmap_callbacks import private_dds_parent

ROOT = Path(__file__).resolve().parents[1]
PROFILE = "vc8-sp1-ltcg-o2"
IMAGE_BASE = 0x10000000
RUNTIME_DLLS = {"msvcr80.dll", "msvcp80.dll"}
SYMBOL = re.compile(r"^[A-Za-z_?@.$][A-Za-z0-9_?@.$]*$")
MAP_FUNCTION = re.compile(r"^\s+[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8}\s+(\S+)\s+([0-9A-Fa-f]{8})\s+f(?:\s|$)(.*)$")
MAP_SYMBOL = re.compile(r"^\s+[0-9A-Fa-f]{4}:[0-9A-Fa-f]{8}\s+(\S+)\s+([0-9A-Fa-f]{8})\s+(.*)$")
PIN_FILES = ("bin/cl.exe", "bin/c1xx.dll", "bin/c2.dll", "bin/link.exe", "lib/msvcrt.lib", "lib/msvcprt.lib",
             "PlatformSDK/Lib/WS2_32.Lib")
PIN_DIRS = ("include", "PlatformSDK/Include")
STATIC_LIBS = ("lib/libcmt.lib", "lib/libcpmt.lib", "lib/oldnames.lib", "PlatformSDK/Lib/Kernel32.Lib")
# The markup parser calls these VC8 deque instantiations with the SDK's
# thiscall ABI. Keeping their link exports prevents private specialization.
MARKUP_DEQUE_EXPORTS = frozenset({
    "??A?$deque@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
    "V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@"
    "QAEAAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@1@I@Z",
    "?_Growmap@?$deque@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
    "V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@IAEXI@Z",
    "?_Tidy@?$deque@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
    "V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@IAEXXZ",
})
SDK_PRESERVED_ABIS = MARKUP_DEQUE_EXPORTS | {
    "?clear@?$vector@HV?$allocator@H@std@@@std@@QAEXXZ",
    "??1?$vector@HV?$allocator@H@std@@@std@@QAE@XZ",
    "?push_back@?$vector@IV?$allocator@I@std@@@std@@QAEXABI@Z",
    "?_Tidy@?$deque@IV?$allocator@I@std@@@std@@IAEXXZ",
}
SDK_IMPORTS = {
    "_recvfrom@24": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 17,
                     "iat": "__imp__recvfrom@24",
                     "member_sha256": "51c9604b5c5dc748d2c8abc2bc6ac225a32f90ffd4ef0b4c74f113adeed8f890"},
    "_ntohs@4": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 15,
                 "iat": "__imp__ntohs@4",
                 "member_sha256": "8a4ca799fc16d327dbd304cef7e564ec9da92150a668a2d82ad81e7c987e6de0"},
    "_htons@4": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 9,
                 "iat": "__imp__htons@4",
                 "member_sha256": "6a356cf78a8c8550f1baede458762f8bde96aaa1cec8bd55e5e821469af8a832"},
    "_sendto@24": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 20,
                   "iat": "__imp__sendto@24",
                   "member_sha256": "677c886dace564fc7dd6ca26b7eec488a4b65d67c46847ba0da1b9396d261168"},
    "_socket@12": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 23,
                   "iat": "__imp__socket@12",
                   "member_sha256": "d3c6e6387665f36169a5b5649dbe67aa19249e6a7cddcd1147abd020bd894b4e"},
    "_bind@12": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 2,
                 "iat": "__imp__bind@12",
                 "member_sha256": "8d6182b4151c429585d3685c73ab00b5c230906b2ca9fd97612db703b958dc46"},
    "_closesocket@4": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 3,
                       "iat": "__imp__closesocket@4",
                       "member_sha256": "2ab9ac949224406b47fbeeb9ee921e5c72fc7e3bf51206ae2ca8f4160bc89f41"},
    "_htonl@4": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 8,
                 "iat": "__imp__htonl@4",
                 "member_sha256": "6de876fd4bc401b2d08266480f0b0b5fd7cc775ee65988e336c9cbee89c846d4"},
    "_inet_addr@4": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 11,
                     "iat": "__imp__inet_addr@4",
                     "member_sha256": "ae39668f66a9ca9fed3e3648270eb3aa878a25eb3554d4c520b040f81cdb91ed"},
    "_gethostbyname@4": {"library": "PlatformSDK/Lib/WS2_32.Lib", "dll": "ws2_32.dll", "ordinal": 52,
                         "iat": "__imp__gethostbyname@4",
                         "member_sha256": "e9d4198b3d164edfe77157e5d8e7a8d302575e6bbd53d926bb83325a058d1e41"},
}


def parser_versions() -> dict[str, str]:
    versions = {"capstone": capstone.__version__, "pefile": pefile.__version__}
    # Public CI uses4.0.2; the development image uses5.0.6. Both decoders are
    # exercised by the contract tests. A build/compare must use the same one.
    if versions["capstone"] not in {"4.0.2", "5.0.6"} or versions["pefile"] != "2024.8.26":
        raise ValueError("linked comparison needs the pinned requirements-ci.txt parsers")
    return versions


def sha(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def tree_sha(path: Path) -> str:
    digest = hashlib.sha256()
    for entry in sorted(p for p in path.rglob("*") if p.is_file()):
        digest.update(str(entry.relative_to(path)).encode("utf-8") + b"\0")
        digest.update(bytes.fromhex(sha(entry)))
    return digest.hexdigest()


@lru_cache(maxsize=1)
def comparator():
    spec = importlib.util.spec_from_file_location("linked_canonical", ROOT / "scripts/compare-function.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def single_destructor_vtable_owner(symbol: object) -> str | None:
    """Accept named classes and one ordinary pointer-to-class template argument."""
    if not isinstance(symbol, str):
        return None
    named = r"\?\?_7[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@6B@"
    # VC8 owner<T*> at global or namespace scope, with T a named
    # class/struct. No nested/value/multiple arguments or arbitrary suffix.
    pointer_template = (
        r"\?\?_7\?\$[A-Za-z_]\w*@PA[UV][A-Za-z_]\w*"
        r"(?:@[A-Za-z_]\w*)*@@(?:@[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*)?@@6B@"
    )
    if not (re.fullmatch(named, symbol) or re.fullmatch(pointer_template, symbol)):
        return None
    return symbol[4:-5]


def validate_contract(unit: dict, data_keys: set[str]) -> None:
    from linked_lifecycle import validate_contract as validate_lifecycle
    from linked_noreturn import validate_contract as validate_error_tails
    validate_lifecycle(unit, data_keys)
    from linked_wave_callbacks import validate as validate_wave_callbacks
    validate_wave_callbacks(unit)
    from linked_literals import validate as validate_literals
    validate_literals(unit, data_keys)
    from linked_reader_vtables import validate as validate_reader_vtables
    validate_reader_vtables(unit, data_keys)
    from linked_xiph_sdk import validate as validate_xiph
    from linked_ogg_callbacks import validate as validate_ogg_callbacks
    validate_xiph(unit)
    from linked_png_sdk import validate as validate_png
    validate_png(unit)
    validate_ogg_callbacks(unit, data_keys)
    from linked_numeric_literals import validate as validate_numbers
    validate_numbers(unit, data_keys)
    if unit.get("profile") != PROFILE or not str(unit.get("object", "")).endswith(".dll"):
        raise ValueError("linked_candidate requires its LTCG profile and a .dll output")
    mappings = unit.get("link_data_targets")
    if not isinstance(mappings, list):
        raise ValueError("linked_candidate needs explicit link_data_targets")
    names = set()
    for mapping in mappings:
        name, separator, key = str(mapping).partition("=")
        if not separator or not SYMBOL.fullmatch(name) or key not in data_keys or name in names:
            raise ValueError("invalid/duplicate linked data binding: " + str(mapping))
        if name.startswith("??_7") or key.startswith("??_7"):
            raise ValueError("native vtables require the typed RTTI/entry contract")
        names.add(name)
    imports = unit.get("link_import_targets", [])
    if not isinstance(imports, list):
        raise ValueError("linked SDK imports must be an explicit list")
    import_names = set()
    for mapping in imports:
        symbol, separator, address = str(mapping).partition("=")
        if (not separator or symbol not in SDK_IMPORTS or symbol in names or symbol in import_names
                or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", address)):
            raise ValueError("invalid/duplicate pinned SDK import mapping")
        import_names.add(symbol)
    from linked_named_imports import validate_contract as validate_named_imports
    validate_named_imports(unit, names | import_names)
    code_names = {binding["symbol"] for binding in code_bindings(unit)}
    if code_names & (names | import_names):
        raise ValueError("a linked code binding repeats a data or import symbol")
    coff_sources = unit.get("linked_coff_sources", [])
    if (not isinstance(coff_sources, list)
            or any(not isinstance(p, str) or not p.startswith("src/")
                   or not p.endswith(".cpp") or ".." in Path(p).parts for p in coff_sources)
            or len(set(coff_sources)) != len(coff_sources)
            or unit.get("source") in coff_sources):
        raise ValueError("linked COFF inputs must be distinct repository C++ sources")
    if coff_sources:
        from workflow_manifest import repository_path
        if any(not repository_path(path).is_file() for path in coff_sources):
            raise ValueError("linked COFF source is missing")
    cil_sources = unit.get("linked_cil_sources", [])
    if (not isinstance(cil_sources, list)
            or any(not isinstance(entry, dict) or set(entry) != {"source", "inline_mode"}
                   or not isinstance(entry["source"], str)
                   or not entry["source"].startswith("src/")
                   or not entry["source"].endswith(".cpp")
                   or ".." in Path(entry["source"]).parts
                   or entry["inline_mode"] not in ("default", "explicit", "disabled")
                   for entry in cil_sources)):
        raise ValueError("linked CIL inputs need source and a supported inline mode")
    cil_paths = [entry["source"] for entry in cil_sources]
    if (len(set(cil_paths)) != len(cil_paths)
            or set(cil_paths) & {unit.get("source"), *coff_sources}):
        raise ValueError("linked CIL inputs must be distinct translation units")
    if cil_sources:
        from workflow_manifest import repository_path
        if any(not repository_path(path).is_file() for path in cil_paths):
            raise ValueError("linked CIL source is missing")
    vtables = unit.get("link_vtables", [])
    if not isinstance(vtables, list):
        raise ValueError("linked vtable contracts must be a list")
    for table in vtables:
        base_keys = {"symbol", "target", "entry", "target_type_name"}
        if not isinstance(table, dict) or set(table) not in (base_keys, base_keys | {"initializer"}):
            raise ValueError("linked vtable requires exact symbol/target/entry/RTTI fields")
        symbol, key, entry = table["symbol"], table["target"], table["entry"]
        owner = single_destructor_vtable_owner(symbol)
        if (owner is None or symbol in names or not isinstance(key, str)
                or key not in data_keys or not isinstance(entry, str)):
            raise ValueError("invalid/duplicate linked single-destructor vtable")
        entry_name, separator, address = entry.partition("=")
        if (not separator or entry_name != "??_G" + owner + "@@UAEPAXI@Z"
                or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", address)
                or not isinstance(table["target_type_name"], str)
                or not table["target_type_name"].startswith(".?AV")
                or not table["target_type_name"].endswith("@@")):
            raise ValueError("linked vtable must identify its own scalar deleting destructor and RTTI")
        if "initializer" in table:
            initializer, separator, init_address = str(table["initializer"]).partition("=")
            if (not separator or initializer != "?initialize@" + owner + "@@UAE_NPBXI@Z"
                    or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", init_address)):
                raise ValueError("two-slot resource vtable needs its own bool(const void *, unsigned) initializer")
        names.add(symbol)
    exports, symbols = set(), set()
    functions = unit.get("functions")
    if not isinstance(functions, list) or not functions or any(not isinstance(f, dict) for f in functions):
        raise ValueError("linked unit needs function contracts")
    from linked_design_vtables import validate as validate_design_vtables
    for function in functions:
        validate_error_tails(function)
        validate_design_vtables(unit, function)
        alignment = function.get("alignment_sites", [])
        if (not isinstance(alignment, list) or len(alignment) > 8
                or len(set(alignment)) != len(alignment)
                or any(not isinstance(site, str) or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", site)
                       for site in alignment)):
            raise ValueError("linked alignment sites must be distinct explicit target addresses")
        if not isinstance(function, dict):
            raise ValueError("invalid linked function contract")
        if "private_static_leaf" in function and (
                function["private_static_leaf"] is not True
                or not isinstance(function.get("private_from"), dict)
                or "via" not in function["private_from"]):
            raise ValueError("private static leaf requires an explicit included-source call path")
        symbol = function.get("symbol_base")
        if not isinstance(symbol, str) or not SYMBOL.fullmatch(symbol) or symbol in symbols:
            raise ValueError("linked function needs its exact map symbol")
        symbols.add(symbol)
        if "vptr_seed" in function:
            seed = function["vptr_seed"]
            if (not isinstance(seed, dict) or set(seed) != {"site", "symbol"}
                    or not isinstance(seed["site"], str)
                    or not re.fullmatch(r"0x[0-9A-Fa-f]{8}", seed["site"])
                    or seed["symbol"] not in [table["symbol"] for table in vtables]
                    or not re.fullmatch(r"\?\?(?:0[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@QAE|"
                                        r"1[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@UAE)@XZ", symbol)
                    or "eh_cleanup" not in function
                    or any(key in function for key in ("private_from", "private_global", "switch_payload"))):
                raise ValueError("vptr seed needs a declared table and a cleanup-bearing constructor or virtual destructor")
        if (function.get("contiguous_span") or function.get("owned_extent")
                or function.get("dir32_targets")):
            raise ValueError("linked profile does not support remote spans or DIR32 overrides")
        if "vtable_entry" in function:
            tables = [table for table in vtables
                      if table["symbol"] == function["vtable_entry"]
                      and table["entry"] == symbol + "=" + str(function.get("address"))]
            if (len(tables) != 1 or any(key in function
                    for key in ("export_name", "private_from", "private_global"))):
                raise ValueError("linked vtable entry needs its exact destructor contract without an export")
        if "private_texture_global" in function:
            continue  # Validated by the separate complete texture lifecycle contract.
        if "private_global" in function:
            continue  # Validated as a paired, startup-reachable lifecycle above.
        if "private_from" in function:
            witness = function["private_from"]
            path = isinstance(witness, dict) and "via" in witness
            if path:
                validate_private_path_contract(witness, function)
                if "leaf_source" in witness:
                    if witness["leaf_source"] not in cil_paths or unit.get("link_objects"):
                        raise ValueError("cross-CIL path leaf must name a declared CIL source")
                elif unit.get("link_objects"):
                    raise ValueError("private static paths cannot use source-owned link objects")
            if "export_name" in function or not isinstance(witness, dict):
                raise ValueError("private linked function needs only an explicit caller/site witness")
            if not path:
                if "stdcall_graph" in witness:
                    from linked_stdcall_graph import validate as validate_stdcall_graph
                    validate_stdcall_graph(witness, function, unit)
                elif "relocation_free_member" in witness:
                    from linked_member_leaf import validate as validate_member_leaf
                    validate_member_leaf(witness, function, unit)
                elif "cleanup" in witness:
                    from linked_cleanup_caller import validate as validate_cleanup_caller
                    validate_cleanup_caller(witness, function, unit)
                elif "caller_eh" in witness:
                    from linked_caller_eh import validate as validate_caller_eh
                    validate_caller_eh(witness, unit)
                else:
                    private_direct_sites(witness)
            callers = [f for f in functions if f.get("address") == witness["caller"]]
            if witness.get("tail") is True and (len(callers) != 1 or any(
                    key in callers[0] for key in ("private_from", "private_global", "private_texture_global",
                                                   "switch_payload", "error_tails", "eh_cleanup", "eh_int_catch"))):
                raise ValueError("private tail edge requires an ordinary exported forwarding body")
            through_exact = witness.get("through_exact_caller") is True
            if len(callers) == 1 and "private_global" in callers[0]:
                from linked_global_caller import validate as validate_global_caller
                validate_global_caller(function, callers[0], unit)
            if (len(callers) != 1 or callers[0] is function
                    or ("private_from" in callers[0] and not through_exact
                        and not private_dds_parent(function, callers[0]))
                    or ("private_global" in callers[0] and not through_exact)
                    or "vtable_entry" in callers[0]):
                raise ValueError("private linked function needs a distinct configured exported caller")
            if witness.get("source_only_caller") is True:
                normal_ctor = re.fullmatch(r"\?\?0[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@QAE@XZ", symbol)
                normal_stdcall = re.fullmatch(r"\?[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@YG[A-Z].+@Z", symbol)
                if (not (normal_ctor or normal_stdcall) or "eh_cleanup" not in function):
                    raise ValueError("source-only caller requires a normal constructor/stdcall function and complete cleanup EH")
            if through_exact:
                parent = callers[0].get("private_from", {})
                if (not supports_exact_parent(witness, parent, functions) or "caller_eh" in witness):
                    raise ValueError("exact caller extension needs a bounded direct caller chain")
        elif "vtable_entry" in function:
            continue
        else:
            export = function.get("export_name", symbol)
            if not isinstance(export, str) or not SYMBOL.fullmatch(export) or export in exports:
                raise ValueError("invalid/duplicate linked export: " + str(export))
            exports.add(export)
    preserved = unit.get("preserve_public_members", [])
    if (not isinstance(preserved, list)
            or any(not isinstance(symbol, str) or not SYMBOL.fullmatch(symbol)
                   or not (symbol in SDK_PRESERVED_ABIS
                    or re.fullmatch(r"\?[A-Za-z_]\w*@[^?]+@@[QU][AB]E.+", symbol)
                    or re.fullmatch(r"\?\?1[A-Za-z_]\w*(?:@[A-Za-z_]\w*)*@@QAE@XZ", symbol)
                    or re.fullmatch(r"\?[A-Za-z_]\w*(?:@[A-Za-z_]\w*)+@@Y[AG].+@Z", symbol))
                   for symbol in preserved)):
        raise ValueError("preserved exports must use a normal public ABI or a pinned SDK member ABI")
    if len(preserved) != len(set(preserved)) or set(preserved) & (symbols | exports):
        raise ValueError("preserved public exports duplicate a configured entry")
    if not exports and not unit.get("link_objects"):
        raise ValueError("linked unit needs an exported source root")


def pinned_tools(static: bool = False) -> tuple[Path, dict[str, str]]:
    base = Path(os.environ.get("TH105_MSVC8_ROOT", ROOT / ".tools/msvc80-sp1")).resolve()
    pins = tomllib.loads((ROOT / "config/tools.lock.toml").read_text())["msvc8_sp1_ltcg"]
    actual = {name: sha(base / name) for name in PIN_FILES}
    actual.update({name: tree_sha(base / name) for name in PIN_DIRS})
    if actual != pins:
        raise ValueError("LTCG compiler/linker/import-library hashes differ from pinned tools")
    if static:
        pins = tomllib.loads((ROOT / "config/tools.lock.toml").read_text())["msvc8_sp1_ltcg_static"]
        extra = {name: sha(base / name) for name in STATIC_LIBS}
        if extra != pins:
            raise ValueError("static CRT/SDK libraries differ from pinned tools")
        actual.update(extra)
    return base, actual


def target_bindings(unit: dict) -> list[dict]:
    c = comparator()
    c.verify_target()
    target = pefile.PE(str(c.TARGET))
    known = c.known_data_targets()
    imports = {}
    for dll in target.DIRECTORY_ENTRY_IMPORT:
        for entry in dll.imports:
            if entry.name:
                imports.setdefault(entry.name.decode("ascii"), []).append(entry.address)
    bindings = []
    for mapping in unit["link_data_targets"]:
        symbol, _, key = mapping.partition("=")
        base, raw, addends, validation = known[key]
        for addend in addends:
            if c.target_bytes(base + addend, len(raw)) != raw:
                raise ValueError(f"linked data bytes differ: {key}+{addend:#x}")
            section = target.get_section_by_rva(base + addend - target.OPTIONAL_HEADER.ImageBase)
            if section is None or section.Characteristics & 0x20000000:
                raise ValueError("absolute link bindings must be data, never code: " + symbol)
        if symbol.startswith("__imp__"):
            plain = symbol[len("__imp__"):].split("@", 1)[0]
            if imports.get(plain) != [base] or addends != frozenset({0}) or validation != "literal" or len(raw) != 4:
                raise ValueError("linked IAT name/slot/bytes are not attested: " + symbol)
        bindings.append({"symbol": symbol, "key": key, "address": base,
                         "data_hex": raw.hex(), "addends": sorted(addends), "validation": validation})
    return bindings


def code_bindings(unit: dict) -> list[dict]:
    """Out-of-link callees and taken code addresses (`link_code_targets`).

    Each address must start a candidate in config/functions.csv. LINK cannot
    use absolute symbols as REL32 targets, so each binding is a one-byte INT3
    placeholder in its own object; the comparator maps that placeholder to the
    target address for E8 calls and push/mov address operands, and rejects any
    other use. The placeholder bytes are never compared. `link_code_addresses`
    names functions compiled inside the link whose address is taken; they get
    the same typed role without a placeholder.
    """
    mappings = unit.get("link_code_targets", [])
    internal = unit.get("link_code_addresses", [])
    if not isinstance(mappings, list) or not isinstance(internal, list):
        raise ValueError("linked code targets must be an explicit list")
    with (ROOT / "config/functions.csv").open(newline="", encoding="utf-8") as stream:
        starts = {int(row["address"], 16) for row in csv.DictReader(stream)}
    bindings, seen = [], set()
    for mapping in [*mappings, *internal]:
        symbol, separator, address = str(mapping).partition("=")
        if (not separator or not SYMBOL.fullmatch(symbol) or symbol in seen
                or not re.fullmatch(r"0x[0-9A-F]{8}", address) or int(address, 16) not in starts):
            raise ValueError("invalid/duplicate linked code binding: " + str(mapping))
        seen.add(symbol)
        bindings.append({"symbol": symbol, "key": "code:" + address, "address": int(address, 16),
                         "data_hex": "", "addends": [0], "validation": "code",
                         "in_link": mapping in internal})
    if len({binding["address"] for binding in bindings}) != len(bindings):
        raise ValueError("two linked code bindings share one target address")
    return bindings


def code_stub_object(bindings: list[dict]) -> bytes:
    """COFF object with one INT3 per code binding in a single .text section."""
    strings = bytearray(struct.pack("<I", 4))
    count = len(bindings)
    header = struct.pack("<HHIIIHH", 0x14C, 1, 0, 20 + 40 + count, count + 1, 0, 0)
    section = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, count, 20 + 40, 0, 0, 0, 0, 0x60500020)
    symbols = bytearray(struct.pack("<8sIhHBB", b".text", 0, 1, 0, 3, 0))
    for index, binding in enumerate(bindings):
        symbol = binding["symbol"]
        if not SYMBOL.fullmatch(symbol):
            raise ValueError("invalid code binding symbol")
        offset = len(strings)
        strings.extend(symbol.encode("ascii") + b"\0")
        symbols.extend(struct.pack("<IIIhHBB", 0, offset, index, 1, 0x20, 2, 0))
    struct.pack_into("<I", strings, 0, len(strings))
    return header + section + b"\xcc" * count + symbols + strings


def code_binding_refs(bindings: list[dict], functions: dict) -> tuple[dict, list[dict]]:
    """Map each linked placeholder to its target: call resolutions and typed address refs."""
    calls, refs = {}, []
    for binding in bindings:
        if binding["validation"] != "code":
            continue
        hits = [va for va, aliases in functions.items() if any(name == binding["symbol"] for name, _ in aliases)]
        if len(hits) != 1:
            raise ValueError("linked code binding has no unique placeholder: " + binding["symbol"])
        calls[hits[0]] = (binding["symbol"], binding["address"])
        refs.append({"kind": "code_address", "source_address": hits[0], "address": binding["address"],
                     "symbol": binding["symbol"], "size": 4})
    return calls, refs


def import_identity(entry):
    # pefile supplies convenient names for known ordinal imports. Those names
    # are annotations; preserve the actual PE import lookup identity here.
    return entry.ordinal if entry.import_by_ordinal else entry.name.decode("ascii")


def target_imports(unit: dict, tools: Path, *, generate: bool = False) -> list[dict]:
    from linked_named_imports import contracts as named_contracts
    named = named_contracts(unit, tools, generate=generate)
    mappings = unit.get("link_import_targets", [])
    if not mappings:
        return named
    c = comparator()
    c.verify_target()
    game = pefile.PE(str(c.TARGET))
    imports = {entry.address: (dll.dll.decode("ascii").lower(), import_identity(entry))
               for dll in game.DIRECTORY_ENTRY_IMPORT for entry in dll.imports}
    with (ROOT / "config/functions.csv").open(newline="") as stream:
        ledger = {int(row["address"], 0): row for row in csv.DictReader(stream)}
    with (ROOT / "config/function-origins.csv").open(newline="") as stream:
        origins = {int(row["address"], 0): row for row in csv.DictReader(stream)}
    spec = importlib.util.spec_from_file_location("linked_archive", ROOT / "scripts/extract-msvc-library-object.py")
    archive = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(archive)
    known, result = c.known_data_targets(), []
    for mapping in mappings:
        symbol, address = mapping.split("=", 1)
        contract, address = SDK_IMPORTS[symbol], int(address, 0)
        members = [body for _, body in archive.archive_members((tools / contract["library"]).read_bytes())
                   if hashlib.sha256(body).hexdigest() == contract["member_sha256"]]
        if len(members) != 1:
            raise ValueError("pinned SDK short import member is missing or ambiguous")
        member = members[0]
        expected_strings = symbol.encode("ascii") + b"\0" + contract["dll"].encode("ascii") + b"\0"
        header = struct.unpack_from("<HHHHIIHH", member)
        if (header[:4] != (0, 0xffff, 0, 0x14c) or header[5:] != (len(member) - 20, contract["ordinal"], 0)
                or member[20:].lower() != expected_strings):
            raise ValueError("pinned SDK member has the wrong symbol/DLL/ordinal/code type")
        iat, raw, addends, validation = known[contract["iat"]]
        section = game.get_section_by_rva(address - game.OPTIONAL_HEADER.ImageBase)
        iat_section = game.get_section_by_rva(iat - game.OPTIONAL_HEADER.ImageBase)
        origin = origins.get(address, {})
        if (ledger.get(address, {}).get("size") != "6" or section is None
                or not section.Characteristics & 0x20000000 or iat_section is None
                or iat_section.Characteristics & 0x20000000
                or (origin.get("origin"), origin.get("disposition")) != ("import_thunk", "exclude")
                or addends != frozenset({0}) or validation != "literal" or len(raw) != 4
                or c.target_bytes(iat, 4) != raw
                or imports.get(iat) != (contract["dll"], contract["ordinal"])
                or c.target_bytes(address, 6) != b"\xff\x25" + struct.pack("<I", iat)):
            raise ValueError("SDK target is not its attested six-byte import thunk and IAT")
        result.append({"symbol": symbol, "target": address, "target_iat": iat, **contract})
    return result + named


def absolute_data_object(bindings: list[dict]) -> bytes:
    """COFF symbol table only: zero sections and no copied code/data/stubs."""
    strings = bytearray(struct.pack("<I", 4))
    records = bytearray()
    for binding in bindings:
        symbol = binding["symbol"]
        if not SYMBOL.fullmatch(symbol):
            raise ValueError("invalid absolute data symbol")
        offset = len(strings)
        strings.extend(symbol.encode("ascii") + b"\0")
        records.extend(struct.pack("<IIIhHBB", 0, offset, binding["address"], -1, 0, 2, 0))
    struct.pack_into("<I", strings, 0, len(strings))
    return struct.pack("<HHIIIHH", 0x14C, 0, 0, 20, len(bindings), 0, 0) + records + strings


def coff_inputs(unit: dict, image: Path) -> list[dict]:
    from workflow_manifest import repository_path
    result = []
    for index, source in enumerate(unit.get("linked_coff_sources", [])):
        obj = image.with_suffix(f".coff{index}.obj")
        result.append({"source": source, "source_sha256": sha(repository_path(source)),
                       "object": obj.name, "object_sha256": sha(obj)})
    return result


def cil_inputs(unit: dict, image: Path) -> list[dict]:
    from workflow_manifest import repository_path
    result = []
    for index, entry in enumerate(unit.get("linked_cil_sources", [])):
        obj = image.with_suffix(f".cil{index}.obj")
        result.append({"source": entry["source"], "inline_mode": entry["inline_mode"],
                       "source_sha256": sha(repository_path(entry["source"])),
                       "object": obj.name, "object_sha256": sha(obj)})
    return result


def pe_data(pe, address: int, size: int) -> bytes:
    rva = address - pe.OPTIONAL_HEADER.ImageBase
    section = pe.get_section_by_rva(rva)
    if (size < 0 or section is None or section.Characteristics & 0x20000000
            or not section.VirtualAddress <= rva <= rva + size <= section.VirtualAddress + section.Misc_VirtualSize):
        raise ValueError("RTTI/vtable data escapes a nonexecutable PE section")
    data = pe.get_data(rva, size)
    if len(data) != size:
        raise ValueError("RTTI/vtable data is truncated")
    return data


def readonly_data(pe, address: int, size: int) -> bytes:
    data = pe_data(pe, address, size)
    if pe.get_section_by_rva(address - pe.OPTIONAL_HEADER.ImageBase).Characteristics & 0x80000000:
        raise ValueError("native vtable/COL must be read-only data")
    return data


def primary_type_name(pe, vtable: int) -> str:
    col, = struct.unpack("<I", readonly_data(pe, vtable - 4, 4))
    signature, offset, cd_offset, descriptor, hierarchy = struct.unpack("<5I", readonly_data(pe, col, 20))
    if signature or offset or cd_offset or not hierarchy:
        raise ValueError("native vtable needs a primary VC8 RTTI COL")
    section = pe.get_section_by_rva(descriptor + 8 - pe.OPTIONAL_HEADER.ImageBase)
    if section is None:
        raise ValueError("native RTTI type descriptor is unmapped")
    available = pe.OPTIONAL_HEADER.ImageBase + section.VirtualAddress + section.Misc_VirtualSize - descriptor - 8
    raw = pe_data(pe, descriptor + 8, min(256, available))
    if b"\0" not in raw:
        raise ValueError("native RTTI type name is unterminated")
    return raw.split(b"\0", 1)[0].decode("ascii")


def target_vtables(unit: dict) -> list[dict]:
    contracts = unit.get("link_vtables", [])
    if not contracts:
        return []
    c = comparator()
    c.verify_target()
    known = c.known_data_targets()
    pe = pefile.PE(str(c.TARGET))
    with (ROOT / "config/functions.csv").open(newline="") as stream:
        candidates = {int(row["address"], 0) for row in csv.DictReader(stream)}
    result = []
    for table in contracts:
        address, raw, addends, validation = known[table["target"]]
        entry_symbol, entry_text = table["entry"].split("=")
        entry = int(entry_text, 0)
        entries = [entry]
        extra = {}
        if "initializer" in table:
            init_symbol, init_text = table["initializer"].split("=")
            initializer = int(init_text, 0)
            entries.insert(0, initializer)
            extra = {"initializer_symbol": init_symbol, "initializer_target": initializer}
        if (len(raw) != 4 * len(entries) or addends != frozenset({0}) or validation != "address"
                or readonly_data(pe, address, len(raw)) != raw
                or primary_type_name(pe, address) != table["target_type_name"]
                or list(struct.unpack("<" + "I" * len(entries), readonly_data(pe, address, 4 * len(entries)))) != entries):
            raise ValueError("target resource vtable/entries/RTTI are not attested")
        for target in entries:
            section = pe.get_section_by_rva(target - pe.OPTIONAL_HEADER.ImageBase)
            if target not in candidates or section is None or not section.Characteristics & 0x20000000:
                raise ValueError("target vtable entry lacks an executable candidate")
        if extra:
            following, = struct.unpack("<I", readonly_data(pe, address + 8, 4))
            section = pe.get_section_by_rva(following - pe.OPTIONAL_HEADER.ImageBase)
            if section is not None and section.Characteristics & 0x20000000:
                raise ValueError("target resource vtable has an unsupported third function slot")
        result.append({"symbol": table["symbol"], "target_key": table["target"],
                       "target_address": address, "target_type_name": table["target_type_name"],
                       "entry_symbol": entry_symbol, "entry_target": entry, **extra})
    return result


def parse_map_symbols(text: str) -> dict[str, list[tuple[int, str]]]:
    result = {}
    for line in text.splitlines():
        match = MAP_SYMBOL.match(line)
        if match:
            result.setdefault(match[1], []).append((int(match[2], 16), match[3].strip()))
    return result


def source_vtables(pe, symbols: dict, functions: dict, contracts: list[dict], cil_owner: str) -> list[dict]:
    result = []
    for table in contracts:
        found = symbols.get(table["symbol"], [])
        if len(found) != 1 or found[0][1].split()[-1:] != [cil_owner]:
            raise ValueError("native vtable is not uniquely owned by the source CIL object")
        address = found[0][0]
        if address % 4:
            raise ValueError("native vtable is not dword-aligned")
        expected_types = {prefix + table["symbol"][4:-5] + "@@" for prefix in (".?AV", ".?AU")}
        if primary_type_name(pe, address) not in expected_types:
            raise ValueError("native vtable RTTI disagrees with its source class")
        names = [table["entry_symbol"]]
        if "initializer_symbol" in table:
            names.insert(0, table["initializer_symbol"])
        entries = list(struct.unpack("<" + "I" * len(names), readonly_data(pe, address, 4 * len(names))))
        for name, entry in zip(names, entries):
            owners = [owner for symbol, owner in functions.get(entry, []) if symbol == name]
            if len(owners) != 1 or owners[0].split()[-1:] != [cil_owner]:
                raise ValueError("native vtable entry disagrees with its source class")
            section = pe.get_section_by_rva(entry - pe.OPTIONAL_HEADER.ImageBase)
            if section is None or not section.Characteristics & 0x20000000:
                raise ValueError("native vtable entry is outside executable code")
        section = pe.get_section_by_rva(address - pe.OPTIONAL_HEADER.ImageBase)
        following_address = address + 4 * len(entries)
        if following_address + 4 <= pe.OPTIONAL_HEADER.ImageBase + section.VirtualAddress + section.Misc_VirtualSize:
            following, = struct.unpack("<I", pe_data(pe, following_address, 4))
            next_section = pe.get_section_by_rva(following - pe.OPTIONAL_HEADER.ImageBase)
            if next_section is not None and next_section.Characteristics & 0x20000000:
                # VC8 frame.obj can immediately follow a one-slot table with
                # its independently named exception-destruction function pointer.
                # This is a separate pinned CRT datum, never an extra class slot.
                adjacent = [(name, owner) for name, locations in symbols.items()
                            for at, owner in locations if at == following_address]
                if (adjacent != [("__pDestructExceptionObject", "libcmt:frame.obj")]
                        or functions.get(following) != [("___DestructExceptionObject", "libcmt:frame.obj")]):
                    raise ValueError("native vtable has an unsupported extra function slot")
                readonly_data(pe, following_address, 4)
                validate_body_relocations(pe, following_address, 4, [{"field_offset": 0}])
        extra = {"source_initializer": entries[0]} if len(entries) == 2 else {}
        result.append({**table, "source_address": address, "source_entry": entries[-1], **extra})
    if len({table["source_address"] for table in result}) != len(result):
        raise ValueError("native vtable mappings alias one source address")
    return result


def validate_body_relocations(pe, start: int, size: int, data_refs: list[dict]) -> None:
    expected = {start + ref["field_offset"] for ref in data_refs if "field_offset" in ref}
    found = set()
    for block in getattr(pe, "DIRECTORY_ENTRY_BASERELOC", []):
        for relocation in block.entries:
            address = pe.OPTIONAL_HEADER.ImageBase + relocation.rva
            if not relocation.type or max(start, address) >= min(start + size, address + 4):
                continue
            if relocation.type != 3 or address not in expected or address in found:
                raise ValueError("unsupported/duplicate linked base relocation")
            found.add(address)
    if found != expected:
        raise ValueError("typed internal fields need exact HIGHLOW relocation coverage")


def check_build_phase(phase: str, returncode: int, log: Path) -> None:
    output = log.read_text(errors="replace")
    # LNK's numeric suffix is part of the diagnostic token: a word boundary
    # immediately after "LNK" would miss ordinary warnings such as LNK4210.
    if returncode or re.search(r"\b(?:fatal\s+error|(?:error|warning)\s+LNK[0-9]*)\b", output, re.I):
        raise RuntimeError(f"LTCG {phase} failed; {log}:\n" + output[-4000:])


def build_linked(name: str, unit: dict) -> dict:
    from linked_lifecycle import layout_inputs, layout_specs
    from workflow_manifest import repository_path, unit_input_digest
    static = unit.get("link_runtime", "import") == "static"
    tools, hashes = pinned_tools(static)
    parsers = parser_versions()
    bindings = target_bindings(unit) + code_bindings(unit)
    sdk_imports = target_imports(unit, tools, generate=True)
    vtables = target_vtables(unit)
    source = repository_path(unit["source"])
    output = repository_path(unit["object"], output=True)
    output.parent.mkdir(parents=True, exist_ok=True)
    from linked_xiph_sdk import inputs as xiph_inputs
    xiph_archives = xiph_inputs(unit, output, generate=True)
    from linked_png_sdk import inputs as png_inputs
    png_archives = png_inputs(unit, output, generate=True)
    obj = output.with_suffix(".ltcg.obj")
    data_obj = output.with_suffix(".bindings.obj")
    map_path = output.with_suffix(".map")
    data_obj.write_bytes(absolute_data_object([b for b in bindings if b["validation"] != "code"]))
    stub_bindings = [b for b in bindings if b["validation"] == "code" and not b["in_link"]]
    stub_obj = output.with_suffix(".codestubs.obj")
    if stub_bindings:
        stub_obj.write_bytes(code_stub_object(stub_bindings))
    elif stub_obj.exists():
        stub_obj.unlink()
    environment = os.environ.copy()
    environment.update(WINEPREFIX=environment.get("TH105_WINEPREFIX", str(ROOT / ".tools/wine-msvc8")), WINEARCH="win32", WINEDEBUG="-all")
    # A unit's explicit command/header/library inputs define this profile.
    for variable in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH"):
        environment[variable] = ""

    def win(path: Path) -> str:
        return subprocess.run(["winepath", "-w", str(path)], cwd=ROOT, env=environment,
                              check=True, capture_output=True, text=True).stdout.strip()

    compile_command = ["wine", str(tools / "bin/cl.exe"), "/nologo", "/c", "/O2", "/GL",
                       "/GS" if unit["enable_gs"] else "/GS-", "/GR", "/EHsc", "/MT"]
    for directory in [ROOT / "src", tools / "include", tools / "PlatformSDK/Include"] + [repository_path(p) for p in unit.get("include_dirs", [])]:
        compile_command.append("/I" + win(directory))
    compile_flags = list(compile_command)
    compile_command.extend(["/Fo" + win(obj), win(source)])
    coff_objects, coff_commands = [], []
    for index, path in enumerate(unit.get("linked_coff_sources", [])):
        native_obj = output.with_suffix(f".coff{index}.obj")
        coff_objects.append(native_obj)
        coff_commands.append([p for p in compile_flags if p != "/GL"]
                             + ["/Fo" + win(native_obj), win(repository_path(path))])
    cil_objects, cil_commands = [], []
    for index, entry in enumerate(unit.get("linked_cil_sources", [])):
        cil_obj = output.with_suffix(f".cil{index}.obj")
        cil_objects.append(cil_obj)
        inline = {"default": [], "explicit": ["/Ob1"], "disabled": ["/Ob0"]}[entry["inline_mode"]]
        cil_commands.append(compile_flags + inline + ["/Fo" + win(cil_obj), win(repository_path(entry["source"]))])
    layout_commands = [[p for p in compile_flags if p != "/GL"]
                       + ["/Fo" + win(output.with_suffix(f".layout{i}.obj")), win(repository_path(o["layout_source"]))]
                       for i, o in enumerate(layout_specs(unit))]
    link_command = ["wine", str(tools / "bin/link.exe"), "/nologo", "/DLL", "/LTCG",
                    "/NODEFAULTLIB", "/OPT:NOICF", f"/BASE:0x{IMAGE_BASE:X}",
                    "/MAP:" + win(map_path), "/OUT:" + win(output)]
    link_command.append("/OPT:REF" if static else "/NOENTRY")
    link_command.extend("/EXPORT:" + f.get("export_name", f["symbol_base"])
                        for f in unit["functions"] if "private_from" not in f
                        and "private_global" not in f and "private_texture_global" not in f and "vtable_entry" not in f)
    link_command.extend("/EXPORT:" + symbol for symbol in unit.get("preserve_public_members", []))
    libraries = sorted({contract["library"] for contract in sdk_imports})
    libraries.extend(STATIC_LIBS if static else ("lib/msvcrt.lib", "lib/msvcprt.lib"))
    link_command.extend(win(p) for p in [*coff_objects, obj, data_obj, *([stub_obj] if stub_bindings else []),
                                        *(ROOT / a["path"] for a in xiph_archives + png_archives),
                                        *(tools / p for p in libraries),
                                        *cil_objects,
                                        ])
    # Each invocation is serial. /FORCE and unresolved references are forbidden.
    phases = [(f"coff{index}.compile", command) for index, command in enumerate(coff_commands)]
    phases += [(f"layout{index}.compile", command) for index, command in enumerate(layout_commands)]
    phases += [("compile", compile_command)]
    phases += [(f"cil{index}.compile", command) for index, command in enumerate(cil_commands)]
    for phase, command in phases + [("link", link_command)]:
        log = output.with_suffix("." + phase + ".log")
        with log.open("w") as stream:
            completed = subprocess.run(command, cwd=ROOT, env=environment, stdout=stream, stderr=subprocess.STDOUT)
        check_build_phase(phase, completed.returncode, log)
    input_digest, inputs = unit_input_digest(name, unit)
    metadata = {"schema": "th105-linked-pe-v1", "unit": name, "profile": PROFILE,
                "target_sha256": comparator().verify_target(), "input_digest": input_digest, "inputs": inputs,
                "image_sha256": sha(output), "map_sha256": sha(map_path), "source_sha256": sha(source),
                "ltcg_object_sha256": sha(obj), "bindings_object_sha256": sha(data_obj),
                "coff_inputs": coff_inputs(unit, output), "coff_compile_commands": coff_commands,
                "layout_inputs": layout_inputs(unit, output), "layout_compile_commands": layout_commands,
                "vtable_contracts": vtables,
                "sdk_imports": sdk_imports,
                "tools": hashes, "parsers": parsers, "bindings": bindings, "compile_command": compile_command,
                "link_command": link_command}
    if cil_objects:
        metadata.update(cil_inputs=cil_inputs(unit, output), cil_compile_commands=cil_commands)
    if xiph_archives:
        metadata["xiph_archives"] = xiph_archives
    if png_archives:
        metadata["png_archives"] = png_archives
    output.with_suffix(".link.json").write_text(json.dumps(metadata, indent=2) + "\n")
    return metadata


def parse_map(text: str) -> dict[int, list[tuple[str, str]]]:
    functions = {}
    for line in text.splitlines():
        match = MAP_FUNCTION.match(line)
        if match:
            functions.setdefault(int(match[2], 16), []).append((match[1], match[3].strip()))
    if not functions:
        raise ValueError("linker map has no function symbols")
    return functions


def is_branch(instruction) -> bool:
    # LOOP has only BRANCH_RELATIVE (not JUMP) in supported Capstone releases.
    return instruction.group(capstone.CS_GRP_JUMP) or instruction.mnemonic in {
        "loop", "loope", "loopne", "jcxz", "jecxz",
    }


def decode_closed_body(code: bytes, start: int, *, tail: bool = False,
                       external_exits: dict[int, int] | None = None,
                       alignment_sites: set[int] | None = None,
                       switches: dict | None = None, extra_entries: tuple[int, ...] = (),
                       inferred_alignment: set[int] | None = None) -> list:
    decoder = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    decoder.detail = True
    instructions = list(decoder.disasm(code, start))
    terminal = instructions[-1] if instructions else None
    tail_end = (tail and terminal is not None and terminal.size == 5 and terminal.bytes[0] == 0xe9
                and terminal.operands[0].type == capstone.x86.X86_OP_IMM
                and not start <= terminal.operands[0].imm < start + len(code))
    internal_join = (terminal is not None and terminal.id == capstone.x86.X86_INS_JMP
                     and len(terminal.operands) == 1
                     and terminal.operands[0].type == capstone.x86.X86_OP_IMM
                     and start <= terminal.operands[0].imm < start + len(code)
                     and any(i.mnemonic == "ret" for i in instructions))
    if (not instructions or sum(i.size for i in instructions) != len(code)
            or (terminal.mnemonic != "ret" and not tail_end and not internal_join)):
        raise ValueError("linked body does not close through a complete RET boundary")
    by_address = {i.address: i for i in instructions}
    switches = switches or {}
    for site, switch in switches.items():
        jump = by_address.get(site)
        if (jump is None or jump.mnemonic != "jmp" or len(jump.operands) != 1
                or jump.operands[0].type != capstone.x86.X86_OP_MEM
                or jump.operands[0].mem.base or not jump.operands[0].mem.index
                or jump.operands[0].mem.scale != 4 or jump.operands[0].mem.segment
                or (jump.operands[0].mem.disp & 0xffffffff) != switch["table"]
                or not switch["destinations"]):
            raise ValueError("qualified switch dispatch disagrees with its table")
        if "map" in switch:
            from linked_switch_payload import compact_selector
            selector = compact_selector(by_address.get(switch.get("load")), jump)
            if (selector.disp & 0xffffffff) != switch["map"]:
                raise ValueError("qualified compact selector disagrees with its byte map")
    external_exits = external_exits or {}
    for site, destination in external_exits.items():
        instruction = by_address.get(site)
        if (instruction is None or instruction.size != 5 or instruction.bytes[0] != 0xE9
                or instruction.operands[0].type != capstone.x86.X86_OP_IMM
                or instruction.operands[0].imm != destination
                or start <= destination < start + len(code)):
            raise ValueError("qualified linked error exit disagrees with its exact E9 edge")
    pending, reached = [start, *extra_entries], set()
    while pending:
        address = pending.pop()
        if address in reached:
            continue
        if address not in by_address:
            raise ValueError("linked CFG escapes or branches inside an instruction")
        instruction = by_address[address]
        reached.add(address)
        if instruction.group(capstone.CS_GRP_RET):
            continue
        if instruction.group(capstone.x86.X86_GRP_BRANCH_RELATIVE) and not (is_branch(instruction) or instruction.group(capstone.CS_GRP_CALL)):
            raise ValueError("unsupported linked relative control-flow instruction")
        if is_branch(instruction):
            if len(instruction.operands) != 1 or instruction.operands[0].type != capstone.x86.X86_OP_IMM:
                if instruction.address not in switches:
                    raise ValueError("linked indirect jumps are unsupported")
                pending.extend(switches[instruction.address]["destinations"])
                continue
            if instruction.address in external_exits or (tail_end and instruction.address == terminal.address):
                continue  # Its named destination must subsequently pass REL32 resolution.
            pending.append(instruction.operands[0].imm)
            if instruction.id == capstone.x86.X86_INS_JMP:
                continue
        if instruction.group(capstone.CS_GRP_INT) or instruction.mnemonic in {"int3", "hlt", "ud2"}:
            raise ValueError("linked trap/noreturn boundaries are unsupported")
        pending.append(address + instruction.size)
    gaps = set(by_address) - reached
    if inferred_alignment is not None:
        if alignment_sites or len(switches) != 2 or any("map" not in s for s in switches.values()):
            raise ValueError("inferred padding requires two qualified compact switches")
        alignment_sites = gaps
    else:
        alignment_sites = alignment_sites or set()
    if gaps != alignment_sites:
        raise ValueError("linked body has unaccounted unreachable bytes")
    compact = any("map" in switch for switch in switches.values())
    for site in alignment_sites:
        instruction = by_address[site]
        # Keep the original bytes, including any compound VC8 loop padding.
        operands = instruction.operands
        loop_lea = (instruction.id == capstone.x86.X86_INS_LEA and instruction.size in {3, 6}
                    and instruction.bytes[0] == 0x8d and instruction.disp_offset == 2
                    and instruction.disp_size == instruction.size - 2
                    and len(operands) == 2 and operands[0].type == capstone.x86.X86_OP_REG
                    and operands[1].type == capstone.x86.X86_OP_MEM
                    and operands[0].reg == operands[1].mem.base
                    and not (operands[1].mem.index or operands[1].mem.disp or operands[1].mem.segment))
        # VC8 pads ten bytes before a loop head as LEA ESP,[ESP+0] followed
        # by LEA ECX,[ECX+0]; the seven-byte ESP form may lead into another site.
        esp_lea = instruction.bytes.hex() == "8da42400000000"
        compound_nop = esp_lea or compact and instruction.bytes.hex() in {"90", "8bff"}
        if not (loop_lea or compound_nop):
            raise ValueError("declared alignment is not unreachable neutral VC8 loop padding")
        resume = site + instruction.size
        chained = resume in alignment_sites and (compact or esp_lea)
        if not chained and (resume % 16 or resume not in reached):
            raise ValueError("declared loop padding does not end at a reachable aligned instruction")
    if inferred_alignment is not None:
        inferred_alignment.update(alignment_sites)
    return instructions


def vptr_seed_stores(instructions, offset: int, value: int) -> list[tuple[int, int]]:
    """Trace a saved vtable register used only for subobject vptr stores."""
    x = capstone.x86
    start = instructions[0].address
    by_offset = {i.address - start: index for index, i in enumerate(instructions)}
    if (offset not in by_offset or instructions[-1].mnemonic != "ret"
            or instructions[-1].operands or any(i.group(capstone.CS_GRP_RET) for i in instructions[:-1])):
        raise ValueError("vptr seed needs a single RET0 exit")
    index = by_offset[offset]
    load = instructions[index]
    saved = {
        x.X86_REG_EBX: {x.X86_REG_EBX, x.X86_REG_BX, x.X86_REG_BL, x.X86_REG_BH},
        x.X86_REG_ESI: {x.X86_REG_ESI, x.X86_REG_SI},
        x.X86_REG_EDI: {x.X86_REG_EDI, x.X86_REG_DI},
        x.X86_REG_EBP: {x.X86_REG_EBP, x.X86_REG_BP},
    }
    if (load.mnemonic != "mov" or len(load.operands) != 2 or load.size != 5
            or load.operands[0].type != x.X86_OP_REG or load.operands[0].reg not in saved
            or load.operands[1].type != x.X86_OP_IMM or load.operands[1].imm != value):
        raise ValueError("vptr seed is not a dword immediate into a saved register")
    reg = load.operands[0].reg
    def stack_reg(i, mnemonic):
        return (i.mnemonic == mnemonic and i.operands[0].type == x.X86_OP_REG
                and i.operands[0].reg == reg)
    saves = [i.address for i in instructions[:index] if stack_reg(i, "push")]
    if len(saves) != 1:
        raise ValueError("vptr seed must preserve the incoming register")
    receiver, stores, restore = None, [], None
    for insn in instructions[index + 1:]:
        reads, writes = map(set, insn.regs_access())
        if stack_reg(insn, "pop") and restore is None:
            restore = insn.address
            continue
        if saved[reg] & writes or restore is not None and saved[reg] & reads:
            raise ValueError("vptr seed register is changed or used outside its lifetime")
        if not saved[reg] & reads:
            continue
        ops = insn.operands
        if (insn.mnemonic != "mov" or len(ops) != 2 or ops[0].type != x.X86_OP_MEM
                or ops[0].size != 4 or ops[0].mem.index or ops[0].mem.segment
                or ops[0].mem.base not in saved or ops[0].mem.base == reg
                or not 0 < ops[0].mem.disp <= 0x1000 or ops[0].mem.disp % 4
                or ops[1].type != x.X86_OP_REG or ops[1].reg != reg):
            raise ValueError("vptr seed is used outside a dword subobject store")
        if receiver is None:
            receiver = ops[0].mem.base
        if ops[0].mem.base != receiver:
            raise ValueError("vptr seed stores use different receivers")
        stores.append((insn.address - start, ops[0].mem.disp))
    if restore is None or not 2 <= len(stores) <= 8 or len({d for _, d in stores}) != len(stores):
        raise ValueError("vptr seed needs distinct bounded member stores and a restore")
    last = by_offset[stores[-1][0]]
    receiver_writes = [i for i in instructions[:last] if saved[receiver] & set(i.regs_access()[1])]
    if (len(receiver_writes) != 1 or receiver_writes[0].address >= load.address
            or receiver_writes[0].mnemonic != "mov" or receiver_writes[0].operands[0].reg != receiver
            or receiver_writes[0].operands[1].type != x.X86_OP_REG
            or receiver_writes[0].operands[1].reg != x.X86_REG_ECX):
        raise ValueError("vptr seed stores do not use the preserved member receiver")
    # A destructor can skip conditional deallocations, but not a save,
    # receiver definition, seed load, member store or register restore.
    mandatory = [*saves, receiver_writes[0].address, load.address, restore,
                 *(start + off for off, _ in stores)]
    for i in instructions:
        if not is_branch(i):
            continue
        op = i.operands[0]
        if (i.mnemonic == "jmp" or op.type != x.X86_OP_IMM or op.imm <= i.address
                or any(i.address < site < op.imm for site in mandatory)):
            raise ValueError("vptr seed branch skips a required lifetime instruction")
    return stores


def canonicalize(code: bytes, start: int, target: int, bindings: list[dict], resolve_call,
                 image_range: tuple[int, int], game_range: tuple[int, int],
                 vtables: list[dict] = (), *, internal_refs: list[dict] = (), tail: bool = False,
                 external_exits: dict[int, int] | None = None,
                 alignment_sites: set[int] | None = None,
                 switches: dict | None = None, extra_entries: tuple[int, ...] = (),
                 vptr_seed=None) -> tuple[bytes, list, list]:
    instructions = decode_closed_body(code, start, tail=tail, external_exits=external_exits,
                                      alignment_sites=alignment_sites, switches=switches,
                                      extra_entries=extra_entries)
    native_vtables = {table["source_address"]: table for table in vtables}
    seed_offset, seed_value, seed_stores = None, None, None
    if vptr_seed is not None:
        seed_offset, seed_value, seed_stores = vptr_seed
        if (seed_value not in native_vtables
                or vptr_seed_stores(instructions, seed_offset, seed_value) != seed_stores):
            raise ValueError("source vptr seed stores differ from the target")
    from linked_wave_callbacks import typed_push_allowed as wave_callback_push_allowed
    from linked_bitmap_callbacks import typed_push_allowed as bitmap_callback_push_allowed
    from linked_lifecycle import SCHEDULER_GLOBAL, SCHEDULER_THREAD, SCHEDULER_THREAD_HASH
    typed = {ref["source_address"]: ref for ref in internal_refs}
    if len(typed) != len(internal_refs) or set(typed) & set(native_vtables):
        raise ValueError("typed internal address roles overlap")
    permitted = {}
    widths = {}
    for binding in bindings:
        for addend in binding["addends"]:
            permitted.setdefault(binding["address"] + addend, []).append((binding["key"], addend))
            widths[binding["address"] + addend] = max(widths.get(binding["address"] + addend, 0), len(bytes.fromhex(binding["data_hex"])))
    replayed, references = [], []
    canonical = bytearray(code)
    tables = {site: ("switch_table", switch["table"]) for site, switch in (switches or {}).items()}
    tables.update({switch["load"]: ("switch_index_map", switch["map"])
                   for switch in (switches or {}).values() if "map" in switch})
    for instruction in instructions:
        offset = instruction.address - start
        if instruction.address in tables:
            kind, table = tables[instruction.address]
            field = offset + instruction.disp_offset
            rebased = target + table - start
            struct.pack_into("<I", canonical, field, rebased)
            references.append({"kind": kind, "offset": offset,
                "field_offset": field, "source_address": table, "address": rebased})
            continue
        control_immediate = False
        external_tail = ((tail and instruction is instructions[-1] and instruction.bytes[0] == 0xe9)
                         or instruction.address in (external_exits or {}))
        if ((instruction.group(capstone.CS_GRP_CALL) or external_tail)
                and instruction.operands[0].type == capstone.x86.X86_OP_IMM):
            if instruction.size != 5 or instruction.bytes[0] not in (0xE8, 0xE9):
                raise ValueError("linked external call must be ordinary E8 REL32")
            name, destination = resolve_call(instruction.operands[0].imm)
            displacement = destination - (target + offset + 5)
            if not -(2**31) <= displacement < 2**31:
                raise ValueError("linked REL32 displacement overflows")
            struct.pack_into("<i", canonical, offset + 1, displacement)
            replayed.append({"offset": offset + 1, "symbol": name, "target": destination})
            control_immediate = True
        if is_branch(instruction):
            control_immediate = True  # Internal CFG edges are preserved byte-for-byte.
        for operand in instruction.operands:
            value = None
            if operand.type == capstone.x86.X86_OP_MEM and operand.mem.base == 0 and operand.mem.index == 0:
                if operand.mem.segment in {capstone.x86.X86_REG_FS, capstone.x86.X86_REG_GS}:
                    continue
                value = operand.mem.disp & 0xffffffff
                if value not in permitted and value not in typed:
                    raise ValueError(f"unattested linked absolute memory reference {value:#x}")
                if value in permitted and operand.size > widths[value]:
                    raise ValueError("linked absolute read/write exceeds its attested bytes")
            elif operand.type == capstone.x86.X86_OP_IMM and not control_immediate:
                value = operand.imm & 0xffffffff
                if value in native_vtables:
                    destination = instruction.operands[0]
                    if (offset, value) != (seed_offset, seed_value) and (
                            instruction.id != capstone.x86.X86_INS_MOV or len(instruction.operands) != 2
                            or destination.type != capstone.x86.X86_OP_MEM or destination.size != 4
                            or (not destination.mem.base and (destination.mem.disp & 0xffffffff) not in typed)
                            or (not destination.mem.base and typed[destination.mem.disp & 0xffffffff]["kind"] != "object")
                            or destination.mem.index
                            or destination.mem.segment in {capstone.x86.X86_REG_FS, capstone.x86.X86_REG_GS}
                            or instruction.imm_size != 4
                            or not 0 < instruction.imm_offset <= instruction.size - 4):
                        raise ValueError("native vtable address is not a supported dword member vptr store")
                    table = native_vtables[value]
                    field = offset + instruction.imm_offset
                    struct.pack_into("<I", canonical, field, table["target_address"])
                    references.append({"kind": "vptr", "offset": offset, "field_offset": field,
                        "source_address": value, "address": table["target_address"],
                        "symbol": table["symbol"], "target_key": table["target_key"]})
                    continue
                if image_range[0] <= value < image_range[1] and value not in typed:
                    raise ValueError("unresolved internal linked address/literal")
                if game_range[0] <= value < game_range[1] and value not in permitted:
                    raise ValueError(f"unattested linked game address {value:#x}")
            if value in typed:
                ref = typed[value]
                memory = operand.type == capstone.x86.X86_OP_MEM
                if memory:
                    allowed = ref["kind"] in {"object", "runtime"} and operand.size <= ref["size"]
                    if ref["kind"] in {"literal", "callback_slot"}:
                        allowed = (operand.size <= ref["size"] and instruction.mnemonic in {"mov", "movzx", "movsx"}
                                   and (ref["kind"] != "callback_slot" or operand.size == 4 and instruction.mnemonic == "mov")
                                   and len(instruction.operands) == 2
                                   and instruction.operands[0].type == capstone.x86.X86_OP_REG
                                   and instruction.operands[1].type == capstone.x86.X86_OP_MEM)
                    if ref["kind"] == "number":
                        from linked_numeric_literals import READS
                        allowed = (operand.size == ref["size"] and instruction.mnemonic in READS
                                   and len(instruction.operands) == 1)
                    field, width = instruction.disp_offset, instruction.disp_size
                else:
                    allowed = ((ref["kind"] == "object" and instruction.mnemonic in {"mov", "push"})
                               or (ref["kind"] == "object" and ref.get("symbol") == SCHEDULER_GLOBAL
                                   and ref.get("addend") == 0x2C and instruction.mnemonic == "cmp"
                                   and instruction.operands[0].type == capstone.x86.X86_OP_REG)
                               or (ref["kind"] == "scheduler_thread_callback" and instruction.mnemonic == "push"
                                   and instruction.address == ref.get("source_site")
                                   and ref.get("symbol") == SCHEDULER_THREAD and ref.get("address") == 0x419100
                                   and ref.get("size") == 591 and ref.get("callback_exact") is True
                                   and ref.get("canonical_sha256") == ref.get("target_sha256") == SCHEDULER_THREAD_HASH)
                               or (ref["kind"] == "literal" and ref.get("allow_pointer_push") is True
                                   and instruction.mnemonic == "push"
                                   and ref.get("read_offset") == 0
                                   and ref.get("size") == ref.get("literal_size")
                                   and type(ref.get("literal_size")) is int and ref["literal_size"] > 0)
                               or (ref["kind"] == "png_read_callback" and instruction.mnemonic == "push"
                                   and ref.get("callback_exact") is True
                                   and ref.get("address") == 0x0041A8E0 and ref.get("size") == 33
                                   and re.fullmatch(r"[0-9a-f]{64}", str(ref.get("canonical_sha256", "")))
                                   and ref.get("canonical_sha256") == ref.get("target_sha256"))
                               or (ref["kind"] == "wave_lifetime_callback"
                                   and instruction.mnemonic == "push"
                                   and wave_callback_push_allowed(ref))
                               or (ref["kind"] == "bitmap_array_callback"
                                   and instruction.mnemonic == "push"
                                   and bitmap_callback_push_allowed(ref))
                               or (ref["kind"] == "eh_handler" and instruction.mnemonic == "push")
                               or (ref["kind"] == "code_address" and (instruction.mnemonic == "push" or (
                                   instruction.mnemonic == "mov"
                                   and instruction.operands[0].type == capstone.x86.X86_OP_REG)))
                               or (ref["kind"] in {"eh_info", "eh_resume"} and instruction.mnemonic == "mov"
                                   and instruction.operands[0].type == capstone.x86.X86_OP_REG
                                   and instruction.operands[0].reg == capstone.x86.X86_REG_EAX))
                    field, width = instruction.imm_offset, instruction.imm_size
                if not allowed or width != 4 or not 0 < field <= instruction.size - 4:
                    raise ValueError("internal address is used outside its typed operand role")
                field += offset
                struct.pack_into("<I", canonical, field, ref["address"])
                references.append({**ref, "offset": offset, "field_offset": field})
                continue
            if value in permitted:
                references.append({"offset": offset, "address": value, "bindings": permitted[value]})
    return bytes(canonical), replayed, references


def resolve_linked_call(destination: int, pe, functions: dict, imports: dict, targets: dict,
                        sdk_imports: list[dict] | None = None) -> tuple[str, int]:
    if not IMAGE_BASE <= destination < IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage:
        raise ValueError("linked call escapes its image without a named linker identity")
    thunk = pe.get_data(destination - IMAGE_BASE, 6) if IMAGE_BASE <= destination < IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage else b""
    if thunk[:2] == b"\xff\x25" and len(thunk) == 6:
        dll, imported = imports.get(struct.unpack_from("<I", thunk, 2)[0], (None, None))
        if dll not in RUNTIME_DLLS:
            contracts = [contract for contract in sdk_imports or []
                         if (dll, imported) == (contract["dll"], contract.get("name", contract.get("ordinal")))
                         and targets.get(contract["symbol"]) == contract["target"]]
            if len(contracts) != 1:
                raise ValueError("external linked call has no attested pinned SDK import contract")
            contract = contracts[0]
            if functions.get(destination) != [(contract["symbol"], contract.get("map_owner", "WS2_32:WS2_32.dll"))]:
                raise ValueError("SDK thunk map symbol/library identity disagrees")
            return contract["symbol"], contract["target"]
        if not isinstance(imported, str) or not imported:
            raise ValueError("external linked call is not a named pinned VC8 runtime import")
        symbol = imported if imported.startswith("?") else "_" + imported
        if symbol not in targets:
            raise ValueError("unmapped linked runtime call: " + symbol)
        return symbol, targets[symbol]
    mapped = {(symbol, targets[symbol]) for symbol, _ in functions.get(destination, []) if symbol in targets}
    if len({address for _, address in mapped}) != 1:
        raise ValueError(f"unmapped/ambiguous linked function call {destination:#x}")
    return sorted(mapped)[0]


def source_function_start(function: dict, functions: dict, exports: dict, cil_owner: str,
                          vtables: list[dict] = ()) -> int:
    symbol = function["symbol_base"]
    found = [(address, owner) for address, aliases in functions.items()
             for name, owner in aliases if name == symbol]
    if len(found) != 1 or found[0][1].split()[-1:] != [cil_owner]:
        raise ValueError("linked function is not uniquely owned by the configured source CIL object")
    start = found[0][0]
    if "vtable_entry" in function:
        witnesses = [table for table in vtables
                     if table.get("symbol") == function["vtable_entry"]
                     and table.get("entry_symbol") == symbol
                     and table.get("entry_target") == int(function["address"], 0)]
        if (len(witnesses) != 1 or witnesses[0].get("source_entry") != start
                or start in exports.values() or any(key in function
                    for key in ("export_name", "private_from", "private_global"))):
            raise ValueError("linked destructor has no unique unexported native vtable entry")
        # VC8 can give its scalar/vector deleting wrappers the same code.
        # This admits only that compiler alias for this exact class, never
        # unrelated entry aliases or a new calling convention.
        allowed = {symbol, symbol.replace("??_G", "??_E", 1)}
        names = [name for name, _ in functions[start]]
        if len(names) != len(set(names)) or not set(names) <= allowed:
            raise ValueError("linked vtable destructor has unrelated/duplicate aliases")
        for _, owner in functions[start]:
            if (owner.split()[-1:] != [cil_owner]
                    and owner.split()[-4:] != ["CIL", "library:", "CIL", "module"]):
                raise ValueError("linked vtable destructor alias is outside its CIL context")
    elif "private_from" in function or "private_global" in function or "private_texture_global" in function:
        if len(functions[start]) != 1 or start in exports.values():
            raise ValueError("private linked function has an aliased or exported entry")
    elif exports.get(function.get("export_name", symbol)) != start:
        raise ValueError("linked export/map identity disagrees")
    return start


def linked_body(pe, functions: dict, start: int) -> bytes:
    section = pe.get_section_by_rva(start - IMAGE_BASE)
    if section is None or not section.Characteristics & 0x20000000 or section.Name.rstrip(b"\0") != b".text":
        raise ValueError("linked function is outside executable .text")
    section_end = IMAGE_BASE + section.VirtualAddress + section.Misc_VirtualSize
    end = min([address for address in functions if start < address < section_end] + [section_end])
    raw = pe.get_data(start - IMAGE_BASE, end - start)
    if len(raw) != end - start:
        raise ValueError("linked section is truncated")
    return raw.rstrip(b"\xcc")  # Padding is outside the independently decoded RET boundary.


def validate_private_path_contract(contract: dict, function: dict) -> None:
    """An explicit private call path augments, rather than replaces, its export root."""
    address = lambda value: isinstance(value, str) and re.fullmatch(r"0x[0-9A-Fa-f]{8}", value)

    def source_path(path):
        return (isinstance(path, str) and path.startswith("src/") and path.endswith(".cpp")
                and ".." not in Path(path).parts)

    source = contract.get("source_file")
    via = contract.get("via")
    cross_cil = "leaf_source" in contract
    keys = {"caller", "site", "source_file", "via"} | ({"leaf_source"} if cross_cil else set())
    if (set(contract) != keys or not address(contract.get("caller"))
            or not address(contract.get("site")) or not source_path(source)
            or not isinstance(via, list)
            or not (0 if cross_cil or function.get("private_static_leaf") is True else 1) <= len(via) <= 4):
        raise ValueError("private path needs an explicit source file and bounded callers")
    member = re.compile(r"\?[A-Za-z_]\w*(?:@[A-Za-z_]\w*)+@@QAE.+Z")
    if cross_cil:
        symbol = function["symbol_base"]
        valid_path = (len(via) == 1 and member.fullmatch(symbol)) or (
            not via and re.fullmatch(r"\?\?D\?\$_Deque_const_iterator@.+@std@@QBE.+Z", symbol))
        if (not valid_path or not source_path(contract["leaf_source"])
                or contract["leaf_source"] == source
                or any(key in function for key in ("private_static_leaf", "eh_cleanup", "alignment_sites",
                           "error_tails", "switch_payload"))):
            raise ValueError("cross-CIL private path needs a separate member leaf or direct SDK dereference")
    addresses, symbols = {int(contract["caller"], 0), int(function["address"], 0)}, {function["symbol_base"]}
    if len(addresses) != 2:
        raise ValueError("private path cannot witness itself")
    for node in via:
        keys = {"address", "symbol_base"} | ({"sites", "source_file"} if cross_cil else {"site"})
        if (not isinstance(node, dict) or set(node) != keys or not address(node.get("address"))
                or not isinstance(node.get("symbol_base"), str) or not SYMBOL.fullmatch(node["symbol_base"])
                or int(node["address"], 0) in addresses or node["symbol_base"] in symbols):
            raise ValueError("private path has a malformed, duplicate or cyclic caller")
        if cross_cil:
            sites = node["sites"]
            if (not member.fullmatch(node["symbol_base"]) or not source_path(node["source_file"])
                    or not isinstance(sites, list) or not 1 <= len(sites) <= 4
                    or any(not address(site) for site in sites)
                    or [int(site, 0) for site in sites] != sorted({int(site, 0) for site in sites})):
                raise ValueError("cross-CIL member caller needs distinct ordered E8 sites and reviewed source")
        elif not address(node["site"]):
            raise ValueError("private static caller site is malformed")
        addresses.add(int(node["address"], 0)); symbols.add(node["symbol_base"])


def caller_data_witness(pe, instructions: list, functions: dict, bindings: list[dict],
                        game_range: tuple[int, int], switches=None) -> list[dict]:
    """Observe source caller address fields without canonicalizing or accepting that caller."""
    permitted = {}
    for binding in bindings:
        for addend in binding["addends"]:
            address = binding["address"] + addend
            permitted[address] = max(permitted.get(address, 0), len(bytes.fromhex(binding["data_hex"])))
    start = instructions[0].address
    refs = []
    for instruction in instructions:
        if instruction.address in (switches or {}):
            offset = instruction.address - start
            refs.append({"offset": offset, "field_offset": offset + instruction.disp_offset,
                         "source_address": switches[instruction.address]["table"], "kind": "switch_table"})
            continue
        control = instruction.group(capstone.CS_GRP_CALL) or is_branch(instruction)
        for operand in instruction.operands:
            memory = operand.type == capstone.x86.X86_OP_MEM
            if memory:
                if operand.mem.base or operand.mem.index or operand.mem.segment in {
                        capstone.x86.X86_REG_FS, capstone.x86.X86_REG_GS}:
                    continue
                value, field, width = operand.mem.disp & 0xffffffff, instruction.disp_offset, instruction.disp_size
            elif operand.type == capstone.x86.X86_OP_IMM and not control:
                value, field, width = operand.imm & 0xffffffff, instruction.imm_offset, instruction.imm_size
            else:
                continue
            if value in permitted:
                if memory and operand.size > permitted[value]:
                    raise ValueError("caller access exceeds its attested binding")
                refs.append({"offset": instruction.address - start, "address": value, "kind": "binding"})
                continue
            section = pe.get_section_by_rva(value - IMAGE_BASE)
            if section is None:
                if memory or game_range[0] <= value < game_range[1]:
                    raise ValueError("caller has an unattested external address operand")
                continue
            extent = operand.size if memory else 1
            if (width != 4 or not 0 < field <= instruction.size - 4
                    or value + extent > IMAGE_BASE + section.VirtualAddress + section.Misc_VirtualSize
                    or not section.Characteristics & 0x40000000
                    or (memory and section.Characteristics & 0x20000000)
                    or (not memory and section.Characteristics & 0x20000000 and value not in functions)):
                raise ValueError("caller address operand has no complete mapped data/function role")
            refs.append({"offset": instruction.address - start,
                "field_offset": instruction.address - start + field, "source_address": value,
                "kind": "source_only", "section": section.Name.rstrip(b"\0").decode("ascii")})
    validate_body_relocations(pe, start, sum(i.size for i in instructions), refs)
    return refs


def private_path_witness(function: dict, unit: dict, pe, functions: dict, exports: dict,
                         cil_owner: str, ledger: dict, read_target, map_text: str,
                         bindings: list[dict], game_range: tuple[int, int],
                         cil_objects: dict[str, str] | None = None) -> dict:
    from workflow_manifest import source_dependencies, repository_path
    contract = function["private_from"]
    validate_private_path_contract(contract, function)
    leaf_source = contract.get("leaf_source")
    if leaf_source and contract["source_file"] != unit["source"]:
        raise ValueError("cross-CIL private path must root in the main CIL source")
    primary = source_dependencies({"source": unit["source"], "include_dirs": unit.get("include_dirs", [])}
                                  if leaf_source else unit)
    source_file = repository_path(contract["source_file"])
    if source_file not in primary:
        raise ValueError("private path source is not an actual quoted-include dependency")
    roots = [f for f in unit["functions"] if f["address"] == contract["caller"]]
    if len(roots) != 1 or any(key in roots[0] for key in ("private_from", "private_global", "vtable_entry")):
        raise ValueError("private path has no distinct configured exported root")
    nodes = [dict(roots[0], site=contract["site"]), *contract["via"], function]
    starts = [source_function_start(roots[0], functions, exports, cil_owner)]
    if not leaf_source:
        marker = re.search(r"^\s*Static symbols\s*$", map_text, re.M)
        if marker is None:
            raise ValueError("private path needs the actual linker static-symbol table")
        statics = parse_map(map_text[marker.end():])

    def static_start(node):
        hits = [(a, aliases) for a, aliases in functions.items()
                if any(name == node["symbol_base"] for name, _ in aliases)]
        expected = [(node["symbol_base"], "CIL library: CIL module")]
        # An unexported namespace-scope function is as free of a forced ABI as a
        # file-static one; the map lists it with the publics of the LTCG object.
        public = [(node["symbol_base"], cil_owner)]
        if node.get("private_unexported_global") is True:
            if len(hits) != 1 or hits[0][1] != public or hits[0][0] in exports.values() or hits[0][0] in statics:
                raise ValueError("private path node is not a unique unexported CIL global symbol")
            return hits[0][0]
        if (len(hits) != 1 or hits[0][1] != expected or hits[0][0] in exports.values()
                or statics.get(hits[0][0]) != expected):
            raise ValueError("private path node is not a unique unexported CIL static symbol")
        return hits[0][0]
    leaf = None
    if leaf_source:
        if contract["via"]:
            node = contract["via"][0]
            if repository_path(node["source_file"]) not in primary:
                raise ValueError("private member caller is not in the main CIL source closure")
            starts.append(source_function_start(dict(node, private_from={}), functions, exports, cil_owner))
        leaf_owner = (cil_objects or {}).get(leaf_source)
        row = ledger.get(function["address"], {})
        # A direct SDK leaf is classified as compiler-owned rather than authored.
        statuses = {"implemented", "matching"} if contract["via"] else {"identified"}
        if (not leaf_owner or leaf_owner == cil_owner or row.get("source_file") != leaf_source
                or row.get("status") not in statuses):
            raise ValueError("cross-CIL leaf lacks reviewed source and an attested module owner")
        starts.append(source_function_start(function, functions, exports, leaf_owner))
        leaf = {"source_va": f"0x{starts[-1]:08X}", "source_file": leaf_source,
                "map_owner": leaf_owner, "symbol": function["symbol_base"]}
    else:
        starts.extend(static_start(node) for node in contract["via"])
    if function.get("private_static_leaf") is True:
        row = ledger.get(function["address"], {})
        own_file = (function.get("private_unexported_global") is True and isinstance(row.get("source_file"), str)
                    and row["source_file"].startswith("src/")
                    and repository_path(row["source_file"]) in primary)
        if (row.get("status") not in {"implemented", "matching"}
                or (row.get("source_file") != contract["source_file"] and not own_file)):
            raise ValueError("private static leaf has no reviewed source in its included TU")
        starts.append(static_start(function))
        leaf = {"symbol": function["symbol_base"], "source_va": f"0x{starts[-1]:08X}",
                "map_owner": "CIL library: CIL module"}
    elif not leaf_source:
        starts.append(source_function_start(function, functions, exports, cil_owner))
    edges = []
    for index, node in enumerate(nodes[:-1]):
        row = ledger.get(node["address"], {})
        caller_source = node.get("source_file", contract["source_file"])
        if row.get("status") not in {"implemented", "matching"} or row.get("source_file") != caller_source:
            raise ValueError("private path caller has no reviewed source in its included TU")
        source = linked_body(pe, functions, starts[index])
        source_rows = decode_closed_body(source, starts[index])
        data = caller_data_witness(pe, source_rows, functions, bindings, game_range)
        target = read_target(int(node["address"], 0), int(row["size"], 0))
        target_rows = decode_closed_body(target, int(node["address"], 0))
        def calls(rows, destination):
            return [i.address for i in rows if i.size == 5 and i.bytes[0] == 0xe8
                    and i.operands[0].imm == destination]
        source_calls = calls(source_rows, starts[index + 1])
        sites = node["sites"] if "sites" in node else [node["site"]]
        if (len(source_calls) != len(sites)
                or calls(target_rows, int(nodes[index + 1]["address"], 0)) != [int(site, 0) for site in sites]):
            raise ValueError("private path needs all declared reachable E8 sites in both complete callers")
        if index == 0:
            mapping = nodes[1]["symbol_base"] + "=" + nodes[1]["address"]
            if node.get("rel32_targets", []).count(mapping) != 1:
                raise ValueError("private path exported root does not map its actual callee")
        calls_witness = ({"target_sites": sites, "source_sites": [f"0x{call:08X}" for call in source_calls]}
                         if "sites" in node else
                         {"target_site": sites[0], "source_site": f"0x{source_calls[0]:08X}"})
        edges.append({"caller": node["address"], "callee": nodes[index + 1]["address"],
            "source_caller_symbol": node["symbol_base"], "source_caller_va": f"0x{starts[index]:08X}",
            "source_caller_sha256": hashlib.sha256(source).hexdigest(),
            "target_caller_sha256": hashlib.sha256(target).hexdigest(),
            "source_only_address_fields": data, **calls_witness})
    return {"source_file": contract["source_file"], "edges": edges,
            **({"cross_cil_leaf" if leaf_source else "static_leaf": leaf} if leaf else {}),
            "scope": "complete normal caller CFG and source address-role/relocation witnesses only; no caller byte or EH equality"}


def supports_exact_parent(contract: dict, parent: dict, functions: list[dict]) -> bool:
    # Replay at most two exact-caller edges. Only single direct call sites,
    # or an existing cleanup witness, may extend an exact caller edge.
    if "via" in parent:
        return False
    if "through_exact_caller" not in parent:
        return True
    direct = {"caller", "site", "through_exact_caller"}
    if not (set(contract) == set(parent) == direct
            or "cleanup" in contract and "cleanup" not in parent):
        return False
    ancestors = [f.get("private_from", {}) for f in functions if f.get("address") == parent.get("caller")]
    return len(ancestors) == 1 and not {"via", "through_exact_caller"}.intersection(ancestors[0])


def private_direct_sites(contract: dict) -> list[str]:
    """Explicit direct edges; three sites require complete caller equality."""
    address = lambda value: isinstance(value, str) and re.fullmatch(r"0x[0-9A-Fa-f]{8}", value)
    if not isinstance(contract, dict) or not address(contract.get("caller")):
        raise ValueError("private caller address is malformed")
    if (set(contract) == {"caller", "site", "cleanup", "through_exact_caller"}
            and contract["through_exact_caller"] is True and address(contract["site"])
            and type(contract["cleanup"]) is int and 0 <= contract["cleanup"] < 64):
        return [contract["site"]]
    if (set(contract) == {"caller", "site", "through_exact_caller"}
            and contract["through_exact_caller"] is True and address(contract["site"])):
        return [contract["site"]]
    if set(contract) == {"caller", "site"} and address(contract["site"]):
        return [contract["site"]]
    if (set(contract) == {"caller", "site", "tail"} and contract["tail"] is True
            and address(contract["site"])):
        return [contract["site"]]
    if (set(contract) == {"caller", "site", "relocation_free_member"}
            and contract["relocation_free_member"] is True and address(contract["site"])):
        return [contract["site"]]
    if (set(contract) == {"caller", "site", "source_only_caller"}
            and contract["source_only_caller"] is True and address(contract["site"])):
        return [contract["site"]]
    sites = contract.get("sites")
    exact_sites = (set(contract) == {"caller", "sites", "through_exact_caller"}
                   and contract["through_exact_caller"] is True)
    if ((not exact_sites and set(contract) != {"caller", "sites"}) or not isinstance(sites, list)
            or len(sites) not in ((2, 3) if exact_sites else (1, 2)) or any(not address(site) for site in sites)
            or [int(site, 0) for site in sites] != sorted({int(site, 0) for site in sites})):
        raise ValueError("private multi-site witness needs every distinct ordered call site")
    return sites


def private_caller_witness(function: dict, unit: dict, pe, functions: dict, exports: dict,
                           cil_owner: str, ledger: dict, read_target, *, map_text: str = "",
                           bindings: list[dict] = (), game_range: tuple[int, int] = (0, 0),
                           internal_refs: list[dict] = (), exact_caller_replay: dict | None = None,
                           global_lifecycle_witnesses: dict | None = None,
                           cil_objects: dict[str, str] | None = None) -> dict:
    contract = function["private_from"]
    if "stdcall_graph" in contract:
        from linked_stdcall_graph import observe as observe_stdcall_graph
        return observe_stdcall_graph(sys.modules[__name__], function, unit, pe,
            functions, exports, cil_owner, ledger, read_target, exact_caller_replay,
            bindings, game_range)
    member_leaf = contract.get("relocation_free_member") is True
    if "relocation_free_member" in contract:
        from linked_member_leaf import validate as validate_member_leaf
        validate_member_leaf(contract, function, unit)
    if "cleanup" in contract:
        from linked_cleanup_caller import validate as validate_cleanup_caller
        validate_cleanup_caller(contract, function, unit)
    if "via" in contract:
        return private_path_witness(function, unit, pe, functions, exports, cil_owner,
                                    ledger, read_target, map_text, bindings, game_range, cil_objects)
    callers = [f for f in unit["functions"] if f["address"] == contract["caller"]]
    through_exact = contract.get("through_exact_caller") is True
    bitmap_parent = len(callers) == 1 and private_dds_parent(function, callers[0])
    if len(callers) != 1 or ("private_from" in callers[0] and not through_exact and not bitmap_parent):
        raise ValueError("private linked witness has no configured exported caller")
    caller = callers[0]
    bitmap_anchor = None
    if bitmap_parent:
        bitmap_anchor = private_caller_witness(caller, unit, pe, functions, exports, cil_owner,
            ledger, read_target, bindings=bindings, game_range=game_range,
            exact_caller_replay=exact_caller_replay)
    global_parent = "private_global" in caller
    if global_parent:
        from linked_global_caller import validate as validate_global_caller
        validate_global_caller(function, caller, unit)
    caller_row = ledger[contract["caller"]]
    caller_in_source = caller_row["source_file"] == unit["source"]
    if not caller_in_source and caller_row["source_file"]:
        from workflow_manifest import repository_path, source_dependencies
        try:
            caller_in_source = repository_path(caller_row["source_file"]) in source_dependencies(unit)
        except OSError as exc:
            raise ValueError("private linked witness cannot read its source closure") from exc
    tail = contract.get("tail") is True
    statuses = {"implemented", "matching", "identified"} if tail else {"implemented", "matching"}
    if caller_row["status"] not in statuses or not caller_in_source:
        raise ValueError("private linked witness caller must have reviewed source in this TU")
    if tail:
        from linked_lifecycle import private_entry
        start = private_entry(functions, exports, function["symbol_base"], cil_owner, compiler=True)
        if functions[start][0][1] == "CIL library: CIL module":
            marker = re.search(r"^\s*Static symbols\s*$", map_text, re.M)
            if marker is None or parse_map(map_text[marker.end():]).get(start) != functions[start]:
                raise ValueError("private tail destination must be the actual linker static symbol")
    else:
        start = source_function_start(function, functions, exports, cil_owner)
    if through_exact and caller.get("private_from", {}).get("tail") is True:
        # A tail-forwarded parent may only exist in the linker's static map.
        anchor = private_caller_witness(caller, unit, pe, functions, exports, cil_owner,
                                        ledger, read_target, map_text=map_text)
        parent = int(anchor["source_callee_va"], 0)
    else:
        parent = source_function_start(caller, functions, exports, cil_owner)
    source = linked_body(pe, functions, parent)
    target_parent, target_start = int(caller["address"], 0), int(function["address"], 0)
    target_size = int(caller_row["size"], 0)
    target = read_target(target_parent, target_size)
    if tail:
        target_site, = (int(site, 0) for site in private_direct_sites(contract))
        source_body = decode_closed_body(source, parent, tail=True)
        source_end = source_body[-1]
        target_end = decode_closed_body(target, target_parent, tail=True)[-1]
        expected = f"{function['symbol_base']}={function['address']}"
        # Every byte of the forwarding body other than the resolved REL32
        # must match, including the terminal opcode and its exact position.
        if (caller.get("rel32_targets") != [expected] or source_end.bytes[0] != 0xe9
                or target_end.bytes[0] != 0xe9 or source_end.operands[0].imm != start
                or target_end.operands[0].imm != target_start or target_end.address != target_site
                or len(source) != target_size or source[:-4] != target[:-4]
                or any(is_branch(i) or i.group(capstone.CS_GRP_CALL) or i.group(capstone.CS_GRP_RET)
                       for i in source_body[:-1])):
            raise ValueError("private tail edge requires a complete exact direct forwarding body")
        validate_body_relocations(pe, parent, len(source), [])
        return {"caller": caller["address"], "tail": True,
                "source_callee_va": f"0x{start:08X}",
                "target_site": f"0x{target_site:08X}", "source_site": f"0x{source_end.address:08X}",
                "source_caller_symbol": caller["symbol_base"], "source_caller_va": f"0x{parent:08X}",
                "source_caller_sha256": hashlib.sha256(source).hexdigest(),
                "target_caller_sha256": hashlib.sha256(target).hexdigest()}
    source_switches = target_switches = None
    parent_padding = caller.get("alignment_sites", []) if through_exact else []
    target_padding = {int(site, 0) for site in parent_padding}
    source_padding = {parent + site - target_parent for site in target_padding}
    if "switch_payload" in caller and (through_exact or contract.get("source_only_caller") is True):
        from linked_switch_payload import envelope
        game = pefile.PE(str(comparator().TARGET), fast_load=True)
        source_table, target_table, native_payload = envelope(sys.modules[__name__], caller, pe, game,
            source, parent, target_parent, target_size, read_target, caller_only=not through_exact)
        if through_exact:
            switch_report = (exact_caller_replay or {}).get("validated_switch_payload", {})
            payload_hash = hashlib.sha256(native_payload).hexdigest()
            if (switch_report.get("result") != "exact"
                    or switch_report.get("target_payload_sha256") != payload_hash
                    or switch_report.get("canonical_payload_sha256") != payload_hash
                    or switch_report.get("source_payload_size") != len(source)):
                raise ValueError("private child requires its caller's complete exact switch payload")
        source_switches, target_switches = source_table["switches"], target_table["switches"]
        source_padding, target_padding = source_table["alignment_sites"], target_table["alignment_sites"]
        source = source[:source_table["code_size"]]
    source_instructions = decode_closed_body(source, parent, switches=source_switches,
                                             alignment_sites=source_padding)
    eh_caller = "caller_eh" in contract
    if eh_caller:
        from linked_caller_eh import validate as validate_caller_eh
        validate_caller_eh(contract, unit)
    sites = [contract["site"]] if eh_caller else private_direct_sites(contract)
    data = (caller_data_witness(pe, source_instructions, functions, bindings, game_range,
                                switches=source_switches)
            if ("sites" in contract and not through_exact) or contract.get("source_only_caller") is True
            or member_leaf else [])
    if "sites" not in contract and not eh_caller and not through_exact and not contract.get("source_only_caller") and not member_leaf:
        validate_body_relocations(pe, parent, len(source), [])
    source_calls = [i.address for i in source_instructions
                    if i.size == 5 and i.bytes[0] == 0xe8 and i.operands[0].imm == start]
    global_evidence = None
    if through_exact:
        report = exact_caller_replay or {}
        if (caller_row["status"] != "matching"
                or report.get("result") != "exact" or report.get("address") != caller["address"]
                or report.get("linked_function_va") != f"0x{parent:08X}"
                or report.get("source_body_sha256") != hashlib.sha256(source).hexdigest()
                or report.get("target_sha256") != hashlib.sha256(target).hexdigest()
                or report.get("object_compared_sha256") != report.get("target_sha256")
                or report.get("compared_alignment_sites", []) != parent_padding
                or ("private_from" in caller and not report.get("private_caller_witness"))):
            raise ValueError("private child requires a fresh complete exact replay of its private caller")
        validate_body_relocations(pe, parent, len(source), report["validated_data_references"])
        if global_parent:
            from linked_global_caller import observe as observe_global_caller
            global_evidence = observe_global_caller(
                function, caller, unit, report, global_lifecycle_witnesses)
    if "cleanup" in contract:
        from linked_cleanup_caller import observe as observe_cleanup_caller
        edge = observe_cleanup_caller(
            sys.modules[__name__], function, caller, pe, functions, exports,
            cil_owner, start, read_target, exact_caller_replay)
        return {"caller": caller["address"], **edge,
                "source_caller_symbol": caller["symbol_base"], "source_caller_va": f"0x{parent:08X}",
                "source_caller_sha256": hashlib.sha256(source).hexdigest(),
                "target_caller_sha256": hashlib.sha256(target).hexdigest()}
    target_calls = [i.address for i in decode_closed_body(target, target_parent, switches=target_switches,
                                                            alignment_sites=target_padding)
                    if i.size == 5 and i.bytes[0] == 0xe8 and i.operands[0].imm == target_start]
    if (len(source_calls) != len(sites) or target_calls != [int(site, 0) for site in sites]
            or through_exact and [site - parent for site in source_calls]
            != [site - target_parent for site in target_calls]):
        raise ValueError("private linked function needs all declared direct calls in both closed caller bodies")
    mappings = [mapping for mapping in caller.get("rel32_targets", [])
                if mapping.split("=", 1)[0] == function["symbol_base"]]
    if len(mappings) != 1 or int(mappings[0].split("=", 1)[1], 0) != target_start:
        raise ValueError("private linked caller must map its actual source callee to the target entry")
    edge = ({"target_sites": sites, "source_sites": [f"0x{site:08X}" for site in source_calls],
             "source_only_address_fields": data} if "sites" in contract else
            {"target_site": sites[0], "source_site": f"0x{source_calls[0]:08X}"})
    if member_leaf:
        from linked_member_leaf import observe as observe_member_leaf
        edge["relocation_free_member"] = observe_member_leaf(
            sys.modules[__name__], function, pe, functions, start, ledger, read_target,
            source_instructions, decode_closed_body(target, target_parent), source_calls[0])
        edge["source_only_address_fields"] = data
    if contract.get("source_only_caller") is True:
        edge["source_only_address_fields"] = data
        edge["scope"] = "complete caller CFG and source address roles only; no caller byte or EH equality"
        if source_switches:
            edge["caller_switch"] = {"source": source_switches, "target": target_switches}
    if bitmap_anchor is not None:
        edge["private_bitmap_caller"] = bitmap_anchor
    if through_exact:
        edge["exact_caller"] = {key: exact_caller_replay[key] for key in
            ("address", "source_body_sha256", "object_compared_sha256", "target_sha256",
             "validated_data_references", "private_caller_witness")}
        if global_evidence is not None:
            edge["exact_caller"].update(global_evidence)
    if eh_caller:
        from linked_caller_eh import observe as observe_caller_eh
        edge.update(observe_caller_eh(contract, unit, caller, pe, functions, exports,
                    cil_owner, source_instructions, decode_closed_body(target, target_parent),
                    read_target, bindings, game_range, internal_refs))
    return {"caller": caller["address"], **edge,
            "source_caller_symbol": caller["symbol_base"], "source_caller_va": f"0x{parent:08X}",
            "source_caller_sha256": hashlib.sha256(source).hexdigest(),
            "target_caller_sha256": hashlib.sha256(target).hexdigest()}


def preserved_member_witnesses(unit: dict, pe, functions: dict, exports: dict,
                               cil_owner: str, cil_objects=()) -> list[dict]:
    result = []
    for symbol in unit.get("preserve_public_members", []):
        aliases = functions.get(exports.get(symbol), [])
        if len(aliases) > 1:
            raise ValueError("preserved public member has an aliased source entry")
        owner = aliases[0][1].split()[-1] if aliases else cil_owner
        if owner not in {cil_owner, *cil_objects}:
            raise ValueError("preserved public member is not owned by a configured CIL object")
        member = source_function_start({"symbol_base": symbol}, functions, exports, owner)
        body = linked_body(pe, functions, member)
        if not body:
            raise ValueError("preserved public member has no native implementation")
        result.append({"symbol": symbol, "source_address": member,
                       "source_sha256": hashlib.sha256(body).hexdigest()})
    return result


def compare_linked(name: str, unit: dict, addresses: set[str], image: Path | None = None) -> list[dict]:
    if addresses and any(f.get("caller_witness_only") and f["address"] in addresses for f in unit["functions"]):
        raise ValueError("a witness-only caller must be compared in its owning unit")
    from linked_lifecycle import (layout_inputs, validate_static_entry, object_witnesses, cleanup_eh,
                                  validate_static_runtime_initializers)
    from linked_noreturn import witness as error_tail_witness
    from workflow_manifest import repository_path, unit_input_digest
    c = comparator()
    target_hash = c.verify_target()
    image = image or repository_path(unit["object"], output=True)
    metadata = json.loads(image.with_suffix(".link.json").read_text())
    static = unit.get("link_runtime", "import") == "static"
    tool_root, tools = pinned_tools(static)
    bindings = target_bindings(unit) + code_bindings(unit)
    sdk_imports = target_imports(unit, tool_root)
    vtable_contracts = target_vtables(unit)
    from linked_xiph_sdk import inputs as xiph_inputs
    expected = {"schema": "th105-linked-pe-v1", "unit": name, "profile": PROFILE,
                "target_sha256": target_hash, "input_digest": unit_input_digest(name, unit)[0],
                "source_sha256": sha(repository_path(unit["source"])), "image_sha256": sha(image),
                "map_sha256": sha(image.with_suffix(".map")), "tools": tools, "parsers": parser_versions(), "bindings": bindings,
                "ltcg_object_sha256": sha(image.with_suffix(".ltcg.obj")),
                "bindings_object_sha256": sha(image.with_suffix(".bindings.obj")),
                "coff_inputs": coff_inputs(unit, image), "vtable_contracts": vtable_contracts,
                "layout_inputs": layout_inputs(unit, image),
                "sdk_imports": sdk_imports}
    if unit.get("linked_cil_sources"):
        expected["cil_inputs"] = cil_inputs(unit, image)
    if unit.get("link_xiph_sdk"):
        expected["xiph_archives"] = xiph_inputs(unit, image)
    if unit.get("link_png_sdk"):
        from linked_png_sdk import inputs as png_inputs
        expected["png_archives"] = png_inputs(unit, image)
    if any(metadata.get(key) != value for key, value in expected.items()):
        raise ValueError("stale or modified linked build provenance; rebuild the configured unit")
    pe = pefile.PE(str(image))
    if (pe.FILE_HEADER.Machine != 0x14c or pe.OPTIONAL_HEADER.Magic != 0x10b
            or pe.OPTIONAL_HEADER.ImageBase != IMAGE_BASE
            or not pe.FILE_HEADER.Characteristics & 0x2000
            or (pe.OPTIONAL_HEADER.AddressOfEntryPoint == 0 if static else pe.OPTIONAL_HEADER.AddressOfEntryPoint != 0)):
        raise ValueError("linked artifact is not the pinned x86 PE32 image")
    map_text = image.with_suffix(".map").read_text(errors="strict")
    functions = parse_map(map_text)
    code_calls, code_refs = code_binding_refs(bindings, functions)
    bindings = [binding for binding in bindings if binding["validation"] != "code"]
    runtime_initializers = []
    if static:
        validate_static_entry(pe, functions)
        if not unit.get("link_objects") and not unit.get("link_texture_manager_lifetime"):
            runtime_initializers = validate_static_runtime_initializers(
                pe, functions, parse_map_symbols(map_text),
                allow_pinned_stdio=(unit.get("link_xiph_sdk") is True or unit.get("link_png_sdk") is True))
    vtables = source_vtables(pe, parse_map_symbols(map_text), functions,
                             vtable_contracts, image.with_suffix(".ltcg.obj").name)
    from linked_reader_vtables import witnesses as reader_vtable_witnesses
    vtables += reader_vtable_witnesses(unit, pe, parse_map_symbols(map_text), functions,
                                       image.with_suffix(".ltcg.obj").name)
    exports = {}
    if not hasattr(pe, "DIRECTORY_ENTRY_EXPORT") and not unit.get("link_objects"):
        raise ValueError("linked image has no export directory")
    for entry in getattr(getattr(pe, "DIRECTORY_ENTRY_EXPORT", None), "symbols", []):
        export = entry.name.decode("ascii") if entry.name else f"#{entry.ordinal}"
        if entry.forwarder or export in exports:
            raise ValueError("forwarded/duplicate linked exports are unsupported")
        exports[export] = IMAGE_BASE + entry.address
    imports = {entry.address: (dll.dll.decode("ascii").lower(), import_identity(entry))
               for dll in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []) for entry in dll.imports}
    preserved_members = preserved_member_witnesses(unit, pe, functions, exports,
        image.with_suffix(".ltcg.obj").name, [i["object"] for i in expected.get("cil_inputs", [])])
    with (ROOT / "config/functions.csv").open(newline="") as stream:
        ledger = {row["address"]: row for row in csv.DictReader(stream)}
    game = pefile.PE(str(c.TARGET), fast_load=True)
    game_range = (game.OPTIONAL_HEADER.ImageBase, game.OPTIONAL_HEADER.ImageBase + game.OPTIONAL_HEADER.SizeOfImage)
    internal_refs, globals_witnesses = object_witnesses(unit, pe, game, functions, parse_map_symbols(map_text), exports,
        image.with_suffix(".ltcg.obj").name, c.known_data_targets(), c.target_bytes,
        layout_alignments={item["layout"]["symbol"]: item["layout"]["alignment"]
                           for item in expected["layout_inputs"]},
        bindings=bindings, vtables=vtables, imports=imports, sdk_imports=sdk_imports) if static else ([], {})
    from linked_texture_lifecycle import witnesses as texture_witnesses
    texture_refs, texture_witness = texture_witnesses(unit, pe, game, functions,
        parse_map_symbols(map_text), exports, image.with_suffix(".ltcg.obj").name,
        imports, bindings, vtables, internal_refs, sdk_imports, c.known_data_targets(),
        c.target_bytes, expected["layout_inputs"])
    internal_refs += code_refs
    internal_refs += texture_refs
    from linked_literals import witnesses as literal_witnesses
    internal_refs += literal_witnesses(unit, pe, game, parse_map_symbols(map_text),
                                      image.with_suffix(".ltcg.obj").name, c.known_data_targets())
    from linked_ogg_callbacks import witnesses as callback_witnesses
    internal_refs += callback_witnesses(unit, pe, game, parse_map_symbols(map_text), functions,
                                       image.with_suffix(".ltcg.obj").name, c.known_data_targets())
    from linked_numeric_literals import witnesses as number_witnesses
    internal_refs += number_witnesses(unit, pe, game, parse_map_symbols(map_text), c.known_data_targets())
    from linked_png_sdk import callback_witness as png_callback_witness
    internal_refs += png_callback_witness(unit, pe, functions, parse_map_symbols(map_text),
                                         image.with_suffix(".ltcg.obj").name, imports,
                                         c.known_data_targets(), c.target_bytes)
    from linked_wave_callbacks import witnesses as wave_callback_witnesses
    internal_refs += wave_callback_witnesses(unit, pe, game, functions, exports,
        image.with_suffix(".ltcg.obj").name, imports, bindings, vtables, internal_refs,
        sdk_imports, ledger, c.target_bytes, globals_witnesses)
    from linked_lifecycle import SCHEDULER_GLOBAL, scheduler_thread_witness
    internal_refs += scheduler_thread_witness(unit, globals_witnesses.get(SCHEDULER_GLOBAL),
        pe, functions, exports, image.with_suffix(".ltcg.obj").name, imports, bindings,
        internal_refs, game_range, c.target_bytes)
    reports = []
    for function in unit["functions"]:
        if function.get("caller_witness_only") or (addresses and function["address"] not in addresses):
            continue
        cil_owner = image.with_suffix(".ltcg.obj").name
        exact_parent = None
        contract = function.get("private_from", {})
        parents = [f for f in unit["functions"] if f["address"] == contract.get("caller")]
        forwarding = any(f.get("private_from", {}).get("caller") == function["address"]
                         and f["private_from"].get("tail") is True for f in unit["functions"])
        exact_anchor = None
        if len(parents) == 1 and private_dds_parent(function, parents[0]):
            exact_anchor = parents[0]["private_from"]["caller"]
        elif contract.get("through_exact_caller") is True:
            if (len(parents) != 1
                    or not supports_exact_parent(contract, parents[0].get("private_from", {}), unit["functions"])):
                raise ValueError("exact private caller replay needs a bounded direct caller chain")
            exact_anchor = contract["caller"]
        if exact_anchor is not None:
            parent_reports = compare_linked(name, unit, {exact_anchor}, image)
            if len(parent_reports) != 1 or parent_reports[0].get("result") != "exact":
                raise ValueError("private caller does not replay exact in the current image")
            exact_parent = parent_reports[0]
        witness = (private_caller_witness(function, unit, pe, functions, exports,
                                        cil_owner, ledger, c.target_bytes, map_text=map_text,
                                        bindings=bindings, game_range=game_range, internal_refs=internal_refs,
                                        exact_caller_replay=exact_parent,
                                        global_lifecycle_witnesses=globals_witnesses,
                                        cil_objects={i["source"]: i["object"] for i in expected.get("cil_inputs", [])})
                   if "private_from" in function else None)
        path_leaf = ("cross_cil_leaf" if "leaf_source" in contract else
                     "static_leaf" if function.get("private_static_leaf") is True else None)
        if path_leaf:
            if not witness or path_leaf not in witness:
                raise ValueError("private leaf lacks its complete caller-path witness")
            start = int(witness[path_leaf]["source_va"], 0)
        elif witness and witness.get("tail") is True:
            start = int(witness["source_callee_va"], 0)
        else:
            start = source_function_start(function, functions, exports, cil_owner, vtables)
        raw = linked_body(pe, functions, start)
        targets = dict(mapping.split("=", 1) for mapping in function.get("rel32_targets", []))
        targets = {symbol: int(address, 0) for symbol, address in targets.items()}
        if any(f"0x{destination:08X}" not in ledger for destination in targets.values()):
            raise ValueError("linked callee mapping is outside the target candidate ledger")

        def resolve(destination: int) -> tuple[str, int]:
            if destination in code_calls:
                return code_calls[destination]
            return resolve_linked_call(destination, pe, functions, imports, targets, sdk_imports)

        address = int(function["address"], 0)
        target_alignment = {int(site, 0) for site in function.get("alignment_sites", [])}
        source_alignment = {start + site - address for site in target_alignment}
        size = int(ledger[function["address"]]["size"], 0)
        target = c.target_bytes(address, size)
        switch_source = switch_target = switch_native = None
        source_switches = target_switches = None
        payload_raw = raw
        if "switch_payload" in function:
            from linked_switch_payload import envelope
            if not static:
                raise ValueError("linked dense-switch comparison needs the static runtime")
            switch_source, switch_target, switch_native = envelope(
                sys.modules[__name__], function, pe, game, raw, start,
                address, size, c.target_bytes)
            raw = raw[:switch_source["code_size"]]
            source_switches = switch_source["switches"]
            target_switches = switch_target["switches"]
            source_alignment = switch_source["alignment_sites"]
        error_exits, _, error_reports = error_tail_witness(
            sys.modules[__name__], function, pe, game, functions, exports,
            cil_owner, start, raw, target, c.target_bytes)
        refs, eh_reports, extra_entries = internal_refs, [], ()
        function_vtables = vtables
        if function.get("design_object_vtables"):
            from linked_design_vtables import witnesses as design_vtable_witnesses
            function_vtables = [*vtables, *design_vtable_witnesses(pe, game,
                parse_map_symbols(map_text), functions, cil_owner, ledger)]
            if len({v["source_address"] for v in function_vtables}) != len(function_vtables):
                raise ValueError("design vtable witnesses overlap another contract")
        bitmap_callbacks = []
        if function.get("bitmap_array_callbacks"):
            from linked_bitmap_callbacks import witnesses as bitmap_callback_witnesses
            bitmap_callbacks = bitmap_callback_witnesses(pe, game, functions,
                parse_map_symbols(map_text), exports, cil_owner, imports, sdk_imports,
                ledger, c.known_data_targets(), c.target_bytes)
            refs = [*refs, *bitmap_callbacks]
        if "eh_int_catch" in function:
            from linked_lifecycle import int_catch_eh
            raw, extra_entries, refs, eh_reports = int_catch_eh(function, pe, game, functions,
                parse_map_symbols(map_text), exports, cil_owner, start, raw, target,
                internal_refs, bindings, resolve, game_range, c.target_bytes)
        if "eh_cleanup" in function:
            refs, eh_reports = cleanup_eh(function, pe, game, functions, exports, cil_owner,
                start, raw, target, refs, bindings, function_vtables, resolve, game_range, c.target_bytes,
                source_switches=source_switches, target_switches=target_switches,
                source_alignment=source_alignment, target_alignment=target_alignment)
        seed = None
        if "vptr_seed" in function:
            seed_spec = function["vptr_seed"]
            table, = [v for v in vtables if v["symbol"] == seed_spec["symbol"]]
            offset = int(seed_spec["site"], 0) - address
            seed = (offset, table["source_address"],
                    vptr_seed_stores(decode_closed_body(target, address), offset, table["target_address"]))
        code, calls, data_refs = canonicalize(raw, start, address, bindings, resolve,
            (IMAGE_BASE, IMAGE_BASE + pe.OPTIONAL_HEADER.SizeOfImage), game_range, function_vtables,
            internal_refs=refs, external_exits=error_exits, tail=forwarding,
            alignment_sites=source_alignment, switches=source_switches,
            extra_entries=extra_entries, vptr_seed=seed)
        validate_body_relocations(pe, start, len(raw), data_refs)
        if function.get("private_from", {}).get("relocation_free_member") is True:
            from linked_member_leaf import validate_canonical_identity
            validate_canonical_identity(raw, code, calls, data_refs)
        if "stdcall_graph" in function.get("private_from", {}):
            from linked_stdcall_graph import validate_leaf_replay
            validate_leaf_replay(calls, data_refs)
        if target_alignment:
            decode_closed_body(target, address,
                external_exits={int(report["target_site"], 0): int(report["target_helper"], 0)
                                for report in error_reports},
                alignment_sites=target_alignment, switches=target_switches)
        switch_report = None
        if switch_source is not None:
            from linked_switch_payload import finish
            payload, switch_report = finish(switch_source, payload_raw, code, start, address, switch_native)
            mismatch = c.first_mismatch(switch_native, payload, address)
        else:
            mismatch = c.first_mismatch(target, code, address)
        reports.append({"schema_version": 1, "result": "mismatch" if mismatch else "exact",
            "address": function["address"], "object": str(image), "symbol_base": function["symbol_base"],
            "comparison": {"boundary": "linked_symbol_and_cfg", "size": size},
            "target_size": size, "object_section_tail_size": len(code), "object_size_kind": "linked_symbol_body",
            "linked_function_va": f"0x{start:08X}", "source_body_sha256": hashlib.sha256(raw).hexdigest(),
            "first_mismatch": mismatch, "failure": None,
            "target_executable_sha256": target_hash, "target_sha256": hashlib.sha256(target).hexdigest(),
            "object_compared_sha256": hashlib.sha256(code).hexdigest(), "replayed_rel32": calls,
            "validated_data_references": data_refs, "validated_vtables": function_vtables,
            "global_lifecycle_witness": (texture_witness if function.get("private_texture_global")
                else globals_witnesses.get(function.get("private_global", {}).get("object"))),
            "validated_cleanup_eh": eh_reports,
            "validated_static_runtime_initializers": runtime_initializers,
            "validated_error_tails": error_reports,
            **({"validated_switch_payload": switch_report} if switch_report is not None else {}),
            **({"validated_bitmap_callbacks": bitmap_callbacks} if bitmap_callbacks else {}),
            "compared_alignment_sites": function.get("alignment_sites", []),
            "preserved_public_members": preserved_members,
            "private_caller_witness": witness})
    return reports
