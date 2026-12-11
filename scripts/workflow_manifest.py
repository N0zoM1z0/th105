#!/usr/bin/env python3
"""Validate and query reproducible TH105 function-probe build units."""

from __future__ import annotations

import csv
import hashlib
import json
import os
from pathlib import Path
import re
import tomllib
from typing import Any

from match_literals import audit_real_literals


ROOT = Path(__file__).resolve().parents[1]
MANIFEST = ROOT / "config" / "match-units.toml"
FUNCTIONS = ROOT / "config" / "functions.csv"
TARGET_CONFIG = ROOT / "config" / "target.toml"
RELOCATIONS = ROOT / "config" / "reccmp-relocations.csv"
ALLOWED_KINDS = {
    "probe",
    "synthetic_island",
    "linked_candidate",
    "upstream_prebuilt",
    "msvc_prebuilt",
}
ALLOWED_PROFILES = {
    "vc8-sp1-probe-o2",
    "vc8-sp1-probe-o2-ob1",
    "vc8-sp1-probe-o2-ehs",
    "vc8-sp1-probe-o2-fp-strict",
    "vc8-sp1-probe-o2-fp-strict-noexcept",
    "xiph-win32sdk-1.0.1",
    "vc8-sp1-libcmt",
    "vc8-sp1-ltcg-o2",
}
ADDRESS = re.compile(r"0x[0-9A-F]{8}$")
REL32_TARGET = re.compile(r"[^=\s]+=0x[0-9A-Fa-f]{8}$")
DIR32_TARGET = re.compile(r"[^=\s]+=[^=\s]+$")
XIPH_SDK_SHA256 = "fead50bbdf6a17e695b8b628f4ebe2c64a8f589ca6b983909484f4f361afbfcc"
MSVC_ARCHIVE_SHA256 = {
    "libcmt": "3bc6c5b90f8507964839fd0264d8565c3b766d01f9efcad336532a11e8f06ac3",
    "libcpmt": "e1b17cb213bfcf77e3c0988f8cb33ec8be143872d1c52de62c5da07ea1eb8031",
}


def repository_path(raw: str, *, output: bool = False) -> Path:
    relative = Path(raw)
    if relative.is_absolute() or ".." in relative.parts:
        raise ValueError(f"path must be repository-relative: {raw!r}")
    resolved = (ROOT / relative).resolve()
    resolved.relative_to(ROOT)
    if output and resolved != ROOT / "build" and (ROOT / "build") not in resolved.parents:
        raise ValueError(f"generated object must be below build/: {raw!r}")
    return resolved


def canonical_address(raw: str) -> str:
    address = f"0x{int(raw, 0):08X}"
    if not ADDRESS.fullmatch(address):
        raise ValueError(f"invalid function address: {raw!r}")
    return address


def deferred_upstream_include(unit: dict[str, Any], path: str) -> bool:
    """Metadata-only graph checks need no downloaded, independently pinned SDK."""
    from upstream_boost import FOLDER
    from upstream_boost_sources import INCLUDE
    return (unit.get("boost_regex_headers") is True and (path == FOLDER
            or bool(unit.get("boost_regex_source_tu")) and path == INCLUDE)
            or unit.get("kind") == "linked_candidate" and unit.get("link_png_sdk") is True
            and path == ".tools/upstream/zlib-1.2.3")


