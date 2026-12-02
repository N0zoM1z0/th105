# Complete binary design loader source; exactness still open

Target: original Japanese TH10.5 v1.06a, SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`src/ui/DesignBaseLoad.cpp` provides the full CDesignBase binary parser and
its source-visible gauge initializer. Both remain nonexact. The texture-load
dependency now matches through their real linked context; follow
[the current checkpoint](#real-loader-context-and-exact-texture-boundary-2026-12-02).

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
# Expected exit1: the complete cleanup handler differs.
```

## Observed format and ownership

The complete loader `40B000..40BA69` remains 2666 bytes/860 instructions, SHA256
`756f150004243d88a9dd987bcf9aec662b7a4c7caf808a789a72749adf2b16e2`.
Fresh CFG traversal resolves all seven table entries at 40BA6C and reaches all
860 instructions, including the two nonreturning vector-range failure sites.
Thirty static virtual read sites recover this stream:

| Part | Fields |
| --- | --- |
| Header | ignored four-byte signature; unsigned texture count |
| Each texture | unsigned filename byte count; counted filename bytes; signed x/y/width/height words |
| Object header | unsigned object count; then unsigned ID and signed one-byte tag per object |
| Tag 0: sprite | texture index; signed x/y; flags word |
| Tag 1: base object | signed x/y |
| Tags 2..5: gauge | texture index; signed x/y; flags word; mode is tag minus 2 |
| Tag 6: number | texture index; signed x/y; six signed words: glyph width, glyph height, columns, spacing, integer digits, fractional digits |

The loader ignores open/read results and the signature value. Source preserves
those calls and their data destinations. Split-path processing writes the
directory and extension outputs; the latter buffer is reused for counted
texture filenames. Each name buffer is cleared to 260 bytes, then composed with
the directory using the target-owned `%s%s` format. There are three real 260-byte
buffers, without artificial stack padding.

The temporary native rectangle vector is filled from a zero rectangle; the
owner's native handle vector at+4 uses `assign(count,0)`. Texture handles and
rectangle fields use checked `at` access while loading. Factory selection uses
checked subscripts. Number objects retain the otherwise-unused rectangle
subscript's validation, then use their separately supplied dimensions. The
explicit discarded-value expression preserves a real observed check rather
than allocating an unused local.

The four allocation sizes are AC/18/BC/E4. Raw RTTI names the owners
CDesignSprite, CDesignObjectBase, CDesignGage and CDesignNumber. Their sprite,
gauge and number members begin at+18. Member RTTI independently confirms
CTile -> CSpriteBase -> IColor, CSprite -> CSpriteBase -> IColor,
CGage -> CSprite -> CSpriteBase -> IColor, and CNumber -> IColor.
The source uses genuine polymorphic construction and guarded physical layouts;
there are no manual vptr stores or copied instruction bytes.

Positions convert signed integers to float fields+0C/+10. Sprite/gauge flag
bit 0 sets scale X to-1 and Y to 1. Nonzero IDs are inserted without replacing
an existing map key, then the new object is disabled. All recognized objects
are appended to the owning list; unknown tags consume no extra payload.
Existing list/map state is preserved, and the final member iterator becomes
list begin. RAII owns the file and temporary rectangle vector. Objects remain
raw pointers before publication, matching the observed construction model.

## Source boundaries and remaining compiler differences

The initial standalone COFF control had a2532-byte callable plus 28 adjacent switch-table
bytes. These are **unrelocated structure facts**, not a2532-byte canonical
match. The target has an aligned EBP frame; the ordinary source omits it.
Strict comparison first blocks on the unqualified function-local symbol
`__ehhandler$?load@CDesignBase@th105@@UAEXPBD@Z`.

The target's46-byte handler 6BE6A6, FuncInfo6E4E68 and two unwind entries are
independently pinned. Source FuncInfo also has two states, but this does not
establish equal frame offsets, funclets or metadata. No address binding is
introduced to bypass that missing proof. The native Construct_n/Assign_n,
map insertion/list growth and factory-construction boundaries also need honest
TU/ABI recovery before a whole-parent canonical comparison can pass.

For texture loading, source calls the actual normal-ECX public 99-byte
`TitleResourceManager::load_texture @ 404C90`, whose four stack arguments and
RET 16 were freshly verified from the target. The original loader inlines this
operation through 405090/409080/405200. Recovering that source visibility is
still required. The new unit uses the public declaration only; it neither
includes nor copies the inherited naked-assembly implementation. No ordinary
external facade is invented for those private entries.

The old unsupported `int load` header declaration becomes a source-facing
`void load`. The four independently accepted 43FCA0 caller sites ignore EAX;
the parent cleanup does not publish an intentional result. Original nominal
return spelling remains an inference, rather than a new ABI theorem. The
implementation contains no fabricated return value.

## Gauge initializer and bounded controls

`CGage_initialize_texture @ 41B280` is a complete 360-byte/107-instruction
RET 12 callable, SHA256
`e160e6a43225f641135b7b956e43102d8d1c34aa8a6e1962761abbc81a26d93a`.
The factory passes its CGage member in ESI, mode in EAX, and handle/width/height
on the stack. The normal public size query 404E60 receives the **handle parameter
as its width-output destination**, plus one height-output local.

The genuine same-TU C++ helper preserves that alias, writes dimensions/mode,
handle/pivots, UV spans and quad coordinates, colors/Z/RHW, scale and angle.
Interleaving reused float lifetimes with their vertex stores recovers all 65
x87 operation forms under strict FP with exceptions off. Stack scratch homes
and integer scheduling still differ; this is not native numerical, unmasked
exception, arbitrary alias or exact coverage. Source mode is in **ECX**, while
the target requires **EAX**. Both caller and callee are defined together; no
external declaration pretends that those private contracts already agree.

| Private control | Full helper size/result |
| --- | --- |
| double-valued ratios | 277, nonexact |
| float ratios, default FP/exceptions off | 317, nonexact |
| strict FP, four hoisted float locals | 356, nonexact |
| strict FP, immediate exceptions on | 362, nonexact |
| strict FP, interleaved reused floats | 360, nonexact+5; selected |
| texture publication inside query argument | 360, nonexact+5 |
| genuine file-local cdecl definition | 358, nonexact+5 |
| mode-last source parameter order | 360, nonexact+5 |
| genuine internal-class member definition | 368, ordinary thiscall/nonexact+0 |

Same size and instruction count confer no exact credit. These bounded results
leave original member/free-function spelling, private register lowering and
larger TU/LTCG visibility open; they do not prove an impossibility.

## Durable state and replay

The loader's existing authored rule retains its selection and gains current
source evidence. A new positive rule classifies only the 360-byte gauge helper,
with its full target hash, reachable factory call and CGage vtable witness.
All 197 predecessor selectors are unchanged; only these two bounded witness
sets were revalidated. `matches.csv` is unchanged.

The shared return declaration's full quoted-include closure has 15 units,
including the new pending unit. All **50 predecessor accepted functions in
14 actual consumers** were rebuilt serially and remain exact. No unrelated
unit, cold aggregate replay or new aggregate percentage is claimed.

Selected source SHA256:
`0702b0758d231a105cf3dd7aa59d3e4f13bef26f79353bc370e985cca2efbec3`.
Formal COFF SHA256:
`a7389135f6063f4d6f64dad66f6d14cfb4efd2bb3087212dc1619c6f1f074a55`.
Facts, frozen controls, source/EH structure, comparison failures and all
affected replays are under `build/design-base-loader-source-20261021/`;
private recipes are in the same-named `.analysis/` directory. IDA rejects its
wrong-target session; no Ghidra session or database mutation is used. Builds
run serially on CPU 0 at nice 10.

Next work must qualify the EH/TU boundary and recover real private texture and
gauge helper visibility. CDesignBase cleanup 40BB40 and Reimu 496540 remain open.

## Fresh gauge argument-lifetime controls

After the separate cleanup acceptance, a cold build of the unchanged loader
CPP `0702b075` with the current handle-value header still leaves 41B280 at
360 bytes, nonexact +5. Its full canonical helper SHA256 is
`52572feed070b2da682c1b4727319d2a6118f655d32d32d9630b197f5affb1bc`.
The three accepted empty virtuals in the same unit remain exact.

Raw caller 40B707 sign-extends the actual tag into EAX before loading the
checked handle value; 40B725 subtracts 2, and 40B72B calls with ESI pointing at
the member. This motivates two source-owned argument-lifetime controls:
an explicit `const int mode = kind - 2` immediately before the real call, and
that mode capture followed by a separate checked-handle capture. Each local
feeds the actual initializer; there are no inert values or register facades.

Both complete helpers are byte-identical to the baseline, including the ECX
mode input, first +5 mismatch and scratch homes. All three accepted empty
virtuals remain exact in both private builds. These tested captures therefore
do not recover the target private lowering. Original source/member spelling
and honest larger TU/LTCG context remain open; no compiler setting or public
source is changed and no new exact is recorded.

No unrelated replay or aggregate claim is made. The preceding cleanup blocker is now
superseded by its complete 310-byte
acceptance.

## Shared reader forwarding control, 2026-10-31

The later genuine read_file_buffer helper was tested at all 30 reader sites. A fresh
baseline and that control emit identical raw 2580-byte main COMDATs,
SHA-256fe527be121cf925ff120f33f741054dbe3884581598a51ddb115f982e1cc4a19. This is
section data, not a new callable-size or canonical-equality claim. The main remains
blocked by unqualified EH; the gauge stays 360/native360 and nonexact at 5. All three
existing empty-virtual witnesses still compare exact. The helper change was restored
out of selected source. This closes the reader- forwarding question for this current
context without another spelling grid.

## Typed gauge handle and closed member control, 2026-12-02

A real `DesignTextureHandle` by-value parameter recovers the target gauge
helper's private **ESI receiver / EAX mode / RET 12** convention from ordinary
C++. The caller already stores this four-byte class in its checked handle
vector. Its parameter value is also the real width-output destination through
`&handle.value`; no register declaration or layout change is needed.

The complete helper remains 360 bytes / 107 instructions, with only eight
bytes unequal at +214, +218, +234, +238, +247, +263, +292 and +296. These
select scratch homes: source reuses the handle parameter at ESP+8, while
target reuses the dead width parameter at ESP+C. Main-loader comparison still
blocks at its unqualified EH relocation. All three accepted empty virtuals
in the source unit remain exact; no new exact credit is recorded.

A width/height value pair was byte-neutral. Reusing the right-coordinate
variable for the bottom coordinate changed the x87 schedule (356 bytes), so
that control was restored. A genuine CGage member in the retained real
reader/texture/design LTCG context emits 363 bytes with a stack receiver; it
does not recover the native private entry. The selected source retains the
file-local helper and the typed handle. These controls do not resolve the
original member/free-function partition or authorize a fabricated ABI.

Focused command and current evidence:

```bash
scripts/repo-python scripts/build.py --unit gpt-web-design-base-load --compare --json
```

`build/design-load-work/formal.json` records the complete failed comparisons
and three accepted siblings. The target/source helper disassembly and the
closed member control are retained in `build/design-load-work/`.

## Real loader context and exact texture boundary, 2026-12-02

The loader's public texture-load dependency `0x00404C90` is now complete
**99/99 bytes** from ordinary C++ in `exact-first-csv-file-loading`. Its canonical
SHA-256 is `e1e7a44481f2af11e1217f3b250c9170f0855b87c9063a8b643f510ed5fe7917`.
All three REL32 fields replay: acquisition at `+20` to `405090`, bitmap loading
at `+45` to `409080`, and failure recycling at `+61` to `405200`. The source
keeps normal member declarations; the compiler naturally chooses EDI for the
private acquisition receiver and EAX for recycling.

`ScriptFileLoading.cpp` now includes `DesignBaseLoadLinked.cpp` after its real
reader/bitmap providers. The latter composes the selected loader, texture
manager and the virtual implementations needed by the four allocated design
classes. `TitleResourceLoad.cpp` defines real acquisition and calls the actual
`TextureFileLoading::load`, replacing its declaration-only views. Existing
unsigned-list library source supplies the same ordinary library boundary used
by the accepted release context. Three include guards prevent repeated source
composition from defining constructors, integer rendering or token providers
twice. No new exact credit is assigned to those providers.

The context matters: retaining only the reader/bitmap/token graph emits a
93-byte wrapper. Keeping its real design-loader caller and virtual providers
emits all 99 native bytes. Both the earlier private full context and the
selected reusable source composition reproduce this result. The existing CSV
export set is preserved, and its fourteen accepted reader/file/palette/PNG/DDS
entries replay exact in the expanded unit.

### Remaining caller differences

`CDesignBase::load` stays the focused, unaccepted function. Its canonical target
is still 2,666 bytes / 860 instructions. Its complete switch payload is
2,696 bytes, SHA-256
`31ac3171b3a55e616c06c0aa50b6334a276b03aaeeb06ee0337bce1caaa06b36`.
The seven words at offset `2668` point to `40B437`, `40B5B8`, four instances
of `40B66D`, and `40B7ED`; the dispatch is at offset `1072`. The two bytes
between the return and table are `8B FF`, not INT3 padding. The linked function's
manifest entry now enforces this complete native contract.

The current linked candidate has a completely traversed 2,589-byte /
829-instruction callable and a 2,620-byte payload. The linked comparator now
resolves its dense switch and checks the whole envelope. It blocks at
`full lifecycle/EH region differs: cleanup handler`. These sizes are diagnostics,
not a canonical byte score.

Its EH graph has the same two states but different storage: handler frame
references are `-3FC/-400` versus native `-3F4/-3F8`; file cleanup uses
`ECX,[EBP-3A4]` versus `ECX,[EBP-3A8]`; rectangle-vector cleanup uses
`ESI,[EBP-3E4]` versus native `ECX,[EBP-3D0]`. The source inlines handle-vector
assignment where the target calls `_Assign_n` at `40C2E0`, and map insertion
also uses a different private result-buffer protocol. Recover these real STL
boundaries and frame lifetimes next, while retaining the proven texture ABI.

A handle-return overload was byte-neutral in the earlier full context and was
restored. Calling the existing `CNumber::initialize` out of line, then making
its body visible before the loader, changes inlining and texture-call argument
pruning without closing the caller. An ordinary float spacing local recovers
the observed intermediate rounding but leaves the rest different. Those source
controls were also restored; the selected loader body is unchanged.

Focused reproduction and evidence:

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x00404C90 --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

The last command remains blocked. `build/design-load-work/texture-accepted.json`
records the complete successful wrapper comparison;
`csv-accepted-replay.json` and `affected-replay.json` retain the focused accepted
consumer replays. `Canonical-diagnostic.json`, `Canonical-loader.txt` and
`loader-target.txt` retain the complete raw caller CFG/EH and native disassembly.
The COFF gauge/empty-virtual controls remain in `gpt-web-design-base-load`.

## Complete linked switch comparison and assignment inlining, 2026-12-02

The strict linked comparison now reaches the actual cleanup-handler mismatch.
`linked_switch_payload.py` reuses the existing payload contract for one unsigned,
guarded dense table with a shared return. It checks complete callable CFGs,
case ownership, guard bypasses, alignment and every source HIGHLOW table/dispatch
field. The original fixed-base exe strips relocations, so its complete pinned
payload hash and decoded destinations establish the target side. Source code,
alignment and rebased jump words must all equal the target before acceptance.
Indexed maps and multiple linked tables remain outside this extension.

The real loader smoke checks 860 native and 829 source instructions, all seven
destinations and eight source HIGHLOW fields. Its full 46-byte EH handler then
fails equality at the previously observed frame offsets. The handler's final
jump now maps explicitly to `___CxxFrameHandler3 -> 6899E7`, verified from
the native E9 and the actual CRT symbol. Relevant
linked-code, lifecycle, workflow and COFF-payload tests pass, including rejected
guard bypasses, missing/duplicate relocations, partial boundaries and altered
code or table words. All fifteen accepted functions in the expanded unit replay
exact after the tool change.

The assignment boundary has a concrete C2 explanation. Read-only hardware
breakpoints in pinned SP1 C2 locate `ShouldInlineCallTuple`,
`ShouldInlineInlinee` and `InlCallGraphDecision`. For this caller's `_Assign_n`,
both eligibility and final policy return 1. The call-graph cost starts at 92,
receives benefit 10 and reaches the comparison at `10B6A582` with cost **82**,
threshold **84**, weight 7, parent size 553 and nine recorded constants. The
traced link finishes normally and emits the same complete loader payload as
the untraced baseline. The selected source therefore needs its original
cost/context recovered; the current call is not disappearing in the frontend.

Ordinary explicit copy assignment and a named const zero handle are byte-neutral
over the full 2,620-byte source payload. An explicit copy constructor changes
argument temporaries but still inlines `_Assign_n`. Adding the actual accepted
background initializer, first with its existing scalar vectors and then with
shared handle-class vectors, also leaves the loader at 2,589 bytes with the same
EH homes and inlined assignment. Those controls are restored. One additional
real caller is insufficient to recover the native boundary.

The native erase at `40C270` independently equals the complete 99-byte
`vector<DesignTextureHandle>::erase`, including its parameter-check relocation;
the scalar VC8 instantiation is 90 bytes with `memmove_s`. This supports the
current design-vector model and corrects the earlier claim that a caller's
`40C2E0` edge alone proves a scalar element type. Its existing compiler exclusion
is unchanged.

Current evidence is under `build/design-load-work/`: `loader-dense-compare.json`,
`dense-envelope-smoke.json`, `csv-accepted-replay.json`,
`vector-erase-control.json`, and `inline-{callgraph,cost}-trace.txt`. The matching
GDB scripts and launchers reproduce the C2 observations from the current linked
object. Continue with the assignment's source/TU context and stack lifetimes;
the loader remains unaccepted and exact totals stay unchanged.

## Mixed COFF callers recover two loader boundaries, 2026-12-02

A real native COFF background initializer restores the loader's call to
`vector<DesignTextureHandle>::_Assign_n`. The emitted CIL helper at `40C2E0`
equals all **105 bytes**, including its aligned EBP frame and five REL32 fields:
`+32/+45/+74 -> 68A143`, `+61 -> 40C270`, and `+92 -> 40C8F0`. Its canonical
SHA-256 is `0e96086f14d8b6f467c839fa8602ed0b001d88cf5fff4e3b2d9450013cc3c037`.
The helper's origin is now compiler-generated and excluded from authored
progress. Eight raw direct-call candidates point to it, including the loader,
effect/fighter resource loading and five background/weather initializers.

`BackgroundBase` now stores the same four-byte handle class in both vectors.
Keeping packed-token reads and writes explicit through `.value` is necessary:
implicit class assignment changes the 512-byte common initializer to 501 bytes.
The explicit member version retains **512/512**, BG04 **335/335** and BG16
**868/868**. All 45 previously accepted consumers across its 26 affected units
replay exact. The initializer also calls the actual `CSpriteEx` texture method,
replacing the old declaration-only view.

The selected loader unit links that existing background source as COFF, with
the actual sprite texture provider in CIL. It also links the real
`CNumberRuntime.cpp` as COFF. A scoped include guard prevents a second integer
renderer definition in the design-render providers. This recovers the native
seven-argument `CTile::set_texture_options` call rather than the CIL-only
four-argument specialization. The native object independently reproduces the
complete tile initializer **266/266** and integer renderer **312/312**. The
existing linked frontend already compiles and fingerprints native inputs;
its path check now permits ordinary repository C++ sources as well as library
instantiations. Native background code needs no additional exported member.

The complete caller remains **2,504 bytes / 799 instructions**, with a
**2,532-byte** traversed switch payload. Strict comparison still fails the
cleanup handler: source frame references `-3FC/-400` differ from target
`-3F4/-3F8`; file cleanup is `ECX,[EBP-3B4]` versus `ECX,[EBP-3A8]`, and vector
cleanup is `ESI,[EBP-3E4]` versus `ECX,[EBP-3D0]`. The source also retains a
different private map-insert result-buffer protocol. Recover these lifetimes
and STL boundaries next. The original TU partition remains unknown.

Closed controls: splitting handle construction into two 16-bit stores, using
actual base-pointer containers, a default rectangle temporary and a raw-token
assignment overload do not close the complete caller. Linker ICF preserves the
same remaining frame differences. Exporting the tile API alone changes code
but does not reproduce the caller; the retained context uses real runtime
source instead. Adding the large select constructor as native context requires
62 unrelated unresolved symbols, so that expansion was stopped and restored.

Focused commands remain the three in the preceding checkpoint. Current private
evidence is `build/design-load-work/vector-assignment-control.json`,
`Canonical-diagnostic.json`, `loader-dense-compare.json`,
`background-accepted-replay.json`, `csv-accepted-replay.json`, and
`gpt-web-design-number-render-mixed-replay.json`. All 64 affected accepted
functions remain exact; 76 linked-comparison and 35 workflow tests pass, as does
basic CI. `mixed-native-provider-compare.json` records the three complete COFF
provider comparisons. `compare-assignment.py` replays
the complete helper from the built image; the canonical `.coff2.obj` retains
the complete number/tile providers. No main-loader exact is recorded.
