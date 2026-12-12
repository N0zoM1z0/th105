#!/usr/bin/env python3
"""Replay the CSV range insert's two outlined pushes and string construction."""
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess
import tomllib

from coff_exception_rtti import Reader
import linked_pe as core
from linked_logic_error_origins import require

SOURCES = (
    ("cfile-list", 0x40F8F0, 91, (18, 49, 75)),
    ("menu-connect-history", 0x410E20, 92, (18, 47, 73)),
)
STRING = "V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@"
CONSTRUCT = f"??$_Construct@{STRING}V12@@std@@YAXPA{STRING.removesuffix('std@@')}0@ABV10@@Z"
ASSIGN = f"?assign@{STRING[1:]}QAEAAV12@ABV12@II@Z"
GROW = f"?_Growmap@?$deque@{STRING}V?$allocator@{STRING}@2@@std@@IAEXI@Z"


def rebound(reader, read, name, address, size, refs, *, executable=True, extent=True, tail=False):
    symbol, section = reader.symbol(name), reader.section(name)
    require(bool(section.characteristics & 0x20000000) == executable,
            f"wrong COFF section for {name}")
    if extent:
        require(section.raw_size - symbol.value == size, f"wrong COFF extent for {name}")
    raw = bytearray(reader.raw(name, size))
    found = reader.refs(name, size)
    require(found == [(off, kind, sym) for off, kind, sym, _ in refs],
            f"COFF reference identity differs at {address:#x}: {found}")
    for off, kind, sym, dst in refs:
        require(raw[off:off + 4] == b"\0" * 4, f"unexpected addend for {sym}")
        if kind == 0x14:
            require(raw[off - 1] in (0xe8, 0xe9), "REL32 must belong to a direct transfer")
            struct.pack_into("<i", raw, off, dst - address - off - 4)
        else:
            require(kind == 6, "unexpected COFF relocation kind")
            struct.pack_into("<I", raw, off, dst)
    require(raw == read(address, size), f"canonical bytes differ at {address:#x}")
    if executable:
        core.decode_closed_body(raw, address, tail=tail)
    return dict(symbol=name, address=hex(address), size=size, sha256=hashlib.sha256(raw).hexdigest(),
                relocations=[dict(offset=o, type=k, symbol=s, address=hex(a)) for o, k, s, a in refs])


def qualify(object_path, read, push, target, size, fields):
    r = Reader(object_path)
    construct = CONSTRUCT
    handler = "__ehhandler$" + construct
    action = "__unwindfunclet$" + construct + "$0"
    info = "__ehfuncinfo$" + construct
    unwind = "__unwindtable$" + construct
    code = [rebound(r, read, push, target, size, [
        (fields[0], 0x14, GROW, 0x40fe30),
        (fields[1], 0x14, "??2@YAPAXI@Z", 0x689dcb),
        (fields[2], 0x14, construct, 0x410430),
    ]), rebound(r, read, construct, 0x410430, 97, [
        (3, 6, handler, 0x6ba781), (16, 6, "___security_cookie", 0x6f7a88),
        (77, 0x14, ASSIGN, 0x4020d0),
    ])]
    require(r.symbol(action).section_number == r.symbol(handler).section_number and
            r.symbol(handler).value - r.symbol(action).value == 17,
            "construction action does not own the 17 bytes preceding its handler")
    require(r.symbol(unwind).section_number == r.symbol(info).section_number and
            r.symbol(info).value - r.symbol(unwind).value == 8,
            "construction unwind record does not precede its FuncInfo")
    eh = [rebound(r, read, action, 0x6ba770, 17, [(9, 0x14, "??3@YAXPAX0@Z", 0x402810)], extent=False),
          rebound(r, read, handler, 0x6ba781, 27, [(13, 0x14, "@__security_check_cookie@4", 0x689d25),
                    (18, 6, info, 0x6e02c4), (23, 0x14, "___CxxFrameHandler3", 0x6899e7)], tail=True),
          rebound(r, read, unwind, 0x6e02bc, 8, [(4, 6, action, 0x6ba770)], executable=False, extent=False),
          rebound(r, read, info, 0x6e02c4, 36, [(8, 6, unwind, 0x6e02bc)], executable=False)]
    return dict(object_sha256=core.sha(object_path), code=code, eh=eh)


def main():
    c = core.comparator()
    sha = c.verify_target()
    work = core.ROOT / "build/csv-string-push"
    work.mkdir(exist_ok=True)
    env = os.environ | {"TH105_ENABLE_GS": "1", "TH105_INLINE_MODE": "default"}
    tools, _ = core.pinned_tools()
    compiler_sha = core.sha(tools / "bin/cl.exe")
    proofs = []
    for origin, address, size, fields in SOURCES:
        doc = tomllib.loads((core.ROOT / f"config/vc8-generated-{origin}-std-origin-anchors.toml").read_text())
        anchor, = (a for a in doc["anchors"] if int(a["address"], 0) == address)
        require(anchor["size"] == size and doc["target_sha256"] == sha, "unexpected origin anchor")
        require(compiler_sha == doc["compiler_sha256"], "unexpected anchor compiler")
        source = core.ROOT / doc["source"]
        obj = work / (source.stem + ".obj")
        log = work / (source.stem + ".log")
        with log.open("w") as stream:
            process = subprocess.run([str(core.ROOT / "scripts/compile-unit.sh"), str(source), str(obj)],
                                     cwd=core.ROOT, env=env, stdout=stream, stderr=subprocess.STDOUT, timeout=36)
        core.check_build_phase("COFF deque push", process.returncode, log)
        proofs.append(dict(source=doc["source"], **qualify(obj, c.target_bytes, anchor["symbol"], address, size, fields)))
    print(json.dumps(dict(target_sha256=sha, compiler_sha256=compiler_sha, proofs=proofs), indent=2))


if __name__ == "__main__":
    main()
