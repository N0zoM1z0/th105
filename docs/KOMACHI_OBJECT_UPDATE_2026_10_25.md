# KomachiObject complete update: 2026-10-25

Current status (2026-12-01): `KomachiObject_update_action_state @ 0x005F9420`
is **canonically exact** under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`
(`exact-first-komachi-object-update`): zero byte differences across all
**27,874** callable bytes (`22f3ca6f2c23e5b1b9be280869a611f54930f55d447de2486e42367de76c48c2`)
and all **28,520** complete switch-payload bytes
(`c5bed7baea5bbb97517f1bdebdaad6451db1491222180f16a705e767e8ae5b54`, 15 switch
tables, 111 destination words, 200 primary-remap bytes, 6 internal alignment
spans). See the [exact-match resolution](#canonical-exact-match-2026-12-01)
below; earlier chronological notes below are retained for provenance.

## Observed target and boundary

The executable is original Japanese 1.06a, SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The GUI IDA preflight rejects a different executable. No reads or writes use
that session.

The existing RTTI-backed roster origin anchor binds KomachiObject primary
slot 28 cell 6C6004 to 5F9420. Separate slot 3C cell 6C6018 points to 600390, the
already retained initializer. Its source, seven-byte residual and unit remain
unchanged. Three INT3 bytes precede 5F9420 after the independently reviewed
205-byte pair-emission helper 5F9350.

Main `[5F9420,600102)` is 27874 bytes, SHA256
`22f3ca6f2c23e5b1b9be280869a611f54930f55d447de2486e42367de76c48c2`.
All 6780 instructions decode. CFG traversal reaches 6773 instructions/27852
bytes,37 RET 0s,315 direct calls to 19 entries and six virtual calls. No edge
leaves the main span. Seven unreachable instructions account for 22 explicitly
attested internal padding bytes:

| Address | Exact bytes |
| --- | --- |
|5FA5FD|8d4900|
|5FB93D|8d4900|
|5FE7BD|8d4900|
|5FF3A7|eb07|
|5FF3A9|8da42400000000|
|5FF74F|90|
|5FF90D|8d4900|

The audit checks this complete address/byte set. It neither masks these bytes
nor accepts additional unreachable instructions. The main size includes this
padding; reachable instruction bytes are reported separately.

The prologue aligns ESP to eight bytes and allocates 0x40 bytes. It saves EBX,
EBP, ESI and EDI below the frame; this remains in ESI. There is no GS/EH frame.
The new header is a pointer-only primary-vtable call view. Never instantiate
or embed it as a recovered allocation. Nominal owner/return types and original
translation-unit boundaries remain unknown.

Complete `[5F9420,600388)` is 28520 bytes, SHA256
`c5bed7baea5bbb97517f1bdebdaad6451db1491222180f16a705e767e8ae5b54`.
Its 646 bytes after the main comprise MOV EDI,EDI alignment at 600102,111
destination DWORDs/444 bytes and 200 primary-remap bytes. Eight INT3 bytes
separate the payload from 600390 and are excluded.

| Address | Destination DWORDs / remap |
| --- | ---: |
|600104|28|
|600174|200 remap bytes for 800..999|
|60023C|5|
|600250|6|
|600268|5|
|60027C|4|
|60028C|6|
|6002A4|5|
|6002B8|6|
|6002D0|5|
|6002E4|5|
|6002F8|7|
|600314|14|
|60034C|4|
|60035C|4|
|60036C|7|

The 27 explicit primary actions are 800,801,810,811,812,815,817,820,821,822,
825,826,827,850,852,853,854,855,856,861,900,901,902,930,980,990,999. Other
remap entries reach the default frame continuation.

## Analysis hypothesis and manual implementation

One direct readonly/noanalysis Ghidra process ran with one CPU, CPU 0/nice10 and
384MiB heap. It attested imported executable identity, PE entry, language/
compiler and all mapped section bytes before decompilation. The temporary
bounded function and declaration-only callee ABI views were read back; the
transaction rolled back and root metadata was read back again. All nine primary
project-file hashes agree before/after. The process terminated 0 with its
attestation sentinel. Its 3356-line output is a hypothesis, not selected source.

The manually written source uses numeric actions, typed offset accesses,
independent actual calls and consumed packet arrays. Raw instructions determine
field widths, signedness, control edges and publication epochs. It does not
mechanically translate decompiler temporaries. Declaration-only callees receive
no new implementation or exact credit. Existing accepted provider evidence is
reused only for reviewed call/return/storage contracts.

| Target | Physical calls | Working call view |
| --- | ---: | --- |
|5575C0|13|three-int repeated emission, AL result|
|435160|34|receiver+4, two float components|
|45C030|6|owner wave handle, unsigned index|
|4067D0|90|cdecl random roll, one int|
|4351C0|10|frame continuation, AL result|
|5F9350|10|owner-gated pair emission, AL result|
|406360 /4063D0|30 /10|quantized sine/cosine, float input/double ST0 result|
|4963A0|19|six-counter continuation, one int/AL result|
|64CCB0|63|unparented spawn, seven stack words|
|64CD00|5|conditional phase continuation, one int/AL result|
|435D60|5|stage height, this/ST0 result|
|435520|6|sprite UV size, two floats|
|406540 /406580|2 /4|cdecl atan2 /square, ST0 result|
|5F9310|5|shared `AnimationObject` descending surface predicate; Komachi takes the low byte at the call site|
|4359D0|1|owner battle-layout scalar, float|
|4E0BF0 /53CBC0|1 each|heading adjustment /ping-pong update|

The source keeps unsigned random conversions, including the unusual unsigned
`roll(100)-50` conversion, and preserves actual floating loop counters. Wider
constants that originate as floats use their observed promoted float values.
Trigonometric results remain double through consumers. The 854 square result
has a real qword lifetime across the second square call. Repeated 817 position
updates and independent 854 state checks remain separate.

A raw stack-depth traversal checks consistent incoming depths on 6699 visited
instruction addresses, stopping at frame restoration. Every one of 63 spawn
calls has a checked LEA/register-push witness for argument slot+20. Packet
addresses relative to aligned ESP are-64 at eight sites,-48 at 29,-32 at 16 and
-12 at 10. Four independently consumed three-float source arrays retain these
storage groups; they are not frame padding. Their current generated frame 0x48
still exceeds target 0x40. Original lexical scopes, temporary reuse and remaining
allocation epochs are unproved. Private receipt: `target-packet-locations.json`.

## Early comparison and target-backed corrections

This section records the first checkpoint `6fdd010`; the follow-up below
supersedes its selected hash and current residuals.

| Complete source/control | Full bytes | SHA256 prefix | Result |
| --- | ---: | --- | --- |
|First manual complete body|29056|bb6323b2|27592 differences; first+8, frame 0x28|
|Review 827 bounds/movement/entry exits|28940|13ea4aa1|27192 differences|
|Restore raw ordered outside guards|28940|bf2204f7|27185 differences;34 component calls restored|
|Four real consumed packet groups|28956|242042e5|27045 differences; frame 0x48|
|Review 801 velocity-packet ownership|28940|cd3509de|first checkpoint;27184 differences; frame 0x48|

The 827 first source incorrectly reused 825's bounds and moved after the guard.
Raw 5FCA68..5FCB63 establishes movement before the 1680/-400/1360/-400 bounds,
then frame continuation and separate entry-phase1/2 retirement. This is corrected.
Several structured decompiler bounds also lose unordered semantics. The raw
FNSTSW/TEST AH,5/JNP and TEST AH,41/JE paths reject ordered outside values;
unordered comparisons continue. Explicit outside comparisons replace the first
source's ordered-conjunction rejection. These corrections follow instructions,
not a lower mismatch count.

At the first checkpoint all 1002 selected section relocations replay. Formal and independent cold
full-payload hashes agree. The entire 200-byte remap agrees, SHA256
`4263dbd9617462fb289d3fb3be165e8348154fe2ede1c45657d1fd17e3ca5c86`.
The source emits 14 destination tables: the five identical destinations for
target 811's table 600268 instead become an ordinary range guard. The full
comparison includes every table/remap/alignment byte; candidate table dimensions
are diagnostic and cannot waive target equality.

At that checkpoint source has 50 RETs versus 37, five virtual calls versus six and 64 spawn
calls versus 63. The other 18 direct-callee counts agree. Static per-case traversal
from all 27 primary entries finds matching direct-callee counts for each case,
but this overapproximates feasible paths and is not execution equivalence.
Different physical sharing explains why aggregate counts differ:

- Target spawn 5F9949 is shared by 801/815/825/827/852/855/856/901. Source 5F9941
  shares only the first six, and another source spawn 5FE6F2 joins 861/901.
- Target 800 and 801 have separate virtual frame calls; source joins both at
  5F9554. No source virtual operation is removed on the corresponding case path.

These are the concrete groups used by the follow-up. Do not infer original source
spelling, a compiler-profile solution or standalone/LTCG impossibility from
matching call counts.

Generated-COFF-only negatives leave the PE and selected object unchanged. A
valid decoded first-instruction mutation changes the previously agreeing+0
byte 55 to 56: full differences rise to 27185, first+0, SHA256
`42d3b4731f483bc6917d80e50e373b0fad28d170e0253c6bb88897b575b8794b`.
A separate last default-remap mutation for action 997 changes valid index 27 to 0
at generated 6003F1/+28625. Parsing succeeds and the complete payload hash
changes to`ed42c15cdcfa56353299b1de3374b1e91cc12745c9593494d6a2e105aa768ab1`.
Its difference count remains 27184 because this emitted byte is beyond the
target extent; no extra agreeing-byte failure is claimed for that negative.
Seven synthetic tests cover all 15 tables/200 indices, invalid indices, metadata
destinations, truncation, external CFG edges and exact unreachable-padding sets.

## Follow-up: rounded radius, facing epochs and 811 lowering

This section records checkpoint `b342a30`; the next follow-up supersedes its
selected hash while retaining these scalar/table corrections.

A fresh baseline build reproduces the preceding checkpoint. IDA still rejects its
different executable; all new instruction evidence uses the hash-attested PE.

Raw 801/825/852 all have a consumed float rounding boundary before multiplication
by the returned sine. The target sequences are FILD counter 144, FMUL qword 0.75,
FSTP DWORD temporary, FMUL that DWORD into the retained ST0 wave, then store 378.
The three rounding stores are 5F97A6,5FC421 and 5FCF56; the corresponding wave
multiplies are 5F97AA,5FC425 and 5FCF5A. The previous source's association
`wave * counter * 0.75` did not represent this boundary. Real consumed
`double radius_wave` and `float radius_scale` locals now do. Each generated
path contains the observed FILD/FMUL/FSTP-DWORD/FMUL-DWORD/store378 sequence.
This corrects scalar semantics; the decision is not based on mismatch count.

Raw 801 and 852 reload signed byte 104 after the cosine call before preparing
the sine argument. Raw 825 instead captures that facing value as a qword at
5FC43B, reloads it after cosine at 5FC46B and consumes it in both coordinate
operations. The source now distinguishes the uncaptured801/852 expression
from 825's actual qword lifetime. This also restores independent 800/801 virtual
frame calls: all six virtual calls are present without a shared call site.

For 811, five distinct ordinary source arms each call `advance_six(0)` once.
VC8 retains a five-entry destination table and then shares its physical call.
The previous common-label spelling became a range guard. Neither version adds
an operation on any executed path. The new full object retains all 15 table
dimensions 28/5/6/5/4/6/5/6/5/5/7/14/4/4/7 and all 200 primary-remap bytes.

| Complete control | Full bytes | SHA256 prefix | Differences / observation |
| --- | ---: | --- | --- |
|Explicit common velocity/final spawn tail|28548|54906cfd|26633; desired eight-state call group restored, but spawn 60 versus 63 and component 33 versus 34|
|Only 856/901 join the final spawn call|28876|eb5bc04a|27287; spawn 61 versus 63; unselected|
|Three rounded radius scales|28956|b1040d19|27000; target scalar boundaries restored|
|Actual packets scoped separately per action|29528|1d80948b|28060; frame grows 0x48 to 0x160; unselected|
|Separate 801/852 facing epochs|29020|d8c1e4f4|27199; six virtual calls restored|
|Independent 811 source arms|29040|58b2730b|27205; all 15 destination tables restored; second checkpoint|

The explicit common-tail candidate joins the target's eight-state spawn group
but also merges 821/861 and two physical 901 calls. Its near-target size does
not establish the target layout. The late-tail alternative also over-factors
calls. Keep both unselected and do not repeat these unchanged controls. Giving
each action only its actually consumed packet arrays also fails to recover
the target frame: VC8 allocates 0x160, rather than reusing storage as hoped.
The selected source keeps the four original consumed arrays. No inert locals,
padding, forced registers, compiler-profile grid or runtime matrix is involved.

At that checkpoint formal and independent cold comparison reproduce full 29040/58b2730b with
all 1008 section relocations replayed. Source has 51 RETs versus 37 and 64 spawn
calls versus 63; frame 0x48 still differs from 0x40 at+8. The other 18 direct-callee
counts agree, as do all six virtual calls and all 15 table dimensions. Static
traversal from each of 27 case entries finds matching direct-callee counts and
virtual-call counts, but still overapproximates feasible paths. Source spawn
5F9951 shares 801/815/825/827/852/855; target 5F9949 additionally shares 856/901.
Source 5FE742 still joins 861/901 separately. These are current physical facts,
not an execution-equivalence or original-TU claim.

A fresh generated-object first-instruction negative changes agreeing+0 byte 55
to 56, remains parser-valid and fails with 27206 differences, first+0, SHA256
`550ae3ff23d9e2365a06ba92984e91b4ca17e3f118bf9d32739aa83d570b0056`.
The selected object and canonical PE remain unchanged. Earlier first-checkpoint
negative hashes above retain their historical scope. Accepted units, literal
bindings, source-present count and exact ledgers do not change in this follow-up.

## Further follow-up: pre-call Y captures and physical frame reuse

Fresh whole-function baseline replay reproduces 29040/58b2730b. No new Ghidra process
or use of the rejected IDA session is involved.

The raw target captures Y as a qword before three stage-height calls, then
compares the returned ST0 against that saved value:

| Action/phase | Y qword store | Height call | Qword compare |
| --- | --- | --- | --- |
|810/0|5F9F4A|5F9F4E|5F9F53|
|812/0|5FAC3B|5FAC3F|5FAC44|
|812/2|5FAEA3|5FAEA7|5FAEAC|

The previous object instead called the helper, reloaded Y from this+F0 and
used FUCOMPP at each site. Explicit consumed `double y_before_height` captures
restore the target's before-call read and FSTP-qword/CALL/FCOMP-qword sequence.
The captures occur only on paths that actually call the height provider. An
initial bool carrier added SETNE/TEST pairs in 812; direct equal-height branches
remove those materializations while preserving the same decisions.

Raw 825 also reads facing before publishing radius 378, then stores and pops
the qword at 5FC43B. Moving the real source capture before the 378 publication
restores FSTP rather than the previous FST that retained an extra x87 value.
It remains a consumed facing value, not a register/liveness forcing local.

The audit now separately reports adjacent qword store/height-call/same-slot
qword-compare facts. It pins the target's four reviewed triples: these three
and 999's existing next-Y capture at 5FFF7D/5FFF81/5FFF86. All four now appear in
the source object. This report is a narrow instruction observation, not a
behavioral matrix or a substitute for complete byte comparison. Five new
synthetic tests reject a float-width store, another stack slot, another callee
and a post-call store, while accepting the valid qword sequence.

The private depth traversal independently checks incoming stack depths and
every spawn packet's LEA/push/argument-slot witness. Frame 64 versus 72 is not
explained by simply counting source variables. Observed storage, relative to
the aligned entry ESP, is:

| Kind | Target offsets / physical call sites | Current source offsets / physical call sites |
| --- | --- | --- |
|Three-float packets|-64:8; -48:29; -32:16; -12:10|-48:31; -36:16; -24:9; -12:8|
|Wide group 1|-32|-56|
|Wide group 2|-48|-64|
|Wide group 3|-64|-72|

After the field-epoch corrections, group 1 in both objects has seven FSTP,
four FCOMP, one FLD and two FADD qword accesses; group 2 has four FSTP/four FSUBR;
group 3 has one FSTP/one FSUBR. These operation/width counts agree, not the byte
encodings or a proved allocation graph. Source packets occupy dense[-48,0)
storage with all three wide groups outside it. The target has noncontiguous
packet regions and reuses their storage for the wide values at different
epochs. Physical overlap does not prove original union types, declaration
counts, alias freedom or an LTCG barrier. No union, scratch byte array, fake
padding or compiler annotation is introduced to force that allocation.

| Complete control | Full bytes | SHA256 prefix | Full differences |
| --- | ---: | --- | ---: |
|Capture Y before the three height calls|29072|cc 749637|27099|
|Direct 812 height gates|29056|5dd32509|27244|
|825 facing capture before radius publication|29072|4746e929|27294|

The last is selected for the observed epochs and instruction forms, despite
its higher full difference count than the preceding checkpoint. Formal and
independent cold builds agree on full 29072/4746e929 and all 1008 relocation
replays. It remains nonexact at+8, frame 0x48 versus 0x40, with 51 RETs versus 37
and 64 spawns versus 63. All 15 table dimensions/200 remap bytes, six virtual calls
and the other 18 direct-callee counts agree. Per-case direct/virtual counts
remain equal under static overapproximation. The source still shares the
six-state826 tail at 5F9951, while the target additionally shares 856/901;
the separate source 861/901 join is now 5FE762.

A fresh generated-object first-instruction mutation 55 to 56 fails at+0, with
27295 differences, SHA256
`71ef97f6dac680772d4db0626727e04d56c0d0f884afb969e3ef1653ccb409dd`.
The selected object and PE remain unchanged. Twelve synthetic audit tests now
cover metadata, exact internal-padding sets and the height-capture diagnostic.
No accepted unit, shared header/layout, compiler setting, literal binding,
origin disposition or aggregate count changes. No new aggregate cold replay
or runtime equivalence is claimed.

## Reproduction and continuation

Use locked repository Python and serial CPU 0/nice10 jobs. The complete source
comparisons intentionally return 1 while nonexact:

```sh
taskset -c 0 nice -n 10 scripts/repo-python scripts/build.py --unit exact-first-komachi-object-update --compare --json
TH105_ENABLE_GS=0 TH105_FP_MODE=default TH105_INLINE_MODE=default \
  taskset -c 0 nice -n 10 scripts/compile-unit.sh src/characters/komachi/KomachiObjectUpdate.cpp build/komachi-object-update-cold.obj
