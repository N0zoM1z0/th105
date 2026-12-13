#!/usr/bin/env python3
"""Compare the complete VC8 COFF cleanup sections for GameConfig's constructor."""

import importlib.util
import json
from pathlib import Path
import sys

from coff_exception_rtti import Reader
from linked_pe import sha
from linked_logic_error_origins import require
from workflow_manifest import ROOT, load_manifest

UNIT = "exact-first-game-config-defaults"
ACTIONS = (0x6B7A60, 0x6B7A68, 0x6B7A73, 0x6B7A86)
HANDLER, END = 0x6B7A91, 0x6B7AAC
UNWIND, INFO = 0x6DDBAC, 0x6DDBCC
STRING_DTOR = "??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ"
DEQUE_DTOR = ("??1?$deque@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
              "V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@QAE@XZ")


def audit(path, function):
    spec = importlib.util.spec_from_file_location("select_eh", ROOT / "scripts/audit-select-constructor.py")
    eh = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(eh)
    target_sha = eh.canonical.verify_target()
    read = eh.canonical.target_bytes
    r = Reader(path)
    owner = function["symbol_base"]
    handler, table, info = (p + owner for p in ("__ehhandler$", "__unwindtable$", "__ehfuncinfo$"))
    actions = [f"__unwindfunclet${owner}${i}" for i in range(len(ACTIONS))]
    code, meta = r.section(handler), r.section(table)
    require((code.name, code.raw_size, meta.name, meta.raw_size) ==
            (".text$x", END - ACTIONS[0], ".xdata$x", 68), "GameConfig EH section extents differ")
    for name, at in zip([*actions, handler], [*ACTIONS, HANDLER]):
        require(r.section(name) == code and r.symbol(name).value == at - ACTIONS[0],
                "GameConfig EH action boundary differs: " + name)
    require(r.section(info) == meta and r.symbol(table).value == 0 and r.symbol(info).value == 32,
            "GameConfig FuncInfo/unwind table layout differs")
    require(r.refs(table, 68) == [(4 + i * 8, 6, name) for i, name in enumerate(actions)] + [(40, 6, table)],
            "GameConfig unwind pointer graph differs")
    require(r.refs(actions[0], END - ACTIONS[0]) ==
            [(4, 20, STRING_DTOR), (15, 20, STRING_DTOR), (20, 6, STRING_DTOR),
             (33, 20, "??_M@YGXPAXIHP6EX0@Z@Z"), (45, 20, DEQUE_DTOR),
             (62, 20, "@__security_check_cookie@4"), (67, 6, info), (72, 20, "___CxxFrameHandler3")],
            "GameConfig cleanup relocation roles differ")
    calls = {STRING_DTOR: 0x401E00, DEQUE_DTOR: 0x40F8E0, "??_M@YGXPAXIHP6EX0@Z@Z": 0x68A2A9,
             "@__security_check_cookie@4": 0x689D25, "___CxxFrameHandler3": 0x6899E7}
    data = [*zip(actions, ACTIONS, (8, 11, 19, 11)), (table, UNWIND, 32),
            (info, INFO, 36), (STRING_DTOR, 0x401E00, 38)]
    absolute = {name: (at, read(at, size), frozenset({0}), "address") for name, at, size in data}
    regions = {}
    for name, section, at in (("funclets_and_handler", code, ACTIONS[0]), ("unwind_and_funcinfo", meta, UNWIND)):
        replayed = eh.replay_section(r.cf, section, at, calls, absolute, read)
        regions[name] = eh.region_result(replayed, read(at, section.raw_size), at)
    return {"target_sha256": target_sha, "object_sha256": sha(path), "regions": regions}


if __name__ == "__main__":
    unit = load_manifest()["units"][UNIT]
    try:
        path = Path(sys.argv[1]) if len(sys.argv) == 2 else ROOT / unit["object"]
        result = audit(path, unit["functions"][0])
        print(json.dumps(result, indent=2))
        raise SystemExit(not all(region["exact"] for region in result["regions"].values()))
    except (OSError, RuntimeError, ValueError) as exc:
        raise SystemExit(str(exc))
