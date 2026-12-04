#!/usr/bin/env python3
"""Replay the CProfileDeckEdit constructor's remote COFF cleanup graph."""

from collections import Counter
import importlib.util
import json
from pathlib import Path
import struct
import sys

from coff_exception_rtti import Reader
import linked_pe as core
from linked_logic_error_origins import require
from workflow_manifest import ROOT, load_manifest

UNIT = "exact-first-profile-deck-constructor"
OWNER = "??0ProfileDeckConstructorView@th105@@QAE@PAUPlayerSlotRecord@1@HPAVCSprite@@@Z"
ENTRY, SIZE, ALIGNMENT = 0x44AAC0, 2136, 0x44AF2D
CLEANUP, INFO = 0x6B9EF0, 0x6DFB14
OFFSETS = (0, 11, 25, 42, 59, 76, 93, 110, 127, 144, 161, 191, 202, 248)
CODE_SYMBOLS = tuple(f"__unwindfunclet${OWNER}${i}" for i in range(12)) + (f"__ehhandler${OWNER}",)
INFO_SYMBOL, TABLE_SYMBOL = f"__ehfuncinfo${OWNER}", f"__unwindtable${OWNER}"
GUIDE, ARRAY = "??1GuideOverlay@th105@@QAE@XZ", "??_M@YGXPAXIHP6EX0@Z@Z"
COOKIE, FRAME = "@__security_check_cookie@4", "___CxxFrameHandler3"
MAP = "??1?$map@FCU?$less@F@std@@V?$allocator@U?$pair@$$CBFC@std@@@2@@std@@QAE@XZ"
STRING = "??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ"
TREE = "?$_Tree@V?$_Tmap_traits@FCU?$less@F@std@@V?$allocator@U?$pair@$$CBFC@std@@@2@$0A@@std@@@std@@"
DEQUE_TYPE = "?$deque@Viterator@?$_Tree@V?$_Tmap_traits@HUSpellRecordView@"


