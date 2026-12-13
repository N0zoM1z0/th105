# Group-A/B collision traversal: restored descriptor read lifetime

46BB10 is now complete authored/source-present, not exact. This is a real
read-lifetime correction to the older unselected GeometryGroups.cpp hypothesis,
not another register-allocation spelling experiment.

## Separation order fixed; only the ESI save remains (2026-12-09)

Both predicates (`0x0046BB10` and `0x0046BCA0`) now differ in 22 bytes
instead of 44. The four separation differences are sorted by
`OptLeftWeightTree`; the two leading subtractions weigh about
`0x40*s2 + 0x20*s1` against `0x40*s1 + 0x20*s2`, where `s1`/`s2` are the
symbol numbers of the first and second box pointers. The target order needs
the second box numbered first. Symbols are numbered by first use, so declaring
`second_box` before `first_box` inside the plain-box branch fixes it; giving
`first_box` a name before the inner loop does not. Both sources now use plain
`for` loops with that order.

What remains is where the second receiver is saved: the target pushes ESI and
loads `second` before the outer count guard, VC8 does so after it. Loop form
(`for`, `while`, guarded `do`), top-level view pointers, the scope of
`second_index` (which reuses the `second` argument slot), an inline box-pair
helper and a scratch LTCG link all leave it unchanged. Using a reference
parameter for either or both receivers also gives the same 398-byte body
in each predicate (`build/goal-21/pair/reference-receivers*.log`).
A two-pointer aggregate passed across the actual member boundary also uses
`RET 8`, but changes stack homes and still saves ESI after the guard.
Declaring one counter in the outer body for both inner loops is byte-neutral.
The pair layout and counter scope do not explain the eager save.

In the closed CIL graph with the real callers, private specialization passes
the context in EBX and the second object in ESI instead of the native ECX
context and two stack arguments. Compiling the real attack-candidate resolver
in COFF keeps the group-A entry's native ABI, but gives the same 398-byte
body and 22 differences. The family-2 dispatcher remains 525/525 in that
mixed link. See `build/goal-21/pair/{shared-collision,shared-collision-coff}.log`.

Closing the other side of the graph does not change the entry either. With
all six real extent and descriptor providers, both 398-byte predicates keep
the same 22 differences, whether the providers are COFF or CIL. All six
provider bodies match in both links. A read-only C2 trace places the early
receiver read before the count comparison even before global allocation;
the narrowed 15-difference control is not a late change to the comparison.
See `build/final-review/pair-real-geometry-providers.log` and the `color-*.log`
traces under `build/final-review/pair-traversal-ownership/`.

Reading the incoming pointer through a volatile parameter before the loop
moves ESI into the entry block and recovers the native restore path. The
398-byte A predicate then differs in only 15 bytes: the save and pointer
load come before the count comparison, not after it. C2's shrink-wrap trace
places the ESI save in block 1 instead of block 2. Capturing the count
first makes VC8 materialize the condition instead of carrying the compare
flags through the load. The control is not selected. See
`build/pair-current/goal-entry-cmp-before-load.log` and
`goal-receiver-{baseline,early}-shrink.log`.

Taking the initial count by value before that pointer read splits the load
from its comparison and grows the body to 409 bytes. Passing the count to an
inline predicate or packaging it with the pointer instead reproduces the
398-byte, 15-difference control. Keep the memory comparison and look for why
the native scheduler puts the ESI save and load between it and the branch
(`build/goal-21/pair/entry-count-snapshot.log`).

`/Og-` turns off the shrink-wrap gate but also outlines the box view and
changes the function more broadly. Inlining just that view still leaves
572 bytes in each predicate. `/Ox` with and without SSE reproduces both
398-byte baselines. Keep global optimization and work on the entry load
rather than disabling the whole pass (`build/goal-21/pair/shrink-wrap-*.log`).

## DWORD arithmetic in both group predicates

