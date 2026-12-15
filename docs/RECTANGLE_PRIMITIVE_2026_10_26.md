# Rectangle primitive 4012A0: independent complete review

## Exact: pass the borrowed vertex stream by value

`DrawPrimitiveUP` consumes the same four 20-byte vertices through a local
view that borrows the whole array. Pass that view by value to the inlined
adapter for the COM `const void *` argument. Copying the view inside the
submission call preserves an argument-placement marker in VC8. The vertex
stores and the actual COM signature are unchanged.

In the pinned VC8 SP1 LTCG build, `LoLowerArgplace` (`0x10C4A878`) turns
`func+0xB0` from `0x10001` to `0x20001`. `MdmCanShrinkWrap` rejects that
flag even though the normalized stack alignment is zero. The result has
both ESI and EDI saved at entry and the native `0x50` frame, without
needing the Scenario caller in this unit. Putting the nontrivial copy in
the texture argument also refused shrink-wrapping, but changed the sequence
of pushes. Putting it in the primitive count instead of the stream pointer
swapped EAX and ECX at the final call.

The configured comparison is exact at `0x004012A0`, **395/395 bytes**,
including five relative calls and two absolute fields. The separate binder
link, which still includes Scenario and the rectangle, remained exact at
`0x00404DF0` (107 bytes). The line primitive and integer wrapper replayed
at 148 and 51 bytes. Reports and the compiler trace are in
`build/gpt-6.2-sol-rectangle/handle-scope/`.

## Earlier Scenario-linked comparison

The real `CScenarioData::render` → `draw_rect` → texture binder chain reproduces
both register saves at entry and all 128 instruction positions. The only
remaining difference is a four-byte frame pad: `SUB/ADD ESP,0x54` instead of
`0x50`, shifting the incoming argument displacements. Local vertex offsets,
control flow, all five relative fields and both absolute fields agree. This is
**22 unequal positions in 395 bytes**, not exact. The binder at `0x00404DF0`
still matches all 107 bytes in its own unit.

Row-pair storage, a packed vertex, and passing the first scalar's address do
not remove the pad. Four named vertex fields instead produce a self-aligned
frame with `AND ESP,-8`, which the target does not have. Binding the exact
binder's address without compiling its call chain restores the wrong late
EDI save. The chain explains the selected build's save placement, but it
also pads the independently exact line primitive when both are in CIL.

Local proof: `build/rectangle-current/selected-formal-20.json` and
`build/rectangle-current/binder-replay-20.json`.

## The exact trigger for the frame pad

In `MdmDetermineDoubleAlignAndFpo` (`c2.dll:0x10c57f80`) the pad comes from the
counter at `[esp+0x30]` (`0x10c582e5`). It is set by an address-of operand
(kind 3) whose local symbol has type class 6 or 7 (aggregate or array) and a
size that is a multiple of eight. The counter then sets `[0x10D0F870]`
(`0x10c5848f`), and `MdmFixFrameAlignment` pads the 0x50 frame to 0x54. A
probe at `0x10c58462` in the real link confirms that `draw_rect` reaches the
pad only through this counter. The `lea` of the 80-byte `vertices` array
passed to `DrawPrimitiveUP` is that operand. The target makes the same call
with `lea ecx,[esp+0xc]`; the instruction does not distinguish an array
from another source-level owner. In the selected build, `&vertices[0]` and
`&vertices[0].x` still refer to the array. Wrapping the array in a struct or union self-aligns the frame
(`AND ESP,-8`). Four separate vertex locals are not valid source: VC8 drops
the three it cannot see being read. Removing `#pragma fenv_access` doubles
the residual. Fast trials (compile the IL object, then relink with
`link_trace.py`) take a few seconds.

## The target needs entry saves without inherited alignment

