# Fighter battle reset 0x00460200

## Native sequence deque

The two calls to `0x0045FC80` now come from the SDK's `deque::clear()`,
and the out-of-line read at `0x004399C0` comes from its checked subscript.
`cross-v106a-sequence-enqueue` explicitly instantiates the real
`deque<FighterSequenceSlot>::_Tidy` and compares all 135 bytes, including
its `IColor` vtable relocation and both `operator delete` calls. The existing
114-byte `push_back` and 94-byte checked subscript also replay exact. These
are generated providers, not authored matches.

The byte copied at `0x00460554` is the selection deque's narrowed size:
`Fighter+0x4F0 + SpellDataOwner+0x34 + deque+0x10 = Fighter+0x534`.
The exact `set_sequence_mode(0)` immediately before that load replaces the
selection deque with the loaded spell IDs. Reading `.size()` through the
Fighter storage view and narrowing to `signed char` reproduces the native
byte load. Reusing the previous call's local receiver for the size instead
keeps the receiver live and changes the prologue or branch entry.

The full reset still emits 1,247 bytes with the same 13 differences at
`0x004605DD` and later. The same-source `fighter-input-phase` remains exact.
Replays are in `build/fighter-battle-reset-work/sol76-final-*.json`.

## Actual action virtual interface, 2026-12-02

Using the existing `AnimationSequenceObjectView::set_action_and_finalize(short)`
virtual interface reduces the complete reset from **25 to 13 unequal bytes**,
with the same **1,247-byte / 290-instruction** extent. The first mismatch moves
from `+853` to `+989` (`0x4605DD`). Full relocation replay gives candidate
SHA-256 `24c441f27d17b2f5627838d41e1957cb8a87cb3136cd4b74792d94ac514d789c`
against target
`128d06d3b0200ca588b3edcb8a208df463546771ef8fdf8d82ae11b51821dd64`.
It remains nonexact; exact totals are unchanged.

Fresh raw-PE reads of all fifteen Fighter primary vtables confirm that slot
`+8` is `0x45BFE0`. That independently exact 26-byte implementation calls the
exact 22-byte `0x435200` setter, which consumes a signed word, then returns
`finalize_action()` through EAX. The source now uses this real `short`-argument,
`int`-result virtual declaration at the reset and both action-700 calls. Its
result is ignored by this caller. The manual `void`/`int` function-pointer
interface, captured vtable slot and force-inlined dispatch wrapper are removed.
A compile-time check relates the Fighter and animation-view action offsets.

The original CL/AL copy, preparation-loop registers and early deque-address
placement now agree. The remaining differences are EAX/EDX choices in these
instruction groups:

- `0x4605DC..0x4605E2`: deque block pointer and signed record-ID argument.
- `0x460660..0x460663`: the second signed record-ID argument.
- `0x46066F..0x460685` and `0x460696..0x4606A2`: the stored record value and
  the two independent virtual-call targets.

Narrowing only the old function-pointer parameter to `short` retains all
25 differences. Using the actual virtual member through the old inline helper
or directly gives the same 13-byte candidate; the direct calls are retained.
Replacing the three single-use sequence pointers with immediate expressions is
also byte-neutral and is not retained. Read-only SP1 `Color` tracing shows the
first named front pointer selected into EAX with priority 40 and reference
count 4; the completed traced object reproduces all 13 differences. That
observation does not yet explain the later temporary-register choices.

The accepted same-source consumer `fighter-input-phase` (`0x464200`) was rebuilt
and remains exact across all 136 bytes. Tracking and basic CI pass; the latter checks 465 syntax files
and records its result in `build/fighter-reset-work/local-ci.log`.
Other current evidence there includes `formal.json`, `current-diff.txt`,
`input-phase.json`, `vtable-slots.txt`, the bounded control comparisons, and
`current-color-trace.txt` with its `trace.py` / `color.gdb` reproduction commands.

The next question is the EAX/EDX allocation of the signed lookup arguments and
late virtual targets under the recovered interface. The original 25-byte
CL/AL cascade is no longer the current blocker.

### Temporary-register rotation, 2026-12-02

Hardware watches now identify the three remaining signed-word conversions'
physical assignments in `RegAssignDsts`, at the write `0x10BDA6D8`, rather
than in `ChoosePhysReg`. The two lookup arguments become EDX; the record value
becomes EAX. The complete traced COFF still reproduces the 13-byte candidate.

A second read-only probe records `_RegMap` and `_NextIntPos` immediately before
and after these operations. **EAX is free for both lookup arguments.** Their
allocation starts at `0x10D0CFD8`, the EDX entry of the integer preference list;
after choosing EDX, `RegAssign` wraps the cursor to `0x10D0CFD0` (EAX). The
record-value conversion later starts there and chooses EAX. This supersedes
the hypothesis that the live front pointer alone blocks EAX for the arguments.
The upstream selection of that pointer into EAX remains independently observed.

