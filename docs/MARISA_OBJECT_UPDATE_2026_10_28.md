# MarisaObject complete update, 2026-10-28

> [!NOTE]
> **Status update (2026-12-31):** `MarisaObject_update_action_state`
> (`0x004BBE00`, 48,771 bytes) is exact in `exact-first-marisa-object-update`.
> The note below keeps the results and names of its own date.

`MarisaObject_update_action_state @ 004BBE00` now has a complete manual source
hypothesis for all 41 primary actions and the default. It is **not exact**.
The first complete compilation preceded source-property controls. No case,
normalized instruction sequence, mapped byte, or partial body receives credit.

## Observed target

Canonical Japanese TH10.5 v1.06a SHA256:
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
RTTI primary slot 28 cell 6C4524 points to 4BBE00. Table 6C44FC, COL 6D9EC0 and
TD6E7F6C identify MarisaObject. The next independent initializer starts 4C8050.

Callable `[4BBE00,4C7C83)` is 48771 bytes, SHA256
`ee841171c5399bb81bbfd2514da95cfc572a90bf85d8a3f077e6064006b18b36`.
The raw CFG reaches 11310 instructions/48722 bytes, with 71 RET 0s,355 direct
calls to 22 targets and 36 virtual calls. No tail exits the callable. Six
internal alignment ranges account for 49 unreachable bytes:
4BDEE5..4BDEF0,4BDF28..4BDF30,4BE528..4BE530,4C003D..4C0040,
4C0075..4C0080,4C1938..4C1940. The target prologue aligns ESP to 8 and
allocates 0x340 bytes. These bytes remain included in all comparisons.

Complete payload `[4BBE00,4C8050)` is 49744 bytes, SHA256
`ed64218fba02fe174150885db55f58797fbcb3ff7e47f79a54c4c26b9cb64e4d`.
After the callable are one NOP,18 destination tables and four byte remaps.
Table destination counts, in physical order:
42,9,8,5,6,7,11,14,8,7,5,4,7,12,7,8,12,4.
The remaps at 4C7D2C/4C7F60/4C7FC4/4C7FF8 contain 200/22/19/22 bytes.
Inter-remap alignment at 4C7F76/4C7FD7/4C800E is 8BFF/90/8BFF.
The audit validates all table edges, remap ranges, metadata coverage, target
hashes and callable reachability. It compares the entire unmasked payload,
including every relocation after the provisional callable boundary.

## Evidence and source decisions

The repository direct IDA preflight could not load its local MCP runtime.
That direct session was not used. The separate Factory-native th105-ida
stdio provider was independently attested against canonical metadata, entry
68B9D2, entry bytes, function inventory and available operations. Its
4BBE00 decompilation was used only as a navigation hypothesis. Raw canonical
instructions govern all decisions; no target bytes or IDA metadata were edited.

The pointer-only receiver header does not claim an allocation size. Slot 0C,
14,1C,20 and 28 signatures follow the existing engine calls. Member 435160 uses
this+4. Owned spawns 465190 and wave dispatch 45C030 use owner 348. Effect 435240
uses this except the explicit owner call 4C32EB. Owner-relative5B0400 takes
integer offsets 38/54 and returns Fighter*. Shared header consumers are unchanged.

Manual review corrected decompiler omissions of actual sine/cosine/atan2 and
square-helper ST0 results, signed owner state bytes, qword pre-height-call Y
captures, late callback-sensitive owner reloads, orbital Y addition grouping,
and unordered floating guards. Phases 800/848/863 deliberately retain the
observed repeated movement steps. Action 822's inner phase chain is a sequence
of scalar tests, not an extra jump table. Its color conversion is directly to
an unsigned byte, retaining native x87 truncation rather than a helper call.
RNG conversions preserve float conversion before double arithmetic. Early
800/801/802 arm ordering follows raw control flow. No inert locals, manual
register assignments, copied instructions, assembly or padding were introduced.

## Reproduction and current result

```sh
taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py \
  --unit exact-first-marisa-object-update --compare --json
```

The selected canonical full candidate is 50156 bytes,
SHA256`7378dbdae931e6b638b8b04269c50711cf02447b6cd2c75fc35d65a746d53c14`. Full
comparison has 41591 unmasked differing bytes, first+37/4BBE25 in the initial
default-branch displacement. This is not merely a displacement fix: code order,
precision, call/return sharing and later control flow remain nonexact. Candidate
frame 0x340, all 18 table dimensions and four remap lengths agree;37 virtual calls
versus 36 and 92 RETs versus 71 remain. All 22 direct callee counts agree except
advance_frame11 versus 10. These structural facts are diagnostics, not
execution-equivalence or byte-exact acceptance.