```

Changes are local source/header/audit/tests, one nonexact unit, mapping/source
selection and 79 exclusively named literal aliases. No accepted unit references
these aliases. Shared headers/layouts/compiler settings and prior provider
implementations remain unchanged. Tracking records mapped 1579/source1560 and
599 configured units/1567 functions. All 1563 floating target references pass.
Accepted graph remains 524 units/1412 functions; the prior Remilia checkpoint is
still the latest aggregate cold receipt. No new aggregate cold replay or exact
credit is claimed. No runtime matrix, assembly, byte-array source, inert local,
fake return, register forcing or padding was used.

Continue 5F9420 from its genuine frame/temporary lifetimes and the current
physical call/return groups above. Close the tested explicit spawn joins and
per-action packet-scope forms absent new independent evidence. The three
height captures and 825 facing publication are now explicit; do not repeat their
old after-call/after-publication controls. Allocation reuse needs new source-
ownership/visibility or temporary-lifetime evidence. Each control
must answer one raw-target question and recompare the complete extent. Stop
repeated neutral controls. Remaining
unknowns include complete execution equivalence, other scalar precision/
publication epochs, original expressions and nominal types, lexical scopes,
and original TU/compiler context. The 811 table-lowering question is resolved
for this selected source/profile; it is not a general compiler recipe.

## Action 810 trail height capture, 2026-11-05

Native `0x005FA268..0x005FA295`, `0x005FA577..0x005FA5A4` and
`0x005FA79E..0x005FA7CB` retain `Y + 25.0` in a QWORD across the random
call before subtracting its result. The previous source stored that sum in a
float first, introducing an early rounding step. Each of the three paths now
uses a double capture and converts the subtraction result to float. Fresh VC8
emits the corresponding QWORD store/call/subtract sequence at `0xED4`,
`0x11D5` and `0x1444`. Random call order is unchanged. This does not establish
whole-root or unmasked-exception equivalence.

The 27,874-byte callable remains nonexact from +8; the candidate section
tail is 29,056 bytes. No exact credit is added.

## Actions 854 and 855 orbit layer, 2026-11-05

The target chooses layer 255 when the sine result is ordered and nonnegative, including exactly zero; it chooses layer 1 for negative or unordered results. The five native checks are `0x5FD40A..0x5FD423`, `0x5FD551..0x5FD56A`, `0x5FD843..0x5FD85C`, `0x5FD985..0x5FD99E` and `0x5FDA82..0x5FDA9B`. The prior negated `> 0` incorrectly chose layer 1 at zero. All five source checks now negate `>= 0`, preserving the native zero and unordered behavior. Fresh VC8 uses an equivalent comparison, including `test ah, 1` at candidate `0x41B1..0x41CB`. An initial two-site edit attempt failed its count assertion because there are five sites; no source change or result was credited from that attempt. The verified full 27874-byte root remains non-exact (candidate section tail 29056, first mismatch +8); no exact credit is claimed.

## Action 822 orbit layer, 2026-11-05

Unlike actions 854/855, the target action 822 check at `0x5FBFCB..0x5FBFE8` selects layer 1 for sine values at or below zero or unordered, and 255 for ordered positive values. The prior ordered `<=` missed the unordered case. The source now preserves this distinct behavior; focused compilation emits the equivalent `test ah, 0x41; jne` selection at `0x2C4D..0x2C6C`. The 27874-byte root remains non-exact (candidate section tail 29056, first mismatch +8); no exact credit is claimed.

## Action 853 trail facing, 2026-11-05

The target captures the unsigned trail-facing byte before either RNG(50) call at `0x5FD219..0x5FD238`; Y is computed between calls and X after the second. The earlier source computed the coordinates first and read facing afterward. An ordinary facing local now preserves the target lifetime; focused compilation captures it at `0x3F1C` before the first call while retaining the coordinate order. The full 27874-byte root remains non-exact (candidate section tail 29040, first mismatch +8); no exact credit is claimed.

## Action 820 trail facing, 2026-11-05

The target captures the unsigned facing byte before both RNG(50) calls at `0x5FB88E..0x5FB8B2`, computes Y between the calls, and computes X after the second. The previous source read facing only after both calls. A facing local now preserves the native order; focused VC8 compilation captures it at candidate `0x24F2` before the first call and retains the coordinate order. The full root remains non-exact; no exact credit is claimed.

## Actions 810 and 812 trail facing, 2026-11-05

Six trail paths capture unsigned facing after generating the packet but before the coordinate RNG calls: `0x5F9DB7`, `0x5FA249`, `0x5FA558`, `0x5FA77F`, `0x5FABBF` and `0x5FAE1E`. The first, fifth and sixth retain Y across RNG(100); the other three retain `Y + 25.0` across RNG(50), then use RNG(100) for X. Previously all six read facing after the coordinate RNG calls. The source now captures facing before those calls, and focused VC8 compilation confirms the six corresponding lifetimes. The root remains non-exact (27874-byte target, 28768-byte candidate section tail, first mismatch +8); no exact credit is claimed.

## Action 856 spawn facing, 2026-11-05

At `0x5FE17F..0x5FE1C0`, the target captures unsigned facing and both double-precision coordinate centers before the first RNG(60); it computes Y between the two calls and X after the second. The earlier source captured the centers but loaded facing after both calls. An unsigned-byte local now captures facing in the proper interval; focused VC8 output loads it at `0x4EFD` before either coordinate RNG call and keeps both QWORD centers. The full 27874-byte root remains non-exact (candidate section tail 28944, first mismatch +8); no exact credit is claimed.

## Burst speed arithmetic, 2026-11-05

The shared burst paths multiply the random value by the double-promoted `0.01f`, add the base and only then store the packet float. For example, native `0x5F9895..0x5F98B2` and `0x5F9E7D..0x5F9E9A` have no intervening float store. The previous source explicitly converted the product to float before the addition; the burst macro now retains the native expression, and focused VC8 output confirms multiply/add/store at `0xA38..0xA4F`. A check of the ordinary bounded RNG results found no final float difference for the two current base/range combinations; the correction is to the recorded arithmetic lifetime, not a claim of an observed gameplay difference. The full 27874-byte root remains non-exact (candidate section tail 28800, first mismatch +8); no exact credit is claimed.

## Actions 861 and 901 expansion rounding, 2026-11-05

For object 861 sequences 2/3 and object 901 sequences 2/3, the target first
rounds `state_370 + 2` or `state_370 + 8` to float, then adds the corresponding
`(1 - scale) * 10/30` or `(2 - scale) * 10/30`, and stores the final float.
For example, `0x5FE669..0x5FE698`, `0x5FE725..0x5FE754`,
`0x5FEFB1..0x5FEFE6`, and `0x5FF07F..0x5FF0B0` show the intermediate
float store and reload. The old single expressions added the unrounded state
and constant after the product. Four local float bases now preserve the
observed rounding before the final sum; the focused VC8 body emits a float
store/reload in each corresponding branch.

For finite float inputs `state_370 = 63.4810905456543` and
`scale = 0.9330630302429199`, the sequence-2 calculation gives approximately
66.15045928955078 with the old expression and 66.15046691894531 with the
native rounding order. Reachability of this particular state in ordinary play
is not established. This local numeric distinction does not prove full-root
or exception-order equivalence.

The 27874-byte callable remains nonexact at +8; the candidate section tail is
28832. No exact-function or byte credit is claimed.

## Timer angle conversion order (2026-11-05)

Native 0x5FE88D and 0x5FE8B6 loads the signed timer directly into x87, multiplies by the double angle constant, and rounds to float only after any angle offset. The source now preserves that order instead of first casting the timer to float. The pinned VC8 build already elided the earlier conversion: the compared function bytes remain unchanged (SHA-256 `3154aa4f6e8059cf7c53f43aff605e19b11a4100b1702af994534ec8d437e4b1`). The function remains nonexact; no claim is made that a timer large enough to expose strict floating-point rounding is reachable in normal play.

## Seven phase dispatches (2026-11-06)

Native actions 815, 825, 826, 827, 852, 853 and 855 use signed switch-shaped phase dispatches, including entries `0x5FB02D`, `0x5FC102`, `0x5FC5B4`, `0x5FC79D`, `0x5FCDAE`, `0x5FD0BB` and `0x5FDCF3`. Equivalent if/else chains now use ordinary switches, restoring seven local signed phase loads and branch families in the focused VC8 candidate while retaining handled/default behavior. The full candidate remains nonexact (29008-byte section tail, first mismatch +8); no exact credit is claimed.

### Actions 800 and 850 phase dispatch

The original action 800 dispatch at `0x5F9486` sign-extends the phase and uses an unsigned comparison against 2. Grouping cases 0, 1, and 2 in a switch preserves the existing short-phase behavior and recovers that dispatch family in the candidate. Action 850 at `0x5FCCFB` sign-extends the phase and subtracts 1 before branching; its single-case switch similarly recovers that local sequence. The surrounding code and complete function remain non-exact; the focused candidate section is 28,832 bytes.

Action 817's original dispatch at `0x5FB422` selects phase 0 or 2 once, before either body. A switch restores the sign-extended load and the subtract-0/subtract-2 branch sequence; it also follows the original's single selection rather than re-reading the phase after the phase-0 body. The focused candidate section is 28,800 bytes and the whole function remains non-exact.

### Timer thresholds

The original timer gates at `0x5FBA31`, `0x5FDF50`, and `0x5FE6AC` use thresholds 30, 900, and 480. Equivalent `>=` forms restore their local compare and signed branch instructions in the focused candidate. Integer behavior is unchanged; the complete function remains non-exact with a 28,800-byte candidate section.

The three repeated 4-frame gates at `0x5FBC4F`, `0x5FE57E`, and `0x5FEEA7`, and the 180-frame gate at `0x5FEC57`, now use the equivalent threshold forms observed in the original. Their local comparisons and branches are recovered; integer behavior is unchanged and the full candidate remains non-exact.

Four further 30- and 120-frame bounds at `0x5FCD6E`, `0x5FD145`, `0x5FDC78`, and `0x5FB297` now use equivalent native threshold forms. Their local signed comparisons and branches are recovered; the complete candidate remains non-exact.

The signed state gates at `0x5FEC3E` and `0x5FFA06` now use the equivalent `<= 0` form, recovering their local comparison and branch families. Some register scheduling still differs, and the 28,816-byte complete candidate remains non-exact.

## Shared runtime providers, 2026-11-09

KomachiObject now calls the existing `CharacterObjectRuntime` implementations
for oriented motion, frame advancement, six-state advancement and phase
advancement. The four undefined local aliases and the empty motion-view class
are removed. Only this caller, its private header and its four manifest call
bindings change; the shared runtime declarations and implementations stay intact.

Pointer propagation through all 6,773 reachable native instructions verifies
every affected call: 34 calls to `0x435160` receive owner+4, while 10 calls to
`0x4351C0`, 19 to `0x4963A0` and five to `0x64CD00` receive owner. Calls invalidate
EAX/ECX/EDX facts, and control-flow joins retain only identical proven offsets.
The emitted caller retains those four call counts.

The complete 28,816-byte candidate payload is unchanged, SHA-256
`3b951eb1fd7a5ccb0a90b8385eda7806a4a8f35cfa372670c86a2f958bc340c1`.
All 85 non-debug COFF sections preserve their bytes and relocation roles after
the four provider-symbol substitutions and one compiler-local label renaming.
The source include closure contains only `exact-first-komachi-object-update`.
Fresh comparisons of the three provider units retain exact motion 57, frame 62,
six-state66 and phase 73. Reimu's co-emitted update remains unchanged and nonexact.
Komachi's full target payload is 28,520 bytes and the first difference remains
+8, so this resolves provider identities without adding authored exact credit.

No origin pin or pending input-migration file is changed by this work.

## MI typed-view rewrite and LTCG stack-overlap finding (2026-11-28)

[KomachiObjectUpdate.hpp](../src/characters/komachi/KomachiObjectUpdate.hpp) and
[KomachiObjectUpdate.cpp](../src/characters/komachi/KomachiObjectUpdate.cpp) now use
the verified multiple-inheritance layout (`KomachiLifetimeBase` at `+0x330`
with `__forceinline void retire()`, `KomachiAttackBase` at `+0x000..+0x330`,
`KomachiUpdateMotionView`, `KomachiUpdateOwnerView`), `offsetof` checks,
`unsigned char` facing on `spawn_unparented`, `signed char byte_33c`, positive
fade polarity (`FADE_GE`/`FADE_GT`), and direct call arguments with no `AT(...)`
macros, pointer-copy locals, or synthetic `goto` labels.

Under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT` (`exact-first-komachi-object-update`):

