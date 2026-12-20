# AyaObject action initializer (`0x0061F0B0`): canonical exact

`0x0061F0B0`, AyaObject primary slot `+0x3C`, is **100% canonical exact** in
`src/characters/aya/AyaObjectActionEntry.cpp` (`gpt-web-aya-object-action-entry`,
commit `7e1d1c14`) across all **4,531 callable bytes** and all **4,859
switch-payload bytes** (1 table, 32 destination words, 199 action remap bytes,
1-byte `90` alignment, tail jump to `0x00596370`).

## Resolution of the final 2-byte `+0xBF7/+0xBFF` residual

Removing the artificial cross-case `goto` labels (`action800_810_select`,
`action801_854_select`) and placing `case 801:` and `case 854:` in natural
numeric order lets VC8 tail-merge them identically while advancing `c2.dll`'s
round-robin register cursor (`0x10D0F854`) so `case 856` allocates `ECX` for
`heading_340`, matching all 4,859 payload bytes
(`e7667d2ccbd8681049553b243f9aac7405419fa4a732136f953ed86549b2ef76`).

Verification:
```sh
scripts/repo-python scripts/build.py --unit gpt-web-aya-object-action-entry --compare --json
```

---
## Historical note: AyaObject entry sequence-word ABI, 2026-10-19

Current code shares `AyaObjectActionView.hpp` between both AyaObject methods.
Initializer source is now fa06d792; the complete canonical payload remains
6f70b6f3. Earlier 5ca0fb42 receipts describe the preceding source epoch.

The 4531-byte initializer at 61F0B0 now differs from target in only two bytes.
Its local vslot+0C sequence parameter is `short`: this recovers all 19 virtual
call preparations. The root remains nonexact and earns no exact credit.
A separate natural short-parameter witness reproduces the already-accepted
45C390 callee's entire 202 bytes without changing the shared header.

## Target observations

The original Japanese 1.06a executable SHA256 is
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Callable `[61F0B0,620263)` SHA256 is
`31c7399e608cfc6eb2a663ca53a99e6d8eaf12df221cbe1d0440cbed4ba919bd`.
All 1195 instructions/4531 bytes are reachable through the 32-destination
action switch; there are no unledgered direct targets or unresolved exits.
The one NOP and tables after RET 620262 are outside callable credit.

AyaObject primary vtable 6C624C, proved through COL 6DB6FC, places 45C390 at
slot+0C and this initializer at+3C. Its eight-entry RTTI hierarchy has AyaObject,
CharacterObjectEx<Aya,AyaObject>, CharacterObject, AttackObject and
AnimationObject at primary offset 0, AnimationObjectBase at+4, Environment
at+130 and CObjectBase at+330.
The current method-prefix view does not reconstruct that full hierarchy.

At 45C3E8 the sequence callee loads a full four-byte stack slot into EAX.
Every relevant use consumes its low word: TEST AX at 45C3EC/45C40E, the
word publication at 45C3EF, and modulo-low-word decrement/termination. EAX
is overwritten at 45C419 before the next unrelated computation. RET4 at
45C457 confirms four-byte stack cleanup. The initial DWORD load alone does
not establish an original `int` parameter.

The old int-facing implementation explicitly casts the argument to short
both for publication and every loop test. Its accepted 202-byte equality
therefore did not distinguish a wider source facade from a native narrow
parameter. Target observations establish low 16-bit consumption; the coupled
caller experiment below supports the signed short source interpretation.

## Coupled caller and callee evidence

The older scheduling note
identified 11 CALL EDX sites. Complete current owner comparison finds another
eight CALL EAX sites in the same sequence-operation class. Each obtains its
method from vtable+0C. The old candidate delays MOV ECX,ESI until after
argument preparation; every target site prepares ECX earlier.

Changing only the local Aya view's sequence parameter from int to short
recovers all 19 complete preparation sequences. No argument bits are patched,
instruction order is not forced, and the existing casts/decision bodies are
retained. Vtable order, receiver, four-byte argument slot, fields and root
void-return convention are unchanged.

