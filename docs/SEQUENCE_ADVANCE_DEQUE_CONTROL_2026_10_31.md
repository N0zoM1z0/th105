# Sequence advance: genuine deque control

## The selected pop shares an integer zero

The current `/GS-` replay of `0x0045D040` emits 190 bytes, not the 198 bytes
reported for an earlier source. Its checked front and non-virtual sprite
teardown are already in place. It shares ECX for the inner empty test, two
head clears and the first checked-index argument. The target uses separate
immediates for those operations. The tail also chooses different registers
for the second record ID and the health load.

Testing the count against one removes the shared zero, but C2 instead keeps
one in ECX for the guard and head increment; that control emits 201 bytes.
Binding a separate remaining count restores the native inner test and zero
stores, but replaces `ADD [count],-1` with a load, `SUB` and store. This is a
203-byte control, not a better source. Naming the second lookup's ID or a
short health value did not recover the target tail. Keep the SDK pop.
The 118-byte readiness check and 346-byte consume caller remain exact.
See `build/sequence-advance-cont6-formal.json` and
`build/sequence-advance-cont6/{count,tail,profile}.log`.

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

The new fully matching rotation and implicit sprite copy motivated a bounded
check of the existing source-present advance at 45D040. The canonical native
body remains 198 bytes, SHA-256
b2d9f98e42afffc206e502e400b6112aac95632fbec533c2ef1f191226958a28.
Raw target was hash-attested; no new IDA semantics were used.

Replacing the handwritten checked-pop block with the actual typed card deque's
pop_front emits only 163 bytes. Its generated destructor is correctly bound to
the IColor vtable, but pop_front does not supply the target's checked iterator
construction/dereference checks. Calling real erase(begin()) instead emits 168
bytes with an out-of-line erase call and iterator stack lifetime absent from
the native body. Neither control is accepted. Do not insert an unused front()
call, a dummy iterator or a manual register barrier to recreate checks.

The directly affected front-ready peer stays exact 118 in both controls; consume
stays 346/nonexact at+204. Source and temporary manifest binding are fully restored.
The earlier truthful-destructor/zero-propagation result remains a separate known
boundary; these controls do not resolve it. No ledger or progress changes.

## Real sequence subscript control, 2026-11-09

After proving the actual sequence record's push-back provider, a separate
bounded control replaced every `entry_at_checked` call in `SpellRuntime.cpp`
with the real `std::deque<FighterSequenceSlot>::operator[]`. The emitted
94-byte provider matches `0x4399C0` in full, including all invalid-parameter
calls. This is the existing 0x98-byte record, not a short-element deque.

Readiness remains exact 118. Advance remains 198/native198, first difference +46, and
consume remains 346/native346, first difference+204. Their complete canonical
candidate hashes are unchanged from the current source. Actual subscript visibility
therefore does not resolve either known residual. The control stays private rather
than publishing another declaration-only rename; no source, ledger or acceptance
status changes.
