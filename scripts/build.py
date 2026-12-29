#!/usr/bin/env python3
"""Build focused VC8 match units; use probe-game-link.py for the native game."""

from __future__ import annotations

import argparse
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import subprocess
import sys

# Direct invocations (including external replay drivers) must use the same
# locked interpreter as the documented scripts/repo-python entry point.
if __name__ == "__main__" and os.environ.get("TH105_BUILD_PINNED_REEXEC") != "1":
    wrapper = Path(__file__).resolve().parent / "repo-python"
    os.environ["TH105_BUILD_PINNED_REEXEC"] = "1"
    os.execv(str(wrapper), [str(wrapper), str(Path(__file__).resolve()), *sys.argv[1:]])

from workflow_manifest import (
    MANIFEST,
    ROOT,
    compiler_sha256,
    file_sha256,
    find_unit,
    load_manifest,
    repository_path,
    unit_input_digest,
)


def build_unit(
    name: str,
    unit: dict[str, object],
    json_mode: bool,
    target_sha256: str,
) -> dict[str, object]:
    source = repository_path(str(unit["source"]))
    output = repository_path(str(unit["object"]), output=True)
    output.parent.mkdir(parents=True, exist_ok=True)
    include_dirs = [
        str(repository_path(str(path))) for path in unit.get("include_dirs", [])
    ]
    from upstream_boost import inputs as boost_header_inputs
    boost_header_inputs(unit, ROOT)  # Fail before invoking the compiler on altered headers.
    environment = os.environ.copy()
    if unit["kind"] == "upstream_prebuilt":
        command = [
            sys.executable,
            str(ROOT / "scripts" / "fetch-xiph-sdk-object.py"),
            "--component",
            str(unit["sdk_component"]),
            "--object",
            str(unit["sdk_object"]),
            "--output",
            str(output),
        ]
    elif unit["kind"] == "msvc_prebuilt":
        command = [
            sys.executable,
            str(ROOT / "scripts" / "extract-msvc-library-object.py"),
            "--library",
            str(unit["toolchain_library"]),
            "--object",
            str(unit["toolchain_object"]),
            "--output",
            str(output),
        ]
    elif unit["kind"] == "linked_candidate":
        command = [sys.executable, str(ROOT / "scripts/build-linked-unit.py"), name]
    else:
        for variable in ("CL", "_CL_", "INCLUDE"):
            environment[variable] = ""
        environment["TH105_ENABLE_GS"] = "1" if unit["enable_gs"] else "0"
        fp_mode = {
            "vc8-sp1-probe-o2-fp-strict": "strict",
            "vc8-sp1-probe-o2-fp-strict-noexcept": "strict-noexcept",
        }.get(unit["profile"], "default")
        environment["TH105_FP_MODE"] = fp_mode
        environment["TH105_INLINE_MODE"] = (
            "explicit" if unit["profile"] == "vc8-sp1-probe-o2-ob1" else "default"
        )
        environment["TH105_EXTRA_INCLUDE_DIRS"] = os.pathsep.join(include_dirs)
        command = [
            str(ROOT / "scripts" / "compile-unit.sh"),
            str(source),
            str(output),
        ]
        if unit["profile"] == "vc8-sp1-probe-o2-ehs":
            command.append("--ehs")
    completed = subprocess.run(
        command,
        cwd=ROOT,
        env=environment,
        capture_output=json_mode,
        text=json_mode,
    )
    if completed.returncode != 0:
        detail = (completed.stderr.strip() or completed.stdout.strip()[-2000:]) if json_mode else ""
        raise RuntimeError(detail or f"compiler exited {completed.returncode}")
    input_digest, inputs = unit_input_digest(name, unit)
    provenance = {
        "schema_version": 1,
        "target_sha256": target_sha256,
        "unit": name,
        "kind": unit["kind"],
        "profile": unit["profile"],
        "enable_gs": unit["enable_gs"],
        "fp_mode": {
            "vc8-sp1-probe-o2-fp-strict": "strict",
            "vc8-sp1-probe-o2-fp-strict-noexcept": "strict-noexcept",
        }.get(unit["profile"], "default"),
        "inline_mode": (
            "explicit" if unit["profile"] == "vc8-sp1-probe-o2-ob1" else "default"
        ),
        "include_dirs": [
            str(Path(path).relative_to(ROOT)) for path in include_dirs
        ],
        "source": str(source.relative_to(ROOT)),
        "object": str(output.relative_to(ROOT)),
        "source_sha256": file_sha256(source),
        "object_sha256": file_sha256(output),
        "compiler_sha256": (
            None
            if unit["kind"] in {"upstream_prebuilt", "msvc_prebuilt"}
            else compiler_sha256()
        ),
        "manifest_sha256": file_sha256(MANIFEST),
        "input_digest": input_digest,
        "inputs": inputs,
        "command": command,
        "built_utc": datetime.now(timezone.utc).isoformat().replace("+00:00", "Z"),
    }
    if unit["kind"] == "upstream_prebuilt":
        provenance.update(
            {
                "sdk_archive_sha256": unit["sdk_archive_sha256"],
                "sdk_component": unit["sdk_component"],
                "sdk_object": unit["sdk_object"],
            }
        )
    elif unit["kind"] == "msvc_prebuilt":
        provenance.update(
            {
                "toolchain_archive_sha256": unit["toolchain_archive_sha256"],
                "toolchain_library": unit["toolchain_library"],
                "toolchain_object": unit["toolchain_object"],
            }
        )
    provenance_path = output.with_suffix(output.suffix + ".provenance.json")
    provenance_path.write_text(json.dumps(provenance, indent=2) + "\n", encoding="utf-8")
    return provenance


