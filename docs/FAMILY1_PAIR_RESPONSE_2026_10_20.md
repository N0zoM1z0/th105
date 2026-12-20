# Family 1 collision responses

`resolve_group_b_object_clash` at `0x0046CA80` now matches all 542 bytes in
`cross-v106a-object-responses`. The source gives the negative right-side value
its own branch and shares the right-only response tail. The earlier 557-byte
comparison below is historical. The separate A/B interaction at `0x0046C930`
now also matches all 164 bytes after restoring the narrow effect interface.

## Target observations

Only original Japanese TH10.5 v1.06a is used, executable SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The pair resolver is `[46CA80,46CC9E)`,542 bytes/137 instructions, body SHA256
`ea54fb25e5ab2ac5e4b7c2dc17792e6073ef654b22b20a06fce6a9887c1257d6`.
Raw traversal reaches every instruction and accounts for every byte. There
are eight RET 8 sites, no switch/alignment island or external jump, one call
to 46BCA0 and eight calls to the exact 23-byte reset helper 46B6C0.

The independently exact dispatcher 46DD40 calls it at 46DE75 and 46DFB7 with
ECX context and two object pointer slots. EBX/ESI/EDI are saved; no local frame
or EH machinery is present. The caller ignores the return register. The
selected void member view explains that contract without uniquely proving the
original C++ return declaration or complete class/TU identity.

The predicate consumes prepared shapes. On a hit, signed 16-bit words at
`object->frame_1a8 +10/+12` select 32-bit result 180 and byte slot 184 writes.
Each ordinary slot is its object's unsigned byte 1A0 minus one, wrapping to
one byte. These are observed offsets and comparisons; their priority/gameplay
interpretation is inferred. No broader semantic name is assigned to the words.

| Physical RET | Hit condition after the first predicate | Result writes |
| --- | --- | --- |
|46CB05|Left 12 nonzero and less than right 12|Left 4, right 8, own slots|
|46CB48|Left 12 greater than right 12, right 12 nonzero|Left 8, right 4, own slots|
|46CB74|Left 12 positive, right 12 zero, left 12 less than right 10|Left 4, **left slot from right 1A0**, right unchanged|
|46CBB2|Left 12 positive, right 12 zero, left 12 at least right 10|Left 8, right 5, own slots|
|46CC04|Left 12 zero, right 12 nonzero, right 10 nonnegative|Left 5, right 8, own slots|
|46CC37|Left 12 zero and either right 12 nonzero/right10 negative, or both 12 zero/left10 greater|Right 4 and its slot only|
|46CC5F|Both 12 zero and left 10 less than right 10|Left 4 and its slot only|
|46CC9B|Equal nonzero 12, or both 12 zero/equal10|Both 4 or both 8, own slots|

Every hit path resets extents. Predicate failure also reaches 46CC9B, bypassing
all result writes **and the reset**. Eight physical returns do not mean eight
distinct logical outcomes or an unconditional reset on every return.

## Historical `0x0046CA80` source-shape controls

The first registered `ObjectResponses.cpp` version preserved the cross-source
slot but emitted 557 bytes. Its first strict difference was the entry branch
displacement at `0x0046CA98`. It duplicated the right-only response and merged
part of the right-8 tail into the common outcome; the target shares the
right-only response and has a separate left-5/right-8 return. These controls
predate the exact 542-byte source described above.

| Control | Complete candidate result |
| --- | --- |
| Retained natural source, pinned SP1 |557; canonical 0237b566; nonexact|
| RTM on the same source |Same complete 0237b566 payload|
| Right slot before status at the two equal-outcome sites |Same 0237b566 payload|
| Both slot-before-status pairs / individual inline outcome helper |571; nonexact|
| Both slot computations before statuses |608; nonexact|
| Chained equal status assignment |581; nonexact|
| Explicit shared outcome value, goto or structured ownership |557; canonical 3d02d9e8; nonexact|
| Shared right-only exit, with original equal-outcome ownership |514; nonexact|
| Shared right-only plus other outcome/ordering forms |511/519/591; nonexact|
| Structured shared right-only ownership |487; nonexact|
| Genuine same-context dispatcher/pair definition closure |Pair 557/0237b566; dispatcher remains 686/686 exact|

One natural two-object outcome helper is outlined by ordinary VC8, creating
an extra call boundary absent from the target; the diagnostic comparator
rejects that unresolved local call.

## Exact `0x0046C930` interaction: narrow effect ABI

Commit `9d3c21ab` resolves the long-standing MOVZX/MOV difference without
changing the interaction's statements. The collision-center wrapper and its
virtual effect-sink slot must both accept a `short` effect identifier and
`unsigned char` direction. Changing only the wrapper's formal parameters
had previously broken its body, because it then widened the values again
for the incorrectly full-width virtual declaration.