Both 398-byte predicates now subtract the coarse box gaps as `unsigned`
values before testing bit 31. This preserves the native DWORD wraparound
when a signed difference is out of range. The two relocated candidates are
byte-identical to the previous builds and still have 44 differences each.
The exact resolver at `0x0046DA10` replays unchanged.

The remaining bytes are confined to the second-receiver save/restore and the
order of the coarse separation arithmetic. Naming the receiver pointers,
regrouping the horizontal and vertical separations, and using an inline
method on a box-pair view did not move either window. Copying the boxes into
snapshots changes the frame and is farther from the target. See
`build/primary-collision-work/sol-turn7-pair-shape.txt` for the bounded tests.

## Complete target and independent ownership

The complete [46BB10,46BC9E) body has 398 bytes, all 112 instructions reachable,
and a RET 8 at 46BC9B. Native SHA256:
d588b612c1745b00bfaed71261f0175426f2219bb9dd26558a796ad94da9fefc.
Fresh exact attack-candidate resolver 46DA10/285 calls it at 46DAD7.
Fresh exact geometry preparation 45C500/2156 independently establishes:
signed counts 1AF/1B0, five group-B boxes 1B4, five group-A boxes 204,
five descriptor storage records 254/2A4, primary box 2F4, and five pointer
entries 304/318. The new pointer-only view asserts its consumed offsets;
it is not allocated or presented as the complete game class.

The routine traverses signed-byte nested indices without count clamps or
early-success exits. It ORs every pair result. Two descriptors call 46BA10,
one descriptor calls 46B7B0 with the shaped box first, and two plain boxes
AND four separation differences, test bit 31 and accumulate extents 46B3B0.

## Actual correction and bounded comparison

The initial first-descriptor test at 46BB43 determines the outer branch.
Inside that branch, native 46BB83 and 46BB9E load the first descriptor anew at
each helper call. The old source retained first_descriptor across the complete
inner loop. The new source keeps the outer test but rereads the actual slot
for each argument, computes box pointers within their real branch, and uses
the independently established typed arrays and bit 31 condition.

The retained original compiles to 321 bytes, SHA256
cc19df5aa0e32a54c36ba6a178574c2201c033d9c1ba763e72fc196119298fb5.
The corrected complete source is 398 bytes, SHA256
b4972b1602894e8a3054c1edd07c33217ea6b4bee59483277785d26872b2e75b.
It still differs at 44 byte positions, first+20/46BB24. Source delays saving
and obtaining the second receiver until the outer count passes; native saves
it before that guard. Broad-phase operand scheduling and corresponding
restore order also differ. These are the same bounded residual classes as
the separately reviewed group-B traversal. No new control grid is opened.

## Explicitly limited observer

Five bounded executions run the complete native, old-source and restored-source
traversals with helper calls deliberately substituted. The observer records
arguments and optionally changes the first descriptor slot after call one.
For one first box and two second boxes, native and restored source pass
descriptor A then B; old source passes A twice. With no mutation they agree.
Zero/negative first count and zero second count all produce no calls/result0.

This proves the traversal's read lifetime under a declared helper-boundary
substitution. It does not execute the real geometry helpers or claim those
helpers actually mutate descriptor slots in gameplay. It is not exactness
evidence and does not replace full byte comparison.

## Integration and validation

Selected source:src/battle/GroupAPairCollision.cpp.
The old A/B method in GeometryGroups.cpp remains unselected; primary 197 and
the separate group-B candidate are unchanged. No shared header, ABI, compiler
flags or provider definition changes.

taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-group-a-pair-collision --compare --json
    taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit cross-v106a-candidate-fighter-resolver --compare --json
    taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit gpt-web-collision-geometry-preparation --compare --json

Scoped origin validation uses the complete native hash and fresh exact owner.

Source 1787/authored1807/mapped1814/excluded1801/review419/units766.
Exact 1585/449721 authored bytes stays unchanged. No prefix or equal-length credit.
