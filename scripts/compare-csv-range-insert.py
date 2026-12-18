#!/usr/bin/env python3
"""Rebuild and compare the stock VC8 CSV string deque range insertion."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import subprocess

import capstone
import pefile

import linked_pe as core
from linked_design_vtables import DESIGN_RANGE_EDGES, LOADER, POINTER_XRAN, range_failure
from linked_lifecycle import rebase_data, target_handler, unique_symbol
from linked_logic_error_origins import require
from workflow_manifest import load_manifest, unit_input_digest

UNIT = "exact-first-csv-file-loading"
START = 0x410600
CATCHES = (0x410A4B, 0x410DF7)
INSERT = "??$_Insert@V?$_Deque_const_iterator@V?$basic_string"
FORWARD = "??$insert@V?$_Deque_const_iterator@V?$basic_string"
PLACEMENT_DELETE = "??3@YAXPAX0@Z"
DEQUE = "@?$deque@V?$basic_string"
FONT_OWNER_SOURCE = "src/assets/TextFontOwner.cpp"
FONT_OWNER = "GptWeb_TextFontOwner.ltcg.obj"
FONT_PARSER = "?parse_text_markup@th105@@YGHPAUTextFontOwner194@1@PBDPAI2@Z"
FONT_REGIONS = (
    (0x4113E0, 67, "??0TextFontConfig128@th105@@QAE@XZ"),
    (0x411430, 138, "??0TextFontOwner194@th105@@QAE@XZ"),
    (0x4114C0, 210, "??1TextFontOwner194@th105@@QAE@XZ"),
    (0x4115A0, 439, "?configure@TextFontOwner194@th105@@QAEXPBUTextFontConfig128@2@@Z"),
    (0x4040B0, 26, "?_Buynode@?$list@PAIV?$allocator@PAI@std@@@std@@IAEPAU_Node@?$_List_nod@PAIV?$allocator@PAI@std@@@2@XZ"),
    (0x408A00, 71, "?_Tidy@?$list@PAIV?$allocator@PAI@std@@@std@@IAEXXZ"),
)
CALLS = {
    **{address: symbol for address, _, symbol in FONT_REGIONS},
    0x4020D0: "?assign@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEAAV12@ABV12@II@Z",
    0x402810: PLACEMENT_DELETE,
    0x40E5B0: "??$_Allocate@PAV?$basic_string",
    0x40F8F0: "?push_back" + DEQUE,
    0x40FE30: "?_Growmap" + DEQUE,
    0x410190: "?pop_back" + DEQUE,
    0x4101F0: "?_Xlen" + DEQUE,
    0x410430: "??$_Construct@V?$basic_string",
    0x410600: INSERT,
    0x410E20: "?push_front" + DEQUE,
    0x410E80: "?pop_front" + DEQUE,
    0x410ED0: "??$copy@V?$_Deque_const_iterator@V?$basic_string",
    0x410F40: "??$copy@V?$_Deque_iterator@V?$basic_string",
    0x410FC0: "??$copy_backward@V?$_Deque_iterator@V?$basic_string",
    0x411040: "??$_Copy_opt@V?$_Deque_const_iterator@V?$basic_string",
    0x411100: "??$_Copy_opt@V?$_Deque_iterator@V?$basic_string",
    0x4111C0: "??$_Copy_backward_opt@V?$_Deque_iterator@V?$basic_string",
    0x411280: "??$_Copy_opt@V?$_Deque_const_iterator@V?$basic_string",
    0x411330: "??$_Copy_backward_opt@V?$_Deque_iterator@V?$basic_string",
    0x6898EA: "??3@YAXPAX@Z",
    0x6899E7: "___CxxFrameHandler3",
    0x689D25: "@__security_check_cookie@4",
    0x689DCB: "??2@YAPAXI@Z",
    0x689EB0: "_memmove_s",
    0x68A143: "__invalid_parameter_noinfo",
    0x68A153: "__CxxThrowException@8",
    0x665B8A: "??_U@YAPAXI@Z",
    0x68AA26: "??_V@YAXPAX@Z",
}
PUBLIC = (0x40F8F0, 0x410190, 0x410E20, 0x410E80, 0x410F40, 0x410FC0, 0x411100, 0x4111C0)
CONSTRUCT = ("??$_Construct@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@"
             "YAXPAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@0@ABV10@@Z")
# This order reaches the measured C2 inlining threshold with real game code.
MERGED_INPUTS = (
    "gpt-web-text-texture-runtime", "exact-first-bgm-stream-lifetime", "exact-first-network-rejection",
    "gpt-web-bgm-service-runtime", "gpt-web-audio-scheduler-listeners",
    "exact-first-application-bootstrap-linked", "exact-first-input-state-update",
    "exact-first-texture-stage-binding-linked", "gpt-web-text-font-owner", "exact-first-text-font-renderer",
    # Keep graphics before control so it owns the shared VC8 catch(int) descriptor.
    "cross-v106a-application-graphics-worker", "exact-first-application-initialization",
    "cross-v106a-application-scene-lifecycle", "exact-first-wave-service-load",
)
APPLICATION_STATE = "?g_application_state@th105@@3UApplicationState@1@A"
SHARED_INPUTS = {
    "src/ui/design/TextTextureRuntime.cpp": ("TH105_TEXT_TEXTURE_EXTERNAL_FONT", "TH105_RESOURCE_TOKEN_MANAGER_EXTERNAL"),
    "src/platform/ApplicationBootstrapGrowthLinked.cpp": ("TH105_BATTLE_THREAD_RUNTIME_ELSEWHERE",),
    "src/platform/ApplicationLifecycle.cpp": ("TH105_CRITICAL_SECTION_RUNTIME_ELSEWHERE",),
    # The merged wave input supplies the DirectSound gain and volume leaves.
    "src/audio/BgmServiceRuntime.cpp": ("TH105_BGM_BUFFER_VOLUME_ELSEWHERE",),
    "src/audio/WaveServiceLoad.cpp": ("TH105_WAVE_MERGED",),
}


def member_symbol(symbols, address, *, nonconst_copy=False):
    # Both native callers use the same forward loop; this link emits the
    # const and nonconst input instantiations separately.
    prefix = CALLS[0x411100 if address == 0x411280 and nonconst_copy else address]
    hits = [prefix] if prefix in symbols else [n for n in symbols if n.startswith(prefix)]
    if address in (0x411040, 0x411100, 0x4111C0, 0x411280, 0x411330):
        tag = "random_access" if address in (0x411040, 0x411100, 0x4111C0) else "forward"
        hits = [n for n in hits if f"@U{tag}_iterator_tag@" in n]
    require(len(hits) == 1 and len(symbols[hits[0]]) == 1, f"ambiguous or missing MAP symbol: {prefix}")
    return hits[0]


def current_context(name, unit, work):
    """Reuse current compiler inputs, or rebuild only this contributed unit."""
    tools = core.pinned_tools(unit.get("link_runtime", "import") == "static")[1]
    local = dict(unit, object=str((work / "inputs" / Path(unit["object"]).name).relative_to(core.ROOT)))
    for candidate in (unit, local):
        image = core.ROOT / candidate["object"]
        try:
            metadata = json.loads(image.with_suffix(".link.json").read_text())
            expected = {
                "unit": name, "tools": tools,
                "input_digest": unit_input_digest(name, candidate)[0],
                "ltcg_object_sha256": core.sha(image.with_suffix(".ltcg.obj")),
                "coff_inputs": core.coff_inputs(candidate, image),
            }
            if candidate.get("linked_cil_sources"):
                expected["cil_inputs"] = core.cil_inputs(candidate, image)
            if all(metadata.get(key) == value for key, value in expected.items()):
                return candidate, metadata
        except FileNotFoundError:
            pass
    return local, core.build_linked(name, local)


def merged_link_inputs(unit, work, args, win, contexts, shared_inputs):
    from linked_xiph_sdk import inputs as xiph_inputs
    csv_image = core.ROOT / unit["object"]
    bindings = {b["symbol"]: b for b in core.target_bindings(unit)}
    seen = {"src/library/FontMarkupPlacementDelete.cpp", *unit["linked_coff_sources"],
            *(x["source"] for x in unit["linked_cil_sources"])}
    # Keep one bootstrap (the gamepad-growth input), with the real thread
    # handle from ApplicationLifecycle and critical section from BGM.
    seen.update(("src/engine/AngleLookup.cpp", "src/platform/BattleThreadHandleRuntime.cpp",
                 "src/platform/ApplicationBootstrapLinked.cpp"))
    real_code = {
        "?mt19937_seed_u32@th105@@YAXI@Z", "?wait_for_exit@BattleThreadHandle@th105@@QAEXXZ",
        "_bootstrap_control_thread@4", "_bootstrap_graphics_thread@4", "_bootstrap_scene_thread@4",
        "_application_graphics_worker", "?present_d3d_frame@th105@@YA_NXZ",
        "?create_audio_scheduler_listener_event@th105@@YAPAXXZ",
        "?wait_audio_scheduler_listener_event@th105@@YGHPAX@Z",
        "?remove_audio_scheduler_listener_event@th105@@YGHPAX@Z",
    }
    stubs_seen = {}
    # CSV already owns the binder and lookup. Take only the real aligned
    # Scenario/rectangle/line caller graph from the binder's standalone unit.
    seen.add("src/ui/design/TextureHandleRuntime.cpp")
    # Use the real CIL owner instead of the renderer unit's COFF copy.
    # The font growth COFF source already includes the shared string operations.
    seen.update((FONT_OWNER_SOURCE, "src/library/FontMarkupStringOperations.cpp"))
    additions = []
    for donor, metadata in contexts:
        image = core.ROOT / donor["object"]
        if donor.get("link_xiph_sdk"):
            require(xiph_inputs(donor, image) == metadata["xiph_archives"], "stale merged Vorbis inputs")
        for bind in core.target_bindings(donor):
            if bind["symbol"] == APPLICATION_STATE:
                require(bind["address"] == 0x702820, "wrong application singleton target")
                continue  # ApplicationLifecycle.cpp owns the real initialized object.
            require(bindings.setdefault(bind["symbol"], bind)["address"] == bind["address"],
                    "inconsistent merged data binding: " + bind["symbol"])
        stubs = []
        for b in core.code_bindings(donor):
            name = b["symbol"]
            if b["in_link"] or name in real_code:
                continue
            if name in stubs_seen:
                require(stubs_seen[name] == b["address"], "inconsistent merged code binding: " + name)
            else:
                stubs.append(b)
                stubs_seen[name] = b["address"]
        if stubs:
            path = work / image.with_suffix(".codestubs.obj").name
            path.write_bytes(core.code_stub_object(stubs))
            additions.append(win(path))
        if donor["source"] in shared_inputs:
            additions.append(shared_inputs[donor["source"]])
        elif donor["source"] != "src/assets/TextureStageBinding.cpp":
            additions.append(win(image.with_suffix(".ltcg.obj")))
        for kind in ("coff", "cil"):
            for i, item in enumerate(donor.get(f"linked_{kind}_sources", [])):
                source = item["source"] if kind == "cil" else item
                if source not in seen:
                    additions.append(win(image.with_suffix(f".{kind}{i}.obj")))
                    seen.add(source)
        for arg in metadata["link_command"]:
            library = arg.lower().rsplit("\\", 1)[-1]
            if ((arg.startswith("/EXPORT:") or library.endswith(".lib"))
                    and library not in ("msvcrt.lib", "msvcprt.lib")
                    and arg not in args and arg not in additions):
                additions.append(arg)
    obj = work / "merged.bindings.obj"
    obj.write_bytes(core.absolute_data_object(list(bindings.values())))
    old = win(csv_image.with_suffix(".bindings.obj"))
    require(args.count(old) == 1, "missing configured CSV binding object")
    return [win(obj) if a == old else a for a in args] + additions


def build_control(unit, work, contexts=()):
    """Keep the canonical CSV link intact; change only the range's visibility."""
    exact_reader, = core.compare_linked(UNIT, unit, {"0x0040CF40"})
    require(exact_reader["result"] == "exact", "first rebuild the configured CSV unit")
    base = core.ROOT / unit["object"]
    settings = json.loads(base.with_suffix(".link.json").read_text())
    env = os.environ.copy()
    env.update(WINEPREFIX=env.get("TH105_WINEPREFIX", str(core.ROOT / ".tools/wine-msvc8")),
               WINEARCH="win32", WINEDEBUG="-all")
    for var in ("CL", "_CL_", "LINK", "_LINK_", "INCLUDE", "LIB", "LIBPATH"):
        env[var] = ""

    def run(args, label):
        log = work / (label + ".log")
        with log.open("w") as output:
            ret = subprocess.run(args, cwd=core.ROOT, env=env, stdout=output,
                                 stderr=subprocess.STDOUT, timeout=40)
        core.check_build_phase(label, ret.returncode, log)

    def win(path):
        return subprocess.run(["winepath", "-w", str(path)], env=env, cwd=core.ROOT,
                              capture_output=True, text=True, check=True, timeout=10).stdout.strip()

    def replace(text, old, new):
        require(text.count(old) == 1, "CSV visibility declaration has moved")
        return text.replace(old, new)

    def compile_source(path, source, command, flags=()):
        path.write_text(source)
        obj = path.with_suffix(".obj")
        run(command[:-2] + list(flags) + ["/Fo" + win(obj), win(path)], path.stem)
        return win(obj)

    defaults = settings["compile_command"]
    slot = unit["linked_coff_sources"].index("src/library/CsvParserContainers.cpp")
    coff = settings["coff_compile_commands"][slot]
    containers = (core.ROOT / unit["linked_coff_sources"][slot]).read_text()
    main = (core.ROOT / unit["source"]).read_text()
    archive = (core.ROOT / "src/assets/PackageArchiveLoaderLinked.cpp").read_text()
    placement = archive[archive.index("#include <stddef.h>"):archive.index("#include <string>")]
    includes = "#include <deque>\n#include <string>\n"
    front, back = (f"void std::deque<std::string>::push_{end}(const std::string &);\n"
                   for end in ("front", "back"))
    main = replace(main, "extern template " + back, "")
    main = placement + replace(main, includes, includes + "extern template " + front + "extern template " + back)
    containers = replace(containers, "template __declspec(noinline) " + back, "")
    inputs = {
        defaults[-2][3:]: compile_source(work / "main.ltcg.cpp", main, defaults),
        coff[-2][3:]: compile_source(work / "containers.coff.cpp", containers, coff),
    }
    providers = compile_source(work / "deque-push.ltcg.cpp", includes + "template " + front + "template " + back,
                               defaults, ("/Os",))
    placement_obj = work / "placement-delete.obj"
    run(coff[:-2] + ["/Fo" + win(placement_obj), win(core.ROOT / "src/library/FontMarkupPlacementDelete.cpp")],
        "placement-delete")

    def link(stem, exports=(), *, push_object=providers, shared_inputs=None):
        args = ["/MAP:" + win(stem.with_suffix(".map")) if a.startswith("/MAP:") else
                "/OUT:" + win(stem.with_suffix(".dll")) if a.startswith("/OUT:") else inputs.get(a, a)
                for a in settings["link_command"]]
        args += [push_object, win(placement_obj)] + ["/EXPORT:" + n for n in exports]
        if shared_inputs:
            from linked_design_map_erase import SCENARIO

            args = merged_link_inputs(unit, work, args, win, contexts, shared_inputs)
            # Keep the real COFF destructor and its checked Design tree erasure.
            args.append("/INCLUDE:" + SCENARIO)
        run(args, stem.name)

    internal = work / "private-abi"
    link(internal)
    symbols = core.parse_map_symbols(internal.with_suffix(".map").read_text())
    exports = [member_symbol(symbols, at) for at in PUBLIC]
    if contexts:
        speed = compile_source(work / "O2-construct-export.cpp", includes + "template " + front + "template " + back,
                               defaults)
        # These inputs use the declarations of services already defined in
        # the merged font, application lifecycle and BGM translation units.
        shared = {}
        for donor, metadata in contexts:
            source = donor["source"]
            if source in SHARED_INPUTS:
                name = Path(donor["object"]).with_suffix(".ltcg.cpp").name
                shared[source] = compile_source(work / name, (core.ROOT / source).read_text(),
                    metadata["compile_command"], tuple("/D" + name for name in SHARED_INPUTS[source])
                    + ("/I" + win((core.ROOT / source).parent),))
        merged = work / "merged"
        # Preserve native own alignment on the two Design SDK frames. The
        # byte-vector and pointer-vector error paths keep their 117-byte frame.
        link(merged, [*exports, CONSTRUCT, *DESIGN_RANGE_EDGES], push_object=speed, shared_inputs=shared)
        return merged
    exact_abi = work / "range-insert"
    link(exact_abi, sorted(exports))
    return exact_abi


