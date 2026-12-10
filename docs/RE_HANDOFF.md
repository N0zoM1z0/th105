# TH10.5 reconstruction handoff

Work against the original Japanese TH10.5 v1.06a `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
See [generated progress](PROGRESS.md) for accepted authored bytes and
[local artifacts](ARTIFACTS.md) for evidence that is not tracked in Git.

## Where to pick up (2026-12-10)

1. [Scenario `0x00458440`](#start-with-scenario-0x00458440), the largest
   remaining authored body, still differs at three sites. A guarded scalar
   capacity fixes the load order but changes register allocation; the two
   string sums still require different symbol numbering.
2. [Design `0x0040B000`](#other-high-priority-roots) still differs in 88
   bytes. The number arm now uses SDK `push_back` with unchanged code.
   Preserve the input record; look at the later spills and the gauge's
   delayed indexed fetch. The [font markup parser](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#group-the-allocated-token-buffer-with-its-length-2026-12-10)
   is down to 199 differences with its deque cleanup now exact.
3. The [UDP connection worker `0x00415D60`](NETWORK_UDP_CONNECTION_2026_10_16.md)
   is now exact through its real aligned starter. The starter `0x00415340`
   remains nonexact; use the worker link to compare its allocation cleanup
   and private vector append before changing the shared receive inputs.

`build/match-units/` was emptied in the 2026-12-09 cleanup; build a unit before
comparing or tracing it.

## Resume

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
For reconstruction, confirm the worktree, target and live ledgers:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

`build.py --compare` reports only the first mismatch. To count every
differing byte of a COFF unit function (relocations resolved, switch tables
included), use the local `build/tools/canonical_diff.py UNIT ADDRESS --list`.
Scenario and Design were checked on 2026-12-10; the font accent, UDP
request, worker and start were checked on 2026-12-09.

Use the pinned raw PE unless the chosen analyzer session passes the target
and mapped-byte checks. Run VC8 serially with `timeout` and `nice -n 19`.
Replay the edited unit and affected accepted consumers, including their
relocations, dispatch data and EH. Run `python3 scripts/ci.py` before committing
source or ledger changes. Use `gpt-6.2-sol: <summary>` for commits.

## LTCG patterns that closed network and input functions

Six functions became exact on 2026-12-08/09 by moving them into LTCG
units: `0x004130D0`, `0x00413170`, `0x00412A60`, `0x00416990`, `0x00416B60`
and `0x0040D3F0`. Check these patterns first for any function that is still a
COFF probe:

- **Aligned frames:** `and esp,-8` in a UDP stack frame comes from an
  eight-byte-aligned packet object. Use the shared `NetworkUdpPacketStorage`
  (0x420 bytes, payload at +0x1C). The COFF compile of these helpers keeps a
  4-byte-aligned frame. See the
  [shutdown note](NETWORK_UDP_PREPARE_SHUTDOWN_2026_10_16.md#match-through-ltcg-with-eight-byte-aligned-packet-storage-2026-12-08).
- **Out-of-line STL members:** a small LTCG unit inlines template members
  that the whole-program target calls. Declare them `extern template` in a
  `*Linked.cpp` wrapper that includes the unchanged authored TU, then
  instantiate them under `src/library/`. Where the instance goes picks its
  interface:
  - a COFF input (`linked_coff_sources`) keeps the ordinary `thiscall`/ECX
    entry (`vector<int>::clear` at `0x0040DD60`);
  - a `/Ob0` CIL input (`linked_cil_sources`, `inline_mode = "disabled"`)
    lets LTCG give it a private interface: an ESI receiver
    (`0x0040DC40`, `0x0040DC80`, the tree `_Inc` at `0x004143E0`), or
    `_Assign_n` with the value in EDX and the vector on the stack.
  See the [DirectInput shutdown note](DIRECT_INPUT_SHUTDOWN_SOURCE_2026_10_31.md),
  the [peer removal note](NETWORK_WINSOCK_PEER_REMOVAL_2026_10_16.md) and the
  [sender note](NETWORK_WINSOCK_SEND_SERVER_2026_10_16.md#both-senders-are-exact-2026-12-08).
- **Shared lock destructors** folded at `0x00401870` must be exported
  (`preserve_public_members`) so LTCG keeps their ECX entry.
- **Conversions through a const reference** (COFF too): binding
  `const float &` to a member of another type creates a temporary. That
  changed the scheduling enough to match `0x0041FAD0` in its COFF unit; see
  `src/ui/SelectObjectTransform.cpp`. It had no effect on the font accent
  `0x00411DF0`.

Open in the same family:
- UDP initialize `0x00412E10`: the `/Ob0` CIL pattern fixes `_Assign_n`;
  what remains is ESI/EDI colouring. Its `CreateThread` callbacks can now be
  bound with `link_code_targets` (see the
  [workflow note](RE_WORKFLOW.md#out-of-link-callees-in-linked-comparisons)),
  so a linked unit can be compared. See the
  [initializer note](NETWORK_UDP_INITIALIZE_2026_10_16.md).
- Packet acquire `0x00417660`: in the send-client LTCG link (now GS on, with
  `AngleLookup.cpp` as CIL context) it has the target's frame, cookie,
  pushed `this` loaded into EBX, and the out-of-line `list<unsigned>::erase`
  (`0x004026A0`). Three changes made that possible. The zeroed packet is a
  value-initialized temporary: a named local makes `/GS` treat it as a
  buffer and shadow-copy `token` at entry, which LTCG then passes in ECX.
  `erase` is instantiated `noinline`, and FHasMustAlign keeps `this` off
  EBX. 52 of 125 instructions still differ, all in register choice: the
  target spills `slot` to `[esp+14]` and keeps the list node in EDI; we do
  the reverse. `int`/`= 0`/`*--end()`/explicit `erase` spellings change
  nothing. The send functions in the unit stay exact.
- Endpoint list `0x00415C10` is now exact in the receive-loop link. A COFF
  input that calls an LTCG function (here `push_back`/`erase` from the old
  COFF `NetworkWinsockConnectionStart.cpp`) marks it externally referenced
  (bit `0x2000`), and LTCG then keeps the standard receiver. Compile such
  callers as CIL, and use `preserve_public_members` for a function whose real
  other caller is outside the link; see the
  [receive helpers note](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md).
- Owner destructor `0x00412CC0`: the comparator rejects its multi-state
  cleanup FuncInfo, so `build.py --unit exact-first-network-udp-lifetime
  --compare` reports `blocked`; compare the other members with
  `compare-linked-unit.py --address`.

## Caller context under LTCG (2026-12-09)

Unexplained four-byte frame growth (`sub esp,0x34` for `0x30`, a dead
`push ecx`) can be LTCG keeping eight-byte alignment for callees of a root
that realigns its stack. Link the callee with that caller and bind the rest
of the caller's reach through `link_code_targets`. This made the audio
(`0x00418670`), IME (`0x0040E780`) and gamepad (`0x0040D620`) initializers
exact in `exact-first-application-bootstrap-linked`. Still open in that link:
the root `0x00407DA0`. With `AngleLookup.cpp` as CIL context (FHasMustAlign) its
`initialize_graphics` transport matches; what remains is the store schedule
from `+0x1B` (the target tests `flag_27` before copying the window and
instance) and EAX/EDX swaps in two vtable calls and graphics `0x004147E0`, which
realigns its own frame. The same effect without a realigning caller in the
link is covered under [inherited alignment](#inherited-ltcg-stack-alignment-2026-12-09).

Also matched on 2026-12-09: both `update_and_prune` copies (`0x00422D30`,
`0x0058BE10`) through the real `CObjectBase` token, the byte
interpolator `0x004501B0`, and the ACK constructor `0x0044DAC0` through a
typed, self-zeroing packet result word (two inlined zero stores share one
`XOR`; see [the ACK note](ACK_PACKET_BASE_2026_10_29.md)). Brought closer: the pair predicates
`0x0046BB10`/`0x0046BCA0` (22 bytes each, only the ESI save left) and
`consume_spell_sequence_entry` `0x0045D230` (6 bytes); see
[the shape notes](VC8_SOURCE_SHAPE_PATTERNS.md). A scratch tracer for
`OptLeftWeightTree` sorts in a COFF compile is easy to rebuild from
`build/scenario-next/trace_suffix_sort.py` by matching any function name.

### The target's LTCG never passes arguments in EBX (2026-12-09)

A scan of every function start in the target finds callee-saved registers
read before they are saved or written (LTCG register arguments) 41 times for
ESI, 19 for EDI and 2 for EBP, but for EBX only once, at `0x006679E0` in the
library region. Our VC8 SP1 and RTM links both pass a parameter in EBX when
the callee loads it into EBX at entry (`MdmFlexParams`, `0x10C59460`;
`MdmAllocateFlexParam`'s register map at `0x10D08F88` includes EBX). The
target instead leaves such parameters on the stack and loads them into EBX
itself. Examples:

- `load_raw` `0x004183B0`: `bytes` (`push ebx; mov ebx,[esp+10]`);
- `list<DeviceResetListener*>::erase` `0x00414DE0`, called from
  `remove_battle_base_effect` `0x00414D50` with `push 0x70384C`;
- the endpoint list's range `erase` `0x00416320`, called with `this` pushed.

The condition is `_FHasMustAlign` (`0x10D08FE0`): `MdmFlexParams` adds EBX
to its excluded set when it is set (or when `MdmWillUseEbxConservative`
says so). The call-graph builder sets it when any function in the link
carries `[sym+0x50] & 0x40000`, which `OtlScanFuncLeaves` (`0x10BB8E98`)
gives a function that uses a symbol whose required alignment exceeds four
bytes. A realigning frame alone does not count: `remove_battle_base_effect`
realigns and the flag stays 0. The trigger is an explicit
`__declspec(align(8))` or larger, as in `linear_gain_to_ds_volume`'s
`align(64)` input. The full game has such functions; most of our small links
do not. With `BgmStreamRuntime.cpp` in the link, `0x00401990`, `0x004183B0`
and `0x00418610` became exact (see the
[wave note](WAVE_BUFFER_INITIALIZE_2026_10_28.md)). In the listener-removal
link a scratch CIL input with an `align(8)` local turns the `erase` call into
the target's `push 0x70384C`. `0x00414D50` then differs only in loading
`effect` into EBX at entry. That input was diagnostic and not committed: a
genuine source with such a local is needed.

`src/engine/AngleLookup.cpp` is the smallest genuine source with such locals
(two `align(64)` indices; it links with the static runtime only). As a CIL
input of `exact-first-wave-resource-dispatch` it made the RIFF reader
`0x00419690` exact, together with preserving `FileReaderOwner::open`.
Without that preservation the flag turns `open` into a pushed-`this`
transport. Check other linked units for EBX register arguments in our map
(a function reading EBX before saving it); several still show them.

### Two recurring LTCG differences (2026-12-09)

- **The target's LTCG is less aggressive interprocedurally than ours.** It
  keeps `report_direct_input_error` (`0x0040D540`) out of line, keeps the
  constant size and the null test in `load_raw` (`0x004183B0`), and passes a
  local's address on the stack from the gamepad enumerate callback
  (`0x0040D9F0`) where our link uses EBX. Per-module `/O1`, `/Os`, `/Og-`,
  `/Oy-`, `/Ob1`, `noinline`, split modules and different GS/EH flags do not
  reproduce it. With `initialize` exported, the wave initializer
  `0x00401990` gets the native `0x4001C` frame under LTCG; only the
  propagated size (and two LEA/store orders) remain.
- **Parameter loads at entry.** `0x0046B940`, `0x0046BB10`/`0x0046BCA0` and
  the CV3 reader `0x00419590` load a parameter into a callee-saved register at
  entry (and reuse its dead stack home), where our build loads it after the
  first early exit or call. A COFF build, a scratch LTCG link with the real
  callees, loop forms and parameter copies all keep the late load. In the CV3
  reader, binding `&output->data_size_18` at the top gives the early load but
  also an early `lea` (25 of 88 instructions still differ; see the
  [wave dispatch note](WAVE_RESOURCE_DISPATCH_2026_10_31.md)). The scene commit
  and `draw_rect`, once listed here, are the alignment case in the next section.

`0x0046B940` shows that the target does shrink-wrap: it pushes EBX after the
`primary_box(second)` exit. Only ESI, EDI and EBP are saved first, because
`this` and both parameters are moved into them at entry. The target then
spills the loop index into `first`'s dead parameter home (`[esp+18]`, one
`push ecx` local for `result`), while our build loads the parameters after
the exit and gives `index` its own slot (`sub esp,8`). So the open question is
the parameter-load placement, not the save placement. The gate passes under
`/O1`, `/Os`, `/Ot`, `/Og`, `/Oy-` and `/Ox` as well.

This is source-shape specific, not a global build difference: 13 exact
functions push a callee-saved register and load a parameter into it right
after the first early exit (for example `try_group_b_pair_response`
`0x0046C9E0` in the same collision family, and `resolve_attack_candidate_against_fighter`
`0x0046DA10`). In the pair predicates the late ESI is `second`, loaded where
VC8 places the loop preheader; outer `for`/`while` forms, view-pointer
copies, reference parameters and an unconditional per-iteration use of
`second` all keep it there. The RIFF reader `0x00419690` loads its `payload`
reference at entry although its only use is at the end.

## Inherited LTCG stack alignment (2026-12-09)

The UDP send thread `0x00416D90` and send loop `0x00416DB0`, the texture binder
`0x00404DF0` and the scene commit `0x00408080` became exact through this
mechanism without source changes. The connection worker `0x00415D60` also
matches once its packet owners use ordinary, not forced, alignment. Suspect it whenever the
target saves every callee-saved register at entry where our build
shrink-wraps them, or has an unexplained `push ecx`/`pop ecx` pair or extra
frame word.

How VC8 SP1 LTCG decides it:

- `CgDoubleAlignCollectInfo` gives each function a weight from its eight-byte
  stack traffic (8-byte operands, aggregates whose size is a multiple of 8),
  scaled by loop depth. `CgComputeAccumWeight` adds callee weights times call
  counts, minus one per level without own weight. In our sources the render
  and network chains get their weight from the handle lookups'
  `std::vector::at`/`_Xran`.
- `CgNewDoubleAlignDecision` (`0x10B06F90`, then `CgFinalDoubleAlignDecision`)
  marks a node "inherited" (`0x200000`) when one of its callers is aligned
  and its accumulated weight is at least 1. The caller becomes a provider
  (`0x100000`). A function that realigns its own frame (`and esp,-8`) is the
  usual source. Taking a function's address (for example passing a thread
  entry to `CreateThread`) also creates a caller edge. Virtual calls do not:
  `CgAddVirtualCallee` is only used with PGO data.
- Inheritance sets the function's stack alignment (`func+0x48`) to 8. That alone
  makes `MdmCanShrinkWrap` (`0x10C54FE0`) refuse it, so all saves move to entry.
  The gate also refuses a `/GS` function with C++ EH (`func+0xAC` bit
  `0x40000`; under LTCG the `/GS` test reads the function's own compiland,
  `[0x10D195CC]+0x44C` bit `0x20000`), as in the RIFF reader `0x00419690`.
  `build/tools/shrinkwrap_gate.py FUNC SOURCE` logs the gate inputs for a COFF
  compile, `build/tools/shrinkwrap_locations.py` the per-register save blocks
  of `MscShrinkWrap` when the gate passes.
  `MdmAlignCallTree` pads calls to inherited callees (the send thread's
  `push ecx`).
- `MdmFixFrameAlignment` (`0x10C54070`) pads the frame only when the global
  flag `[0x10D0F870]` is set, or when the function is a provider with
  `func+0xAC` bit `0x800`. `MdmDetermineDoubleAlignAndFpo` sets the flag from
  the function's own eight-byte traffic; taking the address of an aggregate
  whose size is a multiple of 8 is enough.
- The initial threshold is accumulated weight above 6, not local weight.
  An external or address-taken function can still end up self-aligned below
  that threshold if it passes an eight-byte argument and the final pass
  cannot assume that all callers align it. See the
  [font parser trace](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#why-the-exported-parser-still-aligns-its-own-frame-2026-12-10).

To apply it, find the aligned function in the target that reaches the
nonexact one (`build/tools/aligned_ancestors.py` lists them for every
nonexact function), compile its TU as `linked_cil_sources`, export it
(`preserve_public_members`; public virtual members are allowed), and bind its
other callees and data (`link_code_targets`, `link_data_targets`). To see the
decision, rerun the unit's link under gdb with
`build/tools/link_trace.py STEM OBJDIR build/tools/probes/cg_edges.probe`
(`NAMES` selects nodes), or force flags with `probes/force_cg_flags.probe`
(`SETFL`) before building the real context. See ARTIFACTS.md for the tools.

Checked and not solved this way:

- `draw_rect` `0x004012A0`: in the binder unit it inherits and saves at
  entry like the target, but its frame is padded to `sub esp,54`. Skipping
  the frame fix under gdb gives the target bytes; the fix is triggered by
  taking the address of the 80-byte `vertices` array. `&vertices[0]` and a
  user constructor on the vertex type do not avoid it. The separate z stores
  in the current source are already the target's order. See
  [the rectangle note](RECTANGLE_PRIMITIVE_2026_10_26.md).
- Mouse init `0x0040D810` in the bootstrap link: without
  `#pragma optimize("g", off)` it has the target frame, but LTCG inlines the
  22-byte reporter or (with `inline_mode = "explicit"`) propagates its
  constant argument; the target keeps it in EAX. See
  [the mouse note](DIRECTINPUT_MOUSE_SOURCE_2026_10_30.md).
