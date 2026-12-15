# System-effect pool acquisition source, 2026-11-03

The native system-effect pool acquisition at `0x456B70` is 499 bytes, SHA-256 `cefb3b0d53f5882470d1b170a6d2af2e44b77588a509a46b45cbedb6b7c1c012`, with 147 decoded instructions and `RET 4`. Exact tracked-object acquisition calls it at `0x457127`; that 91-byte caller freshly replayed. The actual SystemEffectObject vtable begins at `0x6C2860`.

The source specializes the actual typed pool. Under an ordinary scoped lock it either creates a SystemEffectObject and appends its slot and generation, or reuses a free slot, updates the generation and reconstructs the object. It publishes the observed two-word handle and returns the checked slot. The guard uses normal C++ inlining rather than a forced inline directive. The current shared AnimationSpriteState constructor is bound to its independently exact native `0x421FF0`; no earlier obsolete class-name alias is used. The caller is
reproducible in `exact-first-system-effect-tracked-acquire`.


## Exact: the base constructor at 0x421FF0 is out of line

`0x00456B70` is exact (499/499 bytes) with the same acquisition template body
as the Reimu, effect and weather pools and one change to the object hierarchy:
`AnimationObjectBase` declares its constructor, and `0x00421FF0` is that
constructor. `AnimationSpriteState` has no constructor of its own; the base
constructor builds its sprite member and then resets the state, so the 79
bytes and EH at `0x00421FF0` are unchanged. (Keeping a user constructor on
`AnimationSpriteState` does not work: VC8 does not inline it, because of its
unwind state, and the base constructor becomes a separate wrapper.) All six target calls to `0x00421FF0` come
from constructing an `AnimationObjectBase` subobject (`AnimationObject`,
`AttackObject`, `CSelectObject`, `InfoEffectObject` and both system pool
arms), and nothing constructs `AnimationSpriteState` on its own.

The C2 priority trace shows why this matters. When the base constructor is
inline, its `this` adjustment (`lea [object+0xC]`) is one more global
candidate that ends in the fresh constructor block and in the recycled one.
That raises both blocks' factors (5 and 4 instead of the Reimu pool's 3 and
2), so the fresh object's priority (0x54) beats the recycled slot (0x4D) and
takes EDI. With the out-of-line constructor the slot wins EDI and the object
takes EBP, as in the target. A forced `Color` run (object to EBP, slot to EDI)
had already shown that this swap alone makes the body exact.

## The sibling pools use one template body

The exact Reimu pool 0x493340, the effect pools and the weather pool all use the
same acquisition body; only the inlined object constructor differs. Compiling
the system pool from the same macro form gives the same 498-byte early-read
candidate with 317 differences: a pure EBP/EDI/EBX permutation. In the C2
`Color` trace the fresh object (priority 0x54) beats the slot (0x4D); in Reimu
the slot wins (0x51 against 0x48). None of these changed the bytes or the
priorities: value-initializing `new SystemEffectObject()`, an explicit
`AnimationObjectBase` constructor, explicit base initializers, a defaulted
texture handle, a plain `unsigned` handle, or a `__forceinline` lock guard.
Assigning the texture handle in the constructor body stops VC8 from inlining
the constructor. Zero-based field 17 of a traced `CHOICE` record is a tuple index, not a
liveness feature.

## Borrow the checked slot through the generation update

Keep the reference returned by `back()` until the generation counter is
updated, then read the slot. VC8 now coalesces the first checked tail node
and its slot in EDI and keeps the new object and the free-list receiver in
EBP. Both tail lookups remain. The body is **499 bytes with 22 differences**,
down from 498 bytes and 317 differences. All remaining differences are in
`0x00456C7F..0x00456C95`: the target reads the DWORD slot before advancing
the generation, while the selected build reads it just afterward.

Reading the borrowed slot before the bump restores the earlier register
permutation. Moving the read between increment and wrap, or publishing the
low word through a second read of the reference, also regresses. Keep the
borrow through the counter update; the next question is whether VC8 can
schedule that load earlier without losing EDI. The 91-byte caller and all
three checked library entries remain exact, including `_Xran`'s 79 EH bytes.
The 123-byte pool unwind replay is unchanged, with the guard still resolved
by cleanup role. See `build/system-pool-cont14/` for the complete comparison,
EH replay and scope controls. Using `unsigned long` for the four-byte
counter or moving its increment and wrap into a four-byte class produces
the same early and late bodies. The counter representation does not
recover the early slot read with EDI
(`build/goal-100/pool-generation-counter-representation.log`). Testing the
upper word instead of comparing to `0xffff` gives 20 positional differences,
but only because VC8 substitutes `TEST`/`JE` for `CMP`/`JBE`; the slot load
is still late. Keep the native comparison
(`build/goal-100/pool-generation-word-fit.log`).