A plain COFF compile of the selected source has the native `0x50` frame and
saves ESI at entry, but shrink-wraps the EDI save into the line-drawing
branch. The linked unit saves both registers at entry only because the
Scenario chain gives `draw_rect` inherited alignment (`func+0x48` = 8), and
that same alignment turns the vertex-array flag into the `0x54` pad. The
target saves both at entry with no pad, so something other than inherited
alignment must disable shrink-wrapping. `MdmCanShrinkWrap`
(`c2.dll:0x10c54fe0`) also refuses when `[0x10d0d708]` is zero,
`[0x10d07a24]` is set, the function symbol has `+0x20` bit `0x1000` or
`0x400`, `func+0xb0` has `0x30000` or `0x1000000`, or `func+0xac` has
`0x100300` (`0x100000` is the alignment-provider bit). Which of these the
original had is the open question.

## Which source features can refuse shrink-wrapping (2026-12-15)

Without inherited alignment, `MdmCanShrinkWrap` refuses only for function
flags that come from the IL or from inlinees (`PropagateFlags`,
`c2.dll:0x10b6bfa0`, copies `+0xAC` bits 0x10/0x20/0x100/0x200/0x40000 and
`+0xB0` bits 0x10000/0x1000000 into the caller). `RdrGetTuples` sets them
from helper IDs: 0xD8 (`_alloca`) gives `+0xAC` 0x200; 0xDB, 0x11E and 0x14C
give 0x100; 0x65B/0x65C give `+0xB0` 0x1000000. `+0xB0` 0x10000 marks an
inlined call placed inside another call's argument list (`OPARGPLACE` from
`SduHoistArgs`), but neither `bind_texture(DesignTextureHandle(), 0)` with
any handle constructor spelling nor a small nested-call test sets it in a
COFF build. In the current link `draw_rect` reaches the gate with only
`+0x48` = 8 (inherited), `+0xAC` 0xC68 and `+0xB0` 0x1. None of the refusing
features belongs in a rectangle routine, so the inherited-alignment route,
with vertex storage that does not trigger the pad, remains the likelier
explanation.

Keeping the genuine `draw_line` definition in CIL without Scenario still
saves EDI only in the outline arm. In the same link, passing the result of
an inlined fill-and-bind helper directly to `submit_primitive` is no
better: the emitted rectangle is unchanged. Leaving the fill out of line
makes EDI hold the returned stream across the binder, so both entry saves
and `sub esp,0x50` are present, but the fill call replaces the native vertex
stores. The nested-call spelling alone does not reproduce the native frame.
See the `*-no-scenario.diff` controls in `build/gpt-6.2-sol-rectangle/`.

Exporting only the real `draw_rect_int` wrapper, not `draw_rect`, gives the
same late EDI save with a native COFF wrapper and no Scenario. With the
wrapper in CIL, VC8 instead puts the rectangle receiver in EAX; retaining
Scenario does not restore ECX and still adds the frame pad. The wrapper
at `0x00401260` calls `draw_rect` with ECX unchanged, then returns. Neither of these
linkage changes explains the native frame. See `baseline-*-wrapper-*.diff`
and `baseline-wrapper-*.diff` in the same directory.

## Other callers and the shrink-wrap scan

`CSelect::render` can replace Scenario as the alignment donor. In a diagnostic
CIL link it leaves `draw_rect` with the same eager saves and `0x54` frame.
`Ending::render` and `EventEffectStateData::render_background_effects` do not:
each leaves the `0x50` frame and the late EDI save. The Select and Scenario
traces both reach `MdmFixFrameAlignment` with an eight-byte alignment and a
pad input of `0x1C`, from the 24 incoming argument bytes plus four. Replacing
one alignment donor with another does not change that input.

Without either donor, passing all four line coordinates in a by-value record
makes VC8 save both registers at entry even though `MdmCanShrinkWrap` permits
shrink-wrapping. The later operand scan (`c2.dll:0x10BA0850`) rejects a move to
the stack-pointer symbol generated by the by-value call. That call adds
coordinate temporaries and a `0x60` frame, so it cannot replace the scalar
call. A one-field color wrapper leaves the late EDI save; one-field float
wrappers change the outline's argument moves. The selected source and ABI
are unchanged.