- Arcade finalize `0x00473110` and the CNumber chain `0x00414E40`: their
  aligned callers are reached only through virtual calls.
- Package registration `0x0041BCF0`: inlined into its single aligned caller
  once it is not exported.
- UDP request `0x00415560`: inherited in the rejection link, with the native
  frame. Only stack homes, the `/GS` copy store order and one SIB base/index
  order remain. The same kind of SIB difference is now closed in the
  [UDP probe worker](NETWORK_UDP_PROBE_WORKER_2026_10_16.md).
- Owner destructor `0x00412CC0`: a different problem, an EH state; see
  [the packet pool note](NETWORK_UDP_PACKET_POOL_2026_10_16.md#owner-destructor-eh-states-2026-12-09).

## Operand-order diagnostics (2026-12-08)

When the only differences are base/index order or `add a,b` operand order,
read the `OptLeftWeightTree` weights before trying spellings. In `c2.dll`
the sort key is `OptNodeComplexity << 16 | OptHashNode`:

| Leaf | Low word |
| --- | --- |
| Type-3 temporary | `(symbol << 6) & 0xFFFF` |
| Named local | `(symbol & 0x7FF) << 5` |
| `*local` load | `(((symbol << 6) << 8) + 8) & 0xFFFF` (only the symbol mod 4 matters) |

Tracers (local, see [ARTIFACTS.md](ARTIFACTS.md)):
- COFF: `build/scenario-next/trace_suffix_sort.py`.
- LTCG link: `build/udp-probe-linked/ltcg_sort_trace.py BASE FUNCTION LOG`.
  It replays a unit's `BASE.link.json` under gdb and reads the C2 public
  symbols from `build/bgm-frame-work/c2-symbols.json`.

Use the logged sorts to compute which renumbering would flip only the
differing sites, then look for a source shape that produces it:
- Scenario sums: 120–296 more named symbols are needed before the
  continuation. See the
  [Scenario note](SCENARIO_COMMAND_UPDATE_2026_10_25.md#the-continuation-sums-need-120296-more-named-symbols-2026-12-08).
- The probe worker `0x00416F40` is now exact. Moving the whole per-peer
  send into an inline helper with a reference parameter and a local
  pointer changed the `_Myfirst` copy from `0x189` to `0x18B` without
  affecting other bytes. See the [probe note](NETWORK_UDP_PROBE_WORKER_2026_10_16.md).

## Start with Scenario `0x00458440`

[`CScenarioData::update`](../src/battle/ScenarioCommandUpdate.cpp) is the
largest nonexact authored function. Its selected COFF object has **9 differences
in 6,216 bytes**: 6,121 callable bytes plus dispatch alignment and table.
All 23 destinations, 250 EH bytes and 230 ordered calls match.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

A mismatch is expected. Count and list the differing bytes with the local
helper (re-checked on 2026-12-10: 9 bytes, at the three sites below):

```sh
scripts/repo-python build/tools/canonical_diff.py exact-first-scenario-command-update 0x00458440 --list
```

The older witness that also checked every EH region and ordered call was
deleted with its helper on 2026-12-09. Its last result, with all of them
matching, is `build/scenario-next/result-remaining-coverage.json`.

- **Result pop `0x00458A57`:** Move the capacity load after the zero-count
  branch while keeping EAX for count, EDX for capacity, ECX for head and
  `ADD EAX,-1`. The earlier SDK pop at `0x0045870E` is the native reference.
  Substituting the same helper at the result site changed one switch
  destination and the exit codegen; keep the selected snapshot and staged word.
- **Continuation upper sums `0x00458F4F` and `0x00458F8B`:** Both follow
  symbol numbering only. A diagnostic probe with 255–285 inline parameters at
  the top of `update()` fixes both and changes nothing else, leaving only the
  pop. Look for a natural source shape that adds a similar number of inline
  symbols before the continuation; the probe itself is inert and not
  selectable. See the
  [Scenario notes](SCENARIO_COMMAND_UPDATE_2026_10_25.md#a-probe-with-about-270-inline-parameters-fixes-both-sums-2026-12-08).

## Other high-priority roots

| Root | Selected baseline and next action |
| --- | --- |
| [Design loader `0x0040B000`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#let-ltcg-see-the-rectangle-fill-without-changing-its-abi) | 88 differences / 2,696 bytes; seven switch destinations and 120 EH bytes match. Keep the genuine cdecl rectangle fill visible to LTCG and the 39-byte gauge setup. Start with the number arm's stack groups: converted spacing shares a word with the list entry, and columns with the list receiver in the target. |
| [Font markup `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#a-typed-parser-call-preserves-the-abi-but-loses-inherited-alignment) | 199 differences / 1,744 bytes in the native-ABI COFF parser linked into `exact-first-text-font-renderer`. The configured linked comparison checks the exact 326-byte renderer; the parser itself is a separate body/EH diagnostic. Preserve the surface row and Ruby range split. Same-input CIL can recover early `new[]` cleanup, but the typed call restores the ABI at the cost of inherited stack alignment. The [accent rasterizer](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md#recover-the-gdi-prefix-and-pixel-stores) has 68 differences / 417 bytes. |
| [UDP request `0x00415560`](NETWORK_UDP_REQUEST_2026_10_16.md#direct-ltcg-call-native-frame-and-argument-transport-2026-12-09) | 53 differences / 1,355 COFF bytes; all 38 calls and 39 relocations replay. A direct call with `(*it).second` gives the linked request the native frame and argument transport, and the receive loop stays exact. In the rejection link the request also inherits alignment; what remains there is the stack-home permutation, the `/GS` copy store order and one SIB order. The linked comparator still needs private fastcall cleanup-EH support. |
| [UDP worker `0x00415D60` and start `0x00415340`](NETWORK_UDP_CONNECTION_2026_10_16.md#give-each-handshake-packet-its-own-aligned-storage) | Worker: 75 differences / 1,009 bytes; preserve the separate aligned packet owners and COFF TU (in an LTCG link with the starter it realigns its own frame). Focus on the final frame word, WORD reload and first vector check schedule. Start: 272 differences / 542 bytes, all 79 EH bytes match. Start-call changes must preserve receive and MenuConnect. |
| [Bitmap uploader `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md#read-the-indexed-run-length-as-a-byte-field) | 65 differences / 1,041 bytes; both switch tables and direct-color raw paths match. Recover indexed-raw cursor and row stack homes without changing the loader's private call ABI. |

Design and bitmap share the CSV link; build it once, then compare the
selected address (use `0x0041AE60` for bitmap):

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

`exact-first-network-rejection` verifies the already exact receive loop
`0x0041D7C0` (1,424 callable bytes, 14 destinations and 158 EH bytes) and
its accepted linked helpers.
The CSV deque [range-insert parent `0x00410600`](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#complete-range-insert-parent-2026-12-02)
is compiler-generated, not another authored root.

Other leads: [application worker FP cleanup](APPLICATION_CONTROL_WORKER_2026_10_16.md#the-real-bootstrap-link-keeps-the-startup-cleanups-separate-2026-12-10),
[bootstrap helpers](APPLICATION_BOOTSTRAP_2026_10_16.md),
[system-effect pool](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md), and
[archive registration](PACKAGE_INDEX_UPDATE_2026_10_19.md).

## Origin census

`scripts/function-origins.py --check` takes 15–20 minutes and several GB of
memory; run it alone. It currently reports four known errors:

- `select-base-constructor-authored-106a` selects a row that is now exact.
  It is kept because an audit script still reads it.
- `vc8-linked-endpoint-allocator-106a` and `vc8-linked-peer-allocator-106a`
  pin receive-link source lists that are out of date. Re-pinning them exposed
  deeper failures, so they were left as they are.
- `vc8-linked-network-tree-erase-106a`: the unit it checks was restructured;
  its validator needs rewriting.

Pending: add `0x0040DC40`, `0x0040DC80` and `0x0040DD60` to
`vc8-stl-members-caller-identity-106a` with their three edges from the exact
caller `0x0040D3F0` (sites `0x0040D505`, `0x0040D50F`, `0x0040D519`; all three
verified as direct calls). Commit only if the census shows no new errors.
That moves 3 functions out of review.