def load_manifest(*, binary_contracts: bool = True) -> dict[str, Any]:
    """Validate the graph; native comparison contracts need analysis packages."""
    with MANIFEST.open("rb") as stream:
        manifest = tomllib.load(stream)
    if manifest.get("schema_version") != 1:
        raise ValueError("config/match-units.toml must use schema_version = 1")

    with TARGET_CONFIG.open("rb") as stream:
        target = tomllib.load(stream)["target"]
    if str(manifest.get("target_sha256", "")).lower() != target["sha256"].lower():
        raise ValueError("match-unit target_sha256 does not match config/target.toml")

    with FUNCTIONS.open(newline="", encoding="utf-8") as stream:
        ledger = {row["address"]: row for row in csv.DictReader(stream)}
    with RELOCATIONS.open(newline="", encoding="utf-8") as stream:
        relocation_rows = list(csv.DictReader(stream))
        dir32_allowlist = {row["coff_symbol"] for row in relocation_rows}

    units = manifest.get("units")
    if not isinstance(units, dict):
        raise ValueError("config/match-units.toml units must be a table")
    object_names: set[str] = set()
    addresses: set[str] = set()
    caller_witnesses: set[str] = set()
    for name, unit in units.items():
        if not isinstance(unit, dict):
            raise ValueError(f"match unit {name!r} must be a table")
        if unit.get("kind") not in ALLOWED_KINDS:
            raise ValueError(f"match unit {name!r} has invalid kind")
        if unit.get("profile") not in ALLOWED_PROFILES:
            raise ValueError(f"match unit {name!r} has invalid compiler profile")
        if not isinstance(unit.get("enable_gs"), bool):
            raise ValueError(f"match unit {name!r} enable_gs must be boolean")
        if unit["kind"] == "linked_candidate":
            if unit["profile"] != "vc8-sp1-ltcg-o2" or not str(unit.get("object", "")).endswith(".dll"):
                raise ValueError("linked_candidate requires its LTCG profile and a .dll output")
            if binary_contracts:
                from linked_pe import validate_contract
                validate_contract(unit, dir32_allowlist)
        elif unit["profile"] == "vc8-sp1-ltcg-o2":
            raise ValueError("the LTCG profile requires a linked_candidate unit")
        if unit["kind"] == "upstream_prebuilt":
            if unit["profile"] != "xiph-win32sdk-1.0.1":
                raise ValueError(
                    f"prebuilt match unit {name!r} has the wrong profile"
                )
            if unit.get("sdk_component") not in {"ogg", "vorbis", "vorbisfile"}:
                raise ValueError(
                    f"prebuilt match unit {name!r} has invalid sdk_component"
                )
            sdk_object = unit.get("sdk_object")
            if not isinstance(sdk_object, str) or not sdk_object.endswith(".obj"):
                raise ValueError(
                    f"prebuilt match unit {name!r} has invalid sdk_object"
                )
            if unit.get("sdk_archive_sha256") != XIPH_SDK_SHA256:
                raise ValueError(
                    f"prebuilt match unit {name!r} has the wrong SDK archive hash"
                )
        if unit["kind"] == "msvc_prebuilt":
            if unit["profile"] != "vc8-sp1-libcmt":
                raise ValueError(
                    f"VC8 prebuilt match unit {name!r} has the wrong profile"
                )
            library = unit.get("toolchain_library")
            if library not in MSVC_ARCHIVE_SHA256:
                raise ValueError(
                    f"VC8 prebuilt match unit {name!r} has invalid toolchain_library"
                )
            member = unit.get("toolchain_object")
            if not isinstance(member, str) or not member.endswith(".obj"):
                raise ValueError(
                    f"VC8 prebuilt match unit {name!r} has invalid toolchain_object"
                )
            if unit.get("toolchain_archive_sha256") != MSVC_ARCHIVE_SHA256[library]:
                raise ValueError(
                    f"VC8 prebuilt match unit {name!r} has the wrong archive hash"
                )
        include_dirs = unit.get("include_dirs", [])
        if not isinstance(include_dirs, list) or not all(
            isinstance(path, str) and path for path in include_dirs
        ):
            raise ValueError(f"match unit {name!r} include_dirs must be a string list")
        for raw_include_dir in include_dirs:
            include_dir = repository_path(raw_include_dir)
            if not include_dir.is_dir() and not deferred_upstream_include(unit, raw_include_dir):
                raise ValueError(
                    f"match unit {name!r} include directory does not exist: "
                    f"{raw_include_dir!r}"
                )
        from upstream_boost import validate as validate_boost_headers
        validate_boost_headers(unit)
        source = repository_path(str(unit.get("source", "")))
        if not source.is_file():
            raise ValueError(f"match unit {name!r} source does not exist")
        output = repository_path(str(unit.get("object", "")), output=True)
        if output.name in object_names:
            raise ValueError(f"duplicate match-unit object basename: {output.name}")
        object_names.add(output.name)

        functions = unit.get("functions")
        if not isinstance(functions, list) or not functions:
            raise ValueError(f"match unit {name!r} must define functions")
        unit_addresses: set[str] = set()
        for function in functions:
            if not isinstance(function, dict):
                raise ValueError(f"match unit {name!r} has invalid function row")
            address = canonical_address(str(function.get("address", "")))
            if address not in ledger:
                raise ValueError(f"match unit {name!r} address {address} is absent from ledger")
            if address in unit_addresses:
                raise ValueError(f"function {address} occurs twice in {name!r}")
            unit_addresses.add(address)
            if "caller_witness_only" in function:
                if (function["caller_witness_only"] is not True
                        or unit["kind"] != "linked_candidate"
                        or any(key in function for key in ("private_from", "private_global",
                                                           "private_texture_global", "vtable_entry"))
                        or not any(isinstance(other, dict)
                                   and isinstance(other.get("private_from"), dict)
                                   and other["private_from"].get("caller") == address
                                   and not other["private_from"].get("through_exact_caller")
                                   for other in functions)):
                    raise ValueError(f"function {address} needs a private callee in its witness-only linked unit")
                caller_witnesses.add(address)
            else:
                if address in addresses:
                    raise ValueError(f"function {address} occurs in multiple match units")
                addresses.add(address)
            if "contiguous_span" in function and not isinstance(
                function["contiguous_span"], bool
            ):
                raise ValueError(
                    f"match unit {name!r} function {address} contiguous_span must be boolean"
                )
            if "owned_extent" in function and not isinstance(function["owned_extent"], bool):
                raise ValueError(
                    f"match unit {name!r} function {address} owned_extent must be boolean"
                )
            if function.get("owned_extent"):
                from function_byte_ownership import load
                ownership = load({int(key, 16): value for key, value in ledger.items()})
                if function.get("contiguous_span") or int(address, 16) not in ownership:
                    raise ValueError(
                        f"match unit {name!r} function {address} needs one reviewed owned extent"
                    )
            if "switch_payload" in function:
                if unit["kind"] not in {"probe", "linked_candidate"} or function.get("contiguous_span"):
                    raise ValueError("switch payload requires one reviewed candidate extent")
                if binary_contracts:
                    from coff_switch_payload import function_code_size, validate_contract as validate_switch_payload
                    validate_switch_payload(
                        function["switch_payload"],
                        function_code_size(function, list(ledger.values())),
                    )
            for mapping in function.get("rel32_targets", []):
                if not isinstance(mapping, str) or not REL32_TARGET.fullmatch(mapping):
                    raise ValueError(
                        f"match unit {name!r} function {address} has invalid "
                        f"REL32 mapping {mapping!r}"
                    )
            for mapping in function.get("dir32_targets", []):
                if not isinstance(mapping, str) or not DIR32_TARGET.fullmatch(mapping):
                    raise ValueError(
                        f"match unit {name!r} function {address} has invalid "
                        f"DIR32 mapping {mapping!r}"
                    )
                allowlist_key = mapping.partition("=")[2]
                if allowlist_key not in dir32_allowlist:
                    raise ValueError(
                        f"match unit {name!r} function {address} references "
                        f"unknown DIR32 allowlist key {allowlist_key!r}"
                    )
    if caller_witnesses - addresses:
        raise ValueError(f"witness-only callers lack comparison owners: {sorted(caller_witnesses - addresses)}")
    audit_real_literals(relocation_rows, manifest)
    return manifest