The manual probe
`scripts/probes/animation-sequence-word-abi.cpp` (removed in `fa59fe05`; `git show fa59fe05^:scripts/probes/animation-sequence-word-abi.cpp` recovers it) uses a real short parameter
and ordinary `while (sequence != 0) { --sequence; ... }`. It inherits the
existing data prefix and calls the real tree lookup and virtual frame setter.
It needs no repeated cast in its loop and reproduces the complete 202-byte
callee, including its ordinary receiver and RET4. This is an alternative
witness at an already-matched address, not a new function/byte claim.

Reproduce it using the existing unit's boundary and relocation contract:

```bash
scripts/compile-unit.sh scripts/probes/animation-sequence-word-abi.cpp \
  build/aya-entry-word-abi.obj
python3 scripts/compare-unit-object.py cross-v106a-animation-sequence-virtuals \
  build/aya-entry-word-abi.obj --address 0x0045C390 --json
```

This is a fresh manual compile followed by an existing-object comparison;
the latter does not attest build provenance or replace the default unit's
producer receipt. The comparator reports 202/202, target/candidate SHA256
`dd6808825102feaf752f50030bba523485d6c03828599435509c2e09359abcd4`.
The shared int facade, its accepted implementation and all other callers
remain unchanged in this bounded checkpoint. No ABI rule is inferred for
another vtable implementation merely because it uses the same slot number.

## Complete selected root result

Selected source SHA256 is
`5ca0fb4209861320d3e69564de51cc53f0ced9ff062e30990c537f1b5b0bb104`.
The canonical 4859-byte COFF payload SHA256 is
`6f70b6f354fdff459a628bdfbf0a7a3c12fe854a65f95f6cf33731b5d606b066`.
Code-prefix/table start remains 4532; actual RET remains at 4530. Comparison
of the **entire payload**, including every relocation and all metadata,
finds only these differences:

| Address / offset | Target | Candidate |
| --- | --- | --- |
| 61FCA7 /+BF7 | MOV ECX,[ESI+340] ModRM8E | MOV EAX,[ESI+340] ModRM86 |
| 61FCAF /+BFF | FLD dword [ECX+8] ModRM41 | FLD dword [EAX+8] ModRM40 |

Both instructions are in action 856 before the real conversion helper. All
later bytes, branch displacements, helper identities and switch metadata
agree exactly. No opcode is normalized away for this finding. The owner
diagnostic rises13/33->31/33; action 856 and the post-RET alignment owner
remain different. Counts or matching individual bytes do not confer partial
exact credit. Original action 856 source lifetime/register choice is unknown.

```bash
python3 scripts/build.py --unit gpt-web-aya-object-action-entry --compare --json
python3 scripts/audit-giant-action-owners.py aya-object-action-entry \
  build/match-units/GptWeb_AyaObjectActionEntry.obj \
  --unit gpt-web-aya-object-action-entry --json
python3 scripts/ci.py
git diff --check
```

The first command intentionally remains nonzero at+BF7. Since the ordinary
machine changes are the 19 commuting call preparations, the complete dataflow
comparison is more direct than a sampled replacement-helper execution.
No new native gameplay or exception-equivalence claim is made.

## Direct angle writeback and a closed native context

The selected source now writes 800/810's angle fields directly before their
common selector tail. It removes the double `shared_angle` temporary, whose
only role was to copy an already loaded float. This source spelling remains
an inference. Its observed ordinary 4859-byte payload is fully identical to
the preceding 8f036434 source: the same two callable bytes differ, and no
metadata or helper/branch byte changes. No new exact credit is claimed.

This also changes the genuine `/GL`+`/LTCG` experiment. The selected 5ca0fb42
source now has the target 10h local frame,4532 metadata start, and full 4859
byte envelope in a real diagnostic DLL. It closes through seven ordinary
source-provider units and CRT startup, with no invented caller, code stub,
ABS code binding or execution. The quantized lookup definitions are genuinely
compiled with the same private float return declarations as their consumers;
there is no float/double symbol alias. Fresh paired compilation verifies that
the float/double variants' complete 94/88-byte raw sections and symbol/addend
relocation inventories agree. This source-to-source correspondence does not
accept either helper against target; their known nonexact status remains.
The sole same-target function alias joins the two receiver-only names for
596370. Shared sources, compiler profiles and accepted helpers are unchanged.

