# Scenario command interpreter 00458440

## Reuse the storage-pointer local in both continuation checks

Assign `text.data()` back to `bytes` in the upper check, after the lower
check has passed. VC8 still reads the storage pointer at both checks; it
now gives the reloaded upper pointer the same symbol as the initial data
pointer instead of a fresh temporary. In the two continuation expansions,
`OptLeftWeightTree` now puts length first: length/data weights are
`0x1DE60/0x1DCE0` and `0x1DFA0/0x1DEE0`. Previously the fresh data
operands weighed `0x1E740` and `0x1F880`. The checks at `0x00458F4F` and
`0x00458F8B` therefore add into ESI and EDX, respectively. Changing only
one expansion fixes only its addition. The traced object repeats the
complete ordinary payload; see `build/scenario-command-work/cont19-{selected,exact}.suffix-sort.txt`.

The clean SP1 COFF build matches all **6,121 callable bytes** and the full
**6,216-byte** payload, including the alignment and 23 switch words. All
280 relocations and 230 ordered calls agree. The nine unwind actions and
handler occupy 142 bytes; FuncInfo and the unwind map occupy another 108.
These match separately and do not increase the authored-byte count.
The eight INT3 bytes after the table are outside this unit; their placement
is still part of eventual executable integration.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python scripts/audit-scenario-command-eh.py
```

## Earlier: save the wait arm's end iterator before retreating

Name the wait arm's SDK `end()` before subtracting one from its other
iterator. This restores the upper-bound sum at `0x00458EB8` without changing
either exact pop. Capturing the wait length instead fixes the sum but changes
the base/index order of the preceding LEA at `0x00458E9B`.

At that checkpoint the payload had **four differences in 6,216 bytes**, all in the
continuation's upper-bound `ADD` and `CMP` operands at `0x00458F4F` and
`0x00458F8B`. Naming both continuation iterators, using the SDK for the
unchanged end, or taking the converted length by value leaves the four
bytes unchanged. See `build/scenario-next/cont18-wait-end-coverage.json`,
`cont18-match-wait-seeds.log`, and `cont18-remaining-sums.log`. All switch
destinations, relocations, calls, and 250 EH bytes still agree.

## Match both deque pops by returning from the result arm

Commit the synchronized result only on a matching control word, then return
`1` once from the whole result arm. The nested equality and the local return
are both needed. Keeping the jump to the shared exit leaves the SDK's second
pop with a register-held zero; changing only the exit leaves the same problem.
With both changes, the two sites can share the ordinary checked-read and
`deque::pop_front` helper. Both defer the capacity load until after the count
check and use immediate zero stores. At `Color` exit both capacity shifts are
still uncolored, as the earlier matching pop was. The traced object repeats
the untraced payload (`build/scenario-next/cont18-pop-selected-trace.log`).

That comparison differed in **six of 6,216 bytes**. The five pop bytes
were fixed; the remaining differences were the destinations of three
upper-bound additions and their comparisons, at `0x00458EB8`, `0x00458F4F`,
and `0x00458F8B`. All 23 switch destinations, 280 relocations, and 230 ordered
calls agree. The local return renumbers COFF unwind symbols; following the
handler through FuncInfo and the nine unwind entries verifies all 250 EH
bytes and the same cleanup receivers. See `build/scenario-next/cont18-coverage.json`
and `cont18-pop-predecessors.log`. Named endpoint pairs, an extent record,
and advancing the storage pointer with `std::advance` do not improve these
three sums in the corrected pop context (`cont18-matched-pop.log`).

## Earlier: separate the compiler decisions

Before the shared SDK pop, SP1 COFF replay differed in seven of 6,216 bytes. The 23
switch destinations, all 280 relocation fields, all 230 call sites and
250 EH bytes agree (`build/scenario-next/cont17-coverage.json`).

Forcing the SDK's `pop_front`, `empty` and `size` inline, individually or
as a group, emits the same 600-difference SDK control. Giving either head
clear its own inline helper still shares zero across the result pop. At the
continuation erase, naming the two iterators in call order is byte-neutral;
keeping them in one aggregate adds two differences at `0x00458EB9` and
`0x00458EBB` without fixing either remaining site. See
`build/scenario-next/cont17-sdk-pop.log` and `cont16-suffix-range.log`.

A guarded mutator that decrements the same count local preserves EAX across
`Color`, defers the capacity load and keeps both immediate zero stores.
It is a better control for the guard than the variant that puts count in
EDX: its remaining pop differences are ECX/EDX exchanged for capacity/head
and `SUB EAX,1` instead of `ADD EAX,-1`. Both choices are already present on
exit from `Color`. The control also changes the following exit scan, so its
57 differences are worse than the selected seven. Splitting the guard from
publication or converting the count type reproduces the same control.
See `build/scenario-next/goal-pop-live-{control,trace}.log`.

At the unchanged continuation end, signed 32-bit lengths bound by reference
are byte-neutral. Value lengths and a separate in-place sum helper lose the
retreating end's correct operand order; widening the captured length changes
the payload size. These controls (`goal-continuation-types.log`) do not
justify changing either checked endpoint.

For the unchanged continuation end, reading `_Mysize` through a real SDK
member pointer instead of `size()` is byte-neutral when the converted length
is retained. Reading the upper bound from that member in *both* expansions
loses the already-correct sum at `0x00458F8B`. Replacing the upper pointer
with explicit inline/heap selection also leaves the wrong sum at
`0x00458F4F`. The useful next comparison is the operand sort before final
lowering, not another way to read string storage. Trials:
`build/scenario-next/goal-{length-storage,sso}.log`.

For the result pop, putting the advance and reset directly in the guarded
body brings back the SDK control's shared zero register, even when one or
both head clears use `memset`. Separating the lock and state methods, or
returning the popped word to the caller that discards it, also fails to
recover the register assignment. Keep the selected snapshot and trace how
the two real checked-read contexts affect coloring. Trials:
`build/scenario-next/goal-pop-{context,zero}.log`.

Passing the real input gate as the pop helper's argument is byte-neutral
with the selected snapshot. Combining peek and pop in one confirmation helper
instead grows the payload by 16 bytes. Capturing capacity only when the count
is nonzero preserves the 6,216-byte extent in the direct controls, but moves
register assignments as early as the locked peek (`0x0045897B`); changing the
snapshot's field order doesn't fix that. See `cont7-sync-owner.log`,
`cont7-guard-record.log` and `cont7-optional-capacity.log` in `build/scenario-next/`.

Using a byte pointer for the unchanged endpoint's upper bound is neutral.
Feeding that bound to an inline helper by address reference leaves its sum
wrong and also reverses the already-correct sum at `0x00458F8B`. The latter
isn't independent of the earlier expression's source shape. Moving the
multibyte marker search into a typed helper is neutral, but moving the
final-marker predicate with it reshuffles case 1. See
`build/scenario-next/cont7-{upper-base,suffix-markers}.log`.

The mutable SDK `front()` path used by `SynchronizedInputState` is another
control: inlining it preserves the result pop's discarded-read checks up
to `0x00458A52`, but the eager snapshot still hoists capacity and the
retreating continuation sum regresses. Guarding the load, or selecting
capacity and head through typed member pointers, still exchanges EAX and
EDX. The checked read's mutable/const spelling is not sufficient to recover
the mutation schedule (`build/scenario-next/continuation2-pop-frontier.log`).

## The two pop sites reach register allocation in different forms

Tracing the selected `/GS /O2 /EHsc` COFF build confirms that the result
pop's capacity load is already before the branch at `Color` entry
(`c2.dll:0x10B0CF40`). In the guarded variant the load enters `Color` on
the nonempty edge, but capacity takes EAX and the old count takes EDX.
The decremented count still takes EAX, so the native in-place `ADD EAX,-1`
cannot survive. Passing the count by writable reference or separating its
store receiver did not change that allocation.

In the earlier, exact pop, VC8 represents the capacity multiply as `shl`
on an unnamed temporary. That temporary is still uncolored on return
from `Color` (`0x10C073F3`), while the count and its decrement already
share EAX. The second SDK expansion has the same kind of shift, but its
shared zero already occupies EDX. The explicit guarded-limit controls
(`* 8u` or `<< 3`, before or after increment) return to that shared-zero
form instead of reproducing the first pop. The useful remaining question
is why `Color` assigns a register to zero only at the second SDK site.
Changing the final capacity-load schedule alone cannot fix either allocation.

The traced selected object reproduces the canonical seven-difference
payload. Replayed all 23 destinations and 250 EH bytes on the fresh formal
build. Local evidence: `build/scenario-next/active-pop-{selected,guarded,sdk}.log`,
`active-pop-scale.log`, and `active-coverage.json`. Switching only the
unchanged endpoint's reads from `data()` to `c_str()`, naming its const
owner, and spelling out the failure branch all leave the same seven bytes.

## Use the converted length for both continuation endpoints (2026-12-10)

Use the same checked-end helper for both iterators in the continuation
`erase`, and bind its length as `const unsigned long &`. On VC8 x86 that
binds a converted 32-bit temporary. The upper check for the iterator that
retreats one byte now adds into EDX at `0x00458F8B`. Calling the helper at
only one endpoint or taking the length by value leaves both sums wrong.

The complete replay drops from nine to **seven differences in 6,216 bytes**.
All 23 switch words, 280 relocation fields, 230 call sites and 250 EH bytes
agree. The unchanged endpoint's sum at `0x00458F4F` and the result pop's
capacity load at `0x00458A57` remain. The converted snapshot did not fix
the pop's register allocation. See `build/scenario-next/converted-end-coverage-dec10.json`
and the `converted-{endpoints,pop}-dec10.log` trials.

Using converted lengths for both wait-arm endpoints instead fixes
`0x00458F4F`, but loses the other continuation sum and three wait bytes.
Giving those wait endpoints separate helpers loses both continuation sums.
Keep the wait arm unchanged. These controls are in
`build/scenario-next/{wait-seeds,split-wait-shapes}-dec10.log`.

Replaying with a fresh object confirms the same seven differences. Computing
only the unchanged endpoint's upper check as a pointer distance moves its two
mismatching bytes from `0x00458F50/52` to `0x00458F4F/50`; it does not fix the
operand order. Re-reading the length in that check is byte-neutral. In the
result pop, using the SDK `empty()` for the guard before the checked read
changes the read itself and does not fix the later capacity load. See
`build/scenario-next/{selected-coverage-12.json,continuation-limits-12.log,pop-checked-access-12.log}`.

## Keep the two pop expansions separate

The native mutation bytes are identical at the two inline pop sites, but
using one eager-snapshot implementation for both does not recover them.
It hoists the capacity load at the **first** site too (`0x00458713`), and
changes two bytes in the wait-arm endpoint sum. That control has 14
mismatches in the full 6,216-byte payload. Putting both snapshots after
the guard instead changes register allocation across the function. Keep
the SDK pop at the first site and the selected snapshot in the result path.
`build/scenario-next/shared-pop-23.log` records both comparisons.

Reading the continuation upper bound through an explicit VC8 string-storage
view reproduces the same wrong ADD/CMP operands. Computing separate sums
inside the inline/heap pointer branches changes the full body instead. The
layout view is not selected; keep the SDK accessors and pursue the operand
order without changing the small-string branch. In a fresh selected replay,
all 23 switch destinations, 280 relocations, 230 calls and 250 EH bytes still
agree; the same seven body bytes differ. See
`build/scenario-next/{string-storage-view-23.log,selected-coverage-23.json}`.

## Earlier: the guarded load also changes register allocation (2026-12-10)

The selected unit still has 9 differences across its 6,216-byte payload.
The target's two inline deque pops have identical mutation bytes, but the
second SDK expansion in our build uses EDX for zero and EBX for capacity.
That removes four bytes from the result pop and moves one switch destination.
It is not enough to reuse `pop_front` from the first site.

Keeping the count by value and reading capacity inside the guard moves the
load as intended, but colors count EDX and capacity EAX and leaves 585
differences. Predeclaring capacity, passing it by pointer, or making the
empty case a separate return all emit the same code. An in-place `--count`
gives the target's extent and EAX count again (57 differences), but swaps
ECX/EDX in the head update, uses `SUB EAX,1`, and changes the exit scan.
Keep the selected snapshot until a shape explains the coloring without
moving the load above the guard. See `build/scenario-next/{pop-guard,sdk-pop}-dec10.log`.

Capturing the continuation length by reference, in a pair assigned in data/
length order, or as a pointer-sized signed integer leaves both sums
unchanged. Binding the unchanged `end()` before the call is byte-neutral
too. Direct SDK increment and list traversal in the preamble left the same
nine differences. Look for a real expansion that changes symbol numbering
without changing stack packing.

The [UDP probe worker's inline scope](NETWORK_UDP_PROBE_WORKER_2026_10_16.md)
closed a similar operand sort, but wrapping Scenario's complete continuation
or result tail leaves all nine bytes unchanged, whether the helper takes a
reference, a pointer or a reference converted to a local pointer. Giving
both continuation endpoints the same explicit-check helper is byte-neutral
if it retains the captured length. The native iterator constructor reloads
it and loses the matching LEA at `0x00458F6C`. See
`build/scenario-next/{operation-scopes,endpoint-shapes}-dec10.log`.

## TU context and LTCG do not renumber the continuation (2026-12-09)

Compiling other Scenario sources before the interpreter in one TU leaves the
9 differences unchanged. Tried: `ScenarioRender`, `ScenarioCharacterInstall`,
`ScenarioRenderEntryFade`, `ScenarioListFadeUpdate`, `ScenarioLabelSelection`,
`ScenarioEventParser`, `ScenarioAdvance`, `ScenarioEventNameResolver`,
`ScenarioStringDispatch`, `ScenarioTextEntryLifetime` and
`ScenarioDataLifetime`. So recycled symbol records from earlier functions do
not reach `update`'s temporaries. (`ScenarioRuntime.cpp` first changes 5,916
bytes, which is a definition change, not renumbering.) A scratch LTCG build
of the interpreter differs in 1,903 instructions, so the original was
probably an ordinary COFF compile.

## Screening renumberings with the sort tracer (2026-12-09)

`build/tools/opsort.py "?update@CScenarioData" src/battle/ScenarioCommandUpdate.cpp src/battle`
prints the continuation pair in three seconds: data temporary 0x7A7 (weight
0x1E9C0) against `length` 0x6D8 (0x1DB00). The target order needs `length`
at or above 0x74F modulo 0x800, or the temporary below 0x36C modulo 0x400.
Numbering is not linear: one extra named local at the top moves `length` to
0x6B9, five to 0xEEB and twenty to 0xF0B. Rejected natural shapes on
2026-12-09: unwrapping `scenario_text_entry` (frame changes, 3,804
differences), declaring `length` before `bytes` (57), dropping `length` (10)
and nesting the continuation erase in another inline helper (3,236). Screen
candidates with the tracer first, then build only those that reach the range.
Unwrapping `scenario_text_available` at its 11 uses does move `length` to
0x7AA, but the build then reshuffles stack homes across the function (3,819
differences): helper wrappers also steer stack packing, so a tracer hit still
needs the full comparison. The other helper unwraps leave the pair at
0x7A7/0x6D8 or lower.

Result-pop trials on 2026-12-09 (baseline 9): holding the capacity by
reference in `ScenarioDequePop` (either member order, by value or by
reference) defers the `[esi+0x44]` load past the guard as in the target, but
colors count EDX and capacity EAX and costs 579–585 differences. Reading
`deque.block_capacity_08` inside the guarded block keeps EAX for count but
loses the `ADD EAX,-1` form (85). Computing `remaining` before advancing the
head gives `LEA EDX,[EAX-1]` and shifts the block by two bytes (604). Passing
the snapshot by const reference changes nothing (9).

Moving all of case 1 into a `__forceinline` helper is byte-neutral (still
the same 9 differences) but lowers the pair's `length` weight from 0x1DB00 to
0x1BAC0 (data stays 0x1EA40), the wrong direction. Its parameter order and a
nested helper for the `state_510` restart do not move it. A
`const std::string &` alias for the command text lowers it too (0x6B5). The
sums need a shape that raises it instead.

The other route, lowering only the data temporary below 0x36C modulo 0x400,
needs about 55 fewer temporaries before the continuation. Wrapping the fade
block in an inline helper lowers it by five, but no preamble wrap is
byte-neutral: it (and an inline `@`/`\` marker helper in case 1) pushes the
function past its inlining budget, so `ScenarioEventHandle`'s constructor
becomes an out-of-line call. Wrapping the text-entry update loop or the
three `update_list` calls leaves both weights unchanged.
Marking `ScenarioEventHandle`'s members `__forceinline` makes the fade wrap
byte-neutral again (9), but then the data temporary stays at 0x7A7. Every
wrap tried moves `length` down; only unwrapping raises it. Unwrapping just the
five `scenario_text_available` uses before the continuation (any one of the
last two, or all five) changes the iterator stack homes (2,700–2,900
differences), so those wrappers are load-bearing for the frame too.

## A probe with about 270 inline parameters fixes both sums (2026-12-08)

A diagnostic-only probe confirms that the two sums depend on symbol numbering
and nothing else. It replaces the first statement, `s.field_514 = 0`, with a
`__forceinline` function that takes K `int` parameters, all passed `0`, and
returns the first one. The emitted code is unchanged apart from the sorts.

| K | Remaining differences |
| ---: | --- |
| 1, 50 | pop `0x00458A57`, sums `0x00458F4F` and `0x00458F8B` (as now) |
| 100, 150 | the same, plus `0x00458EB8` |
| 200 | pop, `0x00458EB8`, `0x00458F4F` |
| 250 | pop, `0x00458EB8` |
| **255–285** | **pop only** |
| 290–300 | pop, `0x00458E99` |
| 350–500 | pop, `0x00458E7C`, `0x00458E99` |

The numbering does not move linearly with K. K=50 leaves every traced symbol
in place, and K=100 lowers the `length` local from 0x6D7 to 0x557, probably
because `SymAlloc` reuses freed slots. At K=275 the traced pair becomes
`length` 0x5F7 against data temporary 0x828, which sorts `length` first as the
target does. No K moves the pop.

The probe is inert code and is not selected. It shows what to look for: a
natural source shape that creates a similar number of inline symbols before
the continuation, for example real SDK calls in place of the condensed
`__forceinline` helpers. The pop is a separate scheduling difference: ours
hoists the `_Mapsize` load (`mov edx,[esi+0x44]`) above the empty-check `je`.
Rewriting that `pop_front` by hand, with or without a count snapshot,
reallocates registers across the function (more than 1,000 differences).

## The continuation sums need 120–296 more named symbols (2026-12-08)

`build/scenario-next/trace_suffix_sort.py` on the selected source logs 977
`OptLeftWeightTree` sorts. Both remaining sums are two-leaf sorts over the
same pair:

- `0x00458F4F` is the SDK `end()` that `erase` evaluates first.
- `0x00458F8B` is the upper check in `scenario_checked_continuation_end`.

The leaves are a named length local (symbol 0x6D7) and a compiler data
temporary (type 3, symbol 0x7A7). `OptHashNode` weighs a type-3 temporary as
`(symbol << 6) & 0xFFFF` (0xE9C0) and a named local as
`((symbol ^ symbol >> 16) & 0x7FF) << 5` (0xDAE0). Data therefore sorts
first. The target needs length first.

Modeling every logged sort shows which renumberings flip exactly these two
sorts and no other:

- Moving only the data temporary works when its number modulo 0x400 falls
  below 0x36B.
- Any uniform shift of temporaries fails. So does any uniform shift of all
  symbols.
- Shifting every **named** symbol at or after any point from 0x3 to 0x6D7
  by 120–296 works. That is the simplest consistent explanation: the
  original function declares 120–296 more named symbols before the
  continuation, such as more locals or more inline-expanded helper
  parameters. Other named and temporary leaves never straddle a weight
  boundary in that window.

Code-neutral probes do not measure this cleanly. Discarded `size()` calls add
nothing. Dead named locals add their own sorts and move other leaves:
10 locals give 11 differences and 150 give 388. The pop at `0x00458A57` is a
coloring tie that may follow the same renumbering. Look for a less condensed
source shape with that many extra named symbols, not a local tweak.

## Snapshot the result deque's count and capacity

Pass the count and block capacity together after the checked read, and stage
the result word before getting its queue receiver. Together these changes
restore EDX for capacity, ECX for the advanced head, `ADD EAX,-1`, and both
operands of the queued word. The earlier staged-word variant rotated the
exit-scan registers; with this snapshot the scan matches again.

Naming the remaining count separately from the snapshot leaves the pop
instructions unchanged and restores the wait suffix's upper sum. The
complete replay drops from 14 to **9 differences in 6,216 bytes**. Five
come from VC8 hoisting the capacity load before the zero-count branch at
`0x00458A57`; moving the snapshot into the guarded block loses the native
mutation schedule. The other four are the two continuation upper sums.
All 23 switch destinations, 250 EH bytes and 230 ordered calls match.
See `build/scenario-next/result-remaining-coverage.json`.

The read-only VC8 SP1 trace locates the wait improvement before late
assignment: the unchanged endpoint's upper sum arrives at
`RegSimpleAssignBody` with EDX (length) as its base instead of EAX (data).
The pass assigns the result to that base, and final lowering emits the
matching ADD/CMP. Both traced objects reproduce the untraced payload hashes.
Follow the base/index ordering before that pass for the two continuation
sums. See `build/scenario-command-work/result-{snapshot-11,remaining-9}.sum-final-lower.txt`.

A second trace isolates the pop problem at `Color`. The selected snapshot
puts the count in EAX and capacity in EDX, but the capacity load is already
above the guard. Constructing the snapshot below the guard puts the count
in EDX and capacity in EAX. That forces `LEA EAX,[EDX-1]` and a separate
`TEST`; the next block starts two bytes early. The older scalar-count
form has the guard in place and the count in EAX, but gives capacity ECX
and the head EDX. All three traced objects reproduce their untraced
payloads. Look for a lifetime that keeps EAX for count while coloring the
post-guard capacity EDX, rather than trying to move the branch in final
scheduling. See `build/scenario-next/pop-pair-trace.txt` and the corresponding
`*.pop-pair.txt` dumps under `build/scenario-command-work/`.

A post-guard scalar load with an in-place decrement is a closer control
than the fresh snapshot: it keeps the count in EAX, the branch at
`0x00458A57`, and all 23 dispatch destinations. The final branch uses flags
from `SUB EAX,1` without a separate test, but the target uses `ADD EAX,-1`.
Capacity and head still trade registers at `Color` and the exit scan
regresses. The full comparison is 57 differences.
Spelling the decrement as addition of unsigned −1 still emits `SUB`.
Moving the scaling across the inline boundary does not recover the native
registers; passing the eager snapshot as two scalars reproduces the selected
nine-difference payload. See `build/scenario-next/{pop-storage,pop-limit-call,pop-in-place}.txt`
and the read-only
`build/scenario-command-work/pop-storage-subassign.pop-pair.txt` trace, whose
canonical payload matches the untraced control.

Capturing the `@` argument length before its data pointer leaves the
marker test bytes unchanged but switches the wait upper sum back to EAX as
its base before `RegSimpleAssignBody`. Neither continuation sum changes.
The shared raw-pointer helper still repairs the continuation's second sum
with that capture, but both forms choose EAX at the wait check, so the
capture does not cancel the wait regression. See
`build/scenario-next/marker-window-at-trace.txt`
and the two `marker-window-at*.sum-final-lower.txt` traces under
`build/scenario-command-work/`. Both reproduce the corresponding untraced
payloads with all 23 destinations in place.

VC8 SP1 `AddrModes` (`0x10C09CF0`) converts all six suffix additions to
indexed LEAs without swapping their virtual operands. The wait and
continuation controls already differ in the `OPADD` sources at the pass
entry; the joined control's repaired continuation sum is length-first
before `Lower` or register allocation. Use that earlier operand pair to
screen source changes. See `build/scenario-next/addrmodes-stages.txt` and
`build/scenario-command-work/{result-remaining-9,marker-window-at,marker-window-at-joined}.addrmodes.txt`.
Each traced object reproduces its untraced canonical payload.

The earlier swap is in `OptFuncExpr`: `OptLeftWeightTree` sorts `OPADD`
children by descending 32-bit weight, and `OptRebuildTuples` writes that
order back. For the continuation's unchanged endpoint, the selected build
sorts data (`0x1e9c0`) before length (`0x1dae0`). The joined control sorts
length (`0x1f880`) before data (`0x10040`), which recovers the native
`ADD EDX,EAX` and `CMP ESI,EDX` at `0x00458F8B`. For these compiler-local
leaves the low part of the weight is derived from the compiler symbol
number, so reversing `a + b` in C++ does not fix it. Look for a genuine
endpoint capture that gives length a different symbol without losing the
wait check, not a later register assignment change.

The read-only `*.suffix-global.txt` and `*.suffix-sort.txt` traces under
`build/scenario-command-work/` bracket the initial sort and `GlobalOptimize`.
Both traced variants replay the same 6,216-byte payloads as their untraced
builds, with 23 switch destinations and 280 relocations each. Replacing the
result pop with the same SDK call used at the earlier pop site moves one
switch destination and leaves 600 differences; sharing that helper is not
a byte-neutral change. See `build/scenario-next/pop-shared-sdk.txt`.

## Earlier: capture the continuation length after taking the string data

In case 1's continuation arm, take the data pointer, then save the length
and reuse it for the retreating endpoint's upper check. That reverses the
base and index of the endpoint `LEA` at `0x00458F6C`. Its single changed byte
now matches, leaving **14 differences in 6,216 bytes**. The wait arm, all
23 dispatch destinations, all 250 EH bytes and 230 ordered calls are
unchanged. See `build/scenario-next/continuation-coverage.json`.

Sharing the length capture with the wait arm loses its two upper-check
operands. Moving both checks into a raw-pointer helper matches the continuation's
second upper sum but still loses those two wait operands. Keep the two
checked-end paths and share only iterator attachment.

## Check the retreating endpoint against an unsigned upper address

In case 1, form the iterator that will move back one byte using the same
VC8 range checks, but compute the upper bound as an unsigned address plus
length. Attach the owner only after validation and leave the unchanged
bound as the SDK `end()`. The wait arm now adds into EDX and compares ESI
against it, fixing `0x00458EB9` and `0x00458EBB` without losing any matching
bytes. The complete payload drops from 17 to **15 differences in 6,216
bytes**. The continuation arm still has five differing operands.

Writing `size() + data()` alone did not change the indexed expression at
`Color`. In the earlier build `RegSimpleAssignBody` chose EAX for the
temporary and `LoFinalLower` turned the LEA into an ADD. The selected
source changes only the retreating endpoint's upper check. All 216 REL32
and 64 DIR32 fields, 23 switch destinations, 250 EH bytes and 230 ordered
calls stay in place. See `pi-scenario-checked-address-envelope.json` and
`pi-scenario-case1-sum-trace-run.txt` under `build/scenario-command-work/`.

On this baseline, naming the endpoint's length, binding the cursor to a
reference or moving the iterator assignments before validation leaves all
five continuation differences. Naming the upper address before the checks
changes their schedule and raises the total to 108. A postfix count guard
in the result pop restores the target capacity/head registers only with the
inline advance; it subtracts from EAX before the guard, tests the old count
in ECX and needs a second test after advancing the head. The total rises to
78 while the unlock and dispatch stay in place. Keep the decrement after
head advance. See `pi-scenario-checked-address-cursor.txt` and
`pi-scenario-pop-postcheck.txt` under `build/scenario-command-work/`.

## The result-word register shift reaches case 1

On the 15-difference baseline, staging the result word repairs `0x00458AB7`
and `0x00458ABC` but introduces 45 new differences: 14 in the exit scan and
text-wait setup, the rest in case 1. All 23 switch destinations stay put.
Naming the countdown value at `0x00458AD5`, binding it by reference, and
using a local predecrement all produce the same 58-difference payload.
The countdown is not a useful place to recover the late scratch allocation
lost when the word is staged. See `build/scenario-current/exit.txt`.

Using the unsigned upper-address helper for both continuation endpoints
is byte-neutral. Taking the string data before adding the length as an
integer also leaves all five endpoint differences; evaluating the length
first moves the erase arm. Keep the original ordering and trace the
late allocation around the checked sums rather than changing the
arithmetic again. See `build/scenario-current/{ends,cursor}.txt`.

## Keep the `BLACK` comparison inline and `Start` outlined

The `compare(const char *)` overload expands at `BLACK` to the target's
four-argument call, with the name length loaded and pushed through ECX.
Inlining the same overload at `Start` adds nine bytes before case 16 and
moves four switch destinations. Bind the C-string overload as a const member
pointer in the `Start` arm: VC8 resolves it to the original direct SDK call
without inlining it or emitting a pointer load.

Only `0x004597A5` and `0x004597B1` changed; both now match. The full 6,216-byte
payload fell to **17 differences**, with all 23 switch destinations, 250 EH bytes
and 230 ordered call sites preserved. See `pi-scenario-black-overload-proof.json`
and `pi-scenario-black-overload-formal.json` under `build/scenario-command-work/`.

## Keep the narrow caller declaration for queue publication

The exact queue provider at `0x0042B270` consumes a DWORD slot and clears its
upper half before passing it by address. That does not recover the caller's
source type. Declaring `queue_control_word(unsigned int)` in the two callers
moves the Scenario payload to 6,232 bytes and displaces all 23 switch entries,
even with the explicit 16-bit cast left in place. The exact collector at
`0x0042B460` also loses its narrow mask/merge sequence. Restoring the existing
declaration gives 17 differences in Scenario and 224/224 in the collector.
See `pi-scenario-packed-dword*.json` and
`pi-scenario-width-control-restored-*.json` under `build/scenario-command-work/`.

The result-pop control using the exact provider's front-read and publication
logic still generates the 96-byte SDK mutation when the output is unused.
Keeping or returning that dead output does not change the mutation. Passing
capacity by value into an inline mutator that owns the nonempty test restores
EDX capacity and ECX head, but reads capacity before that branch. Passing a
reference instead restores the selected payload, including the exchanged
registers. The selected build and the by-value mutator already carry the
register-count `SUB` into VC8 SP1 C2's `Color`. Decrementing the member directly
emits `ADD [ESI+0x4C],-1`,
retains zero in EDX, and moves the unlock call four bytes earlier. To recover
the native `ADD EAX,-1`, look for value flow before coloring rather than
another signed type or an equivalent subtraction spelling. The inline
mutation with `count >= 1u` and a named remaining count does recover both
registers and `ADD EAX,-1`. Its `CMP EAX,1; JB` instead of `TEST EAX,EAX; JE`
moves unlock one byte late. Using `count != 0` with that same mutation
reuses an EDX zero for both head stores and moves unlock four bytes early.
See `pi-scenario-pop-guard-flags.txt`, `pi-scenario-pop-guard-color-run.txt`
and `pi-scenario-pop-field-owner.txt` under `build/scenario-command-work/`.

On the 17-difference baseline, reversing the advance helper's arguments or
passing capacity by const `unsigned long &` is byte-neutral, including
when the decremented count is named before publication. Using an independent
`count - 1u` result instead changes allocation before the checked read and
moves case 1 two bytes early. Rewriting the inner arithmetic alone has not
preserved the 100-byte window while recovering its register and decrement
encodings. Mutable references to the count or head also leave the complete
payload unchanged. Early unlock on either empty check is also byte-neutral.
Passing the already scaled limit rather than raw capacity changes the code
before the checked read and shifts case 1; keep the capacity multiplication
inside the advance helper. See `pi-scenario-pop-scalar-joint.txt`,
`pi-scenario-pop-lvalue-refs.txt` and `pi-scenario-pop-ownership-paths.txt`
under `build/scenario-command-work/`.

The checked front read is not the source of the eight tail differences:
with forced SDK inlining, mutable or const `front()` reproduces the selected
payload byte for byte. Moving the head update into a member of `ShortDeque8`
instead shifts the checked-read path and case 1. Keep the current count
lifetime and compare from the checked read through dispatch when changing
it. On the selected build, sourcing the count from SDK `size()` or changing
its 32-bit scalar type leaves the payload identical. Passing capacity by
value as the SDK's `size_type` is also neutral; passing it by const reference
moves the checked-read path and case 1. See
`pi-scenario-result-pop-checked-read.txt`, `pi-scenario-pop-deque-owner.txt`,
`pi-scenario-pop-value-flow.txt` and `pi-scenario-pop-counter-types.txt`
under `build/scenario-command-work/`.

Staging the word in the first scan and the result phase, but not the text
wait, restores the native EAX load and push at `0x00458AB5`. This variant
has 29 differences: it trades the two queue operands for fourteen changed
operands between `0x00458AF6` and `0x00458BFE`. The case 1 checked ends
stay unchanged. Naming the exit-scan receiver or rewriting the scan as a
`for` loop keeps those fourteen changes; giving the scan its own iterator
affects earlier code as well. A const member pointer to the queue method
leaves the selected 17-difference payload unchanged. Reusing one WORD
local across the three publication sites reproduces those same outcomes
according to which reads are staged; sharing that local with the text
wait's peek/pop output also changes the frame. Moving the queue receiver
lookup into an inline publisher is neutral with a direct narrow argument;
passing the full state into that publisher and converting there changes
case 1. The first downstream difference after recovering the EAX load is
at `0x00458AF6`, where the exit scan uses EDX rather than EAX for the tree
head load. Keep staging in the first scan and text wait. See
`pi-scenario-phase-exit.txt`, `pi-scenario-result-providers.txt`,
`pi-scenario-shared-publication-word.txt` and `pi-scenario-queue-call-boundary.txt`
under `build/scenario-command-work/`.

The exit-scan registers are still unassigned after `Color`. VC8 SP1's
`RegSimpleAssignBody` (`0x10BDA210`) chooses them using `_NextIntPos`.
In the selected build, the result-word push needs a late EDX temporary
and advances that cursor from 2 to 0. Staging the word assigns it EAX during
`Color`, so the late pass starts the exit scan at 2 instead. This accounts
for the cyclic register substitutions through the scan and wait arguments.
Moving the exit block, changing its iterator view, or staging the earlier
peek leaves the shift in place. Follow late temporary allocation in the
preceding result phase rather than changing the scan's source spelling.
The traced objects reproduce the untraced payloads. See
`pi-scenario-exit-{color,simple,rotation}-*.txt` and
`pi-scenario-{exit-block-layout,queue-scratch-flow,stage-peek-flow}.txt`
under `build/scenario-command-work/`.

## Stage the queued word in the text wait

Read the 16-bit control word before getting the queue receiver in the text
wait. This matches the EAX load/push at `0x00458C2A` and also restores four
register operands in case 1's reset setup. The complete payload drops from
25 to **19 differences** without changing dispatch or the 250 matching EH
bytes. Staging the result-phase word also matches both queue arguments, but
changes the checked-end register allocation and regresses the whole body.
See `pi-scenario-queued-word-formal.json` and
`pi-scenario-remnant-setup.txt` under `build/scenario-command-work/`.

The first and second native pop mutation tails have identical instructions
apart from their addresses. Reusing the first pop's SDK operation in the
second restores `ADD EAX,-1`, but VC8 keeps zero in EDX across the two head
stores, uses EBX for capacity, and compares the count to EDX instead of using
ADD's flags. The window shrinks from 100 bytes to 96. Keep the selected
100-byte form and investigate why the second expansion can reuse that zero
register. The read-only C2 trace shows both SDK expansions sharing a virtual
zero before coloring. After coloring, the first expansion uses immediates,
while the second reserves EDX for that zero. Inlining the second call directly
into `update()` does not change that allocation. Giving the first pop the
manual tail and keeping the SDK in the second leaves the second window
byte-identical to the two-SDK control, so removing the first SDK expansion
alone does not fix the second. See `pi-scenario-pop-both-ownership.txt`.
The RTM and SP1 `/Ob1` controls generate the same relocated payload as the
selected build. The mixed LTCG control keeps the same pop differences and
changes the frame to `0x290`.
See `PiScenarioResultFlow-pop-shared-sdk-pop-color.txt`,
`pi-scenario-next.txt` and `pi-scenario-current-linked-envelope.json` under
`build/scenario-command-work/`.

## Inline the SDK operations at the two erase calls

Use `display.erase(display.end() - 1, display.end())` directly in both
marker arms. Make the VC8 SDK's mutable `end()` and iterator `operator-`
inline at those calls, and test `@` before `\` with separate byte flags.
The first checked end now supplies the unchanged bound; the second supplies
the iterator copied and advanced just before erase. Forcing `end()` alone
leaves the subtraction outlined. Replacing it with `-=` inlines both
checks but advances the operand itself rather than the SDK's copy; that
control still moves case 2.

The 6,216-byte relocated payload drops from 622 to **25 differences**.
The first 1,562 bytes, all 23 switch destinations, all 250 EH bytes and the
complete case 2 match. The remaining differences are eight bytes in the
result pop, four in the two queued-word arguments, eleven in case 1, and
two in case 8's `BLACK` comparison. The remaining case-1 differences are
register encodings; both suffix arms have the correct extent and iterator
homes. In the current baseline, moving the erase into an inline
`CScenarioData` member leaves those encodings unchanged. Giving the reset or
lookup its own map iterator instead changes the frame before case 1. Keep
the shared iterator and direct erase calls. On the 17-difference build,
fully inlining `end() + (-1)` or `(rbegin() + 1).base()` also reproduces the
entire payload. Explicit checked construction from `data()` and `size()`
with the constructor inlined adds 16 bytes for one arm or 32 for both.
See `pi-scenario-case1-{display-owner,entry-lifetimes}.txt`,
`pi-scenario-suffix-current-sdk.txt` and `pi-scenario-suffix-sdk-constructors.txt`
under `build/scenario-command-work/`. The refreshed selected replay
(`sol-scenario-source-coverage.json`) still matches all 23 switch destinations,
250 EH bytes and 230 ordered call sites; `pi-scenario-current-collector.json`
confirms 224/224 at `0x0042B460`.

## Earlier: restore the result-phase pop extent

In the result phase, keep the checked front read, reload the count, and advance
and wrap the head through an inline operation that takes capacity by value.
Decrement the mutable count, publish it, and clear the head if it reaches zero.
This is the SDK's pop for this eight-short block layout, but the separate
capacity and count lifetimes recover the native 100-byte span. Both head clears
are immediate stores, and the final branch uses the decrement's flags. Eight
bytes still differ: VC8 exchanges ECX and EDX for the capacity and head, and
emits `SUB EAX,1` instead of `ADD EAX,-1`. Writing `count += -1` is byte-neutral;
inlining the wrap expression directly loses the immediate clears again.

The complete 6,121 callable / 6,216 payload comparison drops from 1,200 to
**622 differences**. Case 1 now starts at `0x00458C86`; only case 2's switch
entry still differs (`0x00458FF6` instead of `0x00458FF3`). All 230 ordered
call sites and the 249/250 EH result are unchanged, and cases 4 and 12 still
match. The first difference is still the earlier checked head spill at
`0x00458662`. See `sol-scenario-result-pop-formal.json`,
`sol-scenario-source-coverage.json` and `sol-pop-member-operations.txt` under
`build/scenario-command-work/`.

Reapplying ordered marker tests and the copy-bound iterator after this change
matches the first 1,562 bytes, through the capacity load's opcode at
`0x00458A59`, and all 250 EH bytes. Case 1 starts at its native address, but
case 2 is still 14 bytes late: the extra seven bytes in each suffix arm do
not come from the pop. Use this control to compare the two checked `end()`
evaluations without the earlier head-spill mismatch. See
`sol-result-pop-suffix.txt` and `SolTurn36Erase-ordered+erase-both-copy-bound-first.json`.

## Earlier slot and continuation controls

Keep the inactive slot as a signed byte until passing it to
`finish_fighter_slot_setup`. Widening it at the local declaration makes VC8
load the slot for the *following* character lookup into EAX and push it
*after* loading the global receiver. With the narrow local, the lookup at
`0x00458892` instead receives the signed byte extended through ECX and pushed
before that receiver load. The entire 102-byte local slot-setup arm
`[0x00458851,0x004588B7)` now matches. Changing the width of the later lookup
local rather than the setup local does not recover this order.

The complete 6,216-byte comparison drops from 1,208 to **1,200 differences**.
Only eight bytes change, all matching their target positions; switch destinations
and the 250-byte EH comparison are unchanged.
See `sol-next-signed-slot-{formal,proof}.json` under
`build/scenario-command-work/`.

The interpreter's fighter view now extends `AnimationSequenceObjectView`
instead of repeating its 16 primary slots. The remaining slots at `+0x40`,
`+0x44`, `+0x48` and `+0x4C` come from the 15 native roster tables. Command
12 passes the character from `0x00464290` directly to the inherited wave
helper at `0x0045C030`, with no receiver adjustment. The full payload and
all 250 EH bytes are unchanged, and the wave, reset and system-command
providers still match. See `sol-turn26-primary-view-proof.json` in the same
directory.

With the narrow slot in place, the earlier ordered-marker and named-iterator
control matches the first **1,339** bytes and all nine cleanup receivers. Its
first mismatch at `0x0045897B` is a branch displacement caused by the short
second pop. This is still a separate control: it shifts the later cases and
emits 6,232 payload bytes. Adding a second layout-level nonempty test before
SDK `pop_front()` makes the lock-to-unlock span 101 rather than 96 bytes, but
inserts a third count comparison and leaves both zero stores register-based.
An extra SDK `size()` test is byte-neutral. Keep the current candidate. See
`sol-turn3-suffix-prefix.txt` and `sol-turn3-pop-scopes.txt` in the same directory.

The [COFF probe](../src/battle/ScenarioCommandUpdateContext.cpp) now exposes
only the real slot activity query, with auto-inlining disabled. The character
lookup stays external. Binding the signed slot byte before lookup in the
state scan and commands 4 and 12 recovers all 130 bytes of case 12
(`0x004594AF..0x00459531`) and preserves the exact 288-byte case 4
(`0x004592E3..0x00459403`). The target reads the wave index after the
`get_slot_character` call at `0x0045951C`. When VC8 sees that getter's body,
it moves the read and push before the call.

Only the 22 bytes in case 12 change. The full 6,216-byte envelope falls from
1,230 to **1,208 differences**; the first remains at `0x00458662`. All 23
switch words are unchanged, and 21 match. Of the 250 EH bytes, only the
outgoing-string unwind operand at `0x006BAADD` still differs. The original
slot-query unit still matches both 11-byte helpers. See `sol427-formal.json`,
`sol427-full-proof.json`, and `sol427-battle-setup.json` under
`build/scenario-command-work/`.

Hiding both queries without binding the slot bytes regresses case 4 and
leaves ten differences in case 12. The diagnostic `_ReadBarrier()` isolated
the read motion, but the current call context reaches the same bytes without
it. See `sol420-wave-provider.txt` and `sol426-slot-width.txt`.

Separating the marker exits with `break`, testing the plain-text arm first,
or sharing erase/rebuild between the marker arms did not preserve the native
switch layout. Sharing erase/rebuild merges work the target duplicates and
shortens the 6,216-byte payload to 6,032 bytes. Ordered marker tests can still
recover the ninth unwind receiver, but the tested exit shapes all shift
later cases. A fresh replay also confirms that the first pop already emits
both immediate zero stores: it differs only in the saved head and lock
receiver homes. The second pop keeps the checked head in EBX, and VC8 then
reuses EBX for capacity so it can keep zero in EDX. The same SDK mutation
therefore lowered differently at the two inlined sites. This earlier
baseline had 1,200 differences. See `build/scenario-command-work/sol-turn9-envelope.json`
and `sol-turn8-marker-arms.txt` in the same directory.

Reusing one used `unsigned short` across the second peek and pop is
byte-neutral, whether the peek returns it or writes an output reference.
Wrapping the same two lock acquisitions in an inline acknowledgement
predicate is also neutral. The 96-byte pop is not missing a live control-word
local. A range record initialized with the advanced iterator before the final
end reproduces the older ordered-marker control; initializing both checked
ends before advancing instead grows the payload and loses cleanup homes.
See `build/scenario-command-work/sol-turn10-{result-sync,suffix-range}.txt`.

## Current-provider link

This is an earlier mixed-link control, not the selected COFF probe at the top.
The camera update at `0x00426DF0` calls the same float-returning orientation
lookups as the rest of the game (`0x004063D0` and `0x00406360`). Calling those
functions by their real names replaces the two comparison-only aliases and
preserves all 948 bytes of the update, as well as the other six functions in
`gpt-web-battle-setup-state-helpers`.

The updated private `sol-next-current-ltcg.py` links against the current CSV
aggregate, the SDK equality object from the font unit, and a separate native
build of the actual `FighterPhaseContext::reset_slot_state_465040` definition
(103/103 in `sol-next-slot-reset.json`). It uses the exact setup provider and
no longer needs the older slot-setup stand-in. Ordinary LTCG leaves two
out-of-line render-list `push_back` calls that the target inlines. Forcing the
SDK operation inline, either through `push_back` or `_Insert`, gives a fully
relocatable 6,264-byte payload. The second pop is still 96 rather than 100
bytes from lock to unlock, and the seven tree-advance calls move to `ESP+0x10`
instead of `+0x14`. Keep COFF for the next source trials. See
`sol-next-current-ltcg*.txt` and `sol-next-current-ltcg-push-envelope.json`
under `build/scenario-command-work/`.

## Earlier source changes

Binding the inactive slot index before calling `finish_fighter_slot_setup`
restored the native global receiver load and argument push in the first
33 bytes of this arm. Reading the control word before
resolving the queue receiver also closes the 32-byte send path
`[0x004588B7,0x004588D7)`. The full 6,216-byte payload has 1,275 differences,
down by ten with no other bytes changed. The 23 switch entries and all
250 emitted EH bytes are unchanged; the first difference is still
`0x00458662`. See `sol188-{formal,envelope,ready-proof,slot-edges}.*`
under `build/scenario-command-work/`.

Case 6 now calls the actual stage/music provider `0x00434DE0` from
`0x0045943F`. The caller still passes `this+4` in ECX; the provider does not
read it. The 21-byte command span and the complete 40-byte provider match,
and both battle-controller setup functions remain exact. The interpreter
payload and EH are unchanged. See `sol191-stage-provider.txt` and
`sol191-envelope.json` under `build/scenario-command-work/`.

Naming the later locked peek result reduced the raw distance by shifting the
following dispatch three bytes, but inserted a non-native `MOVZX` and
reversed the comparison operands. It did not fix the four-byte deficit in
the second pop. Keep the original peek compare for that site
(`sol185-argument-homes.txt`, `sol187-ready.txt`).

The font command (case 16) now matches all 90 bytes at
`[0x0045999A,0x004599F4)`. Reading the face name before binding the config
reference puts the address calculation after the first copy argument is
pushed. The height store stays relative to the scenario receiver; the
remaining four stores use the config pointer that survives the copy.
Reading each vertical parameter before its paired horizontal zero recovers
the native load and store order. This change also recovers all 54 bytes of
the following color command (case 18), without changing its source. Rewriting
the color expression alone did not change its output. Binding the backdrop
name to a string reference for the `BLACK` comparison also restores the
native argument push order. Case 8 still differs at two register operands and
three stack operands. At that checkpoint, differences across the full payload
fell from 1,378 to 1,285; see `sol54-backdrop-formal.json` and
`sol54-backdrop-envelope.json` under `build/scenario-command-work/`.

Testing the two trailing markers with separate guarded assignments keeps
ESI on the command and EDI on the accumulated text. The append and both
multibyte searches match all 77 bytes at `0x00458DA4..0x00458DF0`. The
`@` branch still takes priority over `\`.

Of the 23 switch destinations, only commands 1 and 2 differ: `0x00458C82`
instead of `0x00458C86`, and `0x00458FF6` instead of `0x00458FF3`.
Command 2 has the same instruction sequence, but its second outgoing string
uses settled `ESP+0x1C` instead of `+0x44`. With arguments pushed, this is
`[ESP+0x6C]` in the candidate and `[ESP+0x94]` in the target. The resulting
short displacement accounts for all three bytes of the command's size deficit.
The first outgoing string instead lives at settled `+0x24` rather than `+0x1C`.

Explicit copy construction, a full-range substring copy, and a direct call
from case 2 with the SDK copy constructor inlined all reproduce the same
payload and unwind operand. Naming the slot and color fields instead
reschedules the pushes without moving either string home. The missing
long displacement depends on the enclosing frame, not on implicit versus
explicit copies (`build/scenario-command-work/sol517-outgoing-string-sources.txt`).
Computing the `@` flag first fixes the first string's home and its unwind
operand, but the second only moves to `+0x2C` and the dispatcher shifts
(`sol517-marker-flow.txt`).

A pretest `while (!s.state_50c)` replaces the guarded `do` loop. VC8 no
longer inserts the eight-byte entry jump and alignment sequence, and still
emits the footer load without `_ReadBarrier()`. The idle path jumps directly
into dispatch, as the target does. Keeping a barrier on the pretest would
send that path through a redundant status check. The dispatcher is now four
bytes early, not four late; the second synchronized pop is still four bytes
short before that point.

The Stand command (case 3) now has the native **620-byte span and 148-instruction
layout**. `CSprite::set_scale` restores the floating-point store and reload
before the scale write, and the inlined key accessor restores the iterator
check after the color call. The scoped Stand path inlines its final cleanup
without inlining the four concatenation temporaries. Testing the hide arm
first in case 19 moves the shared command-loop footer from the visibility
scan to the end of Stand, where it is in the target.

Comparing the corresponding Stand instructions leaves eleven differences
besides the relative calls and jumps to already identified destinations.
Ten are stack operands: width and height are at `ESP+0x2C/+0x44` instead of
`+0x28/+0x2C`, and the facing conversion uses `+0x24` instead of `+0x1C`.
Declaration order, a named float for facing, and grouping the two sprite
calls in an inline helper leave the payload unchanged. Moving the texture
outputs into the branch keeps the size but raises the local count from 11 to
49 differences. Binding a sprite reference before loading shrinks the frame
and moves the dispatch. See `sol-next-stand-and-markers.txt` and
`sol-turn22-stand-sprite.txt` in `build/scenario-command-work/`.
The last difference is the loop back-edge to `0x00458C58` instead of
`0x00458C5C`. Grouping the dimensions grows the frame and loses a cleanup
home. The path holder's COFF destructor matches all 38 bytes of the native
string destructor at `0x00401E00`; LTCG instead links a 34-byte private
ESI entry for cleanup state 2. Keep using COFF for the root.

In the non-network path, jumping directly to the common continuation when
`is_slot_active` succeeds restores the scan-owner reload at `0x00458851`.
Previously, VC8 kept the owner in ESI across the call. The explicit ready
exit separates those lifetimes and restores the `RET` at `0x00458965`
(`+0x525`). Splitting the nested `if` or copying the checked iterator for
just the test did not restore the reload.

The two inlined peeks now use genuine VC8 `std::deque<short>::begin()` and
checked dereference. Explicit inline visibility for the SDK dereference keeps
both cursor checks and the second count load without `_ReadBarrier()`. The
complete relocated payload and all nine reported unwind actions are unchanged.
Using `queue.empty()` for the outer test instead merges the two count reads
in VC8 and shortens each peek. Keep the existing state-view test. With the
peeks on SDK iterators, the handwritten pop cursor only needs its two checks;
removing the unused element lookup is byte-neutral. The complete result is
also identical with the pinned VC8 RTM compiler (`sol60-pop-check-envelope.json`
and `sol60-native-peek-rtm.json`). The first difference remains the saved head
at `0x00458662` (`ESP+0x20` instead of `+0x24`); the within-block index is at
`+0x1C` instead of `+0x28`.

Both locked pops now use the SDK's checked const iterator for the discarded
read and `std::deque<short>::pop_front()` for the mutation. Bind the mutable
deque to the enclosing input state before the nonempty test, then take a
const view for `begin()`. This preserves ESI as the state base, the checked
comparisons and the two count reads. For comparison, mutable dereference
outlined a call that is absent in the target. The explicit unsigned-short
output controls emitted the same bytes as the discarded read and are not
needed here.

The complete 6,216-byte payload, all 280 relocation destinations, handler,
nine funclets, FuncInfo and unwind table are unchanged. Only the local COFF
label name for the table changed; it still resolves to `update+6124`.
That SDK change left the first difference at `0x00458662`. A later control
that explicitly copies only the first peek iterator leaves its own code
unchanged but swaps two operand bytes in the result-phase peek at
`0x004589C4` and `0x004589C7`. Passing that iterator by value or reference
through an inline dereference helper is byte-neutral.
See `sol-scenario-peek-iterator-materialization.txt` and the earlier
`sol94-selected-formal.json`, `sol94-selected-envelope.json` and
`sol94-selected-coff-lifetimes.txt` under `build/scenario-command-work/`.

The second pop's two cursor checks match all 32 bytes at
`0x00458A32..0x00458A51`, with the saved head in EBX. The next block is
still four bytes short: VC8 keeps zero in EDX and moves the capacity to EBX.
A read-only VC8 SP1 trace shows that both pop sites still compare and store
through the same zero pseudos at `Color` entry (`c2.dll` `0x10B0CF40`). On
return from `Color` (`0x10C073F3`), the first pop already uses immediate-zero
stores; the second has `mov edx, 0` and reuses EDX for both stores. Final
lowering (`0x10C076C6`) changes that `mov` to `xor`, but the allocation choice
is earlier. The traced object reproduces the current complete COFF payload
byte for byte. See `sol55-trace.py`, `sol55-pop-color.gdb` and
`sol55-pop-color.txt` under `build/scenario-command-work/`. Moving the capacity
read ahead of the inner nonempty check was byte-neutral. Moving it before the
checked read changed other blocks without restoring this mutation. Earlier iterator trials rebased ESI onto the deque, but the const view of
the prebound deque removes that artifact. Investigate the allocator's choice
of zero lifetime without changing the checked reads. With the SDK
mutation selected, either a separate network continuation or a positive
agreement test reproduces the same full payload. Sharing the phase-three
call in source also leaves the pop deficit: a two-byte receiver move after
unlock merely shifts the dispatcher (`sol73-result.txt` under
`build/scenario-command-work/`). Explicitly inlining mutable `front()` or
mutable iterator dereference at the second pop alone is byte-neutral.
Using the SDK `size()` or `empty()` for its outer guard instead loses the
matched cursor prechecks (`sol125-result-pop.txt`). Moving the complete
synchronized-result path into an inline helper or snapshotting the capacity
before the inner guard leaves the deficit unchanged
(`sol189-pop-lifetimes.txt`). Binding an output word that the caller discards
and rewriting the local-input continuation also leave the whole payload
unchanged (`sol194-result-path.txt`).

At the second pop, an early unlock edge for an empty count still leaves a
zero register shared across the wrap and empty resets. Clearing the wrapped
head with `memset` instead of assignment emits the same 94-byte diagnostic
span. Testing the previous count against one moves the test before the
count store and still shares the zero register. Expressing the result input
selection as a `switch` moves the local input arm ahead of the network arm
without changing the 96-byte network pop. Keep the SDK operation. See
`build/scenario-command-work/sol506-pop-count-edges.txt`.

An explicit wrap/else-if-empty update still keeps zero in EDX and capacity
in EBX. It merges the two head clears and makes the enter-to-leave span
93 bytes rather than the native 100. The full payload still has 6,216 bytes
and happens to have one fewer difference, but the pop is farther from
native. Binding the input gate by reference is byte-neutral
(`build/scenario-command-work/sol-turn12-local-shapes.txt`).

Guarding the second mutation with unsigned `count >= 1u` frees EDX for
capacity and recovers both immediate head clears. The 44 bytes from the
capacity load through unlock receiver setup match native
`[0x00458A59,0x00458A85)` one byte late: the trial uses `CMP EAX,1; JB`
instead of `TEST EAX,EAX; JE`. The full payload has 1,190 rather than 1,200
differences, but case 1 goes from four bytes early to one byte late.
Replacing the predicate with `count != 0` restores the shared zero register.
Changing the first pop's guard does not fix the second. The predecrement
underflow test also frees EDX, but moves the decrement before the wrap check
and writes the second clear from EAX. Keep the SDK pop in the candidate.
See `build/scenario-command-work/sol-turn16-pop-count-ownership.txt` and
`SolTurn16Pop-guarded-remaining.pop.txt` in the same directory.

Assigning `count ? head : 0` after the decrement keeps the native `TEST`
and the first immediate clear. From `0x00458A32` through the count store,
only the branch displacement to unlock differs. But VC8 reloads and
unconditionally stores the head at the join, so the pop takes 103 instead
of 100 bytes and shifts the dispatch. Removing the redundant write with a
conditional assignment or an early unlock brings back the selected 96-byte
span and its shared zero register. Keep the SDK mutation. See
`build/scenario-command-work/sol-scenario-control-checks.txt` and
`sol-scenario-control-conditional-proof.json`.

Testing whether the *old* count was at least two before leaving the pop
also retains `TEST EAX,EAX` and both immediate head clears. It avoids the
ternary control's redundant write, but VC8 now emits `CMP EAX,2` and
`LEA ECX,[EAX-1]` before storing the count, instead of the native
`ADD EAX,-1` and branch on its flags. This is still a 103-byte pop. Testing
the *remaining* count against one, or using a `switch` on zero, brings
back the shared zero register. The 6,232-byte old-count control matches
none of the 23 destinations; it keeps the selected 249/250 EH bytes and
all 216 call and 64 absolute relocations. Keep the SDK pop selected. See
`sol-second-pop-empty-edge.txt` and `sol-second-pop-double-guard-proof.json`
under `build/scenario-command-work/`.

Signed 16-bit equality on either locked peek emits the same payload as
unsigned equality. Widening the second peek's zero-extended result instead
adds differences without changing the mutation. Restricting the deque owner
or the individual mutation fields likewise leaves the shared-zero choice
intact. Do not revisit the peek's signedness to fix the pop; see
`sol-turn20-peek-type.txt` and `sol-turn20-pop-alias.txt`.

Direct returns on the result path reproduce the whole 6,216-byte candidate.
An inline member on the `ShortDeque8` subobject is also byte-neutral, whether
it calls the SDK pop or expresses the same count and head updates. Saving
the count locally makes the arm two bytes shorter without recovering the
native zero stores. See `sol-turn6-{result-edge,pop-member}.txt` under
`build/scenario-command-work/`.

The two pop sites enter `Color` with the same zero pseudo, but its split
ranges differ. In a read-only SP1 trace, the second pop's range still covers
both zero stores and the outer empty test when `SpillOrDefer` first sees it.
The first pop's stores initially share a different split range. By the time
`Spill` runs, the second store of that first pop has its own range;
`Spill` replaces its register operand with an immediate through
`TupReplaceSrc`. Look for a source change that separates the second pop's
empty test and stores during live-range splitting without changing the
emitted cursor checks. `sol229-zero-uses.txt` records the split ranges and
`sol223-watch-zero.txt` records the operand write. The traced and ordinary
objects have the same relocated payload hash, switch entries and unwind
receivers (`sol229-traced-envelope.json`, `sol230-envelope.json`).

The named send-word control reports one fewer unequal byte in the whole
payload, but that byte at `0x00458BF9` belongs to a displaced instruction.
Aligning the wait-path blocks at their lock calls shows the control pushes
`&word` before loading the queue receiver; native and the selected source
load the receiver first. Keep that order while closing the four-byte pop
shortfall (`SolSc429-whole-send-helper.bin` and
`SolSc488-result-exit-positive.bin` under `build/scenario-command-work/`).

The first peek's stack differences come from frame packing, not from the
checked deque operation. In the current SP1 build, both SDK `__Off` spills
share the DWORD home at settled `ESP+0x1C` with the `@` search result. In the
928-byte-prefix control, both spills instead share `ESP+0x28` with the Stand
texture width. Its continuation flag shares `ESP+0x44` with the synchronized
word, displacing the Stand height to `+0x2C`. The prologue frame size is the
same in both builds. See the read-only color graphs and relocated bodies in
`build/scenario-command-work/sol256-{base,native-prefix}-frame.{txt,json}`.
Moving the Stand outputs into the nonempty branch or into a real inline
texture setup helper leaves the peek homes unchanged; grouping the outputs
loses a cleanup home. Explicit iterator-copy controls also failed to keep
both the prefix and the dispatch layout (`sol257-marker-color.txt`,
`sol258-stand-scope.txt`). Keep the current candidate.

Exposing both outlined input peek/pop definitions reproduces the same payload
and cleanup receivers. Exposing the slot getters without restricting inlining,
or adding the setup option, input accessor or slot setup definitions the same
way, inlines calls the target keeps outlined. See
`build/scenario-command-work/sol267-real-visibility.txt`.

Making the real `ScenarioResultResource::update` and `enter_phase_three`
definitions visible is also byte-neutral: all three calls stay outlined and
the second pop still uses 96 bytes from enter to leave, versus 100 native.
Putting local input before synchronized input shifts all 23 switch entries.
Calling the actual pop provider stays outlined and loses the native cursor
checks in this path. See `build/scenario-command-work/sol275-result-owner.txt`.

Case 1 enters four bytes early, but its reset scan rejoins the target at
`0x00458CC0`. VC8 fills the gap with a short jump and three-byte LEA instead
of the target's one-byte NOP. The next 305 bytes, through both suffix searches,
match at their native addresses. Of the 1,208 unequal payload bytes, only 19
are in the 2,994 callable bytes from case 3 onward. Address the second pop's
four-byte deficit and the independent suffix tail before revisiting those
later cases. Rewriting the reset scan as a `for`, spelling out the break, or
binding the map was byte-neutral; a fresh iterator displaced the dispatch.
See `sol291-case1-scope.txt` and `SolSc488-result-exit-positive.bin` under
`build/scenario-command-work/`.

In the ordered-marker control with a named preceding iterator, moving just
the continuation flag's initialization before the second `_mbsrchr` keeps
the 1,094-byte prefix and all nine unwind receivers, but makes both suffix
arms start 12 bytes later. VC8 spills the zero before the search and emits
two separate continuation test tails instead of sharing the test. Keep the
flag initialization after both searches (`sol495-suffix-flag-initialization.txt`).

The pinned VC8 RTM compiler and headers, and separately SP1 with `/Ob1`,
produce the same relocated COFF payload as the baseline (`cbb12263…`).
Both keep the first mismatch at `0x00458662`, the same switch destinations
and the same cleanup receivers. See `sol294-{rtm,sp1-ob1}.json` in the same
build directory. The mismatch survives these compiler controls.

With the outlined slot providers, case 7 now matches 405 of 407 bytes.
The two differences at `0x004595D8` and `0x004595E1` are one slot: the SDK's
new node lives at settled `ESP+0x24` instead of `+0x1C` across `_Incsize`.
Direct `push_back` with forced SDK inline visibility emits the same bytes,
as does calling the SDK's `_Insert(end(), entry)` inline in both arms.
Naming the end iterator worsens the local comparison, and naming the render
entry changes the cleanup frame (`sol-turn6-list-insert.txt`). Sharing the
texture output locals across Stand and the backdrop commands shrinks the frame, loses a
cleanup home and moves the dispatch. A complete `{width, height, handle}`
record also changes unrelated cases when used in just one arm. Reusing the
backdrop name for the path is byte-neutral; using it for the emptiness test
adds two differences. The handle-returning `TitleResourceManager::load_texture`
overload is byte-neutral in Stand and the foreground arm, but stays out of
line in the backdrop arm, which calls the four-argument entry directly in
native code. Keep the independent lifetimes and the direct calls
(`sol-turn9-texture-arms.txt`, `sol-scenario-texture-result.txt`).
Case 8 remains 670/675: naming its sprite is byte-neutral, and an explicit
zero-handle object shortens the arm by 11 bytes instead of fixing its stack
homes. See `build/scenario-command-work/sol323-shared-lifetimes.txt`,
`sol326-list-owner.txt`, `sol331-prefix-and-case7.txt`, and
`sol296-render-handles.txt`.

COFF still emits the native **6,121 callable / 6,216 payload bytes** and
replays all 280 relocations. The frame `0x288`, saved receiver at settled
`ESP+0x38`, seven scan arguments at `+0x14`, and event and suffix iterator
homes are unchanged. All nine unwind parents and eight cleanup receivers
agree. State 1 still uses `[EBP-0x280]` instead of `[EBP-0x288]` for the first
constructed outgoing string.

Several later differences come from the same DWORD home. The native case 2
first outgoing string, Stand facing conversion, case 7 filename spill and
case 8 sprite receiver all reuse settled `ESP+0x1C`; the candidate puts those
lifetimes at `+0x24`. The case 8 filename already uses the native `+0x1C`,
so the two case 8 values can reuse one home, rather than needing independent
storage. Naming the sprite or wrapping the `BLACK` comparison preserves the
original allocation. Declaring the four-argument SDK `compare` external is
also byte-neutral; it still loads the count through EAX rather than ECX.
Naming the count after binding the string leaves the body unchanged. Taking
the count first moves the string
receiver LEA after the count push without changing EAX to ECX, worsening
case 8 from 5 to 13 differences. Binding the result resource by reference
from `update()` through case 20 leaves its `+0x20` home unchanged; binding
it before the maintenance passes instead shifts the dispatcher
(`sol508-backdrop-count.txt`). Passing a shared word by reference to both
inline peeks and the later locked peek/pop increases the payload from
6,216 to 6,264 bytes without restoring the native homes. The instruction
pairs and controls are in `sol88-render-diff.txt`, `sol88-lifetimes.txt` and
`sol88-textures.txt` under `build/scenario-command-work/`. See also
`sol-scenario-backdrop-binding.txt` for the external `compare` control.
Grouping only the
Stand width and height into a record, with the handle separate, also regresses:
either field order shortens the Stand arm by six bytes and loses a matching
switch destination and cleanup receiver. Keep the separate locals. See
`sol-scenario-stand-output.txt` in the same directory.

The separate control with explicit false flags and guarded assignments in
native order recovers **all nine** cleanup receiver encodings and both
checked-peek homes, but shifts the saved receiver from `ESP+0x38` to `+0x3C`.
The read-only stack-color trace shows the continuation flag, wait word, two
saved string ends and second outgoing string sharing `+0x2C`; the target
uses `+0x44` for the flag, word and second outgoing string. Materializing
the advanced suffix iterator first restores the receiver and keeps all nine
cleanup homes, giving a 928-byte common prefix, but emits the second checked
end after the advance rather than before it. Naming both ends before
`std::advance(last, -1)` keeps that prefix and emits the calls in native order,
but introduces iterator stores before the second check and grows the payload
by 32 bytes (`SolSc59-native-flags+advance-after-first.json`). A named
last iterator with `+= -1` reaches the same 928-byte prefix and all nine
cleanup homes but still emits a 6,248-byte payload. Naming the locked
word, deque count or result receiver does not change the selected payload
(`sol102-suffix-lifetimes.txt`, `sol102-input-lifetimes.txt`). Keep the two
direct end calls until both checked values and stack homes agree. The
928-byte prefix control also reproduces the case 2 outgoing argument block;
its three remaining differences are the REL32 displacements of the two
string assignments and the install call, all at shifted sites.
Giving the SDK's `rbegin()` inline visibility makes reverse-iterator
spellings equivalent to the direct end calls unless the adjusted iterator is
named before the erase call. With native flag order, naming
`const std::string::iterator preceding = text.end() + (-1)` retains the
928-byte common prefix and all nine cleanup homes in 6,232 payload bytes,
16 fewer than the named two-end control. The complete marker-test window
`[0x00458DF1,0x00458E43)` matches in this control, including the flag spill
at `ESP+0x44`. It still advances the iterator before evaluating the final
end, and neither dispatch nor case 2 is exact. Putting the final end first
loses the prefix and the flag home. Naming the preceding iterator in just
one arm does not retain the 1,339-byte prefix: with native marker order,
either arm moves every case from case 2 onward by exactly 16 bytes and
changes the saved receiver. Binding just one final `end()` by reference
is byte-neutral. This ties the prefix recovery to both preceding-iterator
lifetimes together (`build/scenario-command-work/sol-turn12-local-shapes.txt`).
Grouping the two checked ends in `std::pair` before advancing is not neutral:
construction and `make_pair` emit 6,264 bytes and lose two cleanup homes.
Constructing the pair from the already advanced first iterator retains nine
cleanup homes but loses the 1,339-byte prefix. See
`build/scenario-command-work/sol-turn16-suffix-pair.txt`.
Passing both checked ends through an inline erase helper also loses those
homes: the first difference returns to `0x00458491`, and case 2 drops to
129 bytes instead of 132. Naming the final end before constructing the
preceding iterator also loses that prefix with ordered flags, whether the
end is bound by value or by reference. With the selected flag order, both
forms reproduce the baseline bytes. See `sol367-checked-erase-arguments.txt`
and `sol-turn26-erase-call.txt` under `build/scenario-command-work/`.
Explicit checked-iterator construction
from `data() + size()` reproduces `end()` byte for byte. Advancing through
a by-value helper is also neutral; advancing by reference adds 16 bytes and
shifts the switch. See `sol112-*` and `sol157-suffix-checks.txt` under
`build/scenario-command-work/`.

Declaring the genuine range erase as an external template keeps both calls
but grows the frame from `0x288` to `0x290` and changes five cleanup homes.
The same visibility change for counted compare, string assignment or render
node allocation is byte-neutral. Keep range erase visible to the compiler
(`build/scenario-command-work/sol-turn14-provider-visibility.txt`).

The real outlined slot providers extend the ordered-marker control's exact
prefix to 1,094 bytes, ending at `0x00458886`. Both the named preceding
iterator and the separately checked final end bound by reference retain that
prefix and all nine cleanup receiver encodings. The reference gives the
native 132-byte case 2 with only three displaced call operands, but grows the
full payload to 6,248 bytes instead of the preceding iterator's 6,232. Both
still enter case 1 four bytes early. Keep the current unit; the useful next
comparison is the iterator materialization between the marker test and
case 2, not another provider-visibility trial. The real lock wrappers and
the synchronization state's empty test are already byte-neutral. Forcing the
real `pop_control_word` and its SDK `front()` to inline leaves the same 96-byte
second pop (100 native), including the shared zero register for both stores;
it makes the rest of the payload larger. The checked SDK `front()` alone
reproduces the active payload. In the current call context, replacing the
layout view with a real `std::deque<short>` member and testing `empty()` or
`size()` also reproduces the whole payload, including the short pop. The
container view is not responsible for the four-byte deficit. See
`sol368-real-inline-deque.txt`, `sol369-second-pop-window.txt` and
`sol431-deque-member.txt`.

The diagnostic link with the font-command change and native CSV/tree
providers also returns at `+0x525`, but chooses frame `0x290` (first difference
`+0x16`) and advances all seven scans through `ESP+0x10` instead of `+0x14`.
Use COFF for stack-lifetime trials. Earlier link evidence under
`build/scenario-command-work/`: `sol42-final-envelope.json`,
`sol42-final-stand.json` and `sol42-final-link-providers.json`. The linked
control was not selected.

## Earlier continuation and frame controls

One `keep_running` return for the active paths moves the sole `ret` from
`+0x1689` to `+0x517`, immediately after the text-state scan as in the
native layout (`+0x525`). The dispatch moves from `+0x823` to `+0x833`
(target `+0x83F`). Sharing only the returns before the command loop, or only
those in the loop, did not move the epilogue. The zero and negative return
paths remain unchanged in source. All nine linked cleanup actions, including
their parent states and relocation records, are identical to the previous
build (`build/scenario-command-work/sol-keep-running-eh-and-dispatch.json`).

Before restoring the footer reload, both builds recovered frame `0x288`
but first differed at `0x00458491`: saved receiver displacement `0x30`, not
`0x40`. The COFF section was 6,224 bytes and the linked payload was 6,240.
See `sol-keep-running-coff.json` and `ScenarioCommandUpdate.linked-compare.json`
in the same build directory.

### Case 2's string homes depend on case 1

With the `@` test evaluated before the `\` test, two signed-byte flags,
and `first = text.end(); text.erase(first += -1, text.end());` in both
suffix arms, VC8 restores both outgoing string-pointer homes in case 2:
`ESP+0x1C` and `ESP+0x44` relative to the settled frame. It also
restores the state-1 cleanup at `EBP-0x288`; all 250 EH bytes match in this
control. Returning the erase result or discarding it generates the same
code. Applying the iterator change to just one arm, or leaving the flags
in the selected order, does not reproduce the whole case.

All 132 case-2 bytes then agree after rebasing its three real call relocations
(two substring assignments and `install_character`) to `0x00458FF3`. The
control actually starts the case 30 bytes late, at `0x00459011`, and its
6,248-byte payload shifts every switch destination. Keep the selected COFF
candidate. The outgoing constructor expressions already suffice; recover the
preceding suffix layout instead of adding temporary strings to case 2.

Copying a separately bound `end()` into `first` before advancing it removes
one eight-byte iterator-owner zero store in each suffix arm. The 6,232-byte
control keeps the same rebased case and complete EH, moving case 2 only 14
bytes late (`0x00459001`). The remaining excess is seven bytes per suffix
arm: the first bounds check takes four extra bytes, and the second `end()`
and iterator materialization take three. Constructing the checked iterators
from the underlying string end pointer directly is byte-neutral. See
`sol-turn36-copy-before-case2.json` and `sol-turn36-case1-copy-compare.txt`
in `build/scenario-command-work/`.

When the ordered marker tests are kept, binding the erase endpoints by
reference, taking the adjusted reverse iterator's `base()`, and advancing
an iterator through a by-value helper all reproduce the same 6,232-byte
*last-end-first* control. All 250 EH bytes still match, but case 3 starts
11 bytes late and the prologue already differs at `0x00458491`. This is not
the copy-bound-first control above: it shares the case 2 destination but
loses that control's rebased case 2 body and matching prefix. Keep those two
controls separate and use copy-bound-first for the next bounds-check trial.
In that control, ESI retains the SSO storage address through both end checks.
The first native check instead consumes its EAX storage address in place,
avoiding the extra short jump and register copy. Passing both endpoints to
an inline advance helper still gives the inferior last-end-first result.
See `build/scenario-command-work/sol-popwork-suffix-proof.json` and
`sol-suffix-transport.txt` in the same directory.

Building the two checked endpoints from one `data() + size()` snapshot
shortens case 1, but already changes the prologue at `0x00458491` and loses
an unwind receiver match. Putting the endpoints in a range record also
changes the prologue and cleanup homes. Neither is the missing seven-byte
reduction per arm in copy-bound-first. See
`build/scenario-command-work/sol-scenario-suffix-endpoints.txt`.

Binding the display string before the append, after the marker tests, or
inside each erase arm leaves the copy-bound-first payload unchanged. Writing
out the erase arms with the SDK `end()` forced inline produces the same
6,232 bytes and all nine unwind receiver encodings. A single cached command
buffer shortens the body but changes the saved receiver in the prologue;
comparing markers against the one-past-end pointer also moves that receiver.
The excess in the suffix arms survives these changes to their enclosing
string lifetimes. See `build/scenario-command-work/sol-scenario-marker-storage.txt`.

Passing the already checked range end to an inline erase helper, either
by value or by const reference, emits the same 6,248 bytes as copying an
explicit temporary in the call. All three controls retain 250/250 EH bytes,
but differ at `0x00458491` and move every dispatch destination. Passing the
mutable iterator by reference retains the longer common prefix to
`0x0045897B`, but still puts case 2 30 bytes late. The separately compiled
SDK `end()` and range `erase` remain 90/90 and 257/257. The inline problem
is the lifetime between the two checks, not the SDK checks themselves.
In the native wait arm, the checked value spilled at `0x00458E5F` is
loaded for `erase` after the advance at `0x00458ED1`. The iterator passed to
`+= -1` instead comes from the **second** check and is stored immediately
before the advance. In the copy-bound control the first check supplies the
iterator to advance; its owner/pointer stores sit **between** the checks.
The read-only VC8 `Color` trace already shows that split, before final
instruction layout. Traced and ordinary compiles replay the same complete
payload, relocations and 250 EH bytes. Reversing the operands in
`data() + size()` does not change the control. Naming the size in its own
inline helper grows it to 6,248 bytes. See `sol-scenario-suffix-phase-case2.json` and
`SolSuffixDataSizeOrder-ordered+erase-both-copy-bound-first.color.txt`.

Use the 6,232-byte copy-bound control for comparison rather than introducing
another erase helper. See `sol-suffix-range-evaluation.txt` and
`sol-suffix-range-provider-formal.json` under `build/scenario-command-work/`.

### Verified library calls and iterator lifetimes

The small `scripts/probes/ScenarioStringOperationsOrigin.cpp` explicitly
instantiates unchanged VC8 header definitions. Canonical unit
`vc8-scenario-string-operations-origin` passes all eight callable comparisons:

| Address | Operation | Bytes |
| --- | --- | ---: |
| `4020D0` | substring assignment (both case-2 copies) | 218 |
| `408A50` | counted byte append (case-1 `<br>`) | 237 |
| `408B40` | substring append (case-1 command text) | 251 |
| `429970` | C string + string | 179 |
| `408C40` | string + C string | 186 |
| `408D00` | string + string | 165 |
| `412950` | compare with C string | 45 |
| `410360` | const-iterator `operator+=` | 89 |

The three assignment and append bodies replay six, five and five relative
calls, respectively, through all their returns. The counted append also
calls the exact substring append when the source points into the string.
The concatenations share the target's `6BDF18` handler entry. The relocation
witness covers its 27 code bytes; remote exception metadata is outside these
body comparisons. These functions already have compiler exclusions and add
no authored exact credit.

The interpreter declares external template ownership for concatenation,
C-string comparison and render-list growth. The graph supplies their real
compiled objects. This removes the three private concatenation copies and
restores the native argument/result transport. Growth is now selected from the
separately verified 160-byte native object, instead of the previous 165-byte
CIL copy. Final-PE readback agrees with that object's nonrelocation bytes.

The suffix code now calls `std::string::const_iterator::operator+=` directly
on the actual iterator's base subobject, with an external template declaration.
Both root sites reach the exact 89-byte provider in a focused link with
`ScriptFileLoading.cpp` supplied as native COFF. Keeping the CSV CIL body
visible in that link instead inlines the operator. With the native provider,
the canonical COFF and linked root bodies are unchanged by replacing the
former call view, as are all nine linked cleanup actions. See
`SolSc10-selected-direct.boundaries.json` and `SolSc10-selected-direct.linked-compare.json`
under `build/scenario-command-work/`.

The suffix operation keeps the two observed `end()` evaluations and advances
the second iterator by -1 before passing both values to genuine range erase.
The separate scan lifetimes in the older source recovered frame `0x288`, but
split the seven native advance arguments across several slots.

Input-front reads now use `ShortDeque8`'s checked layout directly. The inline
operation captures the head, preserves the constructor's inclusive and
dereference's strict range checks, then wraps the block index once and indexes
eight-short blocks. All accessed offsets are checked at compile time. This
removes the four unwanted ordinary-COFF `front()` calls. The helper takes the
enclosing synchronized input state, preserving its observed base in ESI and
accesses at `40/44/48/4C`; the extra `add esi,3C` instructions disappear.
Explicit nonempty/empty branches put the zero result after the checked read,
and all three control-word comparisons now place the global memory operand
before the register, as observed in the target. These changes remove 16 payload
bytes and three reached instructions from the
previous linked result. Pop still uses the actual deque's `pop_front` operation.

The event cleanup's public boundary restores ECX receiver transport. Its
complete ten-byte fragment matches native `426080`, including the CloseHandle
IAT relocation. This remains a shared remote EH fragment, not a new independent
function candidate. The nine cleanup parents and render-object cleanup slots
`ebp-CC` / `ebp-168` continue to agree with target.

### Earlier stack-color observations

The old candidate and the target both retain the root receiver in EBX. The saved receiver
store encodes `esp+30` in source and `esp+40` in target with two arguments
already pushed; relative to the settled frame those are `esp+28` and
`esp+38`. The target reload at `0x004592CD` confirms `esp+38`. In contrast,
the first map iterator already uses settled-frame offsets (`18/1C` in
source versus `14/18` in target), and its target end-node spill is a
**different** slot at settled `esp+40`. Source event and outgoing-string
cleanup slots remain `ebp-254` and `ebp-290` versus target `25C` and `288`.
The second/fourth concatenation slots remain swapped.

The ordinary VC8 assembly listing identifies the source's saved receiver as
`_this$GSCopy$`: this is the compiler's `/GS` parameter copy, rather than an
ordinary source spill. `ScenarioStackListing.asm` was generated with `/FAs`;
its root's complete bytes and relocation records were checked against the
current ordinary COFF object and are identical. Investigate stack packing and
real object lifetimes next; do not add a local or padding to move the copy.

The seven native tree-advance calls at `458516`, `458616`, `458B4F`, `458D13`,
`459AFA`, `459B6C` and `459C09` all receive `esp+14`. A shared source scan
iterator gives consistent reuse at `esp+10`, but frame `270` and incorrect
event/outgoing-string cleanup slots (`ebp-268` / `ebp-274`). Its 6,208-byte
payload still first differs at +22. The current local-lifetime source is
retained; reuse may reflect different original lifetimes or compiler packing.
Sharing only the four scans inside the switch also lowers the COFF frame
from `0x288` to `0x270` (`shared-switch-scans.json`). The three maintenance
iterators do not account for that 24-byte reduction. Direct-initializing just
the first iterator changes its store order but leaves the saved receiver at
`esp+0x30` at the store.

Only the first native `find` copies back into the scan iterator: `0x00458D43`
returns into settled `esp+C4`, then copies both words into `esp+14/18`.
The other three calls use their results in place (`esp+50`, `+30`, `+3C`).
Sharing the seven scans and just this first find assignment leaves the linked
frame at `0x270`. Giving the two suffix flags explicit false initializers
and guarded assignments raises it to `0x278` and puts all seven advance
receivers at the target `esp+14`, but the saved-receiver store still encodes
`esp+34`, not `esp+40`. See `SolScenario-share-all-first-find.linked-compare.json`
and `SolScenario-shape-share-all-first-find-flags.linked-compare.json`.
Neither control replaces the current source.

On the current source, splitting off the final iterator as
`const iterator last = text.end()` before `erase(text.end() - 1, last)` is
byte-neutral. Advancing the named first iterator in place emits ten extra
bytes before case 2 and moves the dispatch table by sixteen. Neither spelling
changes the flag or receiver homes; the arithmetic on the iterator is less
promising than finding which other object shared those slots in the target
(`sol71-suffix.txt` under `build/scenario-command-work/`).

Keeping the current `keep_running` join in the shared-iterator control and
hoisting Stand's three texture out-parameters above the empty-name check
puts `_this$GSCopy$` at the native settled `esp+38`, while preserving all
seven `esp+14` advances. The linked frame is still `0x278`, and the event
shares `esp+24` with the suffix iterators instead of the native `esp+48`.
The target's other suffix iterator uses `esp+58`. Separate assignments to
the real suffix iterators can restore the missing 16 frame bytes, but only
in variants that outline `std::string::end()`, a call absent from the target.
The checked inline constructor control removes that call and loses the frame
increase.

With the direct external iterator call, `erase(end() - 1, end())` retains
both native calls in the focused link and reduces the shared-iterator
control to a 6,224-byte payload. The frame and scan/receiver slots are
unchanged. All nine cleanup parents agree, and the seven Stand/render
cleanup receiver encodings now match; the event and outgoing-string
receivers still differed. This control provided the scan lifetimes for the
footer-reload trial above.

Without inline visibility for the SDK dereference, the locked peek outlined
`.front()` or the dereference in ordinary COFF. In the earlier closed CIL
graph, `*begin()` retained 216 direct relocations but emitted 6,248 bytes
(`NativeDequeBegin-compare.json`).

`vc8-scenario-text-tree-origin` now replays the actual native COFF `find`
(`0x00455A00`, 122/122) and `_Lbound` (`0x00455270`, 153/153) from the existing
probe. The linked interpreter still selects a different `find`: its local
frame is `0x18` instead of `0x10`. Declaring `find` external in the root makes
all four calls select the exact native provider, but changes the root frame,
cleanup and dispatch; that variant is not selected. The 126-byte tree advance
and 100-byte node allocation remain exact. All are compiler-owned.

The `RootCompleteRelocations` files below describe the earlier linked provider
experiment; use the COFF comparison at the top for the current interpreter.
Its evidence is under `build/scenario-command-work/`:

- `string-operations-origin-compare.json`, `current-standalone-compare.json`;
- `build-current-root.py`, `RootCompleteRelocations-commands.json`,
  `RootCompleteRelocations-compare.json` and `-eh-actions.json`;
- `current-cil-facts.json`, `current-case-shapes.txt`,
  `current-container-callee-comparisons.json` and
  `current-linked-container-bodies.json`;
- `check-current-iterator-boundary.py`, `current-linked-iterator-boundary.json`
  and `current-event-cleanup-fragment.json`;
- `ScenarioStackListing.asm` and `RootSharedAllScans-compare.json`.

```bash
scripts/repo-python scripts/build.py --unit vc8-scenario-render-node-origin --compare --json
scripts/repo-python scripts/build.py --unit vc8-scenario-string-operations-origin --compare --json
scripts/repo-python scripts/build.py --unit vc8-scenario-text-tree-origin --compare --json
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

