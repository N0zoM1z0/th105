# Complete Arcade round finalization source

## Exact: read through the receiver and store each stage directly

`0x00473110` is exact: all 270 code bytes, the nine switch words and both
alignment bytes match, and the preparation override at `0x00473520` and the
transition caller at `0x00473250` stay exact. Two source changes fix the
three register mismatches:

- Read the opponent list and the round count through
  `opponent_progress_5b4()` at each use, instead of binding local
  `progress`/`opponents` references. This alone produces the native `SETE CL`
  for the costume and the EDI switch index.
- Store `selector_random_roll(2) ? 14 : 16` and the stage lookup directly into
  `setup->stage_04` in each arm, with no shared `stage` local. This produces
  the native `SETE DL`/`LEA EDX` rolled stage.

Each change on its own leaves part of the original mismatch. A standalone
reduction with a plain `std::list<int>` member at `+0x5B4` reproduces both
the old 270-byte output and the exact one, so the effect does not depend on
the partial `CBattleManager` view. See `build/arcade-finalize/formal-setup-unit.json`.

The sections below describe the investigation before the fix. The VC8 trace
explains the old output: the local references and the shared stage variable
changed which register each value was assigned.

## The transition tests the opponent list size

`0x00438D80` constructs the checked opponent list at `this+0x5B4` and
zeros its size at `+0x5BC`. The info-phase transition tests that size, not a
separate resource field. The finalizer and info-phase pipeline now use the
same typed view of the list, round counter and fade byte. Keep the existing
receiver expressions in the exact preparation paths: sharing the local view
there makes VC8 change the round store and the list-read schedule.

The finalizer still has the same nine differences in the complete 308-byte
comparison. The four affected exact bodies at `0x473050`, `0x473870`,
`0x473520` and `0x473250` replay, including 79 and 82 bytes of owned EH for
the setup and transition overrides and the five-byte deque destructor shim.
See `build/final-review/arcade-typed-progress-{complete.log,eh.json}` and
`build/final-review/cross-v106a-battle-manager-arcade-*-typed-progress-retained.json`.

## Publish the stage and BGM once in source

Choose the stage inside the character branch, then publish it and look up
BGM at the common exit. VC8 duplicates the two publications into both native
paths and emits separate cdecl cleanups without a self-aligned frame. It also
restores the native saves: EDI before the empty-list guard, EBP and ESI after.

The complete candidate is **270 code + 38 switch bytes**, with **nine
register-encoding differences**. The costume update uses AL instead of CL,
the rolled stage uses EAX instead of EDX, and the switch uses EAX instead of
reusing EDI. All ten relative operands, the table address, all nine case
words and both alignment bytes agree. The 842-byte preparation override,
231-byte transition caller and both 72-byte policy getters still match.
See `build/goal-21/arcade/selected-cont19.payload.json` and the `*.cont19.json`
replays. The `switch_payload` contract requires the full 308-byte comparison
for acceptance.

A read-only VC8 trace reproduces the selected COFF payload and distinguishes
three allocation decisions. The costume `SETE` remains uncolored after
`Color` and becomes AL during local lowering. The rolled stage already
shares AL with the common stage value after `Color`. The switch index is
also colored globally: EDI is eligible, but ties with EAX and loses. A named
round accessor and an explicit bound do not change that choice. See
`build/goal-21/arcade/{color-selected,costume-and-round-flow,stage-publication-scope}.log`.
Using one-based story rounds also normalizes to the same 308 bytes, including
the switch table. An explicit guard for the wrapped zero adds eight bytes
and moves the table. Keep the switch on the stored count
(`build/final-review/arcade-story-round-key.log`). Declaring the actual
`MatchSetup::Side` costume field as `bool`, signed byte, or an eight-bit
field of the same DWORD leaves all 308 bytes unchanged. Binding the two sides
separately changes the preceding character compare/store but still uses AL
for the costume. Keep the shared side layout (`build/goal-100/arcade-side-type.log`).
Making `ArcadeOpponentProgress` a direct derived member after the
constructor-proven `0x5B4` normal-manager extent still emits the same
308 bytes, whether the switch reads the member directly or through the
current accessor. The EAX/EDI tie does not come from the partial view
(`build/goal-100/arcade-owned-round.log`).

Taking a round value before the score lookup gets the native EDI switch
index, but hoists the load ahead of the call and raises the comparison to
89 differences. Taking the value only inside the story arm retains the
late load and puts the index back in EAX. Writing out the shared stage
store for stages 2, 3 and 5 keeps the table and stage-store bytes, but
exchanges the manager and character registers at entry. Linking the
actual score getter does not sink the early read into the story arm:
both early captures use EBP for the switch in that link, while the
six-byte getter matches. Keep the selected per-case stores. See
`build/goal-100/arcade-round-value-scope.log`,
`build/goal-100/arcade-fixed-stage-shared-tail.log` and the comparisons
under `build/goal-100/arcade-round-score/`.

The exact preparation override at `0x00473520` also turns the RNG result
into a stage with `SETE AL`; it keeps that result in AL through a common
stage store. Finalization instead has two separate stores and uses DL in
the rolled arm. A bound roll predicate leaves the finalizer unchanged;
spelling the stage as `14 + 2 * (roll == 0)` changes the arithmetic but
still uses AL. Changing the switch to signed `int` or `unsigned long`,
reversing labels within pairs, and combining the two case stores are also
neutral. Keep the original stage join and switch layout. See
`build/final-review/arcade-round-scalar-flow.log`.