def inspect_cfg(raw, start, catches, throw):
    decoder = capstone.Cs(3, 4)
    decoder.detail = True
    ins = {i.address: i for i in decoder.disasm(raw, start)}
    require(sum(i.size for i in ins.values()) == len(raw) == 2071 and len(ins) == 714,
            "range insert does not contain the complete native instruction extent")
    require([i.op_str for i in ins.values() if i.mnemonic == "ret"] == ["0x2c"] * 3,
            "range insert does not retain all three native return boundaries")
    pending, seen, throws = [start, *catches], set(), set()
    while pending:
        at = pending.pop()
        if at in seen:
            continue
        require(at in ins, "range insert has an unowned CFG edge")
        i = ins[at]
        seen.add(at)
        if i.mnemonic == "ret":
            continue
        if i.bytes[0] == 0xe8 and i.operands[0].imm == throw:
            throws.add(at)
            continue
        if i.group(capstone.CS_GRP_JUMP):
            require(i.operands[0].type == capstone.x86.X86_OP_IMM, "indirect branch in range insert")
            pending.append(i.operands[0].imm)
            if i.mnemonic == "jmp":
                continue
        pending.append(at + i.size)
    gaps = set(ins) - seen
    require({a - start for a in throws} == {0x466, 0x812} and
            {a - start for a in gaps} == {0x13d, 0x67d} and
            all(bytes(ins[a].bytes) == b"\x8d\x49\x00" and (a + 3) % 16 == 0 and a + 3 in seen for a in gaps),
            "range insert catch endings or loop alignment differ")