Traces: `build/gpt-6.2-sol-rectangle/route/{baseline,select-context}.pad.log`
and `baseline%bounds-no-scenario.sw.log` in the same directory. The selected
comparison in `build/gpt-6.2-sol-rectangle/selected.json` still reports 22
unequal positions and replays five relative and two absolute fields;
`binder.json` reports the binder exact.

## Check the line primitive in the binder link

The exact binder link is not a model of the original callers' frame sizes.
In `exact-first-texture-stage-binding-linked`, both `draw_rect` and `draw_line`
reach `MdmCanShrinkWrap` with alignment 8 and set the frame-pad flag. That
relocates the line's vertex stores as well: the link uses `sub esp,0x2c`
where the native line and its exact COFF build use `sub esp,0x28`. The binder
has alignment 8 too, but does not set the frame-pad flag and remains exact.
This separates what the Scenario chain explains for the binder from what
it reproduces for the two drawing routines. The next alignment candidate
should preserve the native line frame if it uses the line as a CIL witness.

Constructing the four vertices individually leaves the rectangle's `0x54`
frame in the Scenario link and late EDI without it. Making the whole strip
a constructor-owned aggregate saves EDI at entry without Scenario, but
uses `AND ESP,-8` and changes the argument base to EBP. A 32-bit fill argument
masked to its low byte, by-value paint bitfields, and a constant member
pointer to `draw_line` all retain the no-Scenario baseline's late save.

See `build/gpt-6.2-sol-rectangle/binder-route/frame-trio.log` and
`binder-route/0x00401180.diff` for the shared link. The independent replays
`line.json` and `binder.json` are exact (148 and 107 bytes); `selected.json`
still differs at 22 of 395 positions after replaying the five relative and
two absolute fields.

## Nested draw arguments do not explain the eager saves

The VC8 public symbols identify `MscSWGatherLiveness` as the late operand
scan and the two global inputs to `MdmCanShrinkWrap` as `_Globopt_flag`
and `_FWvmSafe`. The latter belongs to managed code generation, not a
native shrink-wrap option. The inliner's `GetCandidateInsertionPoint`
sets the argument flag `func+0xB0 & 0x10000` only if `SduHoistArgs` produces
an `OPARGPLACE` after detecting a nested multibyte argument allocation.
It is not enough for one call to be written inside another.

Passing an inline stream descriptor with a pointer and stride (eight
bytes) or an outline edge with four coordinates (sixteen bytes) saves EDI
at entry without Scenario, but the frame trace shows why: VC8 chooses
its own eight-byte alignment and emits `AND ESP,-8`. Adding the real
primitive count to the stream or ARGB to the edge gives twelve- and
twenty-byte records. Both scalarize back to the unaligned baseline,
including the late save. Moving the factory and consumer to a separate
CIL input, or binding the texture in a nontrivial descriptor constructor,
does not set the argument flag either. There is no new calling convention
to carry into the source.

The traces and focused replays are in
`build/gpt-6.2-sol-rectangle/arg-hoist/`. The selected rectangle still has
the `0x54` frame; the separate line and binder units remain exact.

## Historical COFF source registration, 2026-11-04

The first source-present COFF probe emitted 394 bytes against 395 native,
with 85 unequal common positions starting at `0x004012A9`. Three bounded
call-observer cases agreed without executing Direct3D. The linked comparison
above supersedes that COFF result; the rectangle remains source-present but
nonexact.

## Observed target evidence

Only original Japanese 1.06a SHA
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
was inspected. Fresh target/tracking checks passed. IDA preflight again rejected
the 10350095 target; no semantic information or writes from that session were
used. Raw PE decoding and the execution checks below are independent of IDA.

The whole callable is 4012A0..40142B exclusive,395 bytes, SHA
`71aa186253ca2f14ce6ffc30ac72ef5a5ff29b01f2e2e85e3493c4f6d113b347`.
All 128 decoded instructions are reachable. Both RET 24 sites,401351 and 401428,
close inside this extent; there are no escaping direct edges, indirect jumps
or unaccounted alignment operations. Five following INT3 bytes separate 401430.
The scalar local arena is 50 bytes; ESI/EDI are saved, without EH/GS setup.
The existing authored-origin rule independently pins the primitive chain and
eight exact rectangle callers. New exact debug callback 45E950 is corroborating
caller evidence, not an exactness claim for this provider.