def find_unit(name_or_object: str, manifest: dict[str, Any]) -> tuple[str, dict[str, Any]]:
    units = manifest["units"]
    if name_or_object in units:
        return name_or_object, units[name_or_object]
    wanted = Path(name_or_object).name
    matches = [
        (name, unit)
        for name, unit in units.items()
        if Path(str(unit["object"])).name == wanted
    ]
    if len(matches) != 1:
        raise ValueError(f"unknown or ambiguous match unit/object: {name_or_object!r}")
    return matches[0]


def unit_for_address(
    address: str, manifest: dict[str, Any]
) -> tuple[str, dict[str, Any], dict[str, Any]] | None:
    wanted = canonical_address(address)
    for name, unit in manifest["units"].items():
        for function in unit["functions"]:
            if not function.get("caller_witness_only") and canonical_address(function["address"]) == wanted:
                return name, unit, function
    return None


def file_sha256(path: Path) -> str:
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for block in iter(lambda: stream.read(1024 * 1024), b""):
            digest.update(block)
    return digest.hexdigest()


def compiler_sha256() -> str:
    compiler_root = Path(
        os.environ.get("TH105_MSVC8_ROOT", str(ROOT / ".tools" / "msvc80-sp1"))
    )
    compiler = compiler_root / "bin" / "cl.exe"
    if not compiler.is_file():
        raise ValueError("missing VC8 SP1 compiler; run scripts/bootstrap-tools.sh")
    return file_sha256(compiler)