The unit is isolated; aliases only bind this function's literal operands and
match identifier. The callable/source/mapping inventory changes, but
`matches.csv` and confirmed exact totals remain unchanged. Original class
names, full class layout, original expression lifetimes, control-sharing and
translation-unit context remain hypotheses until independently established.

## Target-backed continuation refinement

The selected source now shares the observed 825/826 parented expansion fade,
812/849 owner-hitstop exit and 865/901 RGB fade continuations. These are ordinary
source labels for identical authored behavior, not copied instruction blocks.
The 812 orbital offset expressions preserve native integer-multiply conversion
and compute the sine radius before loading the owner Y. The 825/826 subtractive
integer offsets retain the native FISUB operation. Direct aim-call arguments
restore X-then-Y evaluation without keeping both rounded arguments live across
the call;900 RNG-plus-offset grouping follows its raw x87 additions.

A separate whole-root shared-finish control compiled 50124 bytes but moved
previously aligned early control flow and changed advance_frame sharing to 9
versus native 10. It is not selected. Smaller size is not the acceptance rule.
The selected 50156 bytes remain wholly nonexact, with all 18 destination-table
counts and all 263 remap bytes equal, native 0x340 frame, and the remaining
call/return/control-sharing differences stated above.

## Action 826 effect position grouping, 2026-11-05

Native `0x004C0C4C..0x004C0C71` computes the integer count/facing offset,
adds current X, then adds the random offset. The previous source associated
the random offset with the count/facing offset first. It now expresses
`random + (count_offset + X)`, preserving the native x87 order and its
possible rounding difference. Fresh VC8 emits the corresponding local
`fild`, `fadd X`, `faddp` sequence at `0x4E75..0x4E81`. The random call
order is unchanged. This does not establish whole-root or unmasked-exception
equivalence.

The 48,771-byte callable remains nonexact from +37; the candidate section
tail is 50,156 bytes. No exact credit is added.

## Action 827 phase 6 threshold, 2026-11-05

The target checks the updated angle against 180 at `0x4C1860..0x4C1871` and enters the fade branch only when it is ordered and greater than 180. The previous phase 6 source expressed the opposite branch as `<=` with an `else`, sending unordered values to fade. The source now uses the target's ordered greater-than condition, as the existing phase 0 does. The focused candidate emits the corresponding `test ah, 0x41` branch at `0x5A94..0x5AA5`. Its full callable remains non-exact (target 48771 bytes, candidate section tail 50156, first mismatch +37); no exact credit is claimed.

## Actions 865 and 901 lower Y bound, 2026-11-05

The action 865 phase 8 movement and action 901 phases 8 and 11–14 converge on the same native bounds tail at `0x4C4EC2`; the latter two jump there from `0x4C6766` and `0x4C6844`. The final comparison at `0x4C4F33..0x4C4F3A` retires only for an ordered Y below -100. The previous negated `>=` also retired unordered Y. All three source paths now use ordered `<`; the candidate likewise shares its tail at `0x90CA`, with `test ah, 0x41; je` at `0x913F..0x9142`. The full 48771-byte root remains non-exact (candidate section tail 50156, first mismatch +37); no exact credit is claimed.

## Action 827 emitted speed rounding, 2026-11-05

Native `0x4C1527..0x4C1547` rounds the RNG(250) product with double-promoted `0.01f` to float before adding 10. The former source kept the product at extended precision through the addition. The real intermediate float is now explicit; focused VC8 emits multiply, float store/reload, add and final store at `0x5748..0x5768`. This matters for ordinary values: RNG result 102 produces approximately 11.02000046 with the native sequence versus 11.01999950 without the intermediate rounding. The 48771-byte root remains non-exact (candidate section tail 50208, first mismatch +37); no exact credit is claimed.

## Action 848 emitted speed rounding, 2026-11-05

Native `0x4C1D21..0x4C1D40` stores the RNG(10) product with double-promoted `0.1f` as a float before adding 1. The earlier source added before this intermediate rounding. An ordinary float local now preserves that lifetime; focused VC8 emits the matching multiply/store/reload/add/store sequence. For RNG result 9, the previous expression rounds to about 1.89999998 and the target sequence to 1.90000010. The 48771-byte callable remains non-exact (candidate section tail 50216, first mismatch +37); no exact credit is claimed.

