# UdongeObject complete update, 2026-10-28

> [!NOTE]
> **Status update (2026-12-31):** `UdongeObject_update_action_state`
> (`0x005D46C0`, 42,688 bytes) is exact in `exact-first-udonge-object-update`.
> The note below keeps the results and names of its own date.

`UdongeObject_update_action_state @ 005D46C0` has a complete manual source
hypothesis for 31 primary actions and the default. It is **not exact**. The
first complete body compiled before source controls; no partial branch or
normalized instruction comparison receives exactness credit.

## Observed target and ownership

Canonical Japanese TH10.5 v1.06a SHA256:
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Primary vtable 6C5DA4, COL 6DB294 and TD6E8B04 identify UdongeObject; slot 28
cell 6C5DCC points to 5D46C0. The following independent action initializer is
5DF0E0 and its existing source/unit remain unchanged.

Callable `[5D46C0,5DED80)` is 42688 bytes, SHA256
`11e719f4310c3c30abb1ac1c71b0010c89af29180171d5b1dee319233a90a589`.
All 10269 instructions decode; CFG traversal reaches 10265 instructions and
42671 bytes, with 64 RET 0s and 25 virtual calls. Four internal alignment ranges
account for 17 unreachable bytes:5D482A..5D4830,5D4C3E..5D4C40,
5D647A..5D6480 and 5D71CD..5D71D0. No tail escapes the callable.
The native prologue aligns ESP to 8 and allocates 0x2F0 bytes.

Complete payload `[5D46C0,5DF0D1)` is 43537 bytes, SHA256
`08cad8c18fa386a4775237e631d62dcabb7d989e55472c3b652a7cfd34365b71`.
Seventeen destination tables contain, in order:
32,5,8,12,8,5,11,7,6,9,13,4,11,9,4,5,9 DWORDs.
Primary 800..998 uses 199 remap bytes at 5DEE00; phase 920 uses 17 remap bytes
at 5DF0C0. One NOP at 5DEEC7 aligns the second table. Fifteen INT3 bytes after
the complete payload separate the following initializer and are not claimed.
The audit covers every table edge, both remaps, complete metadata extent,
canonical hashes and all callable/padding bytes without masking.

## Source evidence

The direct repository IDA preflight lacked its local MCP runtime; that
session was not used. Factory-native th105-ida was independently re-attested
at 19:14 UTC with canonical metadata, entry 68B9D2, mapped entry bytes,
function inventory and 46 exposed operations. Its decompilation was only a
navigation hypothesis. Canonical raw instructions determine the source;
no IDA metadata or target bytes were modified.

The new receiver is a pointer-only view, not an allocation/layout claim.
Motion helper 435160 uses this+4; wave 45C030 uses owner 348. Deferred-counter
45D510 calls use target 170, including the two separately reloaded calls in 857.
Bounds helper 4FC710 is the already proved four-int/three-short interface.
Owner-relative5B0400 takes integer offsets and returns Fighter*. Owner
virtual 08 uses the existing short-action contract;920 action700 then reloads
the owner before setting 768 to 60. No shared source header changed.

Raw review corrects omitted sine/cosine/atan2/square return values, signed
owner skill tiers and sequence counters, float RNG conversions, integer
addition before unsigned conversion, qword X/Y and pre-height snapshots,
and callback-sensitive sequential phase tests.848 intentionally ignores the
advance result and can decrement without returning.920 preserves two height
calls and its post-movement next-Y snapshot.800/910/920 half-scale fade tests
use ordered `<0.5`, not `!(>=0.5)`; the latter incorrectly changes the native
unordered path and was corrected after the first whole comparison.

Several native phases store 11C after adding 0.05f and then overwrite 11C from
120. The ordinary source retains these observed expressions; no volatile,
fake alias or instruction insertion forces redundant stores.825's retained
entry guard and inter-action shared continuations are still source-shape
questions, not a license to manufacture dead instructions or fake liveness.

## Reproduction and result