For the focused linked comparison, the retained `sol-link-trial.py` takes a
copy of the current root as its source argument. Set
`TH105_SCENARIO_OPAQUE_CSV=1 TH105_SCENARIO_STRICT_COFF_TREE=1` to use the
native CSV and text-tree providers. The earlier linked and COFF comparisons
at that checkpoint both reported a mismatch at `+0x51` (81 bytes).
`sol-cont10-linked-boundaries.py` reads the selected bodies out of
the linked PE; it verifies both iterator calls, reports the `find` mismatch,
and checks the unchanged root EH sections.
The earlier padding correction, caller-owned render temporaries and exact
257-byte range-erase provider are unchanged.

Useful rejected controls: instantiation-level noinline attributes, earlier
placement of those attributes, inline depth and a local size preference do not
restore the two iterator calls in the transparent expression. Global `/Os`
does, but adds 31 calls and outlines constructors absent from target. Three
named stand strings alter cleanup lifetimes; a pretest command loop produces
frame `2A8`. Sharing the first two/three maintenance iterators does not close
the stack-placement difference. Removing the receiver-reference alias changes
no linked root byte. Those controls are not retained.

## Target identity and ownership

Work only from Japanese v1.06a SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The raw-PE audit is reproducible with:

```bash
scripts/repo-python scripts/audit-scenario-command-update-target.py
```