The low byte of argument six selects the paths. Zero calls 401180 four times,
in this order: left edge top-to-bottom, right edge top-to-bottom, top edge
left-to-right, bottom edge left-to-right. The receiver and packed color are
forwarded; EAX from the fourth call reaches the return.

Any nonzero selector builds four 20-byte XYZRHW/color vertices, in strip order
left/top, right/top, left/bottom, right/bottom. Each X/Y subtracts the canonical
**float 0.5 at 6CD140**. The eight subtractions remain distinct x87 operations;
their results are stored into float fields. A retained 0.5 x87 value supplies
**all four Z fields**; RHW is 1.0 and all four colors are the input color.
The original first source incorrectly used Z0.0; this was corrected from
complete x87-stack tracing and separately confirmed by native execution.

The filled path clears texture handle/stage0 through 404DF0 with ECX 702798,
then calls device slots 164/14C: SetFVF44, DrawPrimitiveUP(type 5, count 2,
vertex pointer, stride 20). The device field at receiver+4 is loaded again
after SetFVF. Its final EAX reaches RET 24. This review adds no exact/origin
credit to the line or texture-binding providers.

## Source and complete comparisons

`src/engine/RectanglePrimitive.cpp` is a complete hypothesis using the existing
RenderModeManager/Title declarations and a declaration-only line receiver view.
It does not change shared headers, compiler profiles, prior bindings or data
relocation rows. The line view is never instantiated. All actual vertex fields
and both returns are represented; no fake return, padding, assembly or inert
locals are used.

| Complete trial | Bytes | Result |
| --- | ---: | --- |
| first complete source |400 | Compared immediately; first 4012A9, incorrect Z0 |
| observed Z0.5 correction |404 | Nonexact; default compiler folds/reuses coordinate results and promotes the subtraction constant |
| local fenv_access(on) |394 | Native distinct single-precision operand/subtraction/store graph; full canonical 85 unequal positions |
| actual common result across branches |394 | Whole canonical payload identical to preceding source |
| ordinary draw_line declaration on the same receiver in a private copied header |394 | Whole canonical payload identical; public header unchanged |

The two neutral controls are retained privately; this finite return/receiver
lane is closed. No option/spelling/type grid was run. The local fenv hypothesis
is supported by native repeated operations/operand width and tested over the
whole function; it does not identify original pragmas or establish exception
environment equivalence.

Two independent public builds (`formal-first.json`, `formal-second.json`) and
the full COFF-section audit reproduce 394 bytes with canonical SHA
`c5f8d5e4a581b0774a2b4579f93a2e20e94db915c7d6b088ce10618510bfa3dd`.
Both REL32 providers and all DIR32 operands are replayed normally. There are 85
unequal positions plus one absent target byte. The target saves EDI before the
branch, whereas this candidate saves it only on the outline path. Filled-path
argument/color scheduling and stack displacements also differ. An equal local
instruction sequence or these small sizes do not establish canonical equality.

## Focused execution evidence and limits

closed CFG, then executes the complete body in the pinned Unicorn environment
with typed observers for the external line, texture and D3D calls. Three finite
cases select 0,1,255. These resolve the concrete x87 depth ambiguity and check
line order, coordinates/color, vertex order/Z/RHW, argument cleanup, saved
registers and final drawing result. SetFVF's observer changes receiver+4 to a
different device, proving the later DrawPrimitiveUP reload under that case.
The corrected candidate produces identical observations in all three cases.
The first complete Z0.0 source is a retained negative control: the same audit
rejects it with `filled coordinate/depth/rhw/color changed`.

These are call-observer cases, not implementations of D3D/resource services,
a general equivalence proof, or a broad behavior matrix. NaNs, unusual FP
environments, precise exception timing, original nominal types/source spelling,
and original TU/backend context remain unknown. Do not infer LTCG necessity
from this standalone mismatch. Resume the closed lane only with new independent
evidence; return to a complete medium/large frontier candidate next.

