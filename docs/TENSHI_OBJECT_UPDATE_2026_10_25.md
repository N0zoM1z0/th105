# Tenshi Object update boundary and canonical exact match, 2026-10-25

**Canonical exact match (`exact-first-tenshi-object-update`).** Root `0x0064CD50`
(`TenshiObject_update_action_state`) matches all **41,001** callable code bytes
(40,993 reachable + 8 internal alignment bytes, SHA-256
`d5ed24f23b4e6e385588593fe81b5e9ec83bd77c402fa7a3d387412823e571b2`) and the
complete **41,984**-byte 28-table switch payload (`[0x0064CD50, 0x00657150)`,
983 metadata bytes: 28 tables, 195 destination words, 199 remap bytes, SHA-256
`44fedf398c8bfbf882959b4a8d33f15217a8a4ddca02cdbcb695fd330af82fc4`) under
standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

```bash
WINEDEBUG=-all DISPLAY= WAYLAND_DISPLAY= scripts/repo-python scripts/build.py --unit exact-first-tenshi-object-update --compare --json
```

Key source properties that closed the root on the MI typed view
([TenshiObjectUpdate.hpp](../src/characters/tenshi/TenshiObjectUpdate.hpp),
[TenshiObjectUpdate.cpp](../src/characters/tenshi/TenshiObjectUpdate.cpp)):

- **MI `TenshiLifetimeBase` (`+0x330` `retire()`) + `TenshiAttackBase` (`+0x000`)**
  with **`TenshiSurfaceView::fill_stage_surface_range(float, float, float)`**
  as `__thiscall` on `+0x130` (`0x00434EE0`) and typed owner arrays
  `terrain_y_7a4[8]`, `pillar_x_7c4[12]`, `pillar_y_7f4[12]` plus `switch
  (sequence_index_13e)` in `960`/`961`/`962` and one shared `float fill_x`.
- **`float p584[4]` in `case 801 seq 4`** (`p584[3]` holds the loop angle while
  `p584[0..2]` are passed with count 3), closing the 4-byte stack gap and
  snapping `sub esp` from `0x2b0` to exact `0x2a8` and all 53 packet slots.
- **Natural `for` loops, zero synthetic alias locals, and `if/else` layer
  spawns** across the 28 actions (snapping the `-672 <-> -680` scalar/qword
  bucket order), splitting `case 848` `547/548` vs `414/415` so `CONST(3)`
  takes `edi`, and writing `case 900 c1` as `if (word_364 == 0) ... else ...
  break;` to raise the `SCALE(*0.95f)` rounding temp weight into `esp+0x20`
  and prevent false tail-merge in `900 c3`.

`scripts/coff_switch_payload.py` allowlists `lea ebx, [ebp + disp]` scheduled
between `cmp` and `ja` (`case 848`) and volatile `edx` CFG register bounds
(clobbered by any call, matching `case 851`).

Historical boundary and ABI notes follow below.

## Target observations

Original Japanese 1.06a SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Primary Object vtable 6C670C, slot 28 cell 6C6734 ->64CD50. Same-owner initializer
657150, slot 3C cell 6C6748, is separate source-present/nonexact context only.

Main `[64CD50,656D79)` is 41001 bytes, SHA-256
`d5ed24f23b4e6e385588593fe81b5e9ec83bd77c402fa7a3d387412823e571b2`.
All 9800 instructions decode;9797 reached instructions cover 40993 bytes. The
three unreachable alignment instructions are 64FFDD:8d4900,65269D:8d4900 and
65561E:8bff (eight bytes). All 67 exits are RET 0, no escaping branches or tails.

Full `[64CD50,657150)` is 41984 bytes, SHA-256
`44fedf398c8bfbf882959b4a8d33f15217a8a4ddca02cdbcb695fd330af82fc4`.
It owns 28 tables/195 destination DWORDs,199 remap bytes at 656DF0 and alignment
656D79:8d4900 /656EB7:90. Seven leading INT3 bytes separate 64CD00's provider.
There is **no trailing INT3 gap**: the last table ends at initializer 657150.
Default 656D6C calls 4351C0 once, ignores AL and performs the aligned RET 0 exit.