- Callable `[0x00458440,0x00459C29)`: 6,121 bytes, SHA-256
  `7062af4006e7ea7f92d8401280bfe123715b729eb1c1bf991e15b6f892de915f`.
- The dispatch at `0x00458C7F` owns 23 destinations at `0x00459C2C`.
  Three alignment bytes and 92 table bytes extend the payload to
  `[0x00458440,0x00459C88)`: 6,216 bytes, SHA-256
  `0a37b616b4d17a6d3cf2d42fa2f9f9b38540cca3005659591f0c44cc856384aa`.
- There are 1,690 reached instructions, 216 direct and 14 indirect calls.
  The three unreached instructions are internal alignment. Eight subsequent
  INT3 bytes have unresolved object/linker ownership.
- Vtable cell `0x006C2998` identifies the entry. ECX receives the owner; exits
  establish AL as `00/01/FF`, without establishing upper EAX. The source uses
  the actual `CScenarioData::update` member with a signed-byte return.

`implemented.csv` now selects the complete interpreter source. The review
covers the input, result and termination paths and all 23 command handlers.
The canonical COFF payload has the same ordered direct-call destinations,
IAT calls and register-call sites by region: 230 calls in all. The command
regions also agree on immediate field stores; the second deque pop stores its
two zeros through a register rather than immediates. See
`build/scenario-command-work/sol-scenario-source-coverage.json`.