- Callable code dropped from `29,072 B` to `27,868 B` vs `27,874 B` target
  (`-6 B`; complete section tail `28,512 B` vs `28,520 B`, zero relocation
  failures).
- 14 of 28 outer cases match target size at `+0 B`, and 7 cases (`800`, `811`,
  `817`, `820`, `980`, `990`, `default`) have zero non-stack-offset instruction
  differences (143 remaining non-stack-offset hunks across the whole root).
- The remaining frame residual (`sub esp, 0x48` vs target `0x40` at `+8`) is
  now explained: target places `motion_packet` at `-12` and overlaps
  `request_packet` (`-32`), `burst_packet` (`-48`), and `trail_packet` (`-64`)
  directly on top of the three compiler `qword` spill slots (`-32`, `-48`,
  `-64`). Minimal VC8 SP1 probes confirm that standalone `/O2` never overlaps
  function-scope address-taken `float[3]` arrays with `qword` spills (because
  an external `spawn_unparented` may escape the pointer), whereas `/GL` +
  `/LTCG` with a visible non-escaping callee does overlap them at the exact same
  stack slot. Block-scoped arrays under standalone `/O2` collapse into fewer
  slots (`sub esp, 0x30` / `0x38`) and do not separate the four semantic groups
  (`10 / 16 / 29 / 8` sites). Reproducing Komachi's `0x40` frame cleanly likely
  requires a linked `/LTCG` unit exposing `spawn_unparented` (`0x0064CCB0`), so
  Komachi is parked here in favor of uncolored-stack Object `+0x28` roots.
  *(Superseded and refuted below on 2026-12-01.)*