```sh
taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py \
  --unit exact-first-udonge-object-update --compare --json
```

Full selected candidate 43873 bytes, SHA256
`86d85bf7ca358e9a9f2b1a8bb021c234c56c2269a2daf8b1063a84ce465fc97c`. Unmasked
comparison reports 38087 differing bytes, first+37/5D46E5 in the initial
default-branch displacement. The actual 812 floating count lifetime recovers the
native 0x2F0 frame; this is still a whole-layout/precision/ physical-sharing
residual, not merely a displacement correction. All 17 table dimensions and all 216
remap bytes agree. Candidate has 74 RETs versus 64 and 25 virtual calls versus 25. All 22
direct-callee counts now agree, including 19 sine calls and 15 advance calls. These
are diagnostics only.

Source and mapping inventory now include this root; exact matches do not.
Original class layout, translation-unit visibility, expression lifetimes,
control sharing and full execution equivalence remain unproved. Continue
from whole-byte evidence; never pad the frame or force register allocation.

## Native lifetime and continuation refinement

The first 44125-byte whole body exposed a real width omission in 812: the
float-rounded owner 60C+8 count is widened into a qword at 5D781C and stays
live through the radial loop. A real double count initialized from that float
recovers frame 2F0 naturally; no filler local or forced stack size is used.
801's randomized X and Y centers are also both qwords at 5D5D92/5D5D9C,
not the decompiler's apparent float X. Spawn argument expressions preserve
right-to-left evaluation and keep computed Y on the outgoing argument stack
while X's trig/RNG call runs.

The selected source shares the actual 816/912 owner-angle-wave continuation
and the generic 817 advance exit, while 849 retains its independent advance
call. This restores all direct/virtual call counts and all 17 table dimensions
without merging semantically different entry-retirement paths. The early
800/910/920 empty-alpha guard uses the native nonpositive spelling. Local
frame offsets, remaining physical tail sharing and instruction scheduling
still differ; matching counts and size reductions are not exactness claims.

## Actions 850 and 853 phase dispatch (2026-11-06)

The native dispatches at `0x5DABD5` and `0x5DB508` sign-extend the phase and branch through cases 0, 1 and 2 using switch-shaped subtraction sequences. Replacing equivalent if/else chains with ordinary switches restores that local signed load and dispatch pattern in the focused VC8 output, preserving the handled and default phases. The complete candidate remains nonexact (43921-byte section tail, first mismatch +37); no exact credit is claimed.

## MI typed-view rewrite and near-exact reduction (2026-11-30)

Rewriting `UdongeObjectUpdate.hpp`/`.cpp` onto checked MI typed members (`UdongeLifetimeBase` at `+0x330`, `UdongeAttackBase` at `+0x000`, `UdongeUpdateOwnerView`, `UdongeUpdateMotionView`), removing synthetic alias locals and `goto` joins, restoring `float count` in `case 812`, hoisting the shared `int count;` loop counter (which snapped all 6 `scale_x_11c += field_374` `FADD` sites in `801`/`810`/`900`), and fixing branch polarities and trig evaluation orders reduced the diff from 660 hunks (`+382 B`) to 12 hunks (`-24 B`; callable 42,664 vs 42,688 B, full section 43,513 vs 43,537 B):

- All 58 LEA packet-array stack slots and `sub esp, 0x2f0` match standalone VC8 SP1 `/O2` with zero `0xf0 -> 0xf8` sites.
- 31 of 32 cases have zero real instruction diffs (remaining 10 hunks outside `802`/`821` are loop-alignment NOPs and remap-table offsets caused by the `-24 B` shift).
- Sole remaining instruction diff: in `case 802` at `0x005D6114` (`cmp cx, 0x19c; jne 0x5d615a`), VC8 SP1 (and RTM, and `/GL /LTCG`) hoists `mov ecx, esi` before `jne` because `0x5d615a` (`select_sequence(2); return;`) has a single predecessor; removing `mov ecx, esi` from `0x5d615a` makes it identical to `case 821`'s `select_sequence(2); return;` (`0x005D8F56`), triggering a `-22 B` tail-merge from `821` into `802`. Still nonexact; no exact credit is claimed.

