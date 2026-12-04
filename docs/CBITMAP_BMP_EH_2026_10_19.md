# CBitmapData BMP: EH lifetime and allocator-interface evidence

Continuation of [the boundary/source-form audit](CBITMAP_BMP_2026_10_19.md),
with one writable scope: authored BMP root `0x00419FF0`. This checkpoint
checks the remaining lifetime assumptions against current target and compiler
evidence.
Original Japanese 1.06a SHA256 remains
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The 2,230-byte callable boundary is unchanged. The current narrow link
matches the complete 88-byte cleanup region and differs in 22 payload bytes.

## Current narrow link

A CIL input containing `assets/CsvFileLoading.cpp` and
`assets/CBitmapDataRuntime.cpp` has the 0x430 frame. Use the static VC8 SP1
linked profile, `TH105_USE_SOURCE_PNG_LIBRARIES`, the real PNG and reader
providers, and exports for the BMP member and `FileReaderOwner::open` and
`~FileReaderOwner`. `build/bmp-work/sol46-context.py minimal public-dtor`
rebuilds this diagnostic with the current sources. Its unit and commands
are beside `Sol46BmpPublic.dll`.

Exporting the real destructor preserves its ECX entry, so the cleanup
funclet at `0x006BDC30` also uses ECX instead of EAX. The selected destructor
matches all 15 bytes; the complete handler, funclet, FuncInfo and unwind map
match **88/88**. The body comparison checks the 2,230-byte callable, 10
REL32 calls, four in-body HIGHLOW fields, and the complete aligned switch
suffix. All five destination DWORDs and 25 index bytes match. Binding both
palette entries by reference during the copy restores the base/index order
at `0x0041A4E4`; taking a pixel pointer for the black test keeps that change
without losing the original channel load order. The narrow payload changed
by just the one SIB byte, now matching the target.

All 22 remaining differences are in the 32-bit palette conversion, starting
at `0x0041A321`. Binding blue, green and red by reference restores the three
address delta homes used by the fourth unrolled entry. The third entry
still keeps the red delta in EDX and spills blue; the target does the
reverse. In the read-only C2 trace all six delta candidates have benefit 86
and the same ranking before and after the new references. The last three
candidates are bound to different channels; the first three are unchanged.
Changing OR association or inlining a conversion helper does not fix the
third entry. See `build/bmp-work/sol47-final-linked.json`,
`sol47-final-linked.diff` and `Sol47a-bmp-chan-bgr-phase.txt`.

This link's opener is not exact. In the full CSV link, the opener is exact
but the BMP frame grows to 0x438, adding nine mismatched callable bytes and
displacing the cleanup records. The standalone COFF recipe still verifies
all five accepted siblings; the full CSV replay also keeps all 16 accepted
peers exact. Keep the narrow link for the remaining palette work. The linked
comparator currently only accepts dense
switch tables, so the compact switch replay here is a private diagnostic.

## Target EH chain and compiler observations

The handler pushed at 419FF2 is `6BDC3B`. It checks an encoded stack cookie
through 689D25, loads EAX=`6E42B4`, then tail-jumps to 6899E7. The latter is the
frame-handler entry referenced by the compiler's `___CxxFrameHandler3`
relocation. FuncInfo-style data at 6E42B4 contains magic 19930522, state count 1,
unwind table 6E42AC, zero further table/specification fields, and flags 1.
The single unwind entry is previous state-1, cleanup action 6BDC30. Named
VC8 COFF records corroborate this layout; field names alone are not target
source evidence.

Cleanup `[6BDC30,6BDC3B)` is `LEA ECX,[EBP-428h]` followed by a tail jump to
40CF20. That 15-byte reader-owner destructor loads its owned reader, tests it,
and calls virtual scalar deletion with argument 1. Exception cleanup therefore
uses the out-of-line owner destructor while normal main-body cleanup expands
it. The target supports one EH-managed owner lifetime; it supplies no evidence
for an additional EH-managed palette/buffer owner.

| Target region | Bytes | SHA256 |
| --- | ---: | --- |
| Cleanup plus handler `[6BDC30,6BDC5C)` |44|`a683fc1ec26d01bd83d23d1a6e3f0515a03249a8e5d3bd05384590a1f69d9e32`|
| Unwind table plus FuncInfo `[6E42AC,6E42D8)` |44|`ccb85b9fdaba12e79b13d719800f8eb9b115f52f578e5f7c11b3bb61533f194a`|

Private replay of the generated COFF metadata binds the destructor, cookie
check, frame handler, FuncInfo, unwind table and cleanup symbols to those
observed target references. This is compiler-metadata investigation, not
acceptance of another authored function:

| Region | Source/target bytes compared | Differing bytes |
| --- | ---: | --- |
| Cleanup thunk |11|One: owner offset-438h versus-428h|
| EH handler |33|Two: cookie-base/cell offsets differ by 8|
| Unwind entry |8|Zero after its action-pointer relocation|
| FuncInfo |36|Zero after its unwind-table relocation|

An actual inline destructor definition in the existing diagnostic header
switch gives the same metadata and canonical body as the earlier visible
out-of-line definition. It does not recover the frame. No shared owner
header or destructor definition is changed publicly. Matching these metadata
fields does not imply that main-body differences are only stack offsets.

A completed direct Ghidra run independently checks imported/raw executable
identity, entry/base/language/compiler, the complete mapped .text, root hash,
and both EH-region hashes. Read-only typed table creation is read back and
its 44 bytes rechecked. All nine primary DB hashes remain unchanged; aliases
are removed. Only completed attested output is used. No target bytes change.

## Stack workspace, using entry ESP as the reference

Let E be ESP on entry, pointing at the return address. Normal CFG ESP
propagation, with checked callee cleanup contracts, closes all 666 target
instructions and every RET4. The selected candidate similarly closes 629
instructions. This is stack-access evidence, not alias-aware compiler liveness.

| Property | Target | Selected candidate | Member 32 diagnostic |
| --- | --- | --- | --- |
| SUB ESP frame |430h|438h|42Ch|
| Steady ESP |E-450h|E-458h|E-44Ch|
|1024-byte palette start |E-40Ch|E-40Ch|E-40Ch|
| Scalar workspace below palette |48 bytes /12 DWORD bins|56 /14|44 /11|
| Owner referenced by EH cleanup |E-428h|E-438h|Not selected|
| Magic-word storage |E-420h|E-420h|Not needed for this control|
| Registration record / state |E-Ch / E-4h|E-Ch / E-4h|Same frame-relative end|

The palette itself does not account for the extra 8 bytes. The owner offset
also differs by 16, so simply reducing SUB ESP by 8 would not recover its
placement. No such byte/stack adjustment is used.

Between the palette 32 allocation return and switch dispatch, target writes
five distinct scalar stack locations: palette 32 and four address deltas.
Selected source writes seven: palette 32 and six address deltas. Target keeps
two of those deltas in registers and reloads the palette base after the loop;
selected source keeps the base in a register across the loop. Palette 16 has
the analogous target base reload. These observations focus the next inquiry
on table-address induction and base-pointer lifetime, without proving the
original source spelling or optimization phase.

## Allocation interface correction

The root's seven array allocations call 665B8A, a five-byte E9 forwarding entry
to 689DCB. Reader-opening helper 40CF40's scalar allocations call 689DCB directly.
Previous BMP COFF used scalar `??2@YAPAXI@Z` even for array expressions because
the TU lacked array-new declarations. Including the real VC8 `<new>` changes
all seven to `??_U@YAPAXI@Z`, preserving their cdecl size/pointer ABI.

The pinned SP1 `libcpmt.lib` member `build/intel/mt_obj/newaop.obj` provides a
compatible counterpart: its `??_U` body is five-byte E9 with one REL32 to
`??2`. Extracted object size 3883, SHA256
`846dc4ebc80bbbd4708c0697c569bfd807aeb1244c9e11b6001e79213fb94276`.
This corroborates the array-allocation binding; a five-byte alias alone does
not prove a unique original public symbol or target runtime release. Existing
compiler/excluded classification is unchanged; no runtime/authored match is
registered from this corroboration.

```bash
python3 scripts/extract-msvc-library-object.py --library libcpmt \
  --object newaop.obj --output build/cbitmap-bmp-eh-20261019/newaop.obj
```

Public changes are the real include and array-allocation symbol mappings in
the four affected CBitmapData functions. Canonical BMP payload remains
`630c5b9151d678505cf448c106ad38a0d30c267da3c08a119166b449977ec2a1`:
2133 callable +3 alignment +45 metadata bytes. Updated source SHA256:
`109e8b2c2dea528c4bf6969b929f7979d486e961bcda061a11653ae721af2ed7`.
All five previously accepted siblings still compare exactly. PNG/file loaders
remain nonexact 680/703 and 440/448; BMP still differs first at+10h.

Paired whole-program context probes (/GL compile, /LTCG link) differ only in the include, and link real
FileReader/CRT definitions with exported root/open/global-data contracts.
Both emit 2152 callable/2197 section bytes and frame 438h. With scalar symbols
bound to 689DCB and array symbols to 665B8A, all 21 differing bytes lie in the
seven allocator REL32 fields; every other canonical byte agrees. Thus the
interface correction fixes provider identity but does not fix code generation.
`open_package_file_entry` remains unresolved via /FORCE in these diagnostic
links, so they are not runnable/acceptance artifacts. In the actual opening
helper the package-entry CALL is 41BFA0, not the separate 40CF30/41BA70 path.

