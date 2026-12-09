# Canonical comparison after VC8 LTCG

`kind = "linked_candidate"`, profile `vc8-sp1-ltcg-o2`, compiles real C++ with
`/O2 /GL /GR /EHsc /MT` and the unit's explicit GS setting, then performs a
resolved `/DLL /NOENTRY /LTCG /NODEFAULTLIB /OPT:NOICF` link. It supplements the
existing COFF path when link-time code generation owns the observed boundary.
It does not change COFF comparison or authorize partial-function matches.

The first accepted example is scene retirement `408870`,281/281, in
`cross-v106a-application-scene-lifecycle`. Its ordinary COFF candidate is 278
bytes; LTCG naturally emits the target's eight-byte-aligned dual-EBP frame.
The same source's scene-handoff producer remains 189/148 nonexact.

The second accepted example is packet-handle manager destruction `413820`,
98/98, now in `exact-first-network-udp-lifetime`. Its ordinary COFF form is 97
bytes. A genuine ordinary COFF `std::list<unsigned int>` instantiation linked
before the CIL input preserves the shared list helper ABI while LTCG retains
the packet deque's private ESI helper. The pool constructor `413780` and the
owner constructor `412B10` are exact in the same unit. The owner destructor
`412CC0` is not: the comparator rejects its multi-state cleanup FuncInfo, so
compare that unit by address. See [the complete evidence](NETWORK_UDP_PACKET_POOL_2026_10_16.md).

The third accepted example is shared handle-token release `405200`,167/167,
in `cross-v106a-network-winsock-send-client`. Its genuine private EAX entry is
generated from an ordinary member definition and its actual sender caller.
The real senders and native thread callback are exported; a typed caller contract independently attests
the private entry. See [the full shared-release evidence](HANDLE_MANAGER_RELEASE_2026_10_16.md).

`CDesignBase::render @ 40BC80` is also complete 135/135. The same native
member-iterator source is 124 bytes under ordinary COFF; GL/LTCG naturally
retains the target eight-byte frame and loop alignment. Its explicit empty
`link_data_targets = []` is accepted because no absolute game data is used;
missing declarations and unbound absolute references still fail. See
[the complete render evidence](DESIGN_BASE_RENDER_2026_10_21.md).

Texture dimension query `404E60` is complete 148/148 with the genuine handle
lookup definition visible and its ordinary thiscall export preserved. The
ordinary COFF query is 147 bytes. Already attested Kernel32 IAT data cells
resolve the real VC8 GS-report helper; no static-lifecycle guard changes or
ABS code providers are used. The lookup's independent probe remains nonexact.


## Build and reference identity

`CDesignBase::virtual_cleanup @40BB40` extends the closed-CFG contract to one
typed vector range-error exit,310/310 exact. `error_tails` must name the actual
unexported CIL `_Xran` helper and exact target E9 site. Independent pinned
target error/throw/record anchors, source CRT throw thunk/IAT, native message,
actual ThrowInfo argument and exception layouts establish the terminating
error role. Both complete caller CFGs then close and the named E9 REL32 field
is replayed normally. This authorizes no general escaped branch, helper/EH
exactness, origin exclusion or literal allowance.

Optional `preserve_public_members` retains normal public thiscall, cdecl or
stdcall ABIs without registering duplicate target functions. Unique source
CIL ownership, actual export identity and native implementations are required;
these roots add no match credit and cannot replace the comparison root.


`config/tools.lock.toml` pins cl/c1xx/c2/link, both complete header trees and
the actual VC8 `msvcrt.lib`/`msvcprt.lib` and Platform SDK `WS2_32.Lib` import libraries. The runtime libraries
resolve runtime function identities with normal linker-produced import thunks;
their bodies are outside the selected authored comparison. No synthetic
callee implementation, assembly, source byte array or forced return is used.
The compiler still uses the stated MT source profile. The import libraries
serve as link resolvers for external runtime calls, whose original static-game
destinations are separately attested and replayed by name.

Optional `linked_coff_sources` accepts only distinct existing C++ files below
`src/library/`. They compile serially with the same flags except `/GL`, and
link before the source CIL object. The input digest, source/object hashes and
commands are recorded in provenance. They supply real compiler-library
instantiations, without authored credit or a claim about original TU partition.