## Exact head-merge trace and complete payload contract (2026-12-02)

The remaining receiver move is introduced by `FgTryHeadMerge`, not the final
scheduler. Read-only hardware watchpoints on the two receiver-move tuples
capture their removal and insertion at C2 PCs `0x10B2ED57` / `0x10B2ED6A`
(true branch) and `0x10B2EDFB` / `0x10B2EE0A` (false branch). Both moves still
exist separately on entry to `dop2_FinalFlowOpts`. The pinned VC8 SP1 C2 and
public-symbol provenance are recorded in
[the BGM investigation](BGM_PLAYBACK_WORKER_2026_10_31.md); reproduce this
bounded trace with `scripts/repo-python build/udonge-call-work/watch-trace.py`
and inspect `watch.gdb` / `watch-trace.txt` in that directory.

`FgOnePathToLabel` at `0x10B29C50` first requires the label reference count
to be 1, then checks the preceding branch. A control that sends the existing 802 and 821
`select_sequence(2)` paths to one post-switch exit stops the 802 hoist, but
places their shared body beside 821. It remains 20 bytes short and is not
retained. Flattening the sequence guards instead creates extra loads and
branches (28 bytes longer than the target). Neither control recovers the native two physical
selection blocks. The next useful control must explain their incoming edges
at the head-merge stage, rather than changing the late scheduler.

Using an `int` sequence parameter, the existing `CharacterObjectRuntime`
receiver for `advance_six(0)`, or a checked common AttackObject base for the
fighter and spawned object leaves the instruction residual unchanged. These
private controls were discarded. The selected source remains unchanged:
42,664 callable bytes versus 42,688, with all 58 packet homes recovered.

The unit now pins the complete 43,537-byte target payload, including all 17
destination tables, both index maps (199 and 17 bytes), and the one-byte table
alignment. `build/udonge-call-work/full-contract.json` is the fresh complete
strict comparison: it still fails at `+37` because of the shifted layout. The
payload contract does not change authored byte ownership or exact credit.


## Coordinate-copy visibility control, 2026-12-02

The target's case-802 position copy at `0x5D6116..0x5D612C` uses two separate
`FLD DWORD` / `FSTP DWORD` pairs, with the receiver move between the copies.
A narrow, offset-checked two-component position view and componentwise copy
assignment preserve this float-copy operation. Ordinary inline visibility
outlines the new operator; its unbound call blocks canonical comparison and
is not assigned a match score. Explicit inlining of that real copy operation
completes the comparison but leaves the entire emitted payload byte-identical
to the baseline: **43,513 candidate bytes versus 43,537 target bytes**.

Complete relocation replay, including all emitted switch bytes, gives both
candidates hash
`632f1db4d663fd06656622013878b2c8398a5517549e4e30260efe2fc5d2b613`;
target hash is
`08cad8c18fa386a4775237e631d62dcabb7d989e55472c3b652a7cfd34365b71`.
The source remains 24 bytes short and the case-802 head merge remains. No
position-view type or operator is retained. Fresh receipts are
`build/udonge-call-work/current-baseline.json`,
`position-copy-comparison.json` and `position-copy-full-payload.json`.

## One head-merge decision separates the source from the target (2026-12-03)

With the case-802 head merge suppressed inside c2, the current source emits
the **complete 43,537-byte target payload**: 42,688 callable bytes, all 17
tables, 158 entries and 216 index bytes. Its canonical payload SHA-256 is the
target's `08cad8c1...`. Suppression is a gdb-only diagnostic: at
`FgTryHeadMerge` (`0x10B2EB00`) the breakpoint returns 0 for the branch whose
compare is `cmp cx, 0x19c`. It is not a source or build setting, so this is not
an exact match. The remaining task is to find the source property that makes
the original compiler decline that one merge.