def audit(path, function):
    spec = importlib.util.spec_from_file_location("select_eh", ROOT / "scripts/audit-select-constructor.py")
    eh = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(eh)
    c = core.comparator()
    target_sha = c.verify_target()
    read = c.target_bytes
    r = Reader(path)

    def definition(prefix):
        names = {s.name for s in r.cf.symbols.values() if s.section_number > 0 and s.name.startswith(prefix)}
        require(len(names) == 1, f"ambiguous or missing cleanup definition: {prefix}")
        return names.pop()

    dq, tidy = (definition(name + DEQUE_TYPE) for name in ("??1", "?_Tidy@"))
    cleanup_calls = (
        ("??1Menu@th105@@UAE@XZ", 0x440730), ("??1CDesignBase@th105@@UAE@XZ", 0x421890),
        ("??1CSprite@@UAE@XZ", 0x40AD50), ("??1CSprite@@UAE@XZ", 0x40AD50),
        ("??1CSprite@@UAE@XZ", 0x40AD50), ("??1CTile@@UAE@XZ", 0x40AD50),
        ("??1CSprite@@UAE@XZ", 0x40AD50), ("??1ProfileDeckResourceGroupNative20@th105@@QAE@XZ", 0x42E900),
        (MAP, 0x43DED0), (dq, 0x448DE0), (ARRAY, 0x68A2A9), (STRING, 0x401E00),
    )
    calls = dict(cleanup_calls) | {COOKIE: 0x689D25, FRAME: 0x6899E7}
    handler = r.symbol(CODE_SYMBOLS[-1])
    code_section, info_section = r.section(handler.name), r.section(INFO_SYMBOL)
    require((code_section.name, code_section.raw_size) == (".text$x", OFFSETS[-1])
            and (info_section.name, info_section.raw_size) == (".xdata$x", 132)
            and r.symbol(INFO_SYMBOL).value == 0 and r.symbol(TABLE_SYMBOL).value == 36,
            "profile constructor EH section layout differs")
    parts = list(zip(CODE_SYMBOLS, OFFSETS, OFFSETS[1:]))
    data = {n: (at, read(at, size), frozenset({0}), "address") for n, at, size in (
        [(GUIDE, 0x43F330, 92), (INFO_SYMBOL, INFO, 36), (TABLE_SYMBOL, INFO + 36, 96)]
        + [(n, CLEANUP + lo, hi - lo) for n, lo, hi in parts[:-1]])}
    require(r.refs(INFO_SYMBOL, 132) == [(8, 6, TABLE_SYMBOL)]
            + [(40 + 8*i, 6, n) for i, n in enumerate(CODE_SYMBOLS[:-1])], "profile unwind pointer graph differs")
    for i, (name, lo, hi) in enumerate(parts):
        sym = r.symbol(name)
        require(sym.value == lo and sym.section_number == handler.section_number, "profile cleanup extent differs")
        refs = ([(19, 20, COOKIE), (32, 20, COOKIE), (37, 6, INFO_SYMBOL), (42, 20, FRAME)] if i == 12 else
                [(1, 6, GUIDE), (25, 20, ARRAY)] if i == 10 else [(hi - lo - 4, 20, cleanup_calls[i][0])])
        require(r.refs(name, hi - lo) == refs, f"profile cleanup relocation roles differ at state {i}")
    code = eh.replay_section(r.cf, code_section, CLEANUP, calls, data, read)
    meta = eh.replay_section(r.cf, info_section, INFO, calls, data, read)
    require(struct.unpack_from("<9I", meta) == (0x19930522, 12, INFO + 36, 0, 0, 0, 0, 0, 1)
            and [struct.unpack_from("<iI", meta, 36 + 8*i) for i in range(12)]
            == [(i-1, CLEANUP + OFFSETS[i]) for i in range(12)], "profile unwind parent chain differs")
    for i, (_, lo, hi) in enumerate(parts):
        destination = calls[FRAME] if i == 12 else cleanup_calls[i][1]
        tails = {} if i == 10 else {CLEANUP + hi - 5: destination}
        core.decode_closed_body(code[lo:hi], CLEANUP + lo, tail=bool(tails), external_exits=tails)

    require((r.symbol(OWNER).value, r.section(OWNER).raw_size) == (0, SIZE), "profile callable extent differs")
    bindings = dict(x.rsplit("=", 1) for x in function["dir32_targets"])
    roots = c.known_targets() | {n: int(v, 0) for n, v in (x.rsplit("=", 1) for x in function["rel32_targets"])}
    body = c.coff_symbol_bytes(path, OWNER, ENTRY, SIZE, roots, c.known_data_targets(), bindings)
    rows = core.decode_closed_body(body, ENTRY, alignment_sites={ALIGNMENT})
    cut = OFFSETS[-2]
    blobs = [("callable", ENTRY, body), ("cleanup", CLEANUP, code[:cut]),
             ("handler", CLEANUP + cut, code[cut:]), ("metadata", INFO, meta)]
    erase = definition("?erase@" + TREE + "QAE?AViterator@12@V312@0@Z")
    delete = {"??3@YAXPAX@Z": 0x6898EA}
    range_calls = {"__invalid_parameter_noinfo": 0x68A143, definition("?_Erase@" + TREE): 0x42CE20,
                   definition("?_Inc@const_iterator@" + TREE): 0x42CD00,
                   definition("?erase@" + TREE + "QAE?AViterator@12@V312@@Z"): 0x43C3A0}
    for name, at, size, edges in ((MAP, 0x43DED0, 52, {erase: 0x43D100} | delete), (erase, 0x43D100, 201, range_calls),
                                  (dq, 0x448DE0, 5, {tidy: 0x420A80}), (tidy, 0x420A80, 104, delete),
                                  (STRING, 0x401E00, 38, delete)):
        require((r.symbol(name).value, r.section(name).raw_size) == (0, size), f"cleanup callee extent differs at {at:#x}")
        blobs.append((hex(at), at, c.coff_symbol_bytes(path, name, at, size, edges, {})))
    regions = {n: eh.region_result(blob, read(at, len(blob)), at) for n, at, blob in blobs}
    return dict(result="exact" if all(region["exact"] for region in regions.values()) else "mismatch",
                target_sha256=target_sha, object_sha256=core.sha(path), regions=regions,
                unreachable_alignment=hex(ALIGNMENT), owned_bytes=sum(i.size for i in rows if i.address != ALIGNMENT),
                callable_relocations=Counter(kind for _, kind, _ in r.refs(OWNER, SIZE)))


if __name__ == "__main__":
    try:
        unit = load_manifest()["units"][UNIT]
        path = Path(sys.argv[1]) if len(sys.argv) == 2 else ROOT / unit["object"]
        result = audit(path, next(f for f in unit["functions"] if int(f["address"], 0) == ENTRY))
        print(json.dumps(result, indent=2))
        raise SystemExit(result["result"] != "exact")
    except (OSError, ValueError, KeyError, RuntimeError, struct.error) as exc:
        raise SystemExit(str(exc))