Independent linked replay checks all 188 owned relocation fields:60 REL32
edges (59 CALLs and the qualified 596370 tail),94 numeric literals, two table
addresses and 32 internal code pointers. All 128 PE HIGHLOWs match the DIR32
inventory. Every direct edge reaches its named real provider; literal bits,
widths and read-only storage and local pointer roles agree before replay.
All other instruction/data bytes agree with the ordinary object. The envelope
comes from the qualified ordinary COFF extent and reconciled CFG, rather than
an assumed next-MAP-symbol function boundary. Callable credit remains 4531
bytes; the one NOP and 327 metadata bytes remain outside it.

The resulting payload is again 6f70b6f3 with only the two ModRM differences. This
closes the previous frame/envelope obstacle for this diagnostic context; it does not
explain the remaining register choice or prove an original TU. The source CIL owns
the exported entry 10001000.

Unselected source controls on 8f036434 were also tested. Explicit 856 active-branch
joins, expanding its target pointer reads, and the two 852 chained scale assignments
each retain the full 6f70b6f3 payload. A real two-float direction value instead
changes the frame 10h->18h and 85 callable bytes. Combining 852 chains with the already
rejected float copy gives 4540/4867 prefix/payload. A signed 64-bit sequence
conversion introduces `_ftol2`; canonicalization rejects that unbound REL32 in
both 856-only and all-call forms, including explicit final narrowing. Target 68A1A0
instead has an SSE2 CVTTSD2SI EAX path and a fallback branch. No `_ftol2` binding is
invented.

A fresh direct read-only Ghidra pass independently checks file/imported identity,
entry, the complete mapped text and this 4531-byte root before semantics. Temporary
thiscall/void/body metadata is read back, and bounded 800/810/856 pcode and
decompiler output remain hypotheses. All nine primary DB hashes remain unchanged and
the project alias is removed. No IDA semantics, factory adapter or target patch is
used.

A final getter control on the selected 5ca0fb42 source replaces only 856's selector
input with a real forced-inline member returning, respectively, float value, const
float reference, or const float pointer. Each compiles and preserves the
complete 6f70b6f3 payload, all 19 conversion calls and the same two differences. None
is selected and no original getter API is inferred. Further unchanged source-API
tuning is deferred pending new ownership/TU evidence.

## Exact-first refresh, 2026-10-23

A fresh configured build on selected source SHA256
`5ca0fb4209861320d3e69564de51cc53f0ced9ff062e30990c537f1b5b0bb104`
still produces the complete 4859-byte payload 6f70b6f3 above. Only+BF7/+BFF
differ; callable 4531, all 19 conversion preparations and metadata are unchanged.
IDA preflight again rejects its open database; no IDA semantics are used.

Thirty complete native source controls were compiled serially on this epoch.
Twenty-five valid controls are fully payload-identical: typed payload records,
real conversion/getter APIs, used reset-zero values, short/implicit856 arguments,
local 903 scalar lifetime, full 856 member/free-function inlining, and typed
pointer/sequence reference accessors. Each helper uses its real inputs; no
out-of-line code binding, dummy local or target-register prescription is added.
Three controls are worse: split 800/810 heading ownership differs at four bytes,
an unsigned sequence field at six, and a pointer-value accessor at 94. None fixes
the two original bytes. These are tested source forms, not impossibility proofs.

The remaining two controls require different qualifications. Pragmas placed
inside 856 emit **C4177** (global/namespace scope required): their byte-neutral
result does not test local floating-environment constraints. A correctly placed
namespace-scope pragma around the complete root emits 4863 bytes and a new
unmapped `__real@43020000` relocation. Formal replay stops there; no binding or
full canonical hash is invented for that object.

The earlier `/Zi` failure is now resolved in a private tooling context. Matching
SP1 compiler/PDB components (14.0/8.0.50727.762) use the task-specific native
PDB endpoint `th105_entry_vc8_20261023` in this repository's Wine prefix. Wine's
missing NTLM helper was supplied by locally extracting verified Ubuntu packages,
without a system install or daemon. The helper is Samba4.19.5; package versions
and digests are in `.tools/pdb-ntlm/{receipt,dependency-receipt}.json`.
With the same native profile plus `/Zi`, compilation exits 0 and creates a real
object and PDB. The full payload is again 6f70b6f3 with only+BF7/+BFF different.
This is an actual negative `/Zi` result; the old C1902 failure was not one.
No other repository's PDB server was stopped or reused.