Three natural source changes were needed. `casediff` normalizes branch targets
to `<L>`, which hid them; an exact-operand diff of the suppressed object found
them:

- Case 817 and the matching 920 phase test `byte_184`, `time_counter_144` and
  the owner's 525..528 range in **one** condition. The target sends three
  tests to the remote retire host `0x5D4FB2` and keeps the inline retire for
  the fall-through test. Two separate `if` blocks used two different hosts.
- In case 849, phase 7 **falls through into `default:`**. The default then
  joins 849's own frame exit at `0x5DAAEE`. As a separate block it merged with
  case 817's exit, which comes earlier on the exit label's reference list.
- In case 815 phase 3, `if (related_34c) { if (seq == 2) retire...; } else
  retire...;`. This places the two retire branches on different hosts,
  `0x5D48C5` and `0x5D4CD5`.

`coff_switch_payload.py` now accepts two target-observed flag-preserving
guard instructions: `mov ebp, 1` (817) and `lea ecx, [edi-4]` (920).

### Why the original declines the 802 merge

`FgTryHeadMerge` runs only in final flow opts (mode 2). It builds a
dependence DAG over at most 30 tuples for each successor and hoists matching
head nodes. In our build, the 802 merge happens in the first of four passes:
both successor DAGs contain `mov ecx, esi` as a head node. The target binary
fits the gate rules everywhere else. Across Udonge, Youmu, Alice and all
exact Object roots, 802 is the only Udonge branch that looks eligible but was
not merged. The exact SuikaObject 854 precedent is explained by
`FgCodeMotion`'s post-loop tail duplication: its arms only jumped to the
shared call during head merge.

These source rewrites of the 412 test are byte-identical and keep the hoist:
an inverted test, a single-case switch, `break` instead of `return`, a local
owner pointer, `else if` chains, and `advance_six(0)` after the `if/else`. The
next lead is a loop-time layout that the post-loop passes (`FgCodeMotion`
phases 1 and 2, `FgCoalesceLabels`, final dead-code removal) normalize away.

Further controls on the current source also keep the hoist. A real
`/GL` compile linked with `/LTCG` still merges at 802. Moving the `x_ec` store
through a computed `char *` pointer does not force an `owner_348` reload,
because VC8 folds the address back to `esi+0xEC`. A different c2 build is
unlikely: the exact YukariObject root hoists `mov ecx, esi` past
`cmp word ptr [ecx+0x140], 6` through the same compare-retry path.

The open lead is pass order. `MscClean` (`0x10B9F040`) runs in
`dop2_PreEncode`, after final flow opts and before scheduling. A redundant
ECX-touching instruction that existed in a successor block at head-merge time
would therefore leave no trace in the final bytes. In the target, `mov ecx, esi`
sits between the x and y copies, which is consistent with such a dependence.
In our build, `MscClean` deletes nothing in cases 800..802. It only rewrites
three `mov reg, imm` constants as `lea`, for example 802's `lea edi, [ebx+0x4f]`.
Pursuing this lead requires a source form that actually leaves a redundant
instruction at head-merge time.

A broader sweep also keeps the hoist. It covered `do/while(0)` and `for(;;)`
wrappers, a `__forceinline` follow or select helper, unreferenced `goto`
labels, an in-body `#pragma warning`, local temporaries for the copy, the
shared `count` loop variable, and `/Ox`, `/Ob1`, `/Gy`, `/Og`, `/GS`, `/Oi-`,
`/GR-`, `/EHs` and `/Z7`. `/Z7 /O2` never creates block-scope pragmas
(`OPBLKSTART`). Cross-case `goto` sharing between 802 and 821 does block the
merge and leaves 802's 412 block exactly as in the target. However, register
allocation then puts `mov ecx, esi` in the shared block, and the block is
placed with 821. The target has no second copy of 802's select block, so
neither a shared block nor a late tail duplicate explains it.

The gdb tracers and the exact-operand diff are in
`build/udonge-headmerge-work/`: `hm.gdb`, `veto.gdb`, `ctm.gdb`, `dump.gdb`,
`exactdiff.py` and `strict.py`.