def compare_unit(unit: dict[str, object], json_mode: bool) -> tuple[int, list[object]]:
    output = repository_path(str(unit["object"]), output=True)
    if unit["kind"] == "linked_candidate":
        from workflow_manifest import unit_for_address
        selected = [f for f in unit["functions"] if not f.get("caller_witness_only")]
        found = unit_for_address(str(selected[0]["address"]), load_manifest()) if selected else None
        if found is None:
            raise ValueError("linked unit is absent from the manifest")
        command = [sys.executable, str(ROOT / "scripts/compare-linked-unit.py"),
                   found[0], "--image", str(output.relative_to(ROOT)), "--json"]
        for function in selected:
            command.extend(["--address", function["address"]])
        completed = subprocess.run(command, cwd=ROOT, capture_output=True, text=True)
        payload = json.loads(completed.stdout)
        if not json_mode:
            print(completed.stdout, end="")
        return completed.returncode, payload["comparisons"]
    reports: list[object] = []
    return_code = 0
    for function in unit["functions"]:  # type: ignore[index]
        assert isinstance(function, dict)
        command = [
            sys.executable,
            str(ROOT / "scripts" / "compare-function.py"),
        ]
        if function.get("contiguous_span"):
            command.append("--contiguous-span")
        if function.get("owned_extent"):
            command.append("--owned-extent")
        if function.get("symbol_base"):
            command.extend(["--symbol-base", str(function["symbol_base"])])
        for mapping in function.get("rel32_targets", []):
            command.extend(["--rel32-target", str(mapping)])
        for mapping in function.get("dir32_targets", []):
            command.extend(["--dir32-target", str(mapping)])
        has_payload = "switch_payload" in function
        capture = json_mode or has_payload
        if capture:
            command.append("--json")
        command.extend([str(function["address"]), str(output)])
        completed = subprocess.run(command, cwd=ROOT, capture_output=capture, text=True)
        return_code = max(return_code, completed.returncode)
        if capture:
            try:
                report = json.loads(completed.stdout)
                if not isinstance(report, dict):
                    raise ValueError("comparison output is not an object")
            except (json.JSONDecodeError, ValueError):
                report = {"result": "error", "failure": {
                    "category": "comparison.output_invalid",
                    "message": completed.stderr or completed.stdout}}
                return_code = 1
            if has_payload:
                if report.get("result") == "exact" and completed.returncode == 0:
                    try:
                        from coff_switch_payload import verify as verify_switch_payload
                        report["validated_switch_payload"] = verify_switch_payload(output, function)
                    except (OSError, ValueError, RuntimeError, KeyError) as error:
                        report["result"] = "blocked"
                        report["failure"] = {"category": "comparison.switch_payload", "message": str(error)}
                        return_code = 1
                else:
                    return_code = 1
            if json_mode:
                reports.append(report)
            else:
                print(json.dumps(report, indent=2))
    return return_code, reports


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    selection = parser.add_mutually_exclusive_group()
    selection.add_argument("--unit", help="build a unit by manifest id")
    selection.add_argument(
        "--object-name",
        help="build the unit owning this object basename (objdiff compatibility)",
    )
    parser.add_argument("--list", action="store_true", help="list configured units")
    parser.add_argument("--check", action="store_true", help="validate the manifest only")
    parser.add_argument("--compare", action="store_true", help="run canonical strict comparisons")
    parser.add_argument("--json", action="store_true", help="emit one JSON result")
    args = parser.parse_args()

    try:
        manifest = load_manifest()
        if args.check:
            result = {
                "ok": True,
                "schema_version": manifest["schema_version"],
                "units": len(manifest["units"]),
                "functions": sum(
                    len(unit["functions"]) for unit in manifest["units"].values()
                ),
            }
            print(json.dumps(result, indent=2) if args.json else (
                f"match-unit graph OK: {result['units']} units, "
                f"{result['functions']} functions"
            ))
            return 0
        if args.list:
            rows = [
                {
                    "unit": name,
                    "kind": unit["kind"],
                    "source": unit["source"],
                    "object": unit["object"],
                    "addresses": [row["address"] for row in unit["functions"]],
                }
                for name, unit in manifest["units"].items()
            ]
            if args.json:
                print(json.dumps(rows, indent=2))
            else:
                for row in rows:
                    print(
                        f"{row['unit']}: {row['source']} -> {row['object']} "
                        f"({', '.join(row['addresses'])})"
                    )
            return 0
        selector = args.unit or args.object_name
        if not selector:
            parser.error("one of --unit, --object-name, --list, or --check is required")
        name, unit = find_unit(selector, manifest)
        provenance = build_unit(name, unit, args.json, manifest["target_sha256"])
        compare_code, comparisons = (0, [])
        if args.compare:
            compare_code, comparisons = compare_unit(unit, args.json)
        if args.json:
            print(json.dumps({
                "result": "ok" if compare_code == 0 else "comparison_failed",
                "build": provenance,
                "comparisons": comparisons,
            }, indent=2))
        return compare_code
    except (OSError, RuntimeError, ValueError) as error:
        if args.json:
            print(json.dumps({
                "result": "error",
                "failure": {"category": "build.error", "message": str(error)},
            }, indent=2))
        else:
            print(f"error: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