A scratch overload taking the real two-WORD `ResourceHandleToken`, by
pointer or by reference, reproduces both complete callable bodies. The
early read still emits 498 bytes and the late read still emits 499 with 22
differences. Moving the returned pointer outside the guard's lexical
scope is also neutral. Keep the packed-token caller and work on the
index/counter order, not the token type or lock wrapper. See
`build/final-review/pool-{true-token-owner,guard-result-lifetime}.log`.

A disjoint pointer to the checked node value does not hoist the DWORD load.
VC8 sinks it farther, past the handle-pointer reload. A disjoint pointer to
the counter instead reverses the low-generation read and slot store.
An explicit checked `--end()` keeps the original residual. Keep the two
lookups rather than adding alias annotations (`build/goal-21/pool/probe.log`).

The exact weather pool at `0x00437520` is a useful control: it reads the
slot before the bump with the same two checked lookups. In the pinned C2
`Color` trace its slot's priority (`0x4F`) beats the fresh object (`0x3C`),
so the slot gets EDI. The system pool gives the fresh object `0x54`. Reading
the slot early leaves it at `0x4D`; the selected late read raises it to
`0x55` and gives EDI back to the slot. Splitting token publication across
the counter-wrap paths does not restore the early read with that order.
Passing `new SystemEffectObject` directly to `push_back` or through inline
factories leaves the early-read payload unchanged. The remaining useful
question is whether a different real constructor or cleanup boundary can
shift the two priorities. See `build/goal-21/pool/{weather,system-early,system-selected}-color.log`
and `{branch-publication,fresh-color}.log` in the same directory.

The Reimu pool at `0x00493340` is a closer control than weather: its 519-byte
body also has the fresh allocation and placement construction unwind states,
and reads the slot before the bump. `Color` ranks its slot at `0x51` and fresh
object at `0x48`, compared with `0x4D` and `0x54` in the early-read system pool.
The traced Reimu object still compares exact. Modeling the system texture token
as a scalar or an aggregate instead of `DesignTextureHandle` is byte-neutral;
modeling the base object's handle as a scalar changes the constructor stores
without fixing the register assignment. Keep both handle types. See
`build/goal-100/{pool/reimu-color.log,pool/reimu-control.json,pool-layout-ctors.log}`.

Naming the pool receiver as Reimu does is byte-neutral for both slot-read
orders. Naming the free-list receiver separately changes the fresh arm,
and borrowing all four fields grows the body to 505 bytes without recovering
the native permutation. A nonalias return annotation on fresh allocation
also leaves both candidates unchanged. See
`build/goal-100/pool-container-reference-roles.log` and
`build/goal-100/pool-fresh-object-alias-contract.log`.

Changing the free-list element to a four-byte value type preserves all 94
bytes of its checked `erase` and reproduces both acquisition bodies byte
for byte after replaying the call. The const `at()` overload also matches
all 90 bytes; substituting it at either checked lookup leaves the same
residual. The slot's local integer signedness and grouping the base
constructor's state and handle as a subobject do not recover the early
load in EDI. See `build/goal-100/pool-{free-list-element-owner,checked-const-at,index-value-owner,constructor-state-owner}.log`.

Putting the real `AnimationSpriteState` constructor in the pool's COFF input
leaves both slot-read candidates unchanged; the constructor still matches
all 79 bytes. A named generation-vector destination changes the store
schedule but does not fix the early slot's register assignment. Binding
only its index or the placement pointer by value is byte-neutral. See
`build/goal-21/pool/{real-ctor-coff,generation-entry-view}.log`.
Initializing `CObjectBase::state_000` in the member list instead changes
the constructor stores but leaves the early slot in EBP. Defaulting the
texture handle or explicitly initializing `AnimationObjectBase` leaves the
498-byte early build unchanged. Keep the existing constructor sequence
(`build/final-review/pool-real-constructor-components.log`).

An inline helper that reads the recycled index, publishes the token and
performs the separate checked erase reproduces the 498-byte early-read
candidate. Returning the index before the erase instead grows the body to
512 bytes. Neither isolates the slot load from the fresh-path register
assignment (`build/goal-21/pool/recycle-owner-edge.log`).

## Verify the vtable installed by both construction paths