Public source, unit, compiler profile and match ledgers remain unchanged. No new
exact credit, native execution or aggregate replay is claimed. Further progress
needs a different target-backed source/TU lead, rather than repeating these
byte-neutral forms or importing TH075's VC7.1 `/Od` profile.

## Full hierarchy and compiler controls, 2026-10-24

Fresh configured compilation retains source 5ca0fb42 and the complete 4859-byte
payload 6f70b6f3. The 4531 callable bytes still decode to 1195 instructions/32 RETs;
the single NOP and all 327 metadata bytes agree. Only +BF7/+BFF differ. No new
exact result, runtime matrix or aggregate replay is claimed.

Raw COL `0x6DB6FC` points to CHD `0x6DB710`, whose base array contains eight entries.
All PMD vbptr displacements are -1. In array order, the observed member offsets
are 0,0,0,0x330,0,0,4,0x130: AyaObject, CharacterObjectEx<Aya,AyaObject>,
CharacterObject, CObjectBase, AttackObject, AnimationObject,
AnimationObjectBase and Environment. The earlier prose summarized six entries;
it was not the complete base array. The last two data bases matter when
testing a physical class view rather than a virtual-prefix-only inheritance.

A private C++ view now represents these data-bearing bases, preserves the
selected field types/operations and checks the observed sprite, environment
and non-primary-base offsets at compile time. Its Animation/Attack/Character
prefix sizes are 158h/330h/348h; these are view constraints, not proof of a
complete Aya allocation. No instance, constructor or replacement vtable is
created. The entire 4859-byte result still equals 6f70b6f3. This tested physical
hierarchy does not explain the two register bytes or recover original fields.

Two documented compiler controls on the unchanged selected source, `/Oi-`
and `/Ob1`, each retain the same complete payload after a manual default-profile
parity build. Neither emits an ignored/overridden-option warning. A negated
active-state exit in 856 is also byte-identical; a switch-based gate instead
produces 4851 bytes, first differs at +7F and retains the original register
differences. It is rejected. No public source or compiler profile changes.