## Alignment context (2026-12-09)

The target `draw_rect` is not shrink-wrapped: ESI and EDI are both saved at
entry. Forcing `MdmCanShrinkWrap` off under GDB makes the COFF build equal to
the target except the z stores, which the target writes in vertex order.
The source now writes them as four statements, and with the gate forced off
the function differs only in relocations. The probe still saves EDI late
because its COFF build has no call-graph alignment. In LTCG, inherited double
alignment sets the function's stack alignment to 8, which disables the gate;
see the inherited-alignment section of `RE_HANDOFF.md` for the mechanism.

## Reproduction

```bash
scripts/repo-python scripts/build.py --unit exact-first-rectangle-primitive --compare --json
```

The current unit links only the rectangle and its verified external call
targets; it matches the complete body. `exact-first-texture-stage-binding-linked`
separately verifies the binder in the Scenario link.

## Frame fix in the binder link (2026-12-09)

In `exact-first-texture-stage-binding-linked` `draw_rect` inherits alignment and
pads its frame to `sub esp,54`. Skipping `MdmFixFrameAlignment` for it under GDB
(clearing the per-function fix flag `[0x10D0F870]` and `func+0xAC` bit `0x800`)
gives the target body exactly, apart from relocations. `MdmDetermineDoubleAlignAndFpo`
sets that flag because the function takes the address of `vertices`, an
80-byte aggregate (a multiple of eight). `&vertices[0]` and a user constructor on
the vertex type both leave the flag set. So either the target's vertex storage is
typed differently, or the target function is not inherited and its shrink-wrap
gate fails for another reason; both give the same bytes. The source is unchanged.

A word-packed stream and a byte stream written with typed copies both retain
the 22 frame differences when the rectangle is built without a stack cookie.
With `/GS`, byte storage adds a cookie of its own. Placement-constructing the
four vertices in aligned byte storage with `/GS-` instead self-aligns the
frame and emits 382 bytes. Replacing the vertex array's representation does
not remove just the inherited pad. See
`build/goal-21/rectangle/{storage,gs-off}.log`.

A fixed-size `_alloca` does not become the native `SUB ESP,0x50`: VC8 creates
an EBP frame and calls `__alloca_probe_16`. A typed position subobject or a
named const reference to the vertex array keeps the 395-byte linked body
with the same frame pad. Avoid taking the address through an inline
`static_cast<const Vertex (&)[4]>`: this VC8 build drops all but the first
coordinate store and passes the coordinate bits as the pointer. The
miscompile occurs in both COFF and LTCG; naming the array reference or
using an ordinary const pointer preserves the vertex data. See
`build/goal-21/rectangle/{fixed-vertex-storage,array-view-address,vertex-subobject-view}.log`
and `coff-{array-cast,named-reference}.bin` in the same directory. The
standalone `array-cast-repro.cpp` confirms the difference: the inline cast
uses `MOV EAX,[ESP]` to pass X, while the named reference uses
`LEA EAX,[ESP]` to pass the array address.

A strip descriptor containing the four vertices and a real constant format,
primitive count, or stride does not avoid the alignment decision. All six
field orders emit 421 bytes and change the prologue to `sub esp,5Ch`. Keep
format, count and stride out of the addressed vertex storage. See
`build/goal-21/rectangle/strip-const-descriptor.log`.

A coherent VC8 RTM link with the same headers and donors reproduces the
395-byte body and all 22 frame differences. Returning the vertex strip
from an inline factory instead creates a `0xA4` self-aligned frame. Filling
the same strip through an inline reference uses `0x50` but still adds an
EBP frame and realignment. Neither recovers the native FPO frame. See
`build/final-review/rectangle-{rtm,strip-owner}.log`.

Adding the real `render_scene_fade_overlay` caller as CIL leaves the complete
rectangle comparison unchanged, even with the 64-byte-aligned orientation
helpers in the same image. Replacing the Scenario caller with the fade
caller instead loses the eager EDI save and emits 394 bytes. Keep Scenario's
alignment edge; the fade caller does not replace it or remove the frame pad.
See `build/final-review/rectangle-fade-context-*.json`.