Before the result-pop change, the 6,216-byte payload had 1,200 differences and one of the 250
EH bytes differs. The entry is not in `matches.csv`.

## Source facts to retain

The interpreter uses the shared Scenario owner and actual script, text-entry,
sprite, map, list, input and audio interfaces. All 23 command IDs and preceding
input/result/wait/termination paths remain in the source. In particular:

- `_mbsrchr`, not byte-oriented `strrchr`, performs the two suffix searches at
  `0x00458DCF` / `0x00458DEC`. Native `0x0068B4EE` is the locale-zero wrapper;
  `@` takes priority over backslash. Rebuild precedes continuation flags.
- Command 2 widens its stored slot byte with `MOVSX` before installation.
  Command 5 uses the registered `TCommand4<std::string,int,float,float>` type
  and explicitly narrows its second value to the spawn interface's 16 bits.
- Command 3 selects a record by map key but builds the Stand path from
  `ScenarioTextEntryDC::text_098`. Node `+0xC0` is the resource-directory string;
  the later active-name publication deliberately uses the key. See the
  [Stand note](SCENARIO_STAND_RESOURCE_2026_11_10.md).
- Stand and both list commands read the texture token through the loader's
  returned pointer. List commands select the destination before the call and
  look up the sprite again afterward. See the
  [texture-publication note](SCENARIO_TEXTURE_PUBLICATION_2026_11_10.md).