The type contract is backed by the real manager: the shared bootstrap at
`0x004378F0` constructs CEffectManager<EffectObject>, its primary vtable
at `0x006C1490` has `0x00437C00` in slot +0x0C, and the independently
exact spawn function uses `short, float, float, unsigned char, unsigned char,
int` (see [the earlier direction-interface evidence](REIMU_ACTION_INITIALIZATION_2026_10_25.md#independently-supported-direction-interface)).
The two relevant narrow formals recover the native 100-byte wrapper and
164-byte interaction simultaneously. The established four-byte flag/context
transport views are not otherwise changed in this checkpoint.

`scripts/repo-python scripts/build.py --unit cross-v106a-object-responses --compare --json`
now returns exact for all three bodies (147, 164 and 542 bytes). The
effect-center, shared battle-phase, battle-round-resolution, candidate
outcome, terminal outcome, general hit resolver and both outcome-path
units also replay exactly; the three real effect-manager spawn bodies
remain 115 bytes each. The pinned VC8 SP1 profile and exact comparator
are unchanged. Evidence: `build/gpt-web/reply14/`, particularly
`final-exact.json`, `narrow-provider.log` and `spawn-family.json`.

The factory claim importer currently rejects a pre-existing main-only
ownership entry (`extent_end does not match the last remote chunk`).
Explicitly spelling the existing extents did not resolve it, so that
trial was reverted without changing any ownership record. This checkpoint
is a canonical repository exact; a new factory acceptance receipt is not
available through that importer.

## Historical `0x0046C930` interaction diagnostics

The other two members of `cross-v106a-object-responses` are exact: 147 bytes
at `0x0046C9E0` and 542 at `0x0046CA80`. The 164-byte interaction differs
only in the load at `0x0046C982`: VC8 emits `mov dx,[eax+0x2a]` where the target
uses `movzx edx,[eax+0x2a]`. Both store DX to the same WORD field. RTM COFF
against the same headers, and a small SP1 LTCG link with the same call
bindings, retain those two differing opcode bytes. Ordinary promotion and a
two-byte representation copy both narrow back to the word load.

Binding the promoted value to a const reference retains the full-width load,
but into ECX. It also moves the byte decrement before the status store and
changes the registers for the subsequent event and effect calls. Naming the
old slot value or borrowing the frame for both WORD reads doesn't undo that
permutation. A second, 164-byte control recovers the entire instruction
order with the widened load: publish the reply code through a promoted
reference, bind the debit to a short value object's lifetime, and bind the
signed event argument to `const int &`. Only five register-encoding bytes
then differ: the code is in ECX instead of EDX, and the event uses EDX/EAX
instead of ECX/EDX. Moving the code read before the slot publication makes VC8
save EBP. In the widened control, C2's global `Color` pass assigns ECX when
ECX and EDX have equal weights. Reading the code before publishing the slot
rules out both ECX and EDX at that pass, hence the EBP save. In the
selected narrow build, the load stays uncolored until local allocation and
lands in DX. Keep the two-byte baseline. Look for a source lifetime that
preserves the widened load without making it globally colored. See
`build/goal-21/response/{color-selected.log,color-all-inline.log,color-after-slot-value-before-slot-publication.log}`.

Changing the destination to a full-width short bitfield or a two-byte
subobject leaves both candidates unchanged: two differences for the ordinary
assignment and five for the promoted reference. Borrowing the event's frame
slot earlier also preserves the five. Capturing its pointer by value instead
lets VC8 reuse the earlier frame, eliminating the reload observed at
`0x0046C998`. Keep that reload (`build/goal-21/response/{destination-word,event-frame-lifetime}.log`).

Linking the real event dispatch, effect emission and extent reset in CIL
reproduces both complete response candidates: two differences for the
ordinary source, five for the widened load. All three callee bodies also
match in the same images, at 28, 100 and 23 bytes respectively. The load
choice survives visibility of the actual effect callees. See
`build/goal-21/response/{actual-effects,prove-effects}.log`.

With both now-exact pair predicates in the same CIL input, the two response
candidates keep the same residuals. Both predicates match 398/398, the
family-2 dispatch matches 525/525, and the group-B clash matches 542/542.
The 147-byte group-B response changes its entry save in that link, so its
exact COFF unit remains selected. Using a byte return or C++ references
for the two object arguments in the COFF probe also leaves both root
candidates unchanged. This rules out the repaired predicate lifetimes and
those declaration choices as causes of the remaining load difference.
See `build/final-review/reply-with-both-exact-pairs.log` and
`build/final-review/reply-return-and-parameter-ownership.log`.

Replacing the three geometry bindings in that CIL graph with real source
still leaves two differences for the ordinary copy and five for the widened
reference. The six linked geometry bodies at `0x0046B3B0`, `0x0046B590`,
`0x0046B5E0`, `0x0046B7B0`, `0x0046B8B0`, and `0x0046BA10` all match, as do
the predicates and dispatcher. Removing the diagnostic no-inline markers
from the ordinary case produces the same result. See
`build/final-review/reply-exact-geometry-context.log`.

`resolve_general_attack_hit` provides a second width control in the same
collision family. At `0x0046C24C`, its below-threshold path zero-extends a
WORD before copying AX to the owner's WORD field. The read-only trace
already shows `_movzxw` before `Sizeext`; the threshold-crossing path's
corresponding copy stays narrow. Both use direct WORD assignments in the
exact source.
The two nearby frame-output copies also stay narrow. This distinguishes
an earlier width decision from the late `Sizeext` promotion seen in geometry
preparation. Moving the adjacent `field_4a4` write across the copy flips
its width in either direction in the two general-hit branches. The reply
also widens a genuine short snapshot taken before the slot write, but
allocates it in EBP and grows to 166 bytes. Taking the snapshot after the
slot write preserves 164 bytes and the narrow DX load. The remaining
problem is to preserve the early width decision without extending the
value's lifetime across the slot write. See
`build/goal-21/response/color-size-extension-general-hit.log` and
`build/final-review/reply-{general-hit-branch-order,direct-word-statement-order}.log`.

A read-only VC8 SP1 trace locates the general-hit widening inside `SizeOpt`.
For the below-threshold copy, `SzoHiZero` splits the load and its register
copy; `SzoHiGarbage` widens the latter to an unsigned conversion. The reply
enters the same pass as one memory-to-memory WORD assignment and stays that
way. Changing WORD signedness or binding the destination leaves the baseline
unchanged. Taking the debit snapshot before publishing the reply either
leaves the narrow load or moves instructions; applying the debit first gives
`MOVZX ECX` but increases the mismatch to 43 bytes. Keep the target's store
order. The next useful control is a genuine split load and store that the
optimizer keeps through `SizeOpt`, without carrying the value across the
slot write. Binding the incoming slot byte as an `unsigned` reference
through the reply read puts the widened code in EDX without an EBP save.
However, it puts the frame in ECX, widens the slot load, and moves the code
read ahead of the slot write (41 differences). Publishing the slot first
loses EDX again. This is a different allocation from the early narrow
slot controls, not a replacement for the two-byte baseline. See
`build/goal-100/reply-slot-{birth,join}.log`,
`build/final-review/reply-sizeopt-block.py` and
`build/final-review/reply-{debit-between-read-and-store,actual-signed-field,slot-result-publication}.log`.
Changing the debit's bound value to unsigned, splitting its subtraction
from its store, and promoting the event index to unsigned all leave the
same five register differences in the widened control. Moving the event's
frame capture before the debit instead removes the reload at `0x0046C998`
and shortens the body to 158 bytes. Keep the event read after the debit.
See `build/goal-100/reply/allocation.log`. Inlining the entire reply
publication with the borrowed frame and debit also retains the five register
encodings. The checked SDK `copy` and `copy_backward` add `memmove_s` calls;
copying through an explicit short local does widen the load, but shifts the
reply's status and slot stores. Keep the original independent assignments
(`build/goal-100/reply-{publication-helper,word-transport}.log`).

A value record holding a promoted reply code and the debit does get
`MOVZX EDX,[EAX+0x2A]`, but reads the debit before the WORD store and
spills the record. Borrowing the debit instead avoids the spill but
returns the reply code to ECX. A view that reads each field at use time
reproduces the original narrow load. The byte slot's wraparound spelling
does not explain the tie either: byte and signed intermediates, unsigned
remainder, and predecrement preserve the same two- and five-difference
baselines. See `build/goal-100/reply-payload-{owner,elision}.log` and
`build/goal-100/reply-slot-base-conversion.log`.

Declaring a reply getter or setter before the caller and defining it after the
caller does not change either baseline, for free functions or actual members.
A setter that takes status, slot and code together loads the code before the
stores, widens into EBP and emits 166 bytes. Passing the frame instead keeps
164 bytes but brings back `MOV DX`. Reassigning one local frame pointer after
the debit and the event call still produces the same five differences in the
promoted control. Keep the direct WORD assignment and the frame reload.
See `build/goal-100/reply-{late-inline-provider,member-inline-provider,publication-parameter-order,reloaded-frame-owner}.log`.

Adding the real preparation and phase to the full predicate/geometry CIL
link gives a 157-byte reply: it saves ESI at entry and merges the false
exits, but still loads the reply with `MOV DX`. The raw reply is identical
when the integer angle calls are external or their real implementations
are linked. Compiling preparation as COFF in that graph also gives the
same raw reply. Keep the 164-byte COFF baseline rather than attributing
the missing width to the angle or preparation boundary. See
`build/final-review/reply-with-preparation-angle-chain.log`.

Adding the real collision phase to the smaller graph closes one more caller edge. Its COFF body
matches all 1,452 bytes and the linked call reaches the exact 525-byte
family-2 dispatcher. Both response candidates remain unchanged. Letting
LTCG specialize the unexported response instead emits 136 bytes with an
EDI object input, not the target's two stack arguments. Keep the public
ABI (`build/final-review/reply-with-collision-phase/coff-owner.log` and
`build/final-review/reply-with-collision-phase.log`).

A layout-preserving 32-bit bitfield pair starting at `PatRecord88+0x28`
keeps the accumulator increment signed and the reply code unsigned. VC8
still uses the same narrow load, or the same five-difference payload with
promotion, for both flat and nested declarations. The exact general-hit
resolver loads the same `+0x2A` member with `MOV AX` at `0x0046C2D8`, so
widening the shared field would not explain both consumers. Keep the 16-bit
member (`build/goal-21/response/aligned-reply-fields.log`). A two-byte class
member with an implicit conversion also narrows back to `MOV DX` unless the
conversion binds a temporary. With the bound temporary it reproduces the
same five register differences as the promoted scalar. Inline getters and
short-lived output references do not change that result; volatile accesses
lengthen the body. See `build/final-review/reply-{record-word,codec-boundary,local-vs-global}.log`.

The focused follow-up on 2026-12-14 rules out additional source-level
layout and lifetime controls. Grouping `CollisionObject`'s status, slot,
reserved byte and code into a layout-preserving subobject, or grouping
`PatRecord88`'s two response words, gives the same 164-byte bodies (two
differences for direct assignment, five for the promoted reference). The
result holds for named and anonymous groups, signed/enum status and signed
snapshot-slot views. A const prepared-frame pointer, unsigned receiver
quantity, or both also leave those baselines unchanged; the early code
snapshot still saves EBP and emits 166 bytes. Shortening the lexical scopes
of the promoted code, debit and event, or factoring their reads into inline
getters, does not alter the five differences. Transporting a named code
through writable references, pointers, a templated setter or a value holder
loses the widening and changes the event/effect registers (17 differences).
None of these trial header or source changes belongs in the selected source.
The current `cross-v106a-object-responses` build still matches both accepted
peers (147 and 542 bytes); the interaction's first mismatch remains at
`0x0046C982`. Keep the direct assignment and investigate the earlier
`SizeOpt` split rather than additional lexical scopes or subobject spelling.

### Constructor-owned object layout and aggregate assignment (2026-12-14)

The flat collision view is not responsible for the width residual. A trial
using the actual `AttackObject` inheritance hierarchy and its
`AttackObjectState` at `+0x158` passes compile-time offset checks for the live
and prepared frame pointers, slot snapshot, reply fields and receiver quantity.
Direct member access, borrowed state references/pointers and a borrowed frame
all retain the 164-byte direct and promoted bodies (two and five differences,
respectively). The inherited facing field also retains the target access at
`+0x104`. This does not warrant replacing the shared collision view to solve
this instruction. See `build/gpt-web/reply2/attack-owner.log`.

Copying `std::pair<unsigned char, unsigned short>` as a single result payload
at `+0x184` does emit `MOVZX EDX,[EAX+0x2A]`, but its 170-byte body copies a
DWORD over the slot, code and reserved byte `+0x185`. The target writes the
slot and WORD independently and preserves the reserved byte. Assigning the
pair members individually instead emits a 163-byte body with a different
schedule and a narrow load. A setter preserving the reserved byte also adds
instructions. Two-byte aggregate, union and class representations for the
frame and destination WORDs do not eliminate the residual: direct and
borrowed scalar-aggregate copies still produce `MOV DX`; local value copies
change the store order. Keep the independent typed assignments rather than
selecting an aggregate copy solely for its widened load. See
`build/gpt-web/reply2/{record,word-record}.log`.

### Compilation-unit ownership controls (2026-12-14)

The response retains the two/five-difference baselines when compiled in the
same ordinary COFF unit as the general-hit resolver, neighboring collision
responses and dispatcher roots. Putting these definitions before or after
the response, including reversed order, does not change either result.
Separately compiled CIL getter and setter providers also preserve the
respective direct and promoted response bodies after the LTCG link. This
rules out those particular front-end ownership and inlining hypotheses.
The expression-level comma sequencing and helper-publication trials likewise
retain the two/five-difference alternatives. See
`build/gpt-web/reply2/{coff-context,cross-tu-getter,cross-tu-setter,expressions}.log`.

The larger merged CIL experiment links nine source inputs covering 23
candidate bodies, including the actual general-hit resolver, outcome paths,
fighter-state update and primary collision test. The response grows to 193
bytes, with its first difference at `0x0046C96F`. Both 398-byte predicates,
the 525-byte dispatcher and all six geometry bodies still compare exactly.
Several other bodies are nonexact or rejected by the strict reference/extent
checks; the larger link is a diagnostic, not a replacement exact unit. The
separate-input variant did not finish within the trial's time bound. See
`build/gpt-web/reply2/graph-ordinary-merged.log`.

The selected COFF unit has been rebuilt: `0x0046C9E0` and `0x0046CA80`
remain exact, and `0x0046C930` retains its two-byte residual at `0x0046C982`.
The ordinary source remains selected. No additional exact credit follows
from these experiments.

### Cross-version width witness (2026-12-14)

The read-only TH123 reference executable contains the analogous leaf at
`0x0047B660` (144 bytes through `RET 8`), separately called by the compound
object wrapper. It has the same slot/status, frame `+0x2A` reply, frame
`+0x1C` debit, event and effect sequence. Its native reply is
`MOVZX ECX,[EAX+0x2A]` at `0x0047B69E` followed by a WORD store at object
`+0x196`. In TH105 the extra initial frame-flag guard changes the physical
register rotation, so the corresponding reply uses EDX and the status
precedes slot publication.

Adapting the selected TH105 C++ to the reference's verified offsets and
removing only that absent guard reproduces the complete TH123 leaf with the
same two-opcode-byte residual: `MOV CX` instead of `MOVZX ECX`. Interchanging
the status and slot statements does not change this result. The promoted
TH105 reference form fixes the reference's widened load but changes five
bytes in its debit/event register allocation. A short snapshot taken before
the status write widens too, but moves the load ahead of that store. The
paired residual in two versions suggests a shared source idiom or compiler
width decision rather than a TH105-specific class-layout discrepancy. This
is a diagnostic reference comparison, not a promotion in either repository.
The scratch source and full comparison are in
`build/gpt-web/reply3/th123-control/` and `th123-control.log` beside it.

### Call argument widths and value transport (2026-12-14)

Recompile the actual event and effect providers before changing their
caller-facing types. `dispatch_indexed_event` is 28/28 with the current
unsigned integer parameter; signed `int` changes the range branch, and
16-bit parameters produce 33-byte bodies. The effect helper is 100/100
with either signed or unsigned full-width parameters individually, but
narrowing either parameter changes its body. Replaying the reply against
both independently exact full-width signedness alternatives retains the
two/five-difference baselines. A narrower callee contract is therefore not
a viable source of the missing extension. See
`build/gpt-web/reply3/{callee_width,callee_width_callers}.log`.

The integer predicate result can be named and returned after the successful
path without altering either residual. Keeping a boolean result live instead
changes the epilogue. A genuine code snapshot between slot publication and
status publication widens into ECX but moves the status store. Distinct
frame-duration and countdown value types with ordinary conversion/assignment
operators, and an unsigned two-WORD duration pair indexed by attacker versus
defender role, do not improve the original source. Keep the current scalar
members and independently verified call contracts. The full-width and narrow
forms remain 164 bytes with five and two differing positions respectively.

### Hitstop field identity (2026-12-14)

The native object manager update at `0x004937D0` reads the unsigned WORD
at object `+0x186`, decrements it when nonzero, and returns before the
object update virtual call. The exact general-hit resolver at `0x0046C2D8`
and `0x0046C2E3` publishes frame WORDs `+0x2A/+0x2C` to that same offset
in the source and target objects. Fighter continuity also consumes the
countdown before updating other timers. The reply writes the first of these
frame WORDs to the source object at `0x0046C986`. This establishes the
hitstop interpretation, independently of the widening residual.

The selected source now uses `source_hitstop_2a`, `target_hitstop_2c` and
`CollisionObject::hitstop_186`, with compile-time offset checks and unchanged
16-bit storage. Earlier probes retain the neutral `candidate_output_2a`,
`fighter_output_2c` and `result_186` spellings. The complete PAT loader unit
and the 1,579-byte general-hit resolver replay exactly after the field-name
change. Both accepted object-response siblings remain exact. The reply itself
still differs in the same two opcode bytes; naming the fields adds no exact
credit.

### Collision hit budget (2026-12-14)

Geometry preparation copies the live byte at object `+0x184` to
`+0x1A0` (native instructions `0x0045C515` and `0x0045C548`).
The collision dispatcher tests the live byte for nonzero at `0x0046DBAB`;
the collision phase checks it before admitting active candidates.
The interaction publishes snapshot minus one to the live byte, as do
the clash branches. These observations support the remaining-hit-budget
interpretation in the collision-specific object views. The names do not
assert the original source identifier or a single interpretation of this
byte in every character action.

The selected collision object, geometry snapshot and object-clash views
now use `remaining_hits_184` and `snapshot_remaining_hits_1a0`.
Their widths, wraparound and asymmetric cross-source clash assignment
are unchanged. Compile-time offsets are checked. The preparation,
family-1 and family-2 dispatcher, and both response sibling bodies
replay exactly; the 164-byte interaction retains the same two opcode
differences. The separate attack-candidate and character-action views
remain unchanged.

### Remaining-hit owner and late call allocation controls

A byte-sized hit-budget value object with a decrement-and-copy method,
or a copied value decremented through its ordinary operator, preserves
the direct/promoted 164-byte baselines. An integer assignment operator
instead changes the initial status/slot schedule. The same result holds
for signed and unsigned storage and each tested conversion result type.
No additional value-class machinery is selected.

The late-call tests combine genuine effect/frame/facing local values
and both narrow and promoted event transports. None supplies a second
DX definition that yields the desired widened hitstop and preserves the
remaining instructions. Bound effect WORDs still land in AX or CX, or
retain an extra conversion. Promoting both effect arguments does not
alter the hitstop's ECX allocation in the five-difference control.

Parameter and local `register` declarations are codegen-neutral.
Restricting either object parameter produces a 158-byte body by losing
the native prepared-frame reload across the receiver update. Do not
replace the target's alias-visible reads with a stronger alias contract.
See `build/gpt-web/reply5/{hit-count-0,hit-count-24,effect-color-0,late-effect-0,late-effect-20,frame-effect-0,qualifiers}.log`.
These trials used the field names at `dfaa5ac7`, before the hit-budget
rename. The current selected unit has been rebuilt with the new names;
its complete body still differs only at `0x0046C982`.

### Cross-version extension gate and layout controls (2026-12-14)

The read-only SP1 backend trace of the adapted TH123 leaf now establishes
the same late width decision as the TH105 control: the success block has
one CX and one DX narrow definition (physical indexes 10 and 11). Both
are eligible for Sizeext but fail its count gate. This is a compiler
trace of the reconstructed reference leaf, not the compiler state of
the original executable. In the native TH123 leaf the CX load is widened.
The raw TH123 exact-unit scan finds 121 comparable load/WORD-store pairs;
the long frame copy/assignment runs provide repeated-register controls,
and the resource-step routine at 0x00463A00 uses its copied value in
subsequent signed division. Neither explains the isolated reply width.
See `build/gpt-web/reply6/th123-trace/color-th123-width.log` and
`reference-scan.log` beside the trace directory.

New source trials preserve the two- and five-byte baselines when using
template member access, checked 1/2/4-byte packing, or live scalar
assignment expressions. Explicit little-endian reconstruction from
two byte fields instead adds loads and shifts; do not replace the
native WORD member. Capturing the hit budget, frame, hitstop and debit
in overlapping lifetimes gives EDX with the wrong frame register
(ECX), or EBP and a larger prologue. Local frame-pointer restrict
qualifiers do not recover the target sequence. The remaining documented
processor/architecture switches likewise preserve both baselines.
See `build/gpt-web/reply6/{templated-0,pack-0,payload-order-0,payload-frame-0,assignment-0,byte-decode,remaining-profile}.log`.

Keep the selected natural source and pinned profile. The repeated
width decision in the two version controls warrants distinguishing
an original compiler-revision difference from a source lifetime
difference; neither explanation has been established. Do not repeat
the closed packing, scalar conversion or template-access controls.

### Predicate ABI and late event conversion (2026-12-14)

The real 398-byte group-A/B predicate independently matches with int,
unsigned int, long and unsigned long results. A 16-bit result changes
the body to 399 bytes; bool changes it to 400. Every independently exact
full-width alternative retains the response's original two/five differences.
Keep the current full-width predicate ABI and nonzero test.

The address-taken short event local produces an early full-width
MOVZX EAX from frame +0x44, followed by the separate sign extension
for dispatch. The unmodified backend trace confirms that it already
has the 32-bit destination before Sizeext; the only narrow definitions
in that block remain the AX debit and DX hitstop, one each. Thus the
second conversion cannot supply the missing narrow DX definition.
Combinations with the effect argument's local value do not recover the
required sequence. See `build/gpt-web/reply7/color-event-pointer-gates.log`
and `predicate.log` / `event-stage-0.log` in the same directory.

Defining the response inside the actual context class, or inline
outside it, with the real family-2 caller before/after the definition
does not change the direct baseline. Explicit-inlining mode leaves an
extra local construction call in three promoted controls; those are
rejected. Named flag bitfields and an aligned 8/8/16-bit destination
record likewise preserve the narrow copy. These controls require no
selected source or toolchain changes. See `inclass-fixed.log`,
`flag-layout.log`, `dest-pair.log` and `control-flow-0.log`.

### Root ABI and independent real CIL providers

A scan of recognized function bodies in both reference executables finds
the same distinction at the exact frame and destination offsets: the
general-hit resolvers copy the source hitstop with a narrow MOV, while
the A/B reply leaves use MOVZX (TH105 0x0046C982 and TH123 0x0047B69E).
See `build/gpt-web/reply8/scan-siblings.log`. This is a bounded
recognized-function scan, not a claim about unreviewed code.

Actual reference parameters (not pointer aliases inside the body) retain
the 164-byte two/five-difference controls for all three pointer/reference
combinations. Byte-sized return alternatives do too; WORD and DWORD
returns change the epilogue. Signed hitstop storage with explicit
zero-extension restores the same five differences, not a new allocation.
The predicate-conditioned publications and typed effect-index member
conversions likewise do not improve the selected source.

A fresh split CIL link uses the current response body plus independent
geometry, event/effect and family-2 caller translation units. With
explicit-only inlining in the three providers, the root retains 164 bytes
and its two opcode differences. Default inlining instead produces 193
bytes. The secondary-provider comparisons are rejected by the primary
CIL ownership check, and the sibling pair response is not exact in either
diagnostic link. Keep the selected ordinary COFF unit; its two accepted
siblings still replay exactly. Logs and build inputs are in
`build/gpt-web/reply8/`; neither link replaces the selected unit.

### Collision facing type and early local-copy elimination

The constructor-backed animation state places its signed facing byte at
object +0x104. Geometry preparation tests that byte against zero with
signed branches. The A/B reply instead zero-extends the byte at
0x0046C9AE when passing the effect direction. The collision object view
now stores a signed char and explicitly converts to unsigned char at
that call boundary. This preserves the observed byte representation
and agrees with the other animation/geometry views; it does not change
the hitstop instruction. The two accepted response siblings and all
five other direct CollisionObject consumer units replay exactly.

Read-only backend traces of a named narrow local and an address-taken
narrow local establish that both are already reduced to a memory-to-memory
WORD assignment before SizeOpt. In contrast, the promoted-reference
control retains the conversion and independent register value. The
remaining problem is therefore not the absence of a source local
declaration, but preserving an independent narrow value through the
early global optimization without changing the target schedule.
See `build/gpt-web/reply9/ir/{local,address,promoted}-early.log` and
`ir-trace.log` in its parent directory.

Disabling global optimization enlarges the direct body to 222 bytes.
Callee noalias/nothrow and exception-specification controls preserve
the two/five-byte residuals; scoped publication objects add loads.
Checked and unchecked SDK copy algorithms retain extra memory-move
calls or larger bodies. None is selected. See
`build/gpt-web/reply9/{profile,attributes,scoped,copy,facing}.log`.
These are diagnostic trials against the parent of the facing-type commit;
formal selected-unit comparisons after that commit are beside them.

### Actual owner and combined late argument controls

Replacing the collision view with a typedef of the constructor-backed
`AttackObject` itself (rather than a derived view) retains the narrow
and promoted 164-byte baselines. Both `PatRecord88 *` and `FrameData *`
with a checked static downcast, and direct, borrowed state and frame
access, were compiled. The actual decorated predicate identity is
resolved from the produced object. No owner replacement is selected.

Combining a reloaded frame pointer or frame-slot reference with genuine
event WORD transport, a bound effect WORD and the signed-facing byte's
unsigned conversion still cannot provide the second DX definition.
The 54 controls use AX/CX for the effect WORD or generate additional
frame reloads. Both local TH123 compiler trees have the same compiler
file hashes as their corresponding TH105 RTM/SP1 trees, so they do not
offer an independent backend revision. Evidence:
`build/gpt-web/reply10/{actual-owner,late-values-0,late-values-18,late-values-36}.log`.
Do not repeat these owner/argument permutations; the unchanged selected
response unit remains the two-byte baseline.

### Historical 2008 discriminator

The archived source and comparison ledger at `dce97d18` (parent of the
canonical-target reset `c10b80ae`) describe the earlier executable with
SHA-256 `49c23d9467b9927ba687ed2b873c4bc2d2f39ddadc9f55051ccf10172c0b7c11`,
PE timestamp 2008-09-22 11:41:47 UTC. Although the old target manifest
mislabels it 1.06a, the [developer's release log](https://tasofro.net/log2008.html)
dates 1.06 to 2008-09-23 and the [2011 log](https://tasofro.net/log2011.html)
dates 1.06a to 2011-10-27. The old `config/functions.csv` row at
0x0046BF20 and `docs/BATTLE.md` (removed in `0c6976a3`; `git show 0c6976a3^:docs/BATTLE.md` recovers it) lines 578–589 explicitly report 162/164
bytes and the same MOVZX/MOV residual at offset 0x52. This is historical
record evidence, not a new comparison against the missing old executable.

The retained old ObjectResponses.cpp and its independent frame-view header
were extracted from Git into a scratch directory and recompiled with the
current pinned SP1 and RTM toolchains. Both complete bodies match the
current canonical 1.06a body except at 0x0046C982–83. See
`build/gpt-web/reply11/historical-replay.log`. The older observation means
a backend change introduced only for the 2011 rebuild cannot explain the
origin of this instruction choice. Microsoft's 3080 (November 2008),
4025 (March 2009) and 5587 (November 2010) compiler releases all postdate
the old executable. If pursuing a compiler-revision explanation, prioritize
an authentic pre-September-2008 backend, for example the documented
[KB936142 revision 870](https://legacyupdate.net/kb/article/936142/fix-a-visual-c-application-closes-unexpectedly-when-you-try-to-compile-the-application-by-using-the-gs-flag-in-visual-studio-2005)
from April 2007. No such additional compiler binary was available locally;
the documented GS defect does not establish the cause of this residual.
The target and the active toolchain remain unchanged.

### Private call boundary and mixed COFF/CIL control

The actual family-2 dispatcher calls the reply at 0x0046DC38 and
0x0046DCF4. Removing the reply's export from the merged CIL control lets
default inlining erase the separate root. With an explicit noinline
diagnostic declaration, LTCG retains a 136-byte private body receiving
the objects in ESI/EDI and context in EBX; the target uses ECX and two
stack arguments. Its hitstop load is still narrow. Neither private
form satisfies the strict caller/body comparison.

Compiling the actual dispatcher as an independent ordinary COFF input
forces the unexported CIL leaf to retain its conventional calling
convention. The complete 164-byte body then has the same two differences
after diagnostic replay of the four actual map-resolved call destinations
at offsets 0x22, 0x73, 0x90 and 0x97. The configured strict witness
rejects the COFF caller's ownership, and the pair sibling differs at
entry. This is a diagnostic only, not a new accepted build. See
`build/gpt-web/reply11/{private-natural,private-noinline,mixed-natural}.log`
and `mixed-natural-body-diagnostic.json`. The selected ordinary COFF
response unit remains the authoritative comparison.

### PCH and return-contract discrimination

Real `/Yc` and `/Yu` builds with both RTM and SP1, using the collision header
alone or with standard library and SDK headers, retain the two/five-byte
residuals in all twelve comparisons. The effect wrapper also matches its
100-byte target when forwarding the underlying virtual emitter's pointer
return, and the reset matches its 23-byte target when returning the last
assigned integer. These alternatives do not change the reply body; the
native code does not establish either alternative return contract.
Keep the selected void declarations. Packing the existing event/effect
words into an alternate DWORD view and extracting each half likewise
reproduces the original residuals.

Among 599 retained 164-byte scratch payloads with at most eight differing
bytes in the first 25 bytes, only 43 distinct payloads were found; 441
were the ordinary two-difference or promoted five-difference baselines.
No retained payload has the target four-byte hitstop load at offset 0x52.
This makes another undirected spelling sweep low value. A genuinely new
compiler revision or source-backed lifetime hypothesis is needed. Rebuild
logs: `build/gpt-web/reply12/{return-provider,pch,event-pair}.log`.

### VC7.1 compiler-generation discriminator

The target's Rich header also contains build-4035 records, so the
possibility of an older compiler for this leaf was tested independently.
The existing reference-repository VC7.1 Professional and SP1 compilers
produce identical 165-byte direct bodies under /O2, with 127 unequal
positions in the common prefix; /G7 or /arch:SSE2 changes the length
to 166 and retains the narrow DX load. The promoted control widens to
ECX instead. Both previously exact response siblings regress under
these profiles. The available VC7.1 Standard compiler also fails to
recover the native optimized shape. These results support keeping
VC8 rather than introducing a new compiler profile on the basis of
Rich metadata alone. They do not prove the compilation origin of
every old-toolset input. See `build/gpt-web/reply13/older-compiler*.log`
and `vc71-processor.log`.

An independently implemented setter returning the previous hitstop,
including a genuine std::swap variant, does not explain the width:
discarding its result produces either a larger 170-byte direct body
or the existing 164-byte/five-difference promoted body. The ordinary
assignment-return setter retains the original residual. Keep the
plain field assignment; see `setter-exchange.log`.

Microsoft's published file table also identifies an x86 C2 14.0.50727.881
from May 7, 2007 ([debugger line-number fix](https://support.microsoft.com/en-au/topic/fix-the-visual-studio-2005-debugger-highlights-the-wrong-line-when-you-debug-an-application-that-was-created-by-using-the-managed-c-project-template-caeaabc8-5183-0c5e-428f-d11199845cf1)).
This is another pre-September-2008 revision worth distinguishing from
the installed SP1, but no verified binary was recovered or executed.
The release description is not evidence that it changes this load.

## Where VC8 widens a matching WORD copy

The exact geometry preparation at `0x0045C500` gives a useful comparison.
Its state and action snapshots each copy a WORD through AX, but the emitted
loads at `0x0045C508` and `0x0045C522` are `MOVZX EAX`. The compiler trace
shows that neither is widened by `Color` or local register assignment.
`Sizeext` widens both when it sees two qualifying AX definitions in the same
basic block and confirms the full-register writes do not conflict.

The response has one qualifying DX definition for the reply and one AX
definition for the debit. Neither reaches the threshold. The later event
and effect loads already define EDX, so they do not count as DX writes.
Copying the signed-destination cast from geometry preparation leaves the
response unchanged. Narrow locals and layout-preserving bitfields for the
event and effect inputs also leave the two-byte residual. Making the event
sign extension explicit with shifts folds back to `MOVSX` and does not
widen the reply. Splitting the event read with a two-byte `memcpy` adds
three bytes, but still leaves the reply as `MOV DX`. Keep the selected
source; the exact geometry comparison shows why identical WORD-copy syntax
need not emit the same load. See
`build/goal-21/response/color-extension-gates-{geometry,response}.log`, the
`*-size-extension-replay.json` files beside them and
`build/goal-100/reply-event-representation.log`.

A linear scan of the accepted authored bodies found three other adjacent
widened copies. `0x0045B2A6` reuses AX for the counter division; `0x004605EE`
uses it for the chained health assignment; `0x0043E39D` is in a block with
multiple AX loads for the scene's input records. None shows an isolated
WORD-to-WORD assignment lowering to a widened EDX load. The scan output is
`build/goal-100/reply-word-copy-controls.log`.

### Late extension counterexample (2026-12-14)

A source-backed two-byte value object for the effect argument (`+0x46`)
can leave its load as `MOV AX` until `Sizeext`. The read-only C2 trace of
that variant counts two AX definitions in the success block (the debit
and effect, physical register index 9), but only one DX definition
(the hitstop, index 11). The pass therefore widens the earlier debit
load to `MOVZX EAX`; its liveness check rejects extending the later
AX definition. The candidate is 167 bytes, with an additional register
conversion before the effect call. This establishes that the count spans
the event call, but not that the extra effect conversion can disappear.
The unmodified compiler subsequently runs final lowering and late global
optimization; neither removes it in this control. Ordinary local WORD,
union and scalar transport of the event argument folds back to MOVSX;
address-taken forms retain an extra conversion. The widened hitstop
remains blocked on a DX width decision without additional instructions.
See `build/gpt-web/reply4/color-effect-width-gates.log` and `event-0.log`,
`event-16.log`, `effect-counts-0.log` beside it.

As a separate source-shape test prompted by the TH123 leaf, splitting the
TH105 guard from the complete response leaf (or just its success tail)
leaves an extra local call with ordinary inline visibility. Forcing actual
inlining in the scratch control reproduces the direct 164-byte baseline,
including its two-byte discrepancy, for member and free functions with
pointer/reference arguments. No helper is selected. The experiments
precede the hitstop field rename; the original field spellings can be
reproduced from the parent of `93aab6c7`. The trace above uses the renamed
fields and the same checked layout.

## Native execution and counterexample

original 46DFF0 parent in the established bounded environment. Pair entries then
execute the real target predicate 46BCA0, AABB extent 46B3B0 and reset 46B6C0; no
predicate/hit/extent/game return is supplied by a callback. Pair code and resource
pages remain read-only; writes are guarded to the arena, stack and one SEH cell. The
pair itself must perform no allocation. The parent seed's limited
node-allocation/free environment is disclosed in the parent audit. The subsequent
parent v2 review initializes the target-pinned source 168 bindings and rejects
non-SEH zero-page reads. Pair codegen remains 557/542.

The final 2638 cases contain:

- 2401 overlapping combinations of four signed words from
  `[-32768,-2,-1,0,1,2,32767]`;
- 49 separated-box misses;
- 160 focused branch cases with independent source bytes 0/1/2/255;
- 28 valid identical-pointer cases with common priorities/source bytes.

Each entry resets the original-parent snapshot and compares all 128KiB of arena
state, ordered direct calls, MXCSR, actual RET/ESP, nonvolatile registers and
restored x87/SEH state. Deliberately nonzero result/slot and extent seeds expose
preserved-state paths. The complete result is **0/2638 mismatches**, all 137
target and 139 source instructions visited, all eight physical returns on each
side visited. This includes 46CB74, missing from the preceding dispatcher audit.
The real predicate runs 2638 times per side; actual extent/reset routines run
2589 times, while 49 predicate misses bypass reset.

A source negative control changes only the cross-source slot to the tempting
left-source expression. It fails **12/219 smoke cases**, with equal call traces
but different left slot 184. Thus the new domain detects that semantic error;
instruction coverage alone would not establish this sensitivity.

The matrix uses prepared single, axis-aligned boxes. It does not validate every
oriented/compound predicate path, startup, invalid geometry or arbitrary game
state. Full pair instruction coverage and finite native equality establish
neither universal behavior nor canonical exactness. The audit reports existing
object producer verification as false; fresh formal producer evidence is kept
separately. Smoke 219 and full 2638 reuse inputs and are not additive coverage.

## Analysis safety and reproduction

IDA preflight still reports the wrong imported executable and supplies no
semantics. Direct Ghidra uses one 128MiB/nice10/CPU0 read-only process, re-attests
file/imported SHA, entry, all mapped text, the 542-byte root and both exact
inbound calls, then reads back the ECX/two-pointer and full-EAX predicate views.
The first disposable signature attempt fails a return-storage resize; it is
corrected before any decompiler result is used. The successful receipt has no
error, and all nine primary database hashes stay unchanged across both runs.
Accepted raw facts remain durable here/in the ledgers; decompiler output is
only a private hypothesis. No factory adapter or target byte patch is used.

```bash
python3 scripts/build.py --unit cross-v106a-object-responses --compare --json
python3 scripts/validate-tracking.py --require-target
python3 scripts/ci.py
git diff --check
```

The formal mixed probe returns 1 for its two disclosed nonexact members; the
accepted 147-byte member remains exact. The selected native audit returns 0; the
deliberately wrong source audit returns 1. This checkpoint adds source coverage only,
**zero exact bytes**. The parent 46DFF0 remains 1449/1452 with its separate+559
residual. No cold aggregate replay or new aggregate percentage is claimed.
