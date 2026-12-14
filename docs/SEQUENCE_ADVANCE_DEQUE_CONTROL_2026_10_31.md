# Sequence advance: genuine deque control

## Exact advance through a local spell-record result

Commit `1683580d` closes all 198 bytes of 0x0045D040 in the selected
`cross-v106a-front-sequence-ready` unit. Keep the genuine checked
front, pop and subscript, unsigned-byte sentinel comparison and
repeated lookup from the previous checkpoint. Reload the size through
the fighter's sequence member and bind the first lookup result to an
ordinary local `const SpellRecordView *record` before testing its
selector. This preserves the native receiver allocation while restoring
the six-byte fighter-relative count load. Both mutable and const local
pointers and a const record reference match; changing the shared lookup
ABI is unnecessary. The 118-byte readiness, 346-byte consume and
259-byte preparation functions still compare exactly.

The successful discriminator was a named result lifetime, not a different
container layout, compiler profile or artificial register constraint.
See `build/gpt-web/sequence18/isolate.log`, `formal-exact.json` and
`prepare-exact.json`. The earlier 195/201-byte comparisons are historical.

## Selected 195-byte body: one count-load address remains

Commit `ecdc6ee8` restores the native immediate zeros through the actual
byte representation of the record selector sentinel (unsigned char,
0xff) and a single deque reference bound after the outer size guard.
The selected body now emits 195 bytes. A complete instruction alignment
confirms 60 instructions in both bodies, all eight branch destinations
and six external calls, and precisely one remaining operand difference:
at 0x0045D0B3 the object reads ESI+0x10 while native reads EBP+0x56C.
Both designate the same deque count; the latter encoding is three bytes
longer. All following instructions and targets agree after alignment.
This is not yet a strict exact match. Readiness, consume and preparation
remain exact (118, 346, 259 bytes).

Reading the sentinel as a signed -1 had let the compiler share the
decrement constant and retain the shared ECX zero. The unsigned byte
comparison restores all four zero immediates without changing the
sentinel's meaning. With a direct fighter-member count reload instead
of the deque reference, the generated body is 201 bytes: global
coloring interchanges EBP and EDI and loads the initial head from the
fighter directly. Read-only color traces distinguish the two cases:
the deque receiver is selected first; the competing weights are 36
versus 34 in the 195-byte body, and 36 versus 38 in the 201-byte body.
The latter moves the fighter receiver ahead of the other value in
allocation order. The remaining task is to preserve the native
count-load base and receiver lifetimes together.

A scan also identifies the corresponding 198-byte TH123 function at
0x00468D10, with the same immediate resets and full fighter-relative
count load. The 94-byte const deque subscript independently matches
the native nonconst subscript body, but changing the call's constness
does not resolve advance. The direct native deque member, explicit
checked iterators, real pop variants, helper boundaries, local
references and conditional spelling controls likewise retain the
195/201-byte alternatives. Keep the genuine SDK operations and the
selected improved body.

Evidence: `build/gpt-web/sequence17/aligned.json`,
`final-compare.json`, `scan.log`, `unsigned-selector.log`, and
`trace/color-{selected,direct}.log` in that directory. Earlier
190-byte comparisons below are historical.

## Embedded spell-data owner and lookup ABI

The fighter's spell-data member now has the actual `SpellDataOwner` type
at +0x4f0. The 0x68-byte extent ends immediately before the +0x558
counter. The former +0x534 pointer placeholder was the count of the
owner's selection-ID deque at +0x34. Constructor initialization,
selection-size reads and spell-resource loading all support this layout.
Commit `408547bb` removes the byte-buffer casts and checks the owner,
counter and sequence offsets. All nine previously exact functions in
the six directly affected units retain their matches; the collision
response unit also remains exact.

A scratch comparison with the real 179-byte record lookup rejects
narrow key formals: short and unsigned short produce 196-byte bodies;
long and unsigned produce 195-byte bodies. The selected int parameter
matches all 179 bytes and leaves advance at 190. Alternative nonvoid
advance return contracts change the epilogue and do not match.
Neither RTM nor SP1 changes the 190-byte residual under speed,
explicit-inlining, no-intrinsics or SSE2 profiles. The SDK range-erase
controls retain an extra call; generalized discard helpers either
outline or add instructions. Keep the selected void advance, int map
key, checked subscript and genuine SDK pop.