- Render commands fade existing entries by -5. A new entry has alpha at `0x98`,
  delta at `0x99` and two implicit trailing padding bytes, with total size
  `0x9C`. Adding an explicit two-byte array incorrectly adds a word copy to
  node allocation. `BLACK` creates the untextured 640-by-480 black sprite.

`CScenarioData::install_character @0x00456EB0` is already exact at 598 bytes in
`gpt-web-scenario-character-install`. The actual nonthrowing entry constructor
restores its initial EH state. The owned entry destructor at `0x00435F00` is
exact at 133 bytes in `gpt-web-scenario-text-entry-release`; it releases the
texture before implicit string and sprite cleanup. Both helpers are verified
in their own units.

Both suffix branches now call `CScenarioData::rebuild_text` directly. The
helper remains exact at `0x00456760` (563 callable and 110 cleanup/EH bytes)
using the real text render list and embedded font. Keeping it in the same
translation unit as `ScenarioRenderEntry9C`'s destructor preserves the native
inline cleanup. With only the destructor declaration visible, the helper
emitted 531 bytes and outlined cleanup that is inline in the target. The
interpreter's 6,216-byte payload, dispatch and all emitted EH regions are
unchanged after replay; the new calls still reach `0x00456760`. See the
`sol121-*` reports in `build/scenario-command-work/`.