def qualify(stem, *, outlined_pushes=False, resource_tokens=False):
    image, maps = stem.with_suffix(".dll"), stem.with_suffix(".map")
    c = core.comparator()
    target_hash = c.verify_target()
    pe = pefile.PE(str(image))
    require(pe.FILE_HEADER.Machine == 0x14c and pe.OPTIONAL_HEADER.Magic == 0x10b and
            pe.FILE_HEADER.Characteristics & 0x2000, "range comparison needs an x86 PE32 DLL")
    text = maps.read_text()
    functions, symbols = core.parse_map(text), core.parse_map_symbols(text)
    decoder = capstone.Cs(3, 4)
    decoder.detail = True
    regions = []

    def named(prefix):
        hits = [prefix] if prefix in symbols else [n for n in symbols if n.startswith(prefix)]
        require(len(hits) == 1 and len(symbols[hits[0]]) == 1, f"ambiguous or missing MAP symbol: {prefix}")
        name = hits[0]
        return symbols[name][0][0], name

    def read(at, size):
        rva = at - pe.OPTIONAL_HEADER.ImageBase
        section = pe.get_section_by_rva(rva)
        require(section is not None and section == pe.get_section_by_rva(rva + size - 1), "range escapes PE section")
        result = pe.get_data(rva, size)
        require(len(result) == size, "range is not fully file-backed")
        return result

    def record(target, result, fields, rel32=()):
        require(result == c.target_bytes(target, len(result)), f"canonical bytes differ at {target:#x}")
        regions.append(dict(address=hex(target), size=len(result), sha256=hashlib.sha256(result).hexdigest(),
                            highlow=fields, rel32=rel32))

    def code(at, target, raw, fields=(), tail=False):
        core.validate_body_relocations(pe, at, len(raw), [dict(field_offset=off) for off, _, _ in fields])
        expect = c.target_bytes(target, len(raw))
        canon, refs = bytearray(raw), []
        for off, source, dest in fields:
            require(struct.unpack_from("<I", raw, off) == (source,), "unexpected code address field")
            struct.pack_into("<I", canon, off, dest)
        src, dst = [list(decoder.disasm(body, a)) for body, a in ((raw, at), (expect, target))]
        require(sum(i.size for i in src) == len(raw), "open instruction extent")
        for a, b in zip(src, dst, strict=True):
            off = a.address - at
            require(off == b.address - target and a.size == b.size, "instruction boundaries differ")
            if a.bytes[0] == 0xe8 or (tail and a.address == src[-1].address and a.bytes[0] == 0xe9):
                require(a.bytes[0] == b.bytes[0] and a.size == 5, "direct transfer encoding differs")
                dest = b.operands[0].imm
                sym = member_symbol(symbols, dest, nonconst_copy=target == 0x411100)
                src_dest, _ = named(sym)
                require(a.operands[0].imm == src_dest and src_dest in functions,
                        f"wrong call destination at {target + off:#x} (expected {dest:#x})")
                refs.append(dict(offset=off + 1, symbol=sym, target=hex(dest)))
                struct.pack_into("<i", canon, off + 1, dest - (target + off + 5))
        record(target, canon, fields, refs)
        regions[-1]["emitted_address"] = hex(at)

    def data(at, target, size, fields):
        raw = core.readonly_data(pe, at, size)
        record(target, rebase_data(pe, at, raw, {off: (src, dst) for off, src, dst in fields}), fields)

    def padding(at, target, size):
        if size:
            core.validate_body_relocations(pe, at, size, [])
            raw = read(at, size)
            require(raw == b"\xcc" * size, "expected the native INT3 alignment tail")
            record(target, raw, [])

    def word(at):
        return struct.unpack("<I", read(at, 4))[0]

    start, symbol = named(INSERT)
    caller, _ = named(FORWARD)
    catches = sorted(a for a, entries in functions.items() if any(n.startswith("__catch$" + symbol + "$") for n, _ in entries))
    require(tuple(a - start for a in catches) == (0x44b, 0x7f7), "catch roots moved")
    end = catches[-1] + len(core.linked_body(pe, functions, catches[-1]))
    handler, _ = named("__ehhandler$" + symbol)
    cookie, _ = named("___security_cookie")
    require(read(cookie, 4) == c.target_bytes(0x6f7a88, 4), "security cookie differs")
    raw = read(start, end - start)
    inspect_cfg(raw, start, catches, named(CALLS[0x68a153])[0])
    inspect_cfg(c.target_bytes(START, 2071), START, CATCHES, 0x68a153)
    code(start, START, raw, [(6, handler, 0x6be302), (0x18, cookie, 0x6f7a88)])
    code(caller, 0x4105a0, core.linked_body(pe, functions, caller))
    require(regions[-1]["size"] == 95 and [r["offset"] for r in regions[-1]["rel32"]] == [0x57],
            "not the complete 95-byte forwarding caller")
    padding(end, 0x410e17, 9)
    padding(caller + 95, 0x4105ff, 1)

    body = core.linked_body(pe, functions, handler)
    require(len(body) == len(target_handler(c.target_bytes, 0x6be302)) == 27, "GS handler extent differs")
    info = word(handler + 18)
    code(handler, 0x6be302, body, [(18, info, 0x6e4a88)], tail=True)
    unwind, tries = word(info + 8), word(info + 16)
    data(info, 0x6e4a88, 36, [(8, unwind, 0x6e4a10), (16, tries, 0x6e4a60)])
    actions = sorted(a for a, entries in functions.items()
                     if any(n.startswith("__unwindfunclet$" + symbol + "$") for n, _ in entries))
    for action, dest in zip(actions, (0x6be2e0, 0x6be2f1), strict=True):
        raw = core.linked_body(pe, functions, action)
        require(len(raw) == 17, "placement cleanup extent differs")
        code(action, dest, raw)
    placement, _ = named(PLACEMENT_DELETE)
    require(core.linked_body(pe, functions, placement) == b"\xc3", "not the SDK placement deallocator")
    code(placement, 0x402810, b"\xc3")
    data(unwind, 0x6e4a10, 48, [(12, actions[0], 0x6be2e0), (36, actions[1], 0x6be2f1)])
    descriptors = [word(tries + off) for off in (16, 36)]
    data(tries, 0x6e4a60, 40, [(16, descriptors[0], 0x6e4a40), (36, descriptors[1], 0x6e4a50)])
    for src, dst, entry, target in zip(descriptors, (0x6e4a40, 0x6e4a50), catches, CATCHES, strict=True):
        data(src, dst, 16, [(12, entry, target)])
    # Preserve the checked copy and copy_backward calls and their hidden
    # result pointers, including both layers beneath the nonconst wrappers.
    helpers = ((0x410190, 85), (0x410e80, 80), (0x410ed0, 112), (0x410f40, 115),
               (0x410fc0, 115), (0x411040, 188), (0x411100, 183), (0x4111c0, 187),
               (0x411280, 170), (0x411330, 172))
    for target, size, nonconst in [(*item, False) for item in helpers] + [(0x411280, 170, True)]:
        at, _ = named(member_symbol(symbols, target, nonconst_copy=nonconst))
        raw = core.linked_body(pe, functions, at)
        require(len(raw) == size, f"incomplete range helper at {target:#x}")
        core.decode_closed_body(raw, at)
        core.decode_closed_body(c.target_bytes(target, size), target)
        code(at, target, raw)
        padding(at + size, target + size, -(target + size) % 16)
    if outlined_pushes:
        for target, size in ((0x40f8f0, 91), (0x410e20, 92), (0x40fe30, 341)):
            at, _ = named(member_symbol(symbols, target))
            body = core.linked_body(pe, functions, at)
            require(len(body) == size, f"incomplete outlined body at {target:#x}")
            core.decode_closed_body(body, at)
            code(at, target, body)
            padding(at + size, target + size, -(target + size) % 16)

        ctor, ctor_name = named(member_symbol(symbols, 0x410430))
        ctor_handler, _ = named("__ehhandler$" + ctor_name)
        action, _ = named("__unwindfunclet$" + ctor_name + "$0")
        ctor_body = core.linked_body(pe, functions, ctor)
        handler_body = core.linked_body(pe, functions, ctor_handler)
        require(len(ctor_body) == 97 and len(handler_body) == 27 and
                ctor_handler - action == 17, "wrong string construction body or EH extent")
        core.decode_closed_body(ctor_body, ctor)
        code(ctor, 0x410430, ctor_body, [(3, ctor_handler, 0x6ba781), (16, cookie, 0x6f7a88)])
        padding(ctor + 97, 0x410491, 15)
        code(action, 0x6ba770, read(action, 17))
        info = word(ctor_handler + 18)
        unwind = word(info + 8)
        code(ctor_handler, 0x6ba781, handler_body, [(18, info, 0x6e02c4)], tail=True)
        data(info, 0x6e02c4, 36, [(8, unwind, 0x6e02bc)])
        data(unwind, 0x6e02bc, 8, [(4, action, 0x6ba770)])

        parser = unique_symbol(symbols, FONT_PARSER, "ExactFirst_TextFontRenderer.ltcg.obj")
        parser_body = core.linked_body(pe, functions, parser)
        require(len(parser_body) == 1744, "Ruby arm needs the full markup parser")
        parser_entries = {i.address for i in core.decode_closed_body(parser_body, parser)}
        font_entries = {}
        for address, size, name in FONT_REGIONS:
            at = unique_symbol(symbols, name, FONT_OWNER)
            body = core.linked_body(pe, functions, at)
            require(len(body) == size, f"wrong font owner extent at {address:#x}")
            core.decode_closed_body(body, at)
            core.decode_closed_body(c.target_bytes(address, size), address)
            code(at, address, body)
            padding(at + size, address + size, -(address + size) % 16)
            font_entries[address] = at
        font_calls = []
        for site, destination in ((0x412298, 0x411430), (0x4122A9, 0x4113E0),
                                  (0x41240D, 0x4115A0), (0x41244E, 0x4114C0)):
            src = parser + site - 0x411FA0
            require(src in parser_entries, f"unowned Ruby call instruction at {site:#x}")
            for pos, raw, dest in ((site, c.target_bytes(site, 5), destination),
                                   (src, read(src, 5), font_entries[destination])):
                require(raw[:1] == b"\xe8" and pos + 5 + struct.unpack_from("<i", raw, 1)[0] == dest,
                        f"Ruby arm does not call its font owner at {site:#x}")
            core.validate_body_relocations(pe, src, 5, [])
            font_calls.append(dict(site=hex(site), source_site=hex(src), target=hex(destination)))
    result = dict(target_sha256=target_hash, image_sha256=core.sha(image), map_sha256=core.sha(maps),
                  symbol=symbol, regions=regions)
    if outlined_pushes:
        from linked_noreturn import BYTE_SYMBOL, HELPER

        result["font_owner_calls"] = font_calls
        game = pefile.PE(str(c.TARGET), fast_load=True)
        owner = "main.ltcg.obj"
        loader = unique_symbol(symbols, LOADER, owner)
        ranges = []
        for name, file in [*((n, owner) for n in DESIGN_RANGE_EDGES), (POINTER_XRAN, owner),
                           (BYTE_SYMBOL, "ExactFirst_InputStateUpdate.ltcg.obj")]:
            proof = range_failure(pe, game, symbols, functions, name, file, owner, c.target_bytes)
            if name in DESIGN_RANGE_EDGES:
                site = DESIGN_RANGE_EDGES[name]
                src = loader + site - 0x40B000
                for at, raw, dest in ((site, c.target_bytes(site, 5), HELPER),
                                      (src, read(src, 5), proof["source_address"])):
                    require(raw[:1] == b"\xe8" and at + 5 + struct.unpack_from("<i", raw, 1)[0] == dest,
                            f"wrong Design loader range destination at {site:#x}")
                core.validate_body_relocations(pe, src, 5, [])
                proof["loader_call"] = site
            ranges.append(proof)
        result["vector_range_failures"] = ranges
    if resource_tokens:
        from linked_resource_tokens import qualify as qualify_tokens
        result["resource_tokens"] = qualify_tokens(pe, game, functions, symbols, c.target_bytes,
                                                    load_manifest()["units"])
    return result


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--merged-image", type=Path,
                      help="replay a prepared range link, requiring both outlined pushes and their callees")
    mode.add_argument("--build-merged", action="store_true",
                      help="build the larger genuine CIL context and replay all outlined range helpers")
    parser.add_argument("--resource-tokens", action="store_true",
                        help="also compare both typed token managers and all four callers in the merged image")
    args = parser.parse_args()
    if args.resource_tokens and not (args.merged_image or args.build_merged):
        parser.error("--resource-tokens requires a merged image")
    if args.merged_image:
        require(args.merged_image.suffix.lower() == ".dll", "merged image must be a linked DLL with an adjacent MAP")
        print(json.dumps(qualify(args.merged_image.with_suffix(""), outlined_pushes=True,
                                 resource_tokens=args.resource_tokens), indent=2))
        return
    work = core.ROOT / ("build/csv-range-merged" if args.build_merged else "build/csv-range-insert")
    work.mkdir(exist_ok=True)
    units = load_manifest()["units"]
    unit, contexts = units[UNIT], []
    if args.build_merged:
        unit, _ = current_context(UNIT, unit, work)
        contexts = [current_context(name, units[name], work) for name in MERGED_INPUTS]
    result = qualify(build_control(unit, work, contexts), outlined_pushes=args.build_merged,
                     resource_tokens=args.resource_tokens)
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