Nondefault actions:800,801,810,811,815,816,820,821,825,848,850,851,852,853,854,
855,856,857,900,920,930,940,960,961,962,980,997,998. Primary dispatch stops at 998.

## ABI facts and interpretation limits

thiscall/RET0, `PUSH EBP; MOV EBP,ESP; AND ESP,-8; SUB ESP,2A8`, then saved
EBX/EBP/ESI/EDI. ESI is the primary receiver. Restore with MOV ESP,EBP/POP EBP.
The cause of source-level alignment is not recovered; do not force it with
padding or inert doubles. Write complete natural source before codegen controls.

The 427 direct calls use 22 entries.22 virtuals use the primary Object at slots
0C/14/1C/20; their providers 45C390/45C220/45C180/45C1A0 are independently exact.
The remaining virtual 651AD3 calls **manager slot 04**, with ECX from
`parent+658`, nine four-byte argument slots and RET 36:
`(0, self[16C], 853, x, y, facing, layer, packet, 3)`.
Do not give that call the primary Object slot/purge contract.

Surface helper 434EE0 is stdcall, three float arguments, RET 12. Sequence helper
4399C0 is thiscall, one unsigned index, pointer/reference result, RET4; both
callers use parent+55C as receiver and read the first WORD. This generated
std::deque island is excluded from authored progress. All other direct call
contracts are retained in the private Java/stack recipes and ordinary accepted
provider sources; no new callee implementation credit is implied.

Backward tracing from actual packet and count argument slots closes 97 requests
(85 unparented,11 parented,one direct factory) with 53 bases/652 bytes. No pointer
or count definition remains unresolved under the recorded call/clobber/span
contracts; this is not general alias/path-feasibility proof. Most packets have 3
words, but p244/654639 has 4, p384/65473F has 5, and p520/654AF8 has 4. p520 is
also used with count 3. Preserve per-call counts and independently initialized
words. There are 46 qword stack accesses at relative offsets -680/-672/-664;
the dataflow is not permission to add artificial alignment storage.

## Complete source and first comparison

`src/characters/tenshi/TenshiObjectUpdate.cpp/.hpp` manually reconstruct all 28 actions
and the default. Numeric states, typed offsets and declaration-only call views
remain deliberate. The declaration-only providers receive no implementation
credit. `config/functions.csv` retains 41001 callable bytes and inclusive end
656D78; the full audit compares 41984 bytes through 657150 separately.

The first complete private body compiled under the ordinary VC8 SP1 `/O2` probe
profile with GS disabled, without alignment or register shaping. It naturally
emitted `AND ESP,-8` and frame 2B0. Full 42068 bytes, SHA-256
`278d5bb4a6c1ea1c1361295568e4b8800d600aa286dd136eaf2cde1d4becbc09`, compared
with 39549 unmasked differences; first 64CD58, frame allocation 2B0 versus native 2A8.
This is a full mismatch, not a similarity/acceptance claim.

That first comparison's per-action call census identified missing **physical**
trigonometric sites in 801/820. The source had chosen a layer before one shared
spawn expression; the native branches evaluate sine/cosine separately in each
layer branch. The selected source preserves those branches, native multiplication
association,801's direct cosine doubling,800's intermediate single-precision
random products and its ordered lower-bound comparison. Other actions' call
censuses already agreed. These are scoped source/dataflow corrections, not an
option/spelling grid or a generic codegen recipe.

The initially configured source and an independent fresh build both emit 42916
bytes, SHA-256
`2391a745177fb117c358ee4560c00d24412cdf4f8f8f2e6322a321b61a657083`.
Full comparison has 40643 unmasked differences, first 64CD58; the selected
natural aligned frame is 2C0 versus native 2A8. It has 83 RETs versus 67.
All 28 per-action direct/indirect call censuses agree, but this does not prove
execution equivalence, packet values, source ownership or exactness.

The native six physical frame-call sites have these owner groups:

- the main common exit for 21 actions;
- 810/820/850;
- 816/961;
- 848;
- 960;
- default, which ignores AL.