Optional `linked_cil_sources` adds real C++ translation units to the same LTCG
link. Each entry names a distinct `src/` source and an `inline_mode`:
`default` retains `/O2` inlining, `explicit` adds `/Ob1`, and `disabled`
adds `/Ob0` for an independently emitted member. Compilation stays
serial, and source/header dependencies, mode, compiled-object hash and commands
are retained in the build evidence. Arbitrary additional flags are rejected.
The [BGM playback worker](BGM_PLAYBACK_WORKER_2026_10_31.md#canonical-completion-with-a-separate-volume-module-2026-12-02)
is the first accepted example: keeping the actual volume method in a separate
`/Ob1` CIL module restores the stream's private EDI entry and the complete
326-byte caller. Comparison roots still require unique ownership by the main
CIL input unless a private call path names a separately compiled leaf.
That path checks the exact linker-map owner against the hashed CIL input,
an unexported intermediate in the main CIL object, and every declared
reachable direct call in both caller CFGs. The leaf still requires complete
canonical equality. The BGM volume setter at `0x00401830` uses this contract.
A direct call (`via = []`) supports a separately instantiated SDK checked deque
const dereference. `CScript::next_command` uses it at `0x00405AF9`; the leaf's
source ledger row is identified as compiler-owned.

With a nonexact caller, `sites` names one or two ordered calls and checks
all mapped source address operands as well as the complete caller CFG.
The package-index registration caller uses one site for the SDK pair
conversion. In a freshly exact caller, `sites` can name two or three calls.
BGM allocation uses two for fresh/reused stream
construction; shutdown uses three for token release. A cleanup witness
can follow one exact
direct caller edge, as for the BGM manager → stream → reader destructors.
Comparison replays each caller and its declared cleanup regions before
accepting the next body.

Unit `link_data_targets` explicitly binds only existing game data and named
Win32 IAT cells. A generated COFF file contains an absolute external symbol
table with **zero sections and no code/data payload**. Every declared field
addend must have its exact ledger bytes in the hash-attested original PE;
IAT names must independently match its import directory. Executable addresses
are forbidden as absolute data bindings. No existing allowlist is widened.

Optional `link_import_targets = ["_sendto@24=0x006898CC"]` links the actual
pinned SDK archive. This narrow registry supports only the independently
hashed i386 code/ordinal20 short import member, with exact `_sendto@24` symbol
and WS2_32 DLL identity. The target must be an excluded, executable six-byte
candidate containing `FF25` to the independently attested ordinal 20 IAT slot;
its literal bytes and zero addend are checked. Comparison requires the source
PE's actual ordinal import, matching linker symbol/library ownership and the
function's explicit callee mapping to agree with that contract. pefile's
convenience name for an ordinal import never replaces the ordinal identity.
Named or different-ordinal SDK calls, arbitrary libraries and executable
absolute bindings remain rejected. The source calls the ordinary stdcall API;
the real library/linker supplies its thunk. See [the send-worker evidence](NETWORK_UDP_SEND_WORKER_2026_10_16.md).

The link must resolve every symbol without `/FORCE`, linker errors or linker
warnings. Compiler/linker environment overrides are cleared. Output is a
function-comparison image referring to the original game's data context;
it is never executed or presented as a standalone reconstructed application.

## Independent boundary and byte checks

`scripts/linked_pe.py` verifies x86 PE32/DLL/NOENTRY identity and source-owned
export/map agreement. A function may instead declare
`private_from = { caller = "0x00416990", site = "0x00416B01" }` when its real
caller is another configured exported function in the same source TU. The
private symbol must have exactly one CIL-owned map entry, without any function
alias or export, including ordinal-only export aliases. Implicit private chains,
self-witnesses and simultaneous export declarations are rejected.

A private compact switch, such as `CsvReader::parse` at `0x0040F200`, requires
one direct `through_exact_caller` edge. The caller is replayed in the same
image before checking the private entry. The parser then gets the same complete
CFG, alignment, selector, jump-word and relocation checks as a public compact
switch, followed by its declared cleanup EH replay.

Its caller must have reviewed implemented/matching source in that TU. Source
and target caller bodies must both close through complete CFGs. Each must have
exactly one ordinary E8 call to the respective private entry, and the target
instruction must be the declared site. The caller's named callee mapping must
agree. Internal base relocations in this first private-caller contract are
unsupported. Caller source/target hashes and actual E8 sites join the result.
The caller is an ownership witness, not an exact claim; selecting only the
private function still repeats every caller check. No synthetic caller,
resolver code or forced register declaration is added.

An explicit static path may additionally specify `source_file` and `via`, as
in `gpt-web-text-font-color-linked`: exported renderer 412670 -> static
parser 411FA0 -> unexported color 411790. This remains one import-runtime CIL
input, with one to four unique static intermediates, complete caller CFGs and
one declared ordinary E8 per edge. The file must be an actual recursive quoted
include of the primary source, and all caller ledger rows must identify its
reviewed source. Each intermediate must appear uniquely in the actual linker
static-symbol table with `CIL library: CIL module` ownership and no export.
The exported root maps its actual first callee; explicit successive path
addresses/symbols identify each remaining edge. No intermediate is accepted
merely by appearing in a path.

Source-only caller data operands are observed without replay: external game
addresses need attested bindings, internal data/function operands need complete
mapped roles and exact HIGHLOW relocation-field coverage. Missing, unexpected,
duplicate, wrong-type and control-displacement relocations fail. These caller
roles do not establish target data or EH equality, and are never used in the
callee canonicalizer. Its existing full ownership, relocation and zero-byte-
difference requirements remain unchanged. The result records every caller
hash, actual source/target callsite and observed address field. See
the complete font color evidence.

The next linker function bounds each available span;
only trailing linker INT3 padding outside a closed RET is removed. Full
instruction decoding and CFG traversal must own every remaining byte, with no
escaped branches, indirect jumps, traps, unaccounted tails or remote chunks.
The target ledger size is used only for the final comparison, never to crop
the linked function. Equal prefixes of differently sized functions cannot pass.

Every external E8 field resolves through a named linker function, a named
MSVCR80/MSVCP80 import thunk, or the typed SDK contract above, with an explicit target-callee mapping. Only its
REL32 displacement is replayed, without masking bytes. Internal CFG encodings
remain untouched. Every absolute memory reference and game-address immediate
must use an attested data binding/addend; reads/writes cannot exceed its attested
width. One narrow internal-address contract supports native primary vtables:
`link_vtables` fixes source symbol, target allowlist key, source scalar deleting
destructor/target entry and original RTTI type name. The source table and entry
must be uniquely owned by the CIL object, with read-only table/COL data,
matching class RTTI, an executable entry and no extra executable function slot.
The original PE independently attests its exact four-byte allowlist prefix,
zero addend, primary VC8 COL, RTTI spelling and executable candidate entry.

Only `MOV dword ptr [base+disp], imm32` of that source-owned vtable is replayed,
replacing the entire immediate with the attested target address. The source
instruction must have exactly one matching HIGHLOW relocation; all other,
overlapping or duplicate base relocations fail. Pushes, register loads,
indexed stores and hardcoded game-vtable addresses fail. Flat absolute data
bindings cannot impersonate a native vtable. This contract currently supports
plain source classes with a single scalar deleting destructor slot, not
general vtables or source class templates. Other internal image addresses,
floating-literal pointers, EH chunks and indirect jump tables remain unsupported.

A configured scalar destructor may set `vtable_entry` to its exact
`link_vtables` symbol. Its native table then witnesses the entry without
exporting that compiler wrapper. Source/target RTTI and the actual source entry
pointer are revalidated, and only the same-class scalar/vector compiler alias
is allowed. This selector cannot combine with export/private/global entry
witnesses or act as an exported caller. The unit retains a real source export
or CRT lifecycle root. Packet wrapper 4138B0 remains 30/30 through this path,
while normal destruction 413820 stays 98/98. Numbered linker warnings and errors
now fail even with exit status zero; no LNK4102/LNK4210 exception is granted.
See [the guard correction and focused replay](LINKED_WARNING_GUARD_2026_10_21.md).

The sidecar records source/input digest, CIL object, binding object, map and
image hashes, additional COFF inputs, typed vtable and SDK import contracts, all
tool/header/library pins and parser versions. Modified or
stale artifacts are rejected before decoding. Both supported Capstone versions
(CI 4.0.2 and development 5.0.6) pass the rejection tests and independently rebuild
the same 281-byte scene,98-byte pool and 167-byte private release examples. A
build and comparison must use the same recorded parser version. pefile is
pinned to 2024.8.26.

```bash
python3 scripts/build.py --unit cross-v106a-application-scene-lifecycle --json
python3 scripts/compare-linked-unit.py cross-v106a-application-scene-lifecycle --address 0x00408870 --json
python3 scripts/build.py --unit exact-first-network-udp-lifetime --json
python3 scripts/compare-linked-unit.py exact-first-network-udp-lifetime --address 0x00413820 --json
python3 scripts/build.py --unit cross-v106a-network-winsock-send-client --json
python3 scripts/compare-linked-unit.py cross-v106a-network-winsock-send-client --address 0x00405200 --json
```

The normal `build.py --compare`, existing-artifact comparison and accepted-unit
replay dispatch to this path only for linked candidates. Mixed units still
compare every configured function when requested, while the accepted-function
replay selects only matching rows. The two-function example intentionally fails
its full comparison because the producer remains nonexact. These PE units use
the canonical CLI rather than a COFF-only object viewer.

`tests/test_linked_pe.py` exercises named call replay, data width/identity,
escaped/indirect CFGs, unreachable/truncated tails, unowned internal literals,
runtime DLL/ordinal/name mismatches, ambiguous map aliases, symbol-only binding
objects and modified build artifacts, including typed vptr/RTTI identity,
exact HIGHLOW coverage, rejected vtable binding bypasses and extra COFF
artifact tampering. Run the affected tests when changing this comparator;
basic `scripts/ci.py` does not run the full linked test suite. Private
caller tests also reject missing/ambiguous/unreachable E8 edges, wrong source
ownership, unreviewed parents, exported aliases and internal relocations.
SDK tests independently reject archive/member ABI changes, wrong thunk/IAT,
ordinal/name confusion, unpinned symbols, map owners and nonexcluded targets.
Actual compiler/linker comparisons remain target-dependent.

### Alternate caller context

A linked descriptor marked `caller_witness_only = true` can anchor a private
callee in a second compiler context. Its address must have an independent
comparison owner. The linker still retains the caller, but the alternate
descriptor cannot be compared or receive exact credit in that unit. The font
color graph uses this distinction for the renderer and its private leaves.

## One in-body `catch(int)`

`eh_int_catch` names the native GS handler, FuncInfo, catch entry and resume
entry (`handler`, `info`, `catch`, `resume`). The worker's unique private CIL
catch and its actual EAX continuation are checked in the complete body.
Only one unnamed `catch(int)` with two null unwind actions is supported.
The decoder follows the attested exceptional entries, and the comparison
replays the complete handler, tables and `.H` type descriptor as well as the
main code. See `cross-v106a-application-graphics-worker`.

## Single private edge from a cleanup-only caller

An explicit `private_from.caller_eh = { handler, info }` may accompany `caller`
and `site` for one-state cleanup-only callers using the real static CRT cookie.
Only the caller's unique compiler handler and cookie address fields are
role-attested. The bounded handler, FuncInfo, unwind map, private compiler
ownership and exact HIGHLOW coverage are checked; extra mapped fields fail.
The source/native caller still must close and have exactly the declared E8 to
the unique unexported source callee. This does not compare or accept caller/EH
bytes, and grants no field waiver in the accepted callee. Legacy `site` and
two-`sites` behavior is unchanged. See CSV_FILE_LOADING_2026_10_29.md.

## Public compact switches

`switch_payload` can describe one compact table: an unsigned range guard,
`MOVZX` through a byte map, and the adjacent indexed indirect jump. Both
address operands and every table word need source PE HIGHLOW relocations.
The complete replay includes both relocations, the original alignment and
index bytes, and all destinations. `alignment_sites` can name unreachable
VC8 loop padding inside the callable; those bytes are still compared.
For example, Palette BMP load uses two six-byte `lea ebx,[ebx+0]`
instructions before its aligned loop headers, with both displacements
encoded as four zero bytes.
`eh_cleanup` checks the same closed switch CFG before comparing its handler
and cleanup records. The [BMP loader](CBITMAP_BMP_EH_2026_10_19.md) is a
complete example.

`TextureFileLoading::upload` uses `additional_tables` for its second compact
switch. The comparator follows both guarded dispatches through all six
returns and compares both maps, all eight table entries and the alignment
between the tables. The target declares its internal alignment sites; the
source may skip different neutral VC8 padding before an aligned instruction.
Those bytes, too, are included in the comparison.

## Private entry behind a tail forwarder

The archive loader uses `private_from = { caller, site, tail = true }`.
Its ordinary source wrapper is nine bytes: load the path into ECX and
jump directly to the private entry. The comparator checks both complete
forwarders, the declared terminal E9 destinations, the byte-identical
prefix, and the unexported callee's map identity. This witnesses the
loader without assigning authored credit to the wrapper.

## Single private edge from a source-only switch caller

The existing `source_only_caller` witness for a normal constructor or
stdcall helper with full cleanup EH can inspect a public caller with one
guarded dense switch. Both callable CFGs must close. The target payload is
pinned, and the compiler image must own the dispatch and all table words
through HIGHLOW relocations. The source may schedule one flag-neutral
stack store between the index comparison and unsigned branch; no incoming
edge may skip that comparison. The caller contributes the unique E8 edge,
not an exact match of its code, table destinations or EH.
See [network rejection](NETWORK_REJECTION_FULL_EH_2026_11_01.md).

## Private member below an exact caller

`private_from = { caller, site, through_exact_caller = true }` permits one
explicit additional edge below an already directly witnessed private caller
or an ordinary public caller.
The caller must be marked matching and freshly replay **exact in the same
image** on every child comparison. Its source raw hash, canonical hash,
target hash, map identity, complete CFG and HIGHLOW coverage are bound to that
replay. Recursion, longer implicit chains and nonexact parents fail. The
child's own complete comparison is unchanged.

Full `eh_cleanup` comparison also supports ordinary unrenamed public members
and this exact-parent private member case, using the real static CRT cookie.
It still compares the entire handler, every cleanup funclet, FuncInfo and
unwind map; this is not the source-only caller-role contract above.

## Source-owned byte-string reads

An explicit link_literals entry identifies a genuine compiler byte-string
symbol, the same target data key and bounded read_offsets. The compiler
name's encoded extent, unique CIL map owner, full source/native bytes,
read-only non-executable sections and existing target-ledger addends must
all agree. Only MOV/MOVZX/MOVSX register reads within those bounds qualify.
Writes, escaping addresses, unlisted offsets and overruns fail. HIGHLOW
coverage is still exact; this is not a general data relocation waiver.

The exact-parent report now uses the generic exact_caller key. A public
parent is eligible only with the same fresh same-image full exact replay,
ledger evidence, hashes, map ownership, CFG and relocation checks as the
private-parent case. Recursion and implicit longer chains remain forbidden.


## Five-slot reader families

link_reader_vtables explicitly admits only the real CFileReader and
CPackageFileReader families. Full five-slot tables, primary RTTI, unique
source CIL method ownership, native executable candidate identities and
source HIGHLOW coverage are mandatory. Extra executable slots fail. The
fixed-base target table is compared in full; its relocation section is
stripped. Existing single-/two-slot and vptr-store gates are unchanged.


Public virtual thiscall source members are also eligible for full cleanup EH
comparison when exported under their actual unrenamed symbol. The static
cookie, complete handler/funclet/FuncInfo/unwind and relocation checks remain
identical.

## Original static Xiph providers and Ogg callback slots

link_xiph_sdk=true selects only the hash-pinned original 1.0.1 archive and its
three static libraries. Their extracted bytes are part of build provenance.
The option requires the pinned static CRT; only its actual libcmt:_file.obj
stdio initializer is added to the fixed C-initializer set for this mode.

link_ogg_callbacks=true verifies the complete source-owned four-function table
against the existing native slot anchors. Only dword MOV register reads are
admitted, and source table/code ownership and HIGHLOW coverage stay mandatory.
There is no arbitrary callback table, data alias, import or code stub contract.


## Source-owned IEEE numeric literals

link_numeric_literals explicitly pairs identical existing VC8 __real@ names.
The complete 4/8-byte IEEE spelling, unique real CIL ownership, readonly source
and target bytes, native literal kind and sole zero addend must agree. Only
single-memory-operand, full-width x87 reads are canonicalized. Writes, narrow
or interior reads and address escapes are rejected. No target anchors expand.
The default contract remains empty.

preserve_public_members also accepts ordinary public nonvirtual normal
thiscall destructors under their real decorated names. Constructors, virtual
destructors and deleting wrappers are not included. The existing unique source
export/ownership witness remains mandatory. See
for the complete cleanup EH example.

A normal nonvirtual private destructor can also carry full cleanup EH through
its real exported caller. Existing private-entry qualification still requires
complete caller CFGs, exact edge multiplicity and unique source ownership.
Only the child receives byte credit; every child instruction, handler, funclet
and metadata byte still compares in full. Other private methods retain the
exact-parent requirement.
