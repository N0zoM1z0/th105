#!/usr/bin/env python3
"""Verify the remote EH of the exact-first Scenario interpreter COFF unit."""

import json
import runpy
import struct

from coff_exception_rtti import Reader
import linked_pe as core
from linked_logic_error_origins import require
from workflow_manifest import ROOT, compiler_sha256, load_manifest, unit_input_digest

UNIT = "exact-first-scenario-command-update"
OWNER = "?update@CScenarioData@th105@@UAECXZ"
HANDLER, INFO, TABLE = (prefix + OWNER for prefix in ("__ehhandler$", "__ehfuncinfo$", "__unwindtable$"))
CODE, HANDLER_AT, META = 0x6BAAD0, 0x6BAB30, 0x6E0600
STRING = "??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ"
EVENT, STAND = "??1ScenarioEventHandle@th105@@QAE@XZ", "??1ScenarioStandPath@th105@@QAE@XZ"
ENTRY = "??1ScenarioRenderEntry9C@th105@@QAE@XZ"
COOKIE, FRAME = "@__security_check_cookie@4", "___CxxFrameHandler3"
CALLS = {STRING: 0x401E00, EVENT: 0x426080, STAND: 0x401E00, ENTRY: 0x434C60,
         COOKIE: 0x689D25, FRAME: 0x6899E7}


def audit(path):
    c = core.comparator()
    target_sha = c.verify_target()
    read = c.target_bytes
    r = Reader(path)
    code, meta = r.section(HANDLER), r.section(INFO)
    require((code.name, code.raw_size, r.symbol(HANDLER).value) == (".text$x", 142, 96)
            and (meta.name, meta.raw_size, r.symbol(INFO).value, r.symbol(TABLE).value)
            == (".xdata$x", 108, 0, 36)
            and r.symbol(TABLE).section_number == r.symbol(INFO).section_number,
            "Scenario EH section ownership differs")
    require([(off, kind) for off, kind, name in r.refs(OWNER, 6121) if name == HANDLER] == [(9, 6)]
            and r.pointer(OWNER, 9) == HANDLER,
            "Scenario entry does not install its EH handler")
    require(r.refs(HANDLER, 46) == [(19, 20, COOKIE), (32, 20, COOKIE), (37, 6, INFO), (42, 20, FRAME)]
            and r.refs(INFO, 36) == [(8, 6, TABLE)], "Scenario handler or FuncInfo edges differ")
    table = read(META + 36, 72)
    actions = [r.pointer(TABLE, 8*i + 4) for i in range(9)]
    require(len(set(actions)) == 9 and r.refs(TABLE, 72) == [(8*i + 4, 6, name) for i, name in enumerate(actions)],
            "Scenario unwind entries differ")
    addresses = [struct.unpack_from("<I", table, 8*i + 4)[0] for i in range(9)]
    require(addresses[0] == CODE and addresses == sorted(set(addresses)) and addresses[-1] < HANDLER_AT,
            "Scenario target cleanup extents differ")
    targets = [(INFO, META, 36), (TABLE, META + 36, 72)]
    destructors = [EVENT, STRING, STAND, STRING, STRING, STRING, STRING, ENTRY, ENTRY]
    for name, at, end, dtor in zip(actions, addresses, addresses[1:] + [HANDLER_AT], destructors):
        n = end - at
        symbol = r.symbol(name)
        require(name.startswith("__unwindfunclet$" + OWNER + "$")
                and symbol.section_number == r.symbol(HANDLER).section_number and symbol.value == at - CODE
                and r.refs(name, n) == [(n - 4, 20, dtor)] and r.raw(name, 4, n - 4) == b"\0" * 4,
                f"Scenario cleanup role or addend differs at {at:#x}")
        targets.append((name, at, n))
    require(all(r.raw(HANDLER, 4, offset) == b"\0" * 4 for offset in (19, 32, 42)),
            "Scenario EH handler call addend differs")
    data = {name: (at, read(at, n), frozenset({0}), "address") for name, at, n in targets}
    helpers = runpy.run_path(str(ROOT / "scripts/audit-select-constructor.py"))
    regions = {}
    for name, section, base in [("code", code, CODE), ("metadata", meta, META)]:
        blob = helpers["replay_section"](r.cf, section, base, CALLS, data, read)
        regions[name] = helpers["region_result"](blob, read(base, section.raw_size), base)
    return dict(result="exact" if all(row["exact"] for row in regions.values()) else "mismatch",
                target_sha256=target_sha, object_sha256=core.sha(path), regions=regions,
                unwind_actions=[dict(symbol=name, address=hex(at)) for name, at in zip(actions, addresses)])


def main():
    unit = load_manifest()["units"][UNIT]
    path = ROOT / unit["object"]
    provenance = json.loads(path.with_suffix(path.suffix + ".provenance.json").read_text())
    digest, _ = unit_input_digest(UNIT, unit)
    require(provenance.get("unit") == UNIT and provenance.get("input_digest") == digest
            and provenance.get("object_sha256") == core.sha(path)
            and provenance.get("compiler_sha256") == compiler_sha256(),
            f"rebuild {UNIT} before auditing its EH")
    result = audit(path)
    print(json.dumps(result, indent=2))
    return result["result"] != "exact"


if __name__ == "__main__":
    try:
        raise SystemExit(main())
    except (OSError, ValueError, KeyError, RuntimeError, struct.error) as exc:
        raise SystemExit(str(exc))