The initial object has five: its main group also owns 816/960;825 merged with
the default. The 825 correction below moves 825 to the common conditional exit
and leaves default alone.810/820/850,848 and 961 remain separate. A call count
alone cannot substitute for the complete physical-owner audit.

## 825 frame-return correction

A subsequent raw-exit review found an actual source error: native 65024F sends
825's nonzero substates to 64D23A, where 4351C0's AL is tested before decrementing
+330. The first candidate incorrectly ignored AL, merging 825 with the default.
The source now takes the common conditional exit;825's zero-substate early RET
and the default's ignored return remain distinct.

825/default799, ready/nonready frame, modes 0/1. It runs the real 4351C0,
45C1A0/45C220, frame-apply and sprite helpers against a readonly one-block
animation fixture, without injected helper results or transfers. The old object
fails exactly one:825/mode0/ready retains lifetime 10 versus native 9. The corrected
object passes 8/8 with the same actor bytes, helper trace, real RET 0 stack cleanup
and x87 control/top. This fixture establishes only the scoped behavior, not
real-game graph reachability or whole-function equivalence.

The correction changes only the four displacement bytes at candidate 65035C..F.
Full 42916 size, frame 2C0,83 RETs and 40643 differing bytes stay unchanged; the
canonical SHA becomes
`f010343c86c5fe1d36512882fe89caaa1524da64cc03548e80a265d045ce8b55`.
This is a semantic correction despite an unchanged aggregate mismatch count.
Formal/current and independent fresh comparisons use the complete 41984 target.
No exact credit is added.

```bash
# Negative control: old complete object fails one native input.
```

Receipts: `frame-return-build.log`, `frame-return-full-audit.json`,
`frame-return-cold-build.log`, `frame-return-cold-full-audit.json`,
`frame-return-native-paths.json`, `frame-return-negative-paths.json`.

## Caller direction width and 801 cosine transfer

The next bounded observation was a concrete stack-dataflow difference, not a
compiler option search. Old candidate 64D665 writes CL into one byte of a home,
then 64D66C loads the whole DWORD before the 801 request. Native 64D5FE and
64D66A instead use MOVZX from +104. A similar byte-home transfer occurs before
854's request. The old frame has 53 packet bases/652 bytes with holes at
-608/-604/-600/-316; qword slots are -704/-680/-608. Target packets have one
four-byte heading gap, with qword slots -680/-672/-664. Both have 46 qword
accesses, so counting doubles alone does not explain the frame.

The selected local emitter declarations now use the independently exact public
provider's **int-facing view** for 64CCB0/4FCA60. Shared provider source and all
accepted units remain unchanged. A fresh `cross-v106a-character-object-effects`
replay corroborates both complete providers 77/77 and 78/78; the mixed unit
also contains the already-nonexact5F9350 and therefore exits nonzero overall.
This is not an aggregate exact-unit claim. Their historical byte-facing
witnesses also remain valid. This does **not** recover original formal width;

The manager factory slot 04 declaration is separate and unchanged.

Changing only these two local declarations emits 42524 bytes, SHA 670b286a...,
frame 2B0. Its 53 packet bases cover 652 contiguous bytes; qword slots are
-688/-672/-664. The remaining eight-byte frame difference is unresolved.
A second target-backed change keeps 801's cosine result as a natural double
value: the native 4063D0 return goes directly to FADD ST0,ST0 and FADD20, with
no intermediate single-precision store/reload. This removes the old local
float transfer while preserving the table-float provider and its two real uses.

Formal and independent fresh builds of the selected source emit 42508 bytes,
canonical SHA-256
`8b9f620a069775b2093f8970d0e6b1fc12a6e8ea799c82b45f1f9f817583e432`.
Full comparison against 41984 has 40093 unmasked differences, first 64CD58;
frame 2B0,83 RETs and five physical frame calls remain nonexact. All 28
per-action call censuses still agree. The smaller payload is diagnostic
progress, not byte acceptance or a general compiler recipe.

eight 854 prefixes from the actual root and eight 801 loop fragments, covering
both layers, facing 1/255 and stack fill 00/A5. The latter begin at the actual
FLD loop counter after the attested motion/zero-crossing prefix; that earlier
setup is outside fragment scope. Each runs real quantized lookup, floor/FTOL,
MT and bounded-RNG instructions as applicable, and stops at 64CCB0 before any
opaque provider return. A deterministic 3600-float cosine table is a runtime
fixture; its original initialization is not part of this check.