A 2×2 array retains the same frame pad. Explicit four-byte alignment on the
vertex type, its array or a strip wrapper instead makes VC8 self-align the
stack: `AND ESP,-8` followed by `SUB ESP,0x50`. The array/byte union also
self-aligns with `/GS-` and adds a stack cookie under `/GS`. The target has
neither realignment nor a cookie. These outcomes distinguish the two frame
modes; the smaller subtraction alone does not resolve the inherited frame.
See `build/final-review/rectangle-alignment-declaration.log`. Splitting the
strip into a first vertex and a three-vertex tail (or the reverse) also
self-aligns, whether the call receives the enclosing object or its first
member. Those variants emit 382 bytes, not the target's 395. An addressed
20- or 60-byte subobject is not enough to recover the native frame when
its owner still holds the full strip. See
`build/final-review/rectangle-vertex-strip-subobjects.log`.

The real Profile overlay at `0x0043F900` also calls this rectangle body,
while its own 97 bytes and tail to `CDesignBase::render` match. It does not
supply Scenario's alignment: without Scenario the rectangle emits 394
bytes and saves EDI late. With both callers the 395-byte payload and all
22 frame differences are unchanged. See
`build/final-review/rectangle-profile-caller-context.log`.

Inlining the existing `submit_textured_primitive` body likewise leaves
this 395-byte payload unchanged. Inlining just `submit_primitive`, after
the separate bind, also preserves all 22 differences and all seven
relocations. Explicit four-byte packing of the vertex type is neutral;
it does not behave like an explicit alignment declaration. See
`build/final-review/rectangle-render-helper-edgelife.log`.

The full binder link also pads the line primitive's two-vertex buffer:
`draw_line` still emits 148 bytes, but reserves `0x2C` instead of `0x28`
and differs at 18 positions. The binder remains 107/107. Keep the exact
COFF line; this shows the linked padding affects both addressed vertex
arrays, not just the rectangle's four-vertex declaration. The real loading
watch caller at `0x004269D0` matches all 217 bytes with or without Scenario.
With Scenario, the rectangle keeps the same 22 differences; without it, EDI
is saved late again. See `build/final-review/rectangle-{exact-line-control,loading-watch-context}.log`.

The debug geometry caller at `0x0045E950` does not replace Scenario's
alignment edge either. The diagnostic CIL link uses the shared line
method: without Scenario, the rectangle emits 394 bytes and saves EDI
late; with Scenario, its payload is byte-identical to the 395-byte
selection. Keep the debug caller's exact COFF unit: the CIL caller has
unaccounted unreachable bytes. Byte- and word-packed vertex types and
TU-wide `/Zp2` or `/Zp4` leave both the eager saves and `0x54` pad unchanged.
See `build/goal-100/rectangle-debug-caller.log` and
`build/goal-100/rectangle-packed-stream.log`.

`/hotpatch` leaves the unaligned COFF comparison byte-identical to its
394-byte control, including the late EDI save. `/fp:except` and `/fp:strict`
still reserve `0x50` and save EDI late, but change the rendering body;
`/Oy-` adds an EBP frame. None separates eager saves from the LTCG frame
pad. See `build/goal-100/rectangle-profile-prologues.log`.

Putting `fenv_access(on)` only on an inline helper for the half-pixel
subtraction reproduces the full 394-byte COFF candidate. The real Scenario
link still emits 395 bytes with the same 22 differences, whether the helper
returns the adjusted coordinate or stores it through a reference. The pad
is independent of where this source places the floating-point pragma.
See `build/goal-100/rectangle-subpixel-{owner,linked}.log`.

Initializing the four vertex colors before the filled check gives plain
COFF both eager saves and the `0x50` frame. It also keeps all four color
stores before the branch, where the target has none. This separates the
save decision from the frame pad without yielding a better body. Passing
the four input coordinates as one bounds record or two corner records
instead reproduces the late-save COFF body byte for byte. See
`build/goal-100/rectangle-color-common-owner.log` and
`build/goal-100/rectangle-value-bounds-abi.log`.
