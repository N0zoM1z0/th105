# General hit resolver 0x0046BF80

## Exact result

The unboosted surface-action branch now assigns the action and explicitly
continues at `action_decided`. VC8 places the common assignment at
`0x0046C18D`, where both native unboosted paths reach it. Writing that exit
only on the other path leaves the old placement. Separate early exits from
both the terminal and surface cases also match; the smaller source change
is selected.

The [prior C2 trace](#resource-conversion-and-isolated-action-tail-2026-12-02)
identified the late merge; the selected ordinary COFF build now matches the
whole 1,579-byte body, without any code or relocation exceptions. The
285-byte attack-candidate caller at `0x0046DA10` replays, including the edge
at `0x0046DB22`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-general-hit-resolver --compare --json
scripts/repo-python scripts/build.py --unit cross-v106a-candidate-fighter-resolver --compare --json
```

## Earlier source recovery and target evidence

The Oct27 source correction in src/battle/collision/GeneralHitResolver.cpp was
unselected/nonexact and added no ledger credit at that checkpoint. The Oct29
typed-dispatch and positive authored/source selection is recorded below.
The shared header and accepted consumers are unchanged; only this source is built.

The hash-attested PE has 1579 bytes through RET 8 at 46C5A8, exclusive end 46C5AB.
All 395 decoded instructions are reachable, with 25 physical calls including two
virtual calls. Native code SHA-256:
6b8c8e4f782020e3225e7aba799448ba3a4cc0cc6bffda61da9a9a52345d5f4e.
The accepted attack-candidate dispatcher 46DA10 calls this member at 46DB22 and
ignores EAX. This is a void thiscall with candidate and victim pointers.
No actual gameplay or exceptional floating-point inputs were executed.

Factory native IDA identity, entry 68B9D2, ten mapped entry bytes and inventory
probe were freshly checked. The direct launcher still lacks mcp 1.26.0.
Raw target instruction decoding supplies the decisive width/control-flow facts.

## Corrections to the retained hypothesis

- The practice gate is g_battle_input_gate at 6FA888, field+24, not stale 6E4E28.
- Candidate flags 20,400 and 1 read the current frame 1A4. Remove the old artificial
  volatile access; ordinary alias-visible loads suffice.
- If alternate action 38 is zero and neither victim flag 1 nor 2 is set, keep the
  initial selected action -1. Do not dispatch action0.
- Action 36/38 and bias-derived results have unsigned 16-bit values, while the
  final dispatch gate tests their signed low 16 bits.
- The surface query is consumed through AL. Its existing int declaration is
  retained without assuming the other return bits are meaningful.
- The boosted quantity narrows the helper result to signed 16 before multiplying
  by 4 and dividing by 3. It does not narrow the intermediate product.
- Deferred 7C uses the separately computed signed resource quantity from frame 32
  times owner 4D0, subsequently scaled by owner 4D8, not the hit quantity.
- The candidate flags are bit predicates; the original threshold guard and
  signed boundary predicates are kept explicitly. No volatile, fake locals,
  padding, assembly or target byte arrays are introduced.

The helper bindings remain independent. In particular 45CED0 consumes the low 16
argument, and 45C0B0 already has an independent exact unit. Neither inherits
new credit from this caller.

## Complete comparisons and residual

The first corrected build was 1570 bytes. Recovering the real action-value widths,
high-threshold-first path, signed resource lifetime and native bit predicates
produces 1581 bytes versus 1579. The selected payload SHA-256 is
146c4a5d34c3104bee8af1fc3545cd3a75b19b39f9178a44965e14dd7338ac06.
There are 571 unequal compared byte positions, first at+449/46C141. The two-byte
size difference is NOT a two-byte mismatch claim.

Remaining differences include shared nonboost action assignment placement and
the deferred-resource x87 multiply/load schedule. Unsigned temporary variants
introduced an inline control-word conversion absent from the native body.
A signed 16 resource local restores the native ftol call. Merely reordering
multiplication operands was byte-neutral. Combined versus nested action gates
and short-value mutation did not recover native branch sharing. These are
phase-scoped negative controls, not proof of LTCG or irrecoverable original TU.
Do not continue a spelling grid without independent caller/type/lifetime evidence.

The ordinary compare-function.py invocation binds every direct callee using the
rel32 mapping in public.obj.preview.json and the complete symbol in
public.obj.relocs.json. The initial partial-symbol invocation failed lookup and is
not a comparison. Native builds use the pinned VC8 compile-unit.sh profile with GS
disabled, CPU 0/nice10, and empty DISPLAY/WAYLAND_DISPLAY.

The mandatory final CI log is local-ci.log in this scope. This is a source
correction checkpoint, not a newly accepted exact function.

## 2026-10-29: typed virtual calls and positive source selection

Existing CBattleManager and AnimationSequenceObjectView declarations now supply
both virtual calls. The context is the manager's primary layout; vtable 6C1504
slot 2C points to 472490, the real fighter-depletion callback already declared
by BattleManagerVirtuals.hpp. Native 46C529 calls that slot with the victim.
Native 46C577 calls the victim's action slot 08; the existing sequence view
provides its short-action method, with the result ignored. The signed-low-word
dispatch gate ensures this narrowing preserves the selected action value.
No function-pointer cast, manually indexed vtable or invented calling convention
is needed. Shared headers and all other consumers remain unchanged.

The complete resulting 1581-byte canonical candidate is byte-identical to the
Oct27 candidate 146c4a5d above. First mismatch remains+449, with 571 unequal
positions in the common prefix plus two extra source bytes,573 total when
length is included. The formal build's compared-prefix hash is different from
the full 1581-byte section hash because its ledger bound is 1579, not a new
candidate. No exact credit is earned.

A fresh closed native CFG again reaches 395 instructions/all1579 bytes through
RET 8, and independently verifies the exact 46DA10 caller's E8 at 46DB22. Its
threshold/action/practice/resource/depletion policy establishes authored game
ownership independently of equality. The function is now mapped/source-present
with an explicit reproducible exact-first-general-hit-resolver unit and a
body-hash/caller-backed origin rule. This removes one review row, not an
exclusion or an exact-byte award. Remaining action-block sharing and x87
schedule are the same bounded unknowns, not a reason for a new spelling grid.

The private typed-call candidate and former whole candidate are retained for direct
equality checks. Default CI follows final ledger/progress edits; only the affected
unit is compiled.

## Resource conversion and isolated action tail (2026-12-02)

An ordinary float `resource_quantity` now captures the signed 16-bit resource
amount inside the positive-scale branch. This restores native FILD before
FMUL at `46C426`, replacing the candidate's early scale load and FMULP.
The complete function is now 1,579 bytes and 395 instructions, with canonical
candidate SHA-256
`146903accf181d44c7e76218b20e3d70ea5413c7c55a6de73aaf1202fa4b33db`.

Strict comparison still fails at `+449` (`46C141`), with 163 unequal byte
positions. The only remaining instruction regions are the unboosted action
assignment at native `46C18D..46C194` versus candidate `46C207..46C20A` and
its incoming/outgoing jumps. Equal length and instruction count do not close
this shared-tail placement difference. The formal full-function receipt and
instruction diff are `build/general-hit-work/final.json` and `final-diff.txt`.

A short selected-action local changes later register allocation and the 4D4
multiply, so the 32-bit local stays. An unsigned 32-bit action, a shared
16-bit action temporary and positive-first terminal checks are byte-neutral.
Default-first assignment and inverted boost tests change the native branch
structure; a two-item switch emits 32-bit subtraction tests absent from the
target. A normal inline mapping helper remains out of line and is rejected.
Only the resource local is retained. This source has no include consumers or
accepted functions in its unit; other accepted receipts are unchanged.


The remaining placement is a late common-tail merge. Hardware tracing of the
pinned C2 shows `FgDoCommonTailMerge` receiving the ground assignment jump
first and the air assignment jump second, with no host swap. The join's
reference list visits air before ground, so the air block survives. The two
assignment tuples still exist separately on entry to `dop2_FinalFlowOpts`;
`FgRelocateLabelsForMerge` then moves their labels. Reproduce the bounded
read-only trace with
`scripts/repo-python build/general-hit-work/merge-pair-trace.py`; its GDB
commands and output are in the same directory. The earlier CFG/reference
order remains the source question, rather than a missing arithmetic operation.

Conditional expressions and the existing Boolean surface-query view are
byte-neutral. Explicit shared unboosted exits produce 1,592 or 1,609 bytes
and disturb other register assignments; reversing only one boost condition
produces 1,606 bytes. These controls were discarded, and the selected
1,579-byte source and exact ledger remain unchanged.