The pool object emits the four-slot `SystemEffectObject` table at
`0x006C2860` and the `SystemEffectObjectBase` table at `0x006C278C`.
Both table graphs match **478 bytes and 43 DIR32 fields**, including the
base adjustments for `CObjectBase` at `+4` and `AnimationObjectBase` at
`+0x0C`. Both weak vector-deleting entries select scalar bodies that match
the same 30 bytes at `0x00454FC0`, explaining the native fold. The pool's
fresh and recycled paths both install the derived table. The five
configured object methods also replay exact. See
`build/system-pool-cont14/{effect-rtti,effect-virtuals}.json`; the RTTI
replay uses `build/system-pool-cont14/effect-rtti.py`.

## Replay both checked container paths in the acquisition object

The actual pool object now compares the 94-byte `list<unsigned>::erase`
at `0x004026A0` and the 117-byte `vector<SystemEffectObject *>::_Xran` at
`0x0056D3D0`, alongside the previously exact 90-byte `at()`. Native
acquisition calls erase at `0x00456CC6`, and `at()` calls `_Xran` at
`0x0056D471` on the range-error path. The two new bodies match with all
relocations. `_Xran` ends at `__CxxThrowException`; the following CC agrees
in source and target but is not callable code.

The same object reproduces `_Xran`'s 79 bytes of cleanup code and records,
and the `out_of_range` vtable, ThrowInfo and three catchable types. The
123-byte acquisition unwind replay still agrees under the existing guard
role binding, and the 91-byte tracked caller remains exact. Acquisition
itself is unchanged at 498 emitted bytes versus 499 native. The SDK
bodies do not add authored credit. See
`build/system-pool-work/continuation3-formal-with-helpers.json` and
`continuation3-xran-with-eh.json` in that directory.

## Reusing the checked iterator isolates the register permutation

Using one checked `--end()` iterator for both the recycled slot read and
its erase gives VC8 the native register assignment: EDI for the slot, EBP
for the fresh object or the reuse arm's list receiver. The first **239
bytes** match, through the fresh-object path up to the displacement of
its jump to the shared return. The full candidate is only 483 bytes: it
omits the target's fresh end-node load and validation after publishing the
handle, and has three invalid-parameter calls instead of four. Keep the
two checked lookups in the selected source.

Refreshing the same iterator before erase restores the selected 498-byte
body and loses the native register assignment. `std::advance`, reverse
iterators and the SDK checked-base refresh also fail to combine the two.
The useful distinction is whether the first iterator remains live across
publication, not the spelling of its decrement. See
`build/system-pool-work/{slot-owner,slot-reset,node-refresh}-19.log`.

## The first node and slot coalesce during `Color`

The one-iterator control reuses EDI for the first tail node and its slot
value before final lowering. The selected two-lookup build already has
EBX for the first node, EBP for the slot and EDI for the list receiver at
`Color` exit. Changing how `back()` returns a reference, or expressing its
two checks over the SDK's real head and predecessor members, reproduces the
selected object. A combined read-and-publish helper changes the frame
instead. Keep both SDK lookups and look for a real lifetime that lets the
first node die into the slot register without saving it for the later erase.
The traced objects reproduce their untraced payloads. See
`build/system-pool-work/goal-pool-color-{selected,one-iterator}.log` and
`goal-{checked-tail,slot-publication}.log`.

## The acquisition differs by a register permutation

The complete 498-byte probe has the same 147 instructions, 14 call roles,
13 internal branch edges, stack homes and data operands as the 499-byte
native body, apart from register assignment and the resulting displacements.
Native keeps the slot in EDI and the fresh object in EBP; the source reverses
those roles. In the reuse arm the checked list receiver is also EDI rather
than EBP. The vptr store at `0x00456C25` consequently uses `[EDI]` instead
of `[EBP+0]` and is the only instruction that changes width. See
`build/system-pool-work/sol303-main-edges.json`.

Naming the incremented generation for the range test and writing an
explicit, otherwise empty SystemEffectObject constructor are byte-neutral.
Keeping the incremented generation live through publication changes the
496-byte candidate's scheduling but does not recover the register roles.
See `build/system-pool-work/goal-pool-generation-value.log`.

A typed publication helper reproduces the 499-byte candidate with 22
mismatches when it bumps the generation before loading the borrowed slot.
Loading the slot first brings back the 498-byte body with 317 mismatches;
passing both as values has the same result in either argument order. Keep
working on the checked slot's lifetime, not how the helper packages the
published token. See `build/final-review/pool-token-publication-expression.log`.

The selected source now uses the same two WORD copies and unsigned
high-word read as the exact weather pools. It no longer accesses the
caller's `unsigned` as an unrelated struct. The native ordering, including
the generation reload after erasure, and all 498 candidate bytes stay the
same. The tracked caller and three checked SDK entries remain exact;
the `_Xran` exception graph and 123-byte pool unwind envelope also replay
(`build/system-pool-live/typed-token-*.json`).