def source_dependencies(
    unit: dict[str, Any], *, include_search_paths: bool = False,
) -> set[Path]:
    """Follow local includes, including C++ implementation aggregates."""
    external_roots = [repository_path(p) for p in unit.get("include_dirs", [])]
    roots = [ROOT / "src", *external_roots]
    pending = [(repository_path(p), ()) for p in [
        unit["source"], *unit.get("linked_coff_sources", []),
        *(entry["source"] for entry in unit.get("linked_cil_sources", [])),
    ]]
    found = set()
    visited = set()
    while pending:
        path, parents = pending.pop()
        if (path, parents) in visited or path in parents:
            continue
        visited.add((path, parents))
        found.add(path)
        contents = path.read_text(errors="strict").replace("\\\n", "")
        for directive in re.findall(r'^[ \t]*#[ \t]*include\b[ \t]*(.*)$', contents, re.M):
            quoted = re.match(r'"([^"]+)"', directive)
            angled = re.match(r'<([^>]+)>', directive) if include_search_paths else None
            if not quoted and not angled:
                if include_search_paths and not directive.startswith("<"):
                    # Macro-expanded includes can select any local source file.
                    found.update(p for root in [path.parent, *roots]
                                 for p in root.rglob("*") if p.is_file())
                continue
            if quoted:
                search = [path.parent, *(parent.parent for parent in reversed(parents)), *roots]
                include = quoted[1]
            else:
                search = roots
                include = angled[1]
            dependency = next((candidate.resolve() for directory in search
                               if (candidate := directory / include).is_file()), None)
            if dependency is not None:
                dependency.relative_to(ROOT)
                if include_search_paths and any(dependency.is_relative_to(root) for root in external_roots):
                    # Explicit vendor include trees are fingerprinted as a whole.
                    found.add(dependency)
                else:
                    pending.append((dependency, (*parents, path) if include_search_paths else ()))
    return found