See `build/gpt-web/sequence16/{lookup-abi,return-contract,owner,rtm,pop}.log`
and the selected unit comparisons beside them. The eight-byte length
difference remains; this is a source-layout improvement, not another
exact promotion.

## Selected native subscript interface

The spell runtime now calls the real out-of-line VC8
`std::deque<FighterSequenceSlot>::operator[]` rather than a handwritten
checked-entry facade. The existing generated-origin witness at
0x004399C0 replays all 94 bytes through
`cross-v106a-battle-info-record-render`; its 353-byte renderer remains
exact. With the new source and symbol bindings, the readiness (118),
consume (346) and /GS preparation (259) bodies retain full exactness.
Commit `d1ad701a` makes this genuine container interface the selected
source. It does not change the 190-byte advance comparison.

Changing the card's implicit destructor to an explicit empty one or
grouping its two real header words into a base/member or standard pair
does not change the advance. A shared operation that copies and returns
the front card before popping is outlined; the copy-or-discard output
helper can inline but still emits 190 bytes. The ordinary front-reference
helper preserves the exact 265-byte rotation with the shared card type
and leaves advance unchanged. Binding the two lookup keys to the actual
unsigned deque index in a pair or selection record also preserves the
zero-sharing residual. None of those alternative structures is selected.

Reproduction: `build/gpt-web/sequence15/` contains the selected comparison
reports and bounded experiments (`record-layout.log`,
`selection-lifetime.log`, `take-front-rotation-control.log`). Keep the
genuine SDK subscript and pop. The remaining question is why the compiler
keeps the shared ECX zero rather than rematerializing the four native
immediates; another spelling sweep is unlikely to answer it.

## Reread the index into the same signed local

Assign the second checked record ID to `record_id` before calling the
lookup again. VC8 now emits EAX for the signed ID and CX for the health
load. From the instruction after the first index push to the end, all
instructions match when aligned and all four calls resolve to the native
targets. The four call displacements still reflect the eight-byte shift.
The 118-byte readiness check, 346-byte consume caller and 259-byte sequence
preparation replay in their two units. See `build/goal-100/sequence/` for the
`*.count-use.json` reports.

## The selected pop shares an integer zero

The `/GS-` replay of `0x0045D040` still emits 190 bytes, not the 198 bytes
reported for an earlier source. Its checked front and non-virtual sprite
teardown are in place. It shares ECX for the inner empty test, two head
clears and the first checked-index argument. The target uses separate
immediates for those operations. Using the published count assignment in
the following condition does not change the pop (`sequence-published-count.log`
under `build/goal-100/`).

Testing the count against one removes the shared zero, but C2 instead keeps
one in ECX for the guard and head increment; that control emits 201 bytes.
Binding a separate remaining count restores the native inner test and zero
stores, but replaces `ADD [count],-1` with a load, `SUB` and store. This is a
203-byte control, not a better source. Keep the SDK pop.
See `build/sequence-advance-cont6/{count,tail,profile}.log` for the counter
and tail controls.

Rebuilding the pre-SDK body with today's headers explains its apparently
correct 198-byte size. Its explicit sprite destructor calls a virtual slot
where the target directly restores the base vptr. That adds three bytes, which
are canceled by a three-byte saving on the count reload from the deque
receiver. Switching just that cleanup to the real element destructor emits
187 bytes and brings back zero sharing. Keep the SDK pop rather than tuning
the old virtual-call body (`build/goal-100/sequence-old-body.log`).

The exact rotation also shares zero after global coloring, in EBP. C2's
post-color cleanup at `0x10C25A90` visits physical registers whose cost field
is at most two. It visits EBP (cost two) in rotation and restores the
immediate stores. In advance, ECX holds zero but its cost is `0x1000000`;
the pass skips it. The difference is not in deque inlining or the initial
constant-sharing pass. A post-decrement test restores immediate zeros but
adds eight bytes for the counter update. Ordinary receiver and index
wrappers leave the ECX allocation. See
`build/final-review/color-seq-zero-{mdm,weights}.log` and
`build/final-review/sequence-{local-pop,receiver-flow}.log`.

A search of the authored target bodies for the `+0x10` empty test,
`+0x0C` head increment and `+0x10` decrement together found only advance
and rotation. Both use immediate zeros for the two head clears. Recasting
the post-pop count branch as a positive test, a zero-case switch, or a
switch on the published assignment does not change the 190-byte advance.
The rotation remains the control for the pop itself, not just for the
later count branch. See `build/goal-100/sequence-pop-immediate-controls.log`
and `build/goal-100/sequence-state-branch-ownership.log`.

