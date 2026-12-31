# EffectObject update, 0x00659AA0: complete nonexact source

> [!NOTE]
> **Status update (2026-12-31):** `EffectObject_update_state` (`0x00659AA0`,
> 8,895 bytes) is exact in `exact-first-effect-object-update`. The note below
> keeps the results and names of its own date.

The entire 8895-byte EffectObject update now has a reproducible source hypothesis
and focused unit. **It is not exact.** The selected candidate contains 8899
callable bytes and 9350 complete emitted bytes, versus native 8895/9448. Canonical
comparison first differs at+8. No matches row or exact-byte credit is added.

Source: `src/battle/effects/EffectObjectUpdate.cpp`.
Unit: `exact-first-effect-object-update`.
Only this new translation unit is compiled; the independently accepted entry
65BF90 remains unchanged. No shared header or compiler profile changes.

## Observed target and boundary

Canonical original Japanese 1.06a SHA256:
56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e.
Primary EffectObject vtable 6C14BC slot 28 cell 6C14E4 points here; COL 6D7E98 names
`.?AVEffectObject@@`. A target-pinned origin rule independently verifies the
whole body hash, RTTI chain and four direct calls; source presence alone is
not used as authorship evidence. The source has a pointer-only receiver, never instantiated,
embedded or allocated as a complete owner.

Raw traversal decodes 2170 instructions in the 8895-byte main span, reaches 2122,
and records 48 unreachable alignment instructions. Those bytes remain compared;
none is silently dropped. All 79 explicitly handled IDs are independently checked
against the 300-byte index map. One 63-entry destination table closes the switch.
Ten RET 0s and one restored-frame tail 65BD5A->4351C0 terminate the body. There are
no remote source chunks or unresolved indirect branches.

Callable end is exclusive 65BD5F; one NOP precedes table 65BD60 (252 bytes), then
index map 65BE5C (300 bytes). Full payload ends 65BF88, followed by eight INT3
bytes before the separately accepted initializer 65BF90.
Callable SHA256:
2958ec9355ae1eaa8fae2562395c02b6dc7b3c1cbb233382e60b76b3f1122bd5.
Full SHA256:
8378f98ce4f95c89f459f3003491051f2653393446b75196d7695b361941bd6f.

All 114 physical CALLs and the one tail are retained in the selected candidate:
MT 19, selector RNG 9, effect emission 66, indexed events 13, motion setup 3,
animation advance 2 plus its tail, sine 1 and FTOL1. A matching census is only
supporting evidence; it is not a substitute for exact bytes.

The direct IDA launcher remains unavailable because mcp/uv is missing. Factory
metadata, entry 68B9D2, exact mapped entry bytes e8ca9f0000e916feffff and inventory
401000/52 were checked before use. The complete decompiler artifact is retained
as a hypothesis, with raw CFG/operands authoritative. Supported name/prototype
metadata was updated/read back; no target byte writes occurred.

## Source behavior and repaired evidence

- Preserve independent first-frame families 1..16/38, exact burst counts and
  paired 102/103 emissions, plus the distinct 7/8 shared-scale update.
- Preserve 52..71 initial events, independent bursts and differing alpha/color
  thresholds; zero/low-alpha paths sometimes kill immediately and sometimes
  still advance animation. They are not collapsed into one generic lifecycle.
- Preserve 100..155 motion, context-relative positions, sequence/health gates,
  shared versus independent scales, mixed byte-channel fading and native NaN
  comparison directions. Context+4A2 is a signed health-like word, not a named
  complete Fighter layout claim.
- Preserve 160..165 signed time remainder, typed decay conversion and original
  bounce gates. Raw FCOMP/TEST41 confirms ordered sum<=0 and velocity<0, not the
  decompiler's unordered-negated shortcut. The decay is converted to int, then
  its low byte is sign-extended for comparison with unsigned alpha.
- Preserve 200/201's independent random motion/spawn choices and signed WORD
  global publication: event 16 adds 40/5 with a999 cap; other events subtract 40/5
  with a1 floor. Deletion dispatches 26. No new saturation behavior is invented.
- Preserve 202's color/motion order and 300's unchecked animation-advance tail.
  Unhandled IDs return without advancing.

The full comparison exposes a real receiver error in the first source:
435160 motion setup receives **this+4**, not this. Itsthree raw LEA sites are
preserved through a declaration-only subobject view. This is a semantics repair,
not a register-forcing trick. Spawn and event receivers remain the full object.
Native repeated post-call reads and unsigned facing passed to emissions are kept.

## Finite complete-body trials

| Trial | Full candidate / finding |
| --- | --- |
|first|9654 bytes; all 114 calls and 79 handled IDs present. Countdown loops had an extra signed-positive TEST/JG and motion receiver was wrong. |
|countdown|9618; actual nonzero countdown condition reproduces native SUB/JNE loops. |
|motion subobject|9622; correct this+4 in allthree motion sites. Retained regardless of size. |
|selected live alpha|9350; direct live alpha field use in 54/64..68 restores the native common post-burst scale/fade block instead of six duplicated local-snapshot tails. |
|normal completion|Changing 300's return to normal break is byte-neutral. |
|upper-case owner|Moving the genuine 300 arm to the start of the switch is byte-neutral. Stop that dispatch-spelling lane. |