The two roster paths now call the real `Fighter::reset_for_roster_45e040`
at `0x0045F640`, and command 12 calls
`AnimationSequenceObjectView::dispatch_character_wave_handle` at `0x0045C030`.
Both provider units replay exact. The full interpreter payload and the 250
bytes of emitted EH code and tables (including their 23 relocations) are
unchanged from the prior candidate. See the `sol122-*` reports in
`build/scenario-command-work/`.

The slot activation paths also use the real `g_fighter_phase_context`.
The calls at `0x004587BC` and `0x0045886D` reach the 38-byte
`FighterPhaseContext::finish_fighter_slot_setup` at `0x00465100`. First
activation sets the slot byte at `+0x34` and calls the 103-byte publisher
at `0x00465040` to rebuild the active vector at `+0x38`. Both helpers and
their directly affected units replay exact. The interpreter payload and all
250 emitted EH bytes are unchanged (`sol126-*` under
`build/scenario-command-work/`).

The interpreter's seven character lookups and two activity checks also use
`FighterPhaseContext`. The complete 11-byte getters at `0x00464290` and
`0x004642A0` read the pointer array at `+0x28` and the byte array at `+0x34`
with the same receiver and unsigned index. Both replay exact under their new
owner. The interpreter keeps the same 6,216-byte payload and 250 emitted EH
bytes; all 28 entries across the six affected exact units replayed. See
`sol158-*` under `build/scenario-command-work/`.