RTM, visibility of the actual animation-state constructor, and putting
this specialization alongside the exact CSelect and InfoEffect pools all
produce the same pool body. Bundling the slot with the object or generation in
an acquisition record adds four or eight frame bytes without restoring the
register roles. Explicitly instantiating the primary member template
instead of specializing it also produces the same body. Inverting the
free-list test or using a `switch` can change block order but still leaves
the slot in EBP. Keep the independent locals. See `sol304-sibling-shape.txt`,
`sol-turn20-pool-state.txt` and `pi-effect-pool-branch-owner.txt` under
`build/system-pool-work/`.

The actual tracked caller in a public or private LTCG link has a different
97-byte aligned frame. Its pool acquisition grows to 635 bytes because VC8
inlines the two checked `at()` calls. Keeping `at()` in native COFF restores
both calls and reduces the body to 515 bytes, but the aligned pool frame
and changed caller remain. See `build/system-pool-work/sol-pool-caller-link.txt`.

Compiling that same caller in COFF instead preserves all **91 bytes** and
its three call relocations in the mixed link. Moving the pool's checked
`at()`, both vector `push_back` methods and the free-list `erase` to native
COFF removes the aligned EBP frame; leaving any of those boundaries in CIL
in the tested combinations does not. The pool still uses a `0x14` local
frame instead of `0x0C`, and EBP and EDI still exchange their roles. Moving
the real SDK placement delete to COFF restores the two placement-buffer
stores and the 17-byte cleanup action's argument transport. That trial
emits 498 bytes with 329 differences after replaying 14 calls and four
absolute fields; the cleanup receiver and frame are still wrong. This
separates the alignment and unwind visibility from the register allocation
problem. Keep the ordinary COFF unit.

See `sol-pool-native-consumer-partition.txt` and the `+placement.pool-compare.json`
and `.pool-diff.txt` reports under `build/system-pool-work/`.

## Checked vector lookup matches in the pool object

The selected pool object emits all 90 bytes of the checked pointer-vector
`at()` at `0x0056D450`. `exact-first-system-effect-pool-acquire` now compares
this body and replays its four calls: one `_Xran` at `0x0056D3D0` and three
invalid-parameter calls. The pool calls it for placement construction and
again for the final return. The helper remains excluded as compiler-generated.
See `build/system-pool-work/sol-pool-with-checked-at.json`.

The pool's generation-vector append at `0x0040DCF0` needs a different
compiler context. Standalone COFF emits 105 bytes; LTCG emits the native
110-byte aligned body when `push_back` retains its ordinary member ABI.
Preserving `insert`'s ABI restores the argument-push order on the growth
path. One edge deeper, emitting `_Insert_n` in ordinary COFF restores all
143 bytes of `insert` at `0x0040DEE0` without exporting a protected SDK
member. Reproduce both with
`scripts/repo-python scripts/build.py --unit vc8-unsigned-vector-append-origin --compare --json`.
The exact `insert` calls `_Insert_n` at `0x0040E060`. Its 475-byte body has
three `RET 16` exits and the SDK's reallocation and two in-place insertion
paths. The separate [BGM stream link](VECTOR_INSERT_SHARED_BODY_2026_11_08.md)
now reproduces the complete growth body. Native inlines the two
moves around reallocation and keeps the moves in the in-place paths out of
line. The ordinary COFF control outlines all four moves (437 bytes), while
the default LTCG control inlines all four. Moving `_Ufill` to COFF also
introduces unwind handling because the linker cannot see that it cannot
throw; outlining it inside the CIL input avoids that change. See
`build/system-pool-work/sol-uint-vector-growth-controls.txt`.

## Cleanup envelope

The target FuncInfo at `0x006E19FC` has three unwind states. The 27-byte GS
handler, 36-byte FuncInfo, 24-byte unwind map, and all three funclets
(8, 11 and 17 bytes) agree after resolving their relocation fields. The
lock action uses the same guard stack home, but binds by role: the COFF
guard destructor tail-calls the wrapper's `leave`, while native `0x00401870`
contains the direct Win32 call. The placement-delete action reaches the
one-byte no-op at `0x00402810` with two DWORD arguments. The raw metadata and
both role bindings are recorded in `build/system-pool-work/sol303-pool-eh.json`.
Making the real wrapper visible in the pool TU, or having the guard call
`LeaveCriticalSection` directly, makes the guard itself **13/13** after the
IAT relocation. Both also change the normal exit, which calls the separate
wrapper in the target. Preserve that call and look for the real separate
cleanup-provider context (`build/system-pool-live/pool-guard.log`).