Selected full canonical SHA256:
4fc56ccdb479afb9158a6dab1c58b22ac8471aa32080a87fe43addf21b52f254.
Remaining material differences include native one-table1..300 dispatch versus
source's separated 300 and 1..202 table, signed remainder lowering, source-owned
shared-return/layout choices and x87/register scheduling. The source main body
is four bytes longer while metadata is 102 bytes shorter. Neither similar length
nor instruction/call counts gives exact credit. Original TU/lifetimes remain
unknown; this is not proof that LTCG is required.

Do not add fake cases, padding, volatile/register liveness, copied instructions
or artificial gotos. Reopen finite neutral controls only with new independent
context. The semantic source is retained, not tuned to a masked score.

## Reproduce and checkpoint

```
scripts/repo-python scripts/build.py --unit exact-first-effect-object-update --compare --json
```

Both comparisons currently return 1 for a genuine mismatch; blocked/error results
are distinct and must not be relabeled as expected mismatches. The full audit
uses the canonical comparator on every emitted byte and relocation. Two added
literal bindings (double 1.25 and the promoted 0.94f value) are pinned by native
absolute FPU operands and exact COFF data, with no existing mapping changes.

Final CI is pending at writing; terminal log/exit is the commit gate. Existing 620
workflow tests are reused, not expanded into a runtime matrix. No game/RNG/callback
execution is claimed. Existing exact totals remain unchanged and incrementally
validated.

## Typed update and bounded x87 verification, 2026-11-10

The selected update now shares `EffectObjectState` with the exact entry method.
Its 79 case labels and their order are unchanged. 421 direct offset accesses
now name coordinates, velocities, scale/angles, color channels, signed action/
frame/time, lifecycle state and tail state. The context at +0x164 is typed;
its signed +0x4A2 word deliberately retains a neutral name. Unsigned facing
at emission sites remains distinct from signed facing in horizontal motion.
The real motion receiver remains this+4, not the completed object.

Full comparison remains nonexact at +8, with the same 8899 callable/9350
payload sizes versus target 8895/9448. All relocations and switch metadata are
unchanged. The only emitted differences from the old source are three x87
addition schedules: `FLD [ESI+F0]; FADD ST(n)` becomes
`FLD ST(n-1); FADD [ESI+F0]`. The surrounding floating-point rounding stores
and expression statements remain. The complete new candidate hash is
`d2eaa42217f82af6ba4113d8bf7142d7b22abe46c42c8aa344e6298abe5feb6c`.

The previously deferred arithmetic question was checked with actual native
instruction windows beginning at `0x65AF45`, `0x65B716`, and `0x65B830`, and
corresponding unique-prefix windows extracted from the freshly compiled body.
Each window includes the real velocity update and its float-store/reload,
then the affected addition, ending after position publication or comparison
status capture. No replacement arithmetic helper is supplied.

A bounded Unicorn diagnostic compares 12 vertical-position bit patterns with
12 velocity patterns at control words 0x027F and 0x037F, across all three windows:
864 comparisons, zero differences. Patterns include both zeros, finite positive/
negative values, the minimum subnormal, maximum finite value, both infinities,
quiet NaNs with differing signs/payloads, and a signaling NaN. Compared state
includes all four position/velocity DWORDs, scratch float stores, live physical
x87 registers/tags, status and AX. This covers the concrete changed schedules;
it does not prove full gameplay behavior, unmasked exception delivery or all
possible floating-point inputs. It gives no exactness credit.

The prior unselected status in the entry note is superseded for this verified
state-view change. Entry source and its exact 2676/2980-byte evidence are unchanged.
Focused CI and diff checks pass; no Factory replay or ledger change.

## Canonical exact closure, 2026-12-01

`EffectObject_update_state` (`0x00659AA0`) is now **canonically exact** across
all **8,895** callable bytes (`2958ec9355ae1eaa8fae2562395c02b6dc7b3c1cbb233382e60b76b3f1122bd5`)
and all **9,448** complete switch-payload bytes (`8378f98ce4f95c89f459f3003491051f2653393446b75196d7695b361941bd6f`;
1 compact table, 63 jump-table words, 300 index bytes, and bound tail jump at
`+8890 -> 0x004351C0`) under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT` via
`exact-first-effect-object-update`.

Key natural-source alignments that closed the remaining differences:

- Merged identical case families (`case 151/153/155` with `alpha_113 < 240`,
  and `case 162/163/164` with typed `signed char decay` and live `alpha_113`)
  so VC8 emits the single compact 1..300 switch table (`63` words, `300` index
  bytes) instead of splitting `300` out.
- Removed the redundant `int time = time_144;` cache in `case 160` so VC8 emits
  `cdq; mov ecx, 6; idiv ecx` directly on `time_144 % 6 == 0`.
- Restored target channel assignment order (`alpha_113` / `blue_110` in `case 71`),
  positive fade polarity (`> 20` / `>= 15` in `58/59`, `60/106`, `100`, `104`,
  `202`), and post-switch shared `if (advance_frame_and_dispatch()) --state_158;`
  for `case 15/16/38/69/70`.
- Bound `const double angle` in `case 9` to align `RankAndSortExpr` `sym->id`
  parity for `y_f0` vs `velocity_y_f8` across `case 131..134`, `160`, and `201`.
- Relaxed the artificial `map_size <= 256` cap in `scripts/coff_switch_payload.py`
  (keeping `1 <= table_entries <= 256` for byte-indexed jump tables while
  allowing index maps wider than 256 case values, covered by unit tests).