The selected source agrees on all 16 full DWORD argument sets, packet words,
actor state, helper trace, RNG bounds/index and x87 control/top. The old
f010343c object fails four 801/A5 inputs: it supplies A5A5A501/A5A5A5FF where
the native full argument is 1/255. Zero-filled stacks conceal that difference.
This diagnoses the caller's full argument transfer; a byte-formal ABI may
permit unspecified high bytes, so it is not evidence of an in-game behavioral
failure or proof of original int formals.825's eight real RET checks still pass.

```bash
# Old byte-view negative: four full-DWORD request mismatches.
```

The separate unselected `comparison-values` control removes eight named
comparison-value carriers while retaining their expressions. It emits 42508,
SHA 63a555b6..., but retains frame 2B0 and the same 46 qword accesses/three slots;
its comparison direction changes do not close the stack question. Do not repeat
this carrier question without independent evidence. No flags, padding, dummy
locals, forced alignment or acceptance criterion changed.

Receipts use the `int-view-*` prefix: formal/cold build and full audits, request
and 825 paths, plus `int-provider-witness.log`. Private `facing-int`,
`cosine-value` and unselected `comparison-values` sources/objects and their
frame/packet traces remain under the same ignored analysis/build directories.

## Specific semantic limits

**Observed:** 821's native x87 calculation at 64FD93..64FDAE adds parent-y and 100
before adding the sine product. The worksheet's flattened association is not
source authority. The source retains the observed association. Repeated calls
and receiver/heading capture epochs remain visible.

**Observed ambiguity:** 900's selector-zero branch 653294 only assigns the
lifetime 60. At 65329F..6532A3, burst interval and limit reload a scratch home;
other selectors 1/2/3 set interval 60, lifetime 180/240/300, limit 2/4/5 and
burst-count10/12/16. The out-of-range selector branch also lacks initialization.
The candidate retains ordinary uninitialized controls rather than inventing
values. Native executions may observe scratch reuse; deterministic behavior on
those paths and original source intent are **unknown**. No equivalence proof or
exact claim covers them.

`g_update_selector` is deliberately temporary: absolute DWORD6FA894 already has
repository `g_match_identifier` provenance. Its gameplay meaning has not been
recovered here; calling it difficulty would be an inference. Weather reads are
DWORD6FA890 and mode reads are BYTE6FA88F. Each new literal/global binding is
isolated in `_tenshi_object_update_*`; no existing accepted unit, shared header,
compiler flag or relocation binding was changed.

## Reproduction and next bounded question

```bash
scripts/repo-python scripts/build.py --unit exact-first-tenshi-object-update --compare --json
```

The first and third commands currently return nonzero for the measured mismatch.
The full audit replays every section relocation, verifies both target hashes,
closes the complete CFG, verifies all 28 tables/199 remap bytes, the aligned
default exit, adjacent independent initializer and exact unreachable alignment.
It also records per-action and physical call ownership separately. Synthetic
negative controls exercise metadata truncation, escaping destinations, default
restoration and the distinction between per-action counts and physical sharing.

The private recipes retain the raw facts, attested Ghidra worksheet, first body and
branch-control source. Reports and private material are not committed.

This bounded width/transfer question is checkpointed. The comparison-carrier
question did not close frame 2B0; retain it rather than repeating a carrier grid.
Next inspect the still source-missing YoumuObject53CEA0 independently, starting
with its provisional boundary. Do not reduce a frame with padding, inert locals
or forced alignment. None of these standalone differences proves LTCG
impossibility.

## Action 900 speed gate, 2026-11-05

The two target speed checks at `0x653084..0x6530A2` enter the trailing-effect path when either speed is at least 3 or unordered. Ordinary `>=` omitted the unordered case. The source now expresses the observed branches; the focused candidate reproduces `test ah, 0x41; jne` at `0x65EC..0x660A`. The complete 41001-byte root remains non-exact (candidate section tail 42508, first mismatch +8); no exact credit is claimed.