### What `FgTryHeadMerge` checks (2026-12-03)

Reading `FgTryHeadMerge` (`0x10B2EB00`) narrows where the original's refusal can
come from. After `FgOnePathToLabel`, it builds a dependence DAG for each
successor and pairs head nodes with `FgMdInstrsMatch` (`0x10B29E90`). If the
tuple before the branch is the flag setter, it first tries to hoist matches
above the compare. A match that interferes with the compare (802's
`mov ecx, esi` against `cmp cx, 0x19c`) is skipped, and the function retries
with the insertion point between the compare and the `jcc`. That retry is where
our build merges.

`FgMdInstrsMatch` requires equal opcodes, equal operand-size bits
(`[t+0xA] & 0xFFF`), equivalent source and destination leaf lists and, when
`_FCantMergeStackRef` is set, no stack references. It also rejects a pair of
register-destination `mov`s whose flag bytes differ in bit `0x04`. In our build
both 802 heads (`mov ecx, esi` in the 412 block and in the `select_sequence(2)`
block) carry flags `0x01`.

That bit is not the answer: at the first final-mode head merge, none of the
11,986 tuples of the Udonge function has it set (`flag4.gdb`).

The remaining ways for the original to refuse come from the two gates before
the DAG. `FgOnePathToLabel` (`0x10B29C50`) needs exactly one reference to the
`select_sequence(2)` label and an unconditional transfer immediately before
it that does not target the label. `FgDagFindEndTuple` (`0x10B31C30`) scans at
most 30 tuples from each successor's start and stops at a label (kind `0x1B`),
a pragma (kind `0x17`, except opcode `0x300`) or kind `0x19`/`0x1A`. If either
successor region is empty, the merge is abandoned. So, at the original's head
merge, the select label had a second reference, or a fall-through into it, or
a label or pragma sat directly after the `jne` at the start of the 412 body.
Any of these must have disappeared before final code. Unreferenced `goto`
labels, block pragmas and `/Z7` were already ruled out above.

Within each final flow-opt pass, all head merges run before the common tail
merges. The target's case-821 `select_sequence(2)` block has no
`mov ecx, esi` (ECX already holds `this` there). Before the head merge, 802's
block still has that move, so an earlier tail merge with 821 cannot be what
blocks the head merge.
`order.gdb` in the same directory prints the per-pass order.

## Exact with one transitional construct (2026-12-03)

The root is now exact: all 42,688 callable bytes and all 43,537 switch-payload
bytes (17 tables, two remaps) match, via
`scripts/repo-python scripts/build.py --unit exact-first-udonge-object-update --compare --json`.

The 802 head merge is blocked by a **transitional** construct, not a claim
about the original source. Case 802's `select_sequence(2)` branch now starts
with `_ReadWriteBarrier();` (from `<intrin.h>`, declared with
`#pragma intrinsic`). The barrier emits no code. In `FgTryHeadMerge` it shows up
as an `OPHARDINTRIN` tuple that every later instruction in that successor
depends on, so it is the successor's only DAG head (`hm.gdb`: D2 is
`[OPHARDINTRIN]`). No head matches `mov ecx, esi` on the 412 side, the merge
returns 0 in every final pass, and the result is the same as the earlier gdb
suppression.

Controls that did not work:

- A barrier at the start of the 412 body: 16 bytes short.
- Two identical `select_sequence(2); return;` blocks behind a dead
  `sequence_index_13e < 150` compare. The DAG ignores control dependence, so
  `mov ecx, esi` stays a head, and the compare survives as `cmp dx, 0x96`.
- `goto` to the next statement in either successor, and unreachable `goto`s
  to the select label: all removed before final flow opts.
- Cross-case sharing of the select block with 821 in either direction: the
  shared block is placed with 821 (20 bytes short).

The original construct that made the compiler decline this merge is still
unknown. Replacing the barrier with it is the remaining source question.