def unit_input_digest(name: str, unit: dict[str, Any]) -> tuple[str, list[str]]:
    """Fingerprint the unit and its build inputs. Comparisons replay current bindings."""

    source = repository_path(str(unit["source"]))
    paths = {
        source,
        ROOT / "scripts" / "build.py",
        ROOT / "scripts" / "compare-function.py",
        ROOT / "scripts" / "compile-unit.sh",
        ROOT / "scripts" / "fetch-xiph-sdk-object.py",
        ROOT / "scripts" / "extract-msvc-library-object.py",
        ROOT / "scripts" / "match_literals.py",
        ROOT / "scripts" / "workflow_manifest.py",
        TARGET_CONFIG,
    }
    paths.update(source_dependencies(unit, include_search_paths=True))
    if any(function.get("owned_extent") for function in unit.get("functions", [])):
        paths.update(ROOT / path for path in (
            "config/functions.csv", "config/function-byte-ownership.toml",
            "config/function-byte-exclusions.toml", "scripts/function_byte_ownership.py",
        ))
    if unit["kind"] == "probe" and any("switch_payload" in function for function in unit.get("functions", [])):
        paths.update(ROOT / path for path in (
            "scripts/coff_switch_payload.py", "scripts/rank_retained_exact.py",
            "config/functions.csv", "scripts/requirements-ci.txt",
        ))
    if unit["kind"] == "linked_candidate" and any("switch_payload" in f for f in unit.get("functions", [])):
        paths.update(ROOT / path for path in ("scripts/linked_switch_payload.py", "scripts/coff_switch_payload.py"))
    # Vendored library translation units include headers beside the source.
    # Hash them too, so an upstream-header change cannot reuse stale evidence.
    if not source.is_relative_to(ROOT / "src"):
        paths.update(source.parent.glob("*.h"))
    if unit["kind"] == "linked_candidate":
        linked_functions = unit.get("functions", [])
        if any(f.get("bitmap_array_callbacks") for f in linked_functions):
            paths.add(ROOT / "scripts" / "linked_bitmap_callbacks.py")
        if any(f.get("design_object_vtables") for f in linked_functions):
            paths.add(ROOT / "scripts" / "linked_design_vtables.py")
        paths.update(repository_path(path) for path in unit.get("linked_coff_sources", []))
        paths.update(repository_path(entry["source"]) for entry in unit.get("linked_cil_sources", []))
        paths.update(ROOT / path for path in (
            "scripts/linked_pe.py", "scripts/linked_caller_eh.py", "scripts/linked_cleanup_caller.py", "scripts/linked_member_leaf.py", "scripts/linked_stdcall_graph.py", "scripts/linked_literals.py", "scripts/linked_reader_vtables.py", "scripts/linked_xiph_sdk.py", "scripts/linked_png_sdk.py", "scripts/linked_wave_callbacks.py", "scripts/linked_texture_lifecycle.py", "scripts/linked_global_caller.py", "config/png-source-lock.json", "scripts/linked_ogg_callbacks.py", "scripts/linked_numeric_literals.py", "scripts/linked_named_imports.py", "scripts/linked_lifecycle.py", "scripts/linked_noreturn.py", "scripts/build-linked-unit.py",
            "scripts/compare-linked-unit.py", "config/tools.lock.toml",
            "scripts/requirements-ci.txt",
        ))
    for raw_include_dir in unit.get("include_dirs", []):
        include_dir = repository_path(str(raw_include_dir))
        paths.update(path for path in include_dir.rglob("*") if path.is_file())
    from upstream_boost import inputs as boost_header_inputs
    paths.update(boost_header_inputs(unit, ROOT))
    digest = hashlib.sha256()
    digest.update(name.encode("utf-8"))
    settings = {key: value for key, value in unit.items() if key != "notes"}
    digest.update(json.dumps(settings, sort_keys=True, separators=(",", ":")).encode("utf-8"))
    relative_paths: list[str] = []
    for path in sorted(paths):
        relative = str(path.relative_to(ROOT))
        relative_paths.append(relative)
        digest.update(relative.encode("utf-8"))
        digest.update(bytes.fromhex(file_sha256(path)))

    if unit["kind"] not in {"upstream_prebuilt", "msvc_prebuilt"}:
        digest.update(bytes.fromhex(compiler_sha256()))
    return digest.hexdigest(), relative_paths