A narrow LTCG link with the same SDK pop also emits 190 bytes with 128
differences in the common range. The earlier diagnostic stopped at the
emitted IColor vptr. The full table has the deleting destructor and three
`_purecall` slots, not just the destructor recorded in the relocation ledger.
Checking those slots, the RTTI name and the linked table's five HIGHLOW
fields resolves the vptr for the diagnostic. The linked destructor at
`0x0040AE80` also matches 31/31. Replacing the view's subscript with the real
SDK member, compiled in COFF or kept public in CIL, gives the exact 94-byte
helper in both links and the same 190-byte advance. Both calls use the
native ECX receiver and stack index. Keep the current COFF unit and focus on
the pop/zero lifetime inside the caller. See
`build/goal-21/sequence/{prove_link.py,subscript.log,subscript-cil.log}`.
A scratch controller with an actual 0x14-byte SDK deque member (or base)
also reproduces the 190-byte instruction stream. Exposing the storage
through the declared type instead of the existing view does not change
the zero sharing (`build/goal-100/sequence-owned-deque-storage.log`).

Keeping advance private through its three real CIL callers (local practice,
spell consume and the deferred counter) changes the receiver ABI. That link
loads the receiver from `[ESP+8]` after saving EBP and uses `RET 4`; native
starts with `MOV EBP,ECX` and uses `RET`. Advance is 194/198 in that link,
while the SDK subscript and IColor destructor remain exact. Keep the normal
receiver boundary (`build/goal-21/sequence/private-callers.log`).

The real spell lookup `0x00432D20` also preserves the 190-byte advance when
linked in COFF. Its 179 bytes and three absolute operands replay exactly.
Giving the lookup to LTCG instead emits 177 bytes for the lookup and 203 for
advance; the latter still shares zero and now has a separate EBP frame.
The checked subscript and IColor destructor remain exact in both links.
Compiling the real rotation in the same COFF input with the same
`FighterSequenceSlot` deque also changes nothing: rotation matches all 265
callable bytes and advance still differs. The exact rotation already uses
immediate zeros in its SDK pop, so the residual is not a different deque
implementation. See `build/goal-21/sequence/{spell-provider,rotation-neighbor}.log`.

The native function has two checked-front range tests, then reads the
count and head again for the pop. SDK `pop_front()` alone emits only 163
bytes: its sprite destructor is correct, but it omits both iterator checks.
`erase(begin())` instead emits 168 bytes and an out-of-line erase call.

Destroying the checked `front()` result directly (by reference, pointer
or `allocator::destroy`) emits 196 bytes. It carries the checked head
index across the pop guard; the target rereads both head and map after
that guard. The control does recover the tail's EAX record ID and CX
health store, as does making only the post-increment head read volatile.
Neither fixes the pop. Making the inner count read volatile restores the
immediate clears and first index, but replaces `CMP [count],0` with a
load/test and emits 199 bytes with the wrong tail registers. Keep the
ordinary SDK read. See
`build/final-review/sequence-{checked-front-value,zero-alias}.log`.

The explicit pop still shares ECX when its two joins are written as forward
branches. Assigning the known-zero count to the head after the decrement, or
copying the clear through `memcpy`, does not change that choice. Size mode
outlines the slot destructor; explicitly qualifying the sprite's nonvirtual
teardown lets the rest of the size-mode control compare, but it emits 185 bytes
and shares EBX from the outer guard through both index pushes. Neither size
scheduling nor the spelling of the joins replaces the SDK pop. See
`build/goal-100/sequence-{explicit-size-scope,forced-inline-member-scope,pop-zero-joins}.log`.

## Real sequence subscript control, 2026-11-09

After proving the actual sequence record's push-back provider, a separate
bounded control replaced every `entry_at_checked` call in `SpellRuntime.cpp`
with the real `std::deque<FighterSequenceSlot>::operator[]`. The emitted
94-byte provider matches `0x4399C0` in full, including all invalid-parameter
calls. This is the existing 0x98-byte record, not a short-element deque.

In that older build, readiness remained exact (118 bytes); advance and
consume were both exact-sized but first differed at +46 and +204,
respectively. Switching to the actual subscript changed none of those bodies.
The later selected advance emits 190 bytes and consume is now exact
(346 bytes), as recorded above.