The backend resets `_NextIntPos` to the start at `0x10BDA34F` inside
`RegSimpleAssignBody` for each function. Reordering earlier functions in a TU
cannot directly seed this cursor. The unresolved input is the sequence of
allocations inside this function before the remaining instructions, including
temporaries that later disappear.

Three source controls all preserve the complete 13-byte candidate: use the
existing `ICharacterObjectManagerRuntime::release_all()` interface for the
owned manager, read the two `SpellRecordCopyShort::value` members directly,
and use `(begin() + 0).operator->()` for the three-check front access. None is
retained. Evidence and commands are `temporary.gdb` / `temporary-trace.txt`,
`register-map.gdb` / `register-map-trace.txt`, `register-map-diff.txt` and the
three corresponding control comparisons in `build/fighter-reset-work/`.

The retained complete FighterInitialization.cpp body was corrected at this
checkpoint but remained unselected and nonexact. It has since been selected
and classified as authored; it still has no exact credit. The original
Japanese 1.06a target is 1247 bytes, ending atRET0 at 4606DE. Three returns include
two independent virtual action700 tails. The native EBP value seen by IDA is a
conditionally saved local, not a usercall argument.

Fresh target metadata/entry/mapped bytes/inventory attestation and raw decoding
precede the scope. The direct IDA launcher still lacks mcp 1.26.0. Decompiler output
was used only as a provisional guide.

## Corrected source and independent evidence

- Default state 4B8 reads the already attested g_fighter_state_4b8_default6FA880,
  not the stale 6E4E20 literal.
- Sequence mode 432520 is the accepted SpellDataOwner::set_sequence_mode byte
  member. Its receiver is Fighter+4F0 on both branches. The old stdcall
  declaration omitted ECX and is removed.
- Sequence clear 45FC80 is a no-argument member operating on the native 20-byte
  deque header; its native body destroys sprite members and releases blocks.
  The earlier declaration-only receiver view has since been replaced by the
  exact SDK provider above.
- The native first-element access has three checked-iterator predicates.
  The real VC8 deque begin()[0] reproduces these checks without manually
  copying the STL guards. Bare *begin() omits one guard and is not selected.
- Native 4605EE loads health once, stores maximum 176 then current 174. The chained
  assignment preserves that publication and removes the old repeated load.
- Signed record IDs below 200 take the lookup branch; the other path writes-1.
  Both independently issue virtual action700 before returning, as shipped.

All other sparse stores and helper calls retain the observed order. The first
833 target bytes already matched after correcting the global, before the
sequence-mode/iterator work. No artificial locals, volatile accesses, fake
returns, assembly, target arrays or register coercion are used.

## Comparison and limits

Initial corrected-global isolation 1231; real mode member 1240; native *begin()
1209; full iterator subscript 1251; actual one-read health publication and branch
ownership 1247. Final source is 1247/1247 with 25 unequal byte positions, first
+853/460555, SHA-256
7b568c7c4fd87bcb204175e355f3e5e86c27add1df6a7d5a8003cf6c731ba31a.
This improves the historical 29-difference note, but is not exact.

Remaining differences are CL/AL and other caller-saved register allocation,
the independent deque-address LEA placement, and virtual-call register choice.
Using an actual clear member rather than the ABI-equivalent one-argument
fastcall leaves these 25 differences unchanged. Do not infer original nominal
type or LTCG impossibility, and do not continue spelling controls absent new
independent lifetime evidence.

Only this source's directly affected accepted fighter-input-phase unit is
freshly rebuilt and canonically compared. It remains exact. No whole corpus is
rebuilt. formal-public.json records the full root mismatch; affected-unit.json
records the accepted consumer. No gameplay execution is claimed.
The final local gate is local-ci.log in the same scope.

## 2026-11-03 source registration

The complete retained source is now selected by the reproducible
`exact-first-fighter-battle-reset` unit. A fresh pinned build gives the same
1247-byte canonical candidate and first mismatch at +853, with SHA-256
`7b568c7c4fd87bcb204175e355f3e5e86c27add1df6a7d5a8003cf6c731ba31a`.
It is still nonexact and earns no matching bytes.

The original whole-body hash and the native call at 4776D3 from the exact
346-byte Fighter extended reset establish authored ownership independently of
source similarity. The generic origin rule checks that body and edge. The
complete raw CFG closes 290 instructions and three returns; the function has
no unresolved indirect or external jumps. This does not establish the
original source spelling or untested runtime behavior. The target-specific
origin rule was validated directly; a full origin census did not finish within
the available factory command window and is not claimed here.