The two Scenario reset calls (`0x004587FA`, `0x004588A0`) take slot `+0x44`
from the Fighter's primary vtable. The calls at `0x0045891E` and `0x004593D4`
use slot `+0x4C` and publish its returned byte as the command's pending state.
Across the 15 [roster vtables](../config/roster-fighter-vtable-origin-anchors.toml),
slot `+0x44` reaches the 14 exact character resets (Remilia and Aya share one),
and slot `+0x4C` always reaches `Fighter_handle_system_command` at `0x004773A0`.
The root now names both operations and still dispatches them virtually. Its
relocated bytes and EH are unchanged. The command provider compares the full
791-byte envelope: 613 code bytes, three alignment bytes, 18 destinations and
103 index bytes. See `sol196-virtuals.txt` and the focused `sol196-*.json`
reports under `build/scenario-command-work/`.

The interpreter's outlined input calls use the native checked deque too.
`BattleInputGate::peek_front_control_word` (`0x004553C0`, 92 bytes) and
`SynchronizedInputState::pop_control_word` (`0x00428930`, 100 bytes) now
call the SDK's `std::deque<short>::front()` directly. The pop uses SDK
`pop_front()` in place of handwritten head/count updates. The 240-byte
control publisher in the same unit remains exact. In the peek, forming the
deque receiver inside the nonempty arm preserves the native ESI state base;
binding it before the guard changes the prologue of that arm. The interpreter
object, switch payload and unwind actions are unchanged. See `sol193-*.json`
under `build/scenario-command-work/`.

The checked front at `0x004321B0` replays all 71 bytes from the unmodified
VC8 header in `cross-v106a-short-deque-front`. It is compiler-owned;
`front_checked` remains a compatibility alias for other consumers.

## Continuing from this checkout

Start with the COFF diagnostic in [the handoff](RE_HANDOFF.md). For a focused
LTCG control, `build/scenario-command-work/sol-link-trial.py` substitutes the
ordered CSV objects from `build/match-units/ExactFirst_CsvFileLoading.link.json`
into the preserved `RootCompleteRelocations` recipe. The resulting link is a
separate compiler context; use `sol191-envelope.json` for the current COFF
payload. To regenerate the assembly listing, omit `/GL` from the compile
command in `RootCompleteRelocations-commands.json` and add `/FAs` and a `/Fa`
path under `build/`.

Use hash-attested raw PE analysis, or attest a fresh Factory-native IDA session
before using it. No active IDA semantic session was used for these comparisons.
Keep private analyzer and worktree state isolated.