## Actions 848 and 999 phase dispatch (2026-11-06)

Native action 848 at `0x4C1980` uses a signed three-phase switch, and action 999 at `0x4C7B7C` groups phases 0 and 1 through a signed switch range. The equivalent source conditions now use ordinary switches. Focused VC8 output restores those local signed loads and dispatch branch families while retaining the same handled/default phases. The complete candidate remains nonexact (50224-byte section tail, first mismatch +37); no exact credit is claimed.

## MI typed-view rewrite and 27-hunk reduction (2026-11-30)

Applying the checked MI typed-view rewrite (`MarisaObjectUpdate.hpp`/`.cpp`,
`sub esp, 0x340`, all 66 LEA packet-array slots matched), converting all 25
countdown loops to count-up loops, and hoisting the shared `int count;` loop
counter (snapping all 10 `field_370` `FADD` sites across `811`, `856`, `861`,
`863`, `869`, and `920`) reduces `0x004BBE00` to **33/43 cases exact** (`42/43`
cases at `+0 B`, `48,778` vs `48,771` callable bytes, `+7 B`, 27 total hunks):

- `case 920 c10`: `ebx`/`ebp` swap for constants `0`/`2` (`mov byte ptr
  [esi+0x184], bl` vs immediate `0` at `0x4c5294`), leaving a `+7 B` unmerged
  prefix (13 hunks in `920` plus 4 shifted remap-table offsets in `prolog`,
  `865`, `900`, `901`).
- 8 `fld [esi+0xf0]; fadd [esi+0xf8]` operand-order sites across `804` (2),
  `821` (2), `827` (1), `863` (2), and `999` (1).

Still nonexact; no exact credit is claimed.

## Canonical exact match (2026-12-01)

`MarisaObject_update_action_state` (`0x004BBE00`) is now **canonically exact** under
standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT` across all 48,771 callable bytes
(`ee841171c5399bb81bbfd2514da95cfc572a90bf85d8a3f077e6064006b18b36`) and the
complete 49,744-byte switch payload
(`ed64218fba02fe174150885db55f58797fbcb3ff7e47f79a54c4c26b9cb64e4d`, 18 switch
tables, 176 words, 263 remap bytes across 4 remaps, 6 internal alignment spans).

Four natural source updates in [MarisaObjectUpdate.cpp](../src/characters/marisa/MarisaObjectUpdate.cpp)
closed all remaining differences:

1. Binding `const double scale_x` in `case 800 c6` (between the first `y_f0` and
   `velocity_y_f8` uses) and `const double pulse` / `const double next_scale` in
   `case 801 c0` (between `velocity_y_f8` and `field_370`) aligned
   `c2.dll:0x10BB64B0` (`RankAndSortExpr`) `sym->id` parity for both `y_f0` +
   `velocity_y_f8` and `field_370`, snapping all 8 `fld [esi+0xf0]; fadd
   [esi+0xf8]` sites (`804`, `821`, `827 c0/c6`, `863 c5`, `999`) with zero
   regressions on the 17 `MOVE()` (`0xf8 -> 0xf0`) or `field_370` sites.
2. Moving `case 827`'s per-arm `FINISH()` calls to a single post-switch
   `FINISH()` (with positive fade polarity in `case 2`/`3`) restored `827 c0`
   tail-merging into `827 c6` (`0x4c18f5`) and `827 c4` into `0x4bc32e`.
3. Splitting `case 920 c11`'s `<= 729 || >= 734` check into `if (<= 729)
   word_364 = 1; else if (>= 734) word_364 = 1;` restored `0x4c7550`'s tail jump
   (`jle 0x4c6fd2`) into `case 920 c7`.
4. Using the same `if (<= 729) word_364 = 2; else if (>= 734) word_364 = 2;`
   form in `case 920 c10` (`word_364 == 0`) tipped `Color` register assignment
   to the target's `ebp = 0`, `ebx = 2` (`xor ebp, ebp; lea ebx, [edi+1]`),
   restoring the shared tail merge into `case 869 c10` at `0x4c5287`.

Verified via:

```sh
taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py \
  --unit exact-first-marisa-object-update --compare --json
```