## Action 997 landing gate, 2026-11-05

The target at `0x656939..0x656946` performs its landing reset only when Y is ordered and at or below zero. The earlier negated greater-than condition also reset an unordered Y. The source now uses ordered `<=`; the focused candidate emits the same `test ah, 1; jne` continuation at `0x9E0F..0x9E1C`. The full 41001-byte root remains non-exact (candidate section tail 42508, first mismatch +8); no exact credit is claimed.

## Object 940 half-spread lifetime (2026-11-05)

For owner mode 4, target `0x654866..0x654890` sign-extends the short spread, computes half of it, rounds that product to float, adds the stored heading, saves the sum as double, and then calls the random selector with the signed spread. The prior source used a short local and kept the half product unrounded. An int snapshot plus a float half-spread now produces the observed local `MOVSX`, float store/reload, heading addition and double save in the candidate (`0x7E40..0x7E6A`); stack offsets and the rest of the root still differ. Every signed 16-bit value multiplied by one half is exactly representable as float, so no normal numerical difference is claimed. The whole object update remains nonexact.

## Action 920 sequence 10 height threshold (2026-11-05)

Native `0x6540EE..0x65418A` compares 255.0 against the related object's
height. A height equal to or greater than 255 takes the zero-alpha path and
does not update scale or test the related object's state. A height below 255
enters the calculation and may advance this object's state. The previous source
used `height <= 255`, incorrectly taking the calculation at equality. The
source now expresses the native condition as `!(height >= 255.0)`. This also
preserves the native branch direction for an unordered comparison; the later
float-to-integer conversion on such an input is not claimed portable or tested.

The focused pinned-VC8 candidate emits the native `test ah,0x41` condition at
`0x76E5`; its inverted branch layout is equivalent for the four x87 comparison
outcomes. The complete root remains nonexact, section tail 42,508 bytes and
compared SHA-256
`99476771f68fe2af5c2d55cb268d9d26bb3b6c77ad05ae7eb7158bd099736f2b`.
No whole-function or exact-byte credit is claimed.

## Direction and counter comparison boundaries (2026-11-06)

For action 848 sequence 0, native `0x650363..0x65038C` writes direction -1
for an angle from 0 through 180 inclusive, and +1 outside that range or when
unordered. The old source used `angle <= 0` in the +1 condition, so exactly
zero selected the wrong direction. Zero can also be produced by the preceding
360-degree wrap; no claim is made about its frequency during play. The source
now preserves both endpoints and the native unordered branch. The focused
candidate emits the corresponding `test ah,0x41` and `test ah,0x1` conditions
at offsets `0x36C2` and `0x36D5`.

For action 920 sequence 9, native `0x65401F..0x654052` resets the owner's
counter above 10 or when unordered, and increments it otherwise. The earlier
ordered `> 10` instead incremented an unordered value. The source now uses
`!(value <= 10.0f)` and the focused candidate emits `test ah,0x1` at `0x75FA`.
This does not establish whether unordered values occur in ordinary play.

The full root remains nonexact, section tail 42,508 bytes and compared SHA-256
`42fa3ca657e4a405155c252e862becd9b3aa2cb6af4202200a7e7016e00de350`.
These local corrections add no exact-function or exact-byte credit.

## Action 940 sequence 14 count guard (2026-11-06)

At `0x6555E9..0x6555FF`, native retires when motion parameter 3 is less than
the object's count at `+0x370` or the comparison is unordered. The earlier
ordered `<` guard continued on an unordered value. It now uses
`!(parameter >= count)`, retaining the same finite-value decisions. Normal
play reachability of unordered values is not established. The focused
candidate's reversed-operand comparison at `0x8B64..0x8B6B` has the same four
comparison outcomes. The full root remains nonexact, section tail 42,508 bytes,
compared SHA-256
`4cb4dd944f75ebe130856e45f2fd47d0aaf1becad2f89cb4f9d6992ac4af34b9`.
No complete-function or exact-byte credit is claimed.

## Timer comparison precision (2026-11-06)