## Standalone `/O2` `sub esp, 0x40` recovery (2026-12-01)

The 2026-11-28 `/LTCG` stack-overlap conclusion above was **incorrect**: the
`sub esp, 0x48` inflation was caused solely by hoisting four packet arrays
(`motion_packet`, `request_packet`, `burst_packet`, `trail_packet`) to function
scope.

Replacing those four function-scope arrays with ordinary block-scoped
`float pkt[3]` / `float p[3]` arrays — together with direct `--lifetime_330` in
`RETIRE()`/`FRAME_EXIT()`, `scale_y_120 = scale_x_11c = static_cast<float>(...)`,
and `ORBIT_WAVE_FACING()` — yields under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

- **Exact `sub esp, 0x40` prologue and all 65/65 stack slots** (zero `/LTCG`
  needed).
- `27,858 / 27,874` callable bytes (`-16 B`; `28,504 / 28,520` section tail,
  `object_compared_sha256`
  `5908e2a03191ce2067f77fc21815262e7af12ea1c298b3b9317116230a1ae64a`).
- **17/28 cases at 0 hunks** (`800`, `811`, `817`, `820`, `821`, `822`, `826`,
  `850`, `853`, `856`, `861`, `902`, `930`, `980`, `990`, `999`, `default`),
  down from 143 non-ESP hunks to **34 total hunks** (33 non-prolog across 11
  cases, with all four `case 854` FADDs exact).