The exact profile-deck update at `0x0044A410` uses `SETE CL` and
`SETE AL` for two identical `flags_40c[3] = !flags_40c[3]` statements
(`0x0044A579` and `0x0044A5CF`). The opcode alone does not distinguish
the source forms; the branch context matters. In the Arcade finalizer,
naming the costume predicate as a bool, byte or promoted integer leaves
all 308 emitted bytes unchanged. Binding the stage predicate as a bool
reference adds a second test, while binding an integer predicate replaces
`TEST`/`SETE` with arithmetic. Neither moves the stage into DL while
keeping the native instruction sequence. See
`build/goal-100/arcade-{scan-predicate-transport,stage-promoted-predicate}.log`.

An inline stage selector returns the same AL result, whether it returns
an ordinary byte or a stage value object. Copying the roll predicate as
one byte still uses AL and changes the arithmetic. Borrowing the score
record or copying the round count as a DWORD leaves the whole payload
unchanged; a switch on the score bit instead puts the story arm first and
reduces the payload to 292 bytes. See
`build/goal-100/arcade-{rolled-stage-selection-owner,policy-representation,score-mode-control-flow}.log`.

The same source in CIL with external setup, score, slot and RNG calls
reproduces the 270-byte candidate. Linking all four real providers into
that input keeps their bodies exact (6, 6, 16 and 27 bytes), but shortens
finalization to 266 bytes and still uses AL for both booleans and EAX for
the switch. The score getter alone accounts for the shorter body and changes
the entry save from EDI to EBP. The match-setup getter and random roller,
linked individually, both keep the 270-byte body and the costume mismatch.
Keep the ordinary COFF unit. See `build/goal-21/arcade/RoundInputs*.compare.json`.

## Earlier controls: cdecl cleanups and register saves

Linking the real stage/BGM getters as CIL reproduces the five separate
`add esp,4` instructions. It also makes the caller self-align and save all
three registers at entry, emitting 280 code bytes. The native 270-byte
function saves EDI before the empty-list guard and EBP/ESI afterward.
Moving only the getters' actual SDK `find` instantiation to COFF removes
the self-alignment, but restores the two merged `add esp,8` instructions.
That link reproduces the 264-byte COFF candidate and its switch payload
exactly. Compiling only one of the two real getters as CIL, with the other
in COFF, still emits the 280-byte aligned root with separate cleanups in
both cases. Either getter is enough to trigger the frame change in the
older source.

With SDK `find` still in COFF, adding the real out-of-line random roller to
CIL leaves the 264-byte body unchanged. Adding the actual scene launcher
instead raises finalization's accumulated alignment weight from 3 to 10.
The linker makes finalization an alignment provider and marks both policy
getters as inherited; the root again emits 280 bytes. The separate cleanups
therefore do not depend on the stage/BGM lookup implementation. Spelling
`WaitForSingleObject` directly inside the launcher's loop removes the
five-weight `wait()` edge and brings back the 264-byte body, including the
merged cleanups. Ordinary and volatile stage/BGM field stores do not split
those cleanups either. See
`build/goal-21/arcade/{policy-companions,policy-stack-trace,policy-publication}.log`.

The target keeps `this` in EDI and the opponent character in EBP. Naming
roles for the checked list, round field and player slots keeps VC8's
opposite allocation. Joining the actual transition caller in CIL without
exporting finalization instead specializes its receiver to EBX and still
self-aligns. Those controls were not selected. See
`build/goal-21/arcade/{base.json,outlined.json,lifetimes.log}`.

The existing CBattleManagerArcade::finalize_arcade_round_473110 is now formally
authored/source-present. No C++ statement, header, compiler flag or helper
implementation changed. It remains nonexact.

## Complete extent and independent owner

The original Japanese 1.06a body [473110,47321E) contains all 89 reachable
instructions, 270 code bytes and the RET 0 at 47321D. Code SHA256:
495bd0881bdb435fe31e51bbba69266cdbbeee050b655f2ac7e63e2a17e858d1.
The nine-entry switch table at 473220 is separately bounded by the unsigned
CMP 8 / JA guard. Every entry reaches an instruction in this body; all code is
reachable after accounting for those table edges. The 36-byte table and two
alignment bytes are not added to authored code credit.

Fresh exact Arcade transition 473250/231 calls the function at 473300.
The existing setup override 473520/842 in the same source also freshly passes.
The scoped authored-origin rule validates the complete target hash and exact
owner edge. This is game policy, not a generated container implementation.

The source reads the real checked opponent-list front at +5B4, publishes the
opponent character and alternate costume into MatchSetup, chooses stage/BGM
from ScoreData flag 100 and the player's character or the current round's
nine-entry stage policy, applies character-six stage override, configures
PlayerSlot input payload, and requests scene four. It neither erases the
opponent nor advances the round counter.

## Reproduce the current comparison

```sh
timeout 45s nice -n 19 scripts/repo-python scripts/build.py --unit cross-v106a-battle-manager-arcade-setup-override --compare --json
scripts/repo-python build/tools/canonical_diff.py cross-v106a-battle-manager-arcade-setup-override 0x00473110 --list
timeout 45s nice -n 19 scripts/repo-python scripts/build.py --unit cross-v106a-battle-manager-arcade-transition-override --compare --json
```

The setup unit should report an exact preparation override and a mismatch
in finalization at `0x0047314B`. Naming the byte results or the round index
has not moved the three registers. An explicit upper-bound guard folds back
to the same switch. See `build/goal-21/arcade/{shared-stage-residual,residual-branches}.log`.