At `0x65574F`, native loads the signed timer with `fild` and directly compares it with parameter 4. Source now converts the timer to double rather than float before that comparison, avoiding premature rounding of large integers. Normal-play reachability of such values is unknown; the focused body remains nonexact and no exact credit is claimed.

The sequence 9/10 threshold at `0x6552C6..0x6552E4` likewise converts the signed timer directly with `fild` before comparing parameter 1. The source now avoids a preliminary float conversion there too; this adjustment leaves the focused candidate hash unchanged. The same reachability and nonexact limitations apply.

### Action 800 integer gates

The original phase-2 frame gate at `0x64CEF3` compares against 1, and the phase-4 signed-byte gate at `0x64D06D` compares against 3. Equivalent source forms recover their local compare-and-branch sequences. Integer behavior is unchanged, and the 42,508-byte candidate remains non-exact.

The signed state gate at `0x64D285` now uses the equivalent `<= 0` form, recovering the local compare and branch. The complete function remains non-exact.

## Actions 960 and 961 unordered height comparisons (2026-11-07)

For the active owner-height paths, native action 960 at `0x655BD9..0x655BEF`
selects the upward branch only when the owner's target height is ordered and
greater than the object's height. Equality, a lower target and an unordered
comparison reach `0x655D82`, which separately checks for an ordered lower
target; unordered values skip both movement branches. Action 961 has the same
structure at `0x656226..0x656243` and `0x6563DA..0x6563E9`.

The previous outer `target <= height` condition instead selected the upward branch
for unordered values. Both source arms now use `!(target > height)`, while retaining
the inner ordered `<` check. Finite and equal cases are unchanged. Whether such
unordered heights occur in ordinary play is unknown. The focused VC8 output uses
reversed operands at `0x9176..0x9198` and `0x976D..0x9791`; its two tests select the
same four comparison outcomes. The full candidate remains nonexact: its section tail
is 42,508 bytes against the 41,001-byte native callable, with first mismatch at +8.
No exact credit is claimed.

## Quantized lookup return contract (2026-11-09)

The local `float(float)` declarations for sine `0x406360` and cosine
`0x4063D0` are not disproved by the `double(float)` declarations in other
translation units. The latter remain an explicit hypothesis in the function
ledger and [the angle evidence](ANGLE_RATIO_EVIDENCE_2026_09_12.md).
No return-type change is justified by the current target observations.

A fresh raw-PE check covers both complete providers (100 and 94 bytes), each
with one ordinary cdecl return. Both read their argument as m32 and finish
with `FLD m32 [EDX*4+0x6FE8B0]`, followed only by restoring ESP/EBP and RET.
Thus the returned ST0 value is loaded directly from the float table. Every
finite table value is exactly representable as either float or double; the
return register itself does not reveal the original C++ return type.

Complete native CFG traversal finds all 42 Tenshi lookup calls, 21 to each
provider. Their first x87 instruction is a multiply at 40 sites, a doubling
at `0x64D5C5`, and another operand load at one site. None immediately rounds
the returned value through a float store. This does not turn those expressions
into evidence of a double-return declaration: the already loaded table value
needs no additional rounding, and subsequent expression promotions and local
lifetimes are separate questions. In particular, action 801's direct doubling
and addition still support its existing double local, not a global prototype
change.

The same check covers Iku's 11 and Udonge's 28 calls. Their local declarations
are double-return views, yet their native windows likewise begin arithmetic
or load another operand rather than distinguish the provider's return type.
Two small, complete callers provide a useful contrast: oriented motion
`0x435160` consumes ST0 directly in multiplication before storing each final
float component, while tangent `0x406430` immediately stores the cosine as a
float for its zero test and later division. Those are distinct, observed
consumer lifetimes, not conflicting provider ABIs. The existing motion and
tangent sources reproduce these callers with different declaration views.

Evidence uses the pinned Japanese v1.06a executable and the existing complete root
payload hashes. The windows are bounded instruction observations, not a universal
floating- point execution proof. No source, manifest, provider pin or exact ledger
was changed. A future shared declaration needs stronger compiler/source evidence and
complete affected-consumer comparisons; changing it merely to agree with another
provisional translation unit would conceal the unresolved question.