- Main remaining diffs: `case 810` (`-19 B`, 10 hunks, `OPSWITCH` tail-merge),
  `case 855` (`+9 B`), `case 900` (`-6 B`), `case 901` (`-5 B`), and `0xf0 ->
  0xf8` FADD operand-order sites (`801`, `825`, `852`).

## Canonical exact match (2026-12-01)

Five natural source updates closed the remaining 34 hunks to 0 byte differences
under standalone VC8 SP1 `/O2 /GS- /GR /EHsc /MT`:

1. Splitting `if (emit_repeated(...)) RETIRE(); if (emit_owner_gated_pair()) RETIRE();`
   in `case 810` (`case 4` and `case 5`) kept `OUTSIDE/STEP/FRAME_EXIT` after
   `case 5` (`0x5fa962`), snapping `case 810` (`-19 B` -> `+0 B`), `case 812`,
   `case 815`, and the `855`/`900`/`901` loop alignments.
2. Binding `double facing = facing_104;` in `ORBIT_WAVE_FACING()`,
   `ORBIT_WAVE_UNCAPTURED()`, and `case 900 c0` restored `fild; fmul [esi+0xf4]`
   at all four sites (`801`, `825`, `852`, `900`) and `fld [esi+0xf8]; fadd
   [esi+0x374]` at `801`/`825`/`852`, matching every case size (`delta = +0`).
3. Binding `const double next_rotation` and `const double next_speed` in
   `case 800` aligned `c2.dll:0x10BB64B0` (`RankAndSortExpr`) `sym->id` parity
   for all ten `CURVED_FADE`/`854`/`856`/`901` `fadd` pairs.
4. Binding `float *params = params_340; params[1] += field_374;` in `case 854`
   (`c0`/`c1`) restored `fld [eax+4]; fadd [esi+0x374]` at `0x5fd430`/`0x5fd869`.
5. Calling `retire(); return;` (through `KomachiLifetimeBase`) in `case 854 c1`
   kept `add dword ptr [esi+0x330], -1` scheduled after `fstp dword ptr
   [esi+0xf0]` at `0x5fdb9a`.

`scripts/repo-python scripts/build.py --unit exact-first-komachi-object-update
--compare --json` reports `"result": "exact"` across all 27,874 callable bytes
(`22f3ca6f2c23e5b1b9be280869a611f54930f55d447de2486e42367de76c48c2`) and all
28,520 switch-payload bytes
(`c5bed7baea5bbb97517f1bdebdaad6451db1491222180f16a705e767e8ae5b54`, 15 tables,
111 words, 200 index bytes).