Compiler-release uncertainty remains distinct from these results. The installed
cl/c1xx/c2 components are 14.00.50727.762. Microsoft separately documents C2
[14.0.50727.3080](https://support.microsoft.com/en-gb/topic/fix-when-you-run-an-application-that-is-built-by-using-the-ot-compiler-option-in-microsoft-visual-studio-2005-service-pack-1-sp1-some-if-statements-may-run-incorrectly-270601b8-04f6-f517-0c20-38e6de2740d7),
[14.0.50727.4025](https://support.microsoft.com/en-us/servicing/visual-studio/hotfix/2017/01/fix-error-message-when-you-build-a-project-that-has-a-very-large-function-in-visual-studio-2005-serv)
and
[14.0.50727.5587](https://support.microsoft.com/nb-no/servicing/visual-studio/hotfix/2017/01/fix-errors-occur-after-an-exception-is-thrown-or-a-declspec-noreturn-function-is-executed-when-you-r).
This corroborates later releases, not their use by TH105 or applicability to these
register choices. No later backend binary was recovered or compiled here. The target
PE timestamp 2011-10-24 is metadata, not a compiler-version proof.

Raw observations, source hypotheses, actual compiler negatives and untested release
candidates are kept separate. The function note now supersedes its old `/Zi`-failure
text.

### Source order, TU and floating profiles

Fourteen new source/TU controls and three explicit floating profiles were
compiled serially from selected source 5ca0fb42. Ten retain the complete 6f70b6f3
payload: numeric case-group order, signed/unsigned normalized switch indices,
four uses of existing heading/scalar temporaries, both adjacent Aya member-source
TU orders, and `/fp:precise`. An unsigned-WORD index adds a third difference at
+0xA: target MOVSX versus candidate MOVZX. None is selected.

Moving 856 first in the switch changes which branch gets the ECX operand.
Its 406-byte/106-instruction owner becomes instruction/edge-identical, including
the ECX pointer, while 803 acquires two register-operand differences. Whole
payload comparison still differs at 3154 bytes. Three other placements are also
worse. The owner diagnostic is not byte-exact acceptance or a compiler barrier.

Compiling the complete initializer and adjacent event bridge together, in either
source order, retains the two root differences; the existing event witness
`0x6203B0` remains 1177/1177 exact in both objects. The common-receiver test below supersedes this earlier two-source context.

`/fp:fast` compiles a 4771-byte section with an unbound `__real@43020000`;
`/fp:except` compiles 4623 bytes and introduces `_ftol2_sse_excpt`, whereas the
target calls `_ftol2_sse`. Full replay correctly stops at those dependencies;
no canonical hash or replacement binding is invented for either object.

Compiler discovery recovered the [archived Connect page DownloadID32789](https://web.archive.org/web/20101225182105/http://connect.microsoft.com/VisualStudio/Downloads/DownloadDetails.aspx?DownloadID=32789) and the
actual Visual Studio 2005 mirror forum44; the old blog linked forum43 (2008).
Listed hotfix topics do not supply recovered binaries. The [official KB932232
Vista package](https://www.catalog.update.microsoft.com/Search.aspx?q=932232) was
hash-verified and its 55 CAB members inspected; no C2 payload was recovered.
It was never executed and its temporary payloads were removed.
No later C2 version was compiled. Empty unvalidated wildcard searches and failed
requests do not establish package absence.

Public source, compiler profiles, accepted units and exact ledgers are unchanged.

## Shared receiver and handoff cleanup, 2026-10-24

One partial `AyaObjectActionView` now replaces the two duplicate class prefixes.
It binds the update definition to virtual slot+28, keeps initializer slot+3C,
and consistently declares short at+0C. Fifteen observed offsets and the 388h
represented prefix are checked at compilation. No view is constructed or embedded.
Aya's constructor publishes primary vtable 6C62D4 at 61861C; both it and AyaObject
6C624C bind+0C to 45C390. The two casts through fighter_owner retain that common
slot ABI. Original complete class layout and TU identity remain unknown.

Six complete source/ABI controls precede the selection: the short update alone,
both separate views together, unified int, two unified short source orders,
and a nonvirtual-update calibration. Every short form retains both payloads;
the int initializer regresses to b4f36926/83 differences. The selected shared
header and member qualifications retain both complete old payloads: initializer
4859/6f70b6f3 and update 20000/5f2966cb. Update source is now 15a6f13a; shared-header
SHA256 is 2ed12ce9. Runtime matrices were not rerun.

A private TU also defines the real frame/phase member bodies under that receiver.
Both definition orders reproduce 4351C0 (62 bytes) and 64CD00 (73 bytes) exactly.
Its update has 11 direct frame calls rather than 12, but grows to 20032 bytes,
canonical 23925cd4, and still differs at+22. The initializer retains its two
register bytes. This candidate is unselected and earns no new exact credit.
Comparing that removed frame-call site with the target is a retained lead.

The new header is consumed only by the two nonexact Aya units. No global relocation,
compiler profile, accepted source or match ledger changed. Current selection and
continuation steps are in `RE_HANDOFF.md`.

## Whole-payload refresh and release search,2026-10-25

A fresh serial SP1 build of the unchanged selected source reproduces the
complete **4859-byte** payload:4531 callable bytes, one alignment byte and 327
metadata bytes. Canonical SHA-256 is
`6f70b6f354fdff459a628bdfbf0a7a3c12fe854a65f95f6cf33731b5d606b066`;
target payload SHA-256 is
`e7667d2ccbd8681049553b243f9aac7405419fa4a732136f953ed86549b2ef76`.
The full replay has only two unequal bytes:61FCA7 native 8E/candidate86 and
61FCAF native 41/candidate40. These select ECX versus EAX for the action 856
heading pointer. The alignment byte and all 327 metadata bytes agree.
There are no masks, relocation omissions or new exact claims.

Reproduce the focused build with `scripts/repo-python scripts/build.py --unit
gpt-web-aya-object-action-entry --compare --json` (expected exit 1). Selected
source/header hashes remain fa06d792/2ed12ce9. No source, header, unit, compiler
profile or relocation ledger changed during this refresh.

Microsoft's retained release tables independently document later C2 versions
[14.0.50727.3080](https://support.microsoft.com/en-gb/topic/fix-when-you-run-an-application-that-is-built-by-using-the-ot-compiler-option-in-microsoft-visual-studio-2005-service-pack-1-sp1-some-if-statements-may-run-incorrectly-270601b8-04f6-f517-0c20-38e6de2740d7),
[14.0.50727.4025](https://support.microsoft.com/en-us/servicing/visual-studio/hotfix/2017/01/fix-error-message-when-you-build-a-project-that-has-a-very-large-function-in-visual-studio-2005-serv)
and
[14.0.50727.5587](https://support.microsoft.com/en-us/servicing/visual-studio/hotfix/2017/01/fix-errors-occur-after-an-exception-is-thrown-or-a-declspec-noreturn-function-is-executed-when-you-r).
Their release existence does not establish which backend built TH105, or that the
documented defects explain this register choice. No executable compiler package was
recovered or executed. Earlier KB932232 payload inspection already established that
package has no C2 member; it was not repeated. Archived support/download pages alone
do not attest a compiler binary. Keep this release question parked until an
authentic package can be recovered; do not repeat the closed source/flag controls.

## Rejected controls and analysis limits

The saved pre-change baseline is sourcec9d1abb5, canonical payloadb4f36926.
Pinned RTM, embedded debug information/Z7,19 explicit int argument carriers,
an inherited virtual-prefix view, a discarded-return declaration and an
action 856 heading-pointer local are fully payload-identical on that input.
That earlier /Zi attempt failed C1902 in its PDB manager and was not a codegen
result. The successful current-epoch /Zi refresh above supersedes that blocker.

After the short fix, direct/explicit short conversions, inherited virtual
prefix, local/shared heading carriers and real shared scalar carriers leave
the same two bytes. An unsigned-short parameter changes the frame and removes
the 19 conversion-helper calls, so it is not selected. Narrowing the real
float-copy-only shared_angle alias to float adds eight bytes and is rejected.
Do not repeat these unchanged controls as if the source context were new.

The earlier action 856 pass started from source 8f036434 and retained the
same 6f70b6f3 payload/two differences. A double Y-offset literal, direct
angle-argument expression, EHa exception model, generic copied-word storage
with real float reads, and a layout-checked multiple-inheritance model are
each fully byte-neutral. The latter preserves a330-byte primary prefix,
an 8-byte secondary base at+330, and the observed 338/340/348 fields; it is
a source-layout control, not proof of the original complete class definition.
A genuine repeated conversion/virtual operation fails the normal comparator
when emitted out of line; no invented binding is supplied. Its inlined
control is also fully payload-identical.

A real sequence-word snapshot changes prefix/payload to 4524/4851 and no longer has
the target comparison structure. Explicitly widening the returned angle before
negation adds the non-target materialization,4540/4867. Combining an unsigned formal
with explicit signed conversion still produces the previously rejected 5052/5379
payload without the 19 conversion calls. None of these controls is selected. No
register-normalized acceptance, source change, native claim or exact credit follows.

The earlier /GL diagnostic used seven actual source-provider objects, real
static CRT/SDK libraries and real DLL startup. The old baseline and preserved-type
short sources both acquired an aligned EBP frame, unlike target. The short
source fixes the call preparations even there. A float-copy variant restores
the entry frame but retains the wrong 4540-byte metadata boundary. Linked
images are neither executed nor accepted; preliminary table/CFG inspection
does not claim full linked relocation or tail qualification.

The link has no placeholder functions, unresolved overrides, fabricated
callers or absolute code bindings. Its only function alias joins the two
source names for the real 596370 receiver-only operation. Six direct engine
providers compare exact;596370 and the two quantized lookup providers retain
their known nonexact status. For a coherent private float lookup declaration,
changing only the two return declarations preserves their full 94/88-byte
COFF sections and relocation inventories. This does not accept those helpers
or modify their public sources.

Direct Ghidra independently verifies imported identity, entry and all mapped text
bytes. Its primary project initially has no Aya function; bounded read-only decoding
of the 1195 attested instruction starts and a4531-byte temporary function supports a
decompiler hypothesis, whose unreachable-block warnings do not override the raw CFG.
All nine DB files remain unchanged and the temporary project alias is removed.
Required IDA preflight rejects its wrong target; no IDA semantics or factory adapter
is used.