## Source-shape controls retained privately

All are ordinary /O2 probes with the real class widths, no fake locals,
padding, register constraints or changed calling conventions:

| Control | Callable / section | Frame / observation |
| --- | --- | --- |
| Inline owner destructor |2156 /2201|438h; same as previously visible real destructor|
| Real `<new>` declarations |2133 /2181|438h; complete canonical payload unchanged|
| `<new>` plus inline owner destructor |2156 /2201|438h; complete payload unchanged from inline-owner control|
| Color assignment method |2133 /2181|438h; no frame recovery|
| RGB1555 member conversion only |2133 /2181|438h; source induction changes|
| ARGB32 member conversion only |2069 /2117|42Ch; pointer/count loop differs from target|
| Both member conversions / plus assignment |2053 /2101 each|42Ch; the two complete payloads agree|
| Both member conversions plus visible destructor |2076 /2121|42Ch; still nonexact|
| Four explicit ARGB32 member calls per iteration |2069 /2117|42Ch; no frame recovery|
| Three scalar channel arguments to free inline converters |2133 /2181|438h; complete selected payload unchanged|
| Explicit palette 16 output iterator |2133 /2181|438h; no frame recovery|
| Explicit palette 32 / both output iterators |2053 /2101 each|42Ch; different induction, still nonexact|
| Allocating palette 32 helper taking the 256-entry array by reference |Not canonicalized|Ordinary inliner retains a new local CALL absent from target|

Smaller code or a frame numerically nearer430h is not a match. None of these
API/iterator/helper controls is selected. TH075's retained source search
provided only clear-color API examples, no BMP/palette reconstruction to
corroborate a shared implementation.

## Receipts, validation and next action

Fresh comparison command remains:

```bash
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-cbitmap-data-runtime --compare --json
```

The local gate initially exposed a stale workflow test requiring the historical
`2197/2230` evidence substring. It now pins the attested callable end 41A8A5
and nonexact percentage instead of a changing COFF section-size phrase.
All five accepted-function checks remain intact.

Generated data, compiler members and linked images stay untracked. Previously
checked 149 execution cases still apply to the unchanged canonical selected payload;
no new behavioral scope is claimed.

Next constraints: recover how the original indexed conversion preserves its
working registers while reloading heap bases, and obtain truthful reader/
package-provider context before relying on an LTCG explanation. The 213-byte
40CF40 opening helper already has retained source but no accepted mapping/
unit member; reviewing it is a concrete dependency step for this large loader.
Keep BMP as the active substantial-function objective. No aggregate exact
percentage or cold-all replay is claimed.

## Retained row-indexing checkpoint, 2026-12-02

The selected BMP source now retains the direct row indexing, conventional
RGB555 expression, bytewise black predicate and inline palette-count bound
previously explored privately. Standalone VC8 SP1 `/O2 /GS /EHsc /MT` emits
2,210 callable bytes plus 47 switch bytes, against the target's 2,230 + 47.
The full ordinary comparator remains nonexact at +52. The match unit now pins
the entire 2,277-byte target payload: two alignment bytes, five destination
DWORDs and 25 index bytes. Callable ownership remains 2,230 bytes.

A minimal LTCG control of the same source, exporting the real reader `open`
and BMP member, reproduces the target's 0x430 frame, 2,230-byte callable size
and 672-instruction count. Diagnostic address replay leaves 13 instruction
differences: palette32 induction/spill ordering at +814..+969 and one SIB
byte at +1268. Size and instruction-count equality are not byte equality.
The production linked comparator still rejects indirect switch dispatch.

Changing OR association/order, using `unsigned long` palette32 elements, or
reversing the indexed-row addition leaves those residuals unchanged. An
unsigned-short opaque-red intermediate changes the loop and grows the body;
a channel-byte array changes `/GS` handling; a color-conversion member stops
the matching unroll. These trials were restored. The next useful question is
the original induction/TU context, not another commutative-expression trial.

Validation: `build/bmp-work/coff-final.json` preserves all five accepted COFF
siblings; `build/bmp-work/accepted-consumers.json` records all 14 accepted
functions in `exact-first-csv-file-loading` still exact, including complete
configured cleanup EH. The whole linked unit also contains unaccepted roots
and stops at an unaccepted CSV loader's cleanup-handler difference. Private
control recipes and target/source disassembly are under `build/bmp-work/`.
No source-present or exact count changes.
