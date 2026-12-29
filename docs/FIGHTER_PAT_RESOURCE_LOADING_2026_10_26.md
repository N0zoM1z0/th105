# Fighter PAT and palette resource loading 0x00461B70

## Four words recover the raw collision-vector insertion

`LocalAabb` holds four 32-bit words, not a character array. In VC8 SP1,
`vector<LocalAabb>::_Insert_n` makes a local copy of the fill value in case
it aliases an element. The byte-array view made that copy a `/GS` buffer,
so VC8 relocated arguments and checked the cookie on normal return. The
four-word type retains the target's EH cookie but restores its original
argument homes and all three `RET 16` exits. Disabling `/GS` also avoided
argument copies, but lost the EH cookie and made the body 13 bytes shorter.

The real PAT loader calls the checked 122-byte assignment at `0x00462655`
and `0x00462702`. That member calls the **600-byte** insertion at
`0x00460C7D`. Both members and eight related copy, erase and fill bodies
now match in `exact-first-fighter-pat-resources`. The insertion's full
16-relocation body includes both catches; the 27-byte handler and 140-byte
`FuncInfo`/unwind/try/catch data match separately. The previous 3,885-byte
loader and both `vector<PatRecord88>` members still match, including their
EH regions. These new SDK matches do not add authored progress.

Evidence: `build/fighter-pat-work/cont6-typed-formal.json`,
`cont6-raw16-eh.json`, and `cont6-previous-pat-eh.json`. The PAT lifetime,
placement, effect loader, character lifetime and collision consumers
also replayed, along with the existing PAT origin anchors.

## Copy assignment identifies the shared 16-byte allocator path

The existing `std::vector<LocalAabb>` copy assignment matches all **317
bytes** at `0x00460AD0`. It clears on empty input, copies in place when the
size suffices, appends into spare capacity, or deletes and buys a new
buffer. `clear` at `0x0045FD10` (57 bytes) and the unchecked copy at
`0x0045F990` (43 bytes) also match. Its `_Ucopy` is byte-identical to the
already compared `_Umove` at `0x0045FBA0` and calls the same uninitialized
copy. Build and compare `exact-first-fighter-pat-resources` to replay the
assignment and its seven call operands.

The exact call at `0x00460BE5` identifies `0x0040C860` as the SDK's
`_Buy`. Its length check and allocation call the same two target addresses
as the inlined `_Buy` in the Design loader's rectangle constructor
`0x0040C610`. The PAT COFF `_Buy` moves `POP EDI` before clearing `AL` on the
zero-capacity return, so it remains nonexact. Reports:
`build/design-current/goal-pat-assignment-unit.json` and
`build/design-current/goal-pat-{buy,ucopy}-coff.json`. These are
compiler-generated paths, not new authored matches.

## Keep the record destructor visible to vector insertion

In the real PAT loader TU, make `PatRecord88`'s existing lifetime definitions
visible without inlining them. VC8 SP1 then generates all **768 bytes** of
`std::vector<PatRecord88>::_Insert_n` at `0x00461640`. With only the declaration,
VC8 emits a 775-byte member: a seven-byte EH state reset before destroying the
temporary, and different register scheduling in the reallocation catch. The
actual destructor body recovers both; no new `throw()` contract is needed.

The native chain is `0x004621A2 -> 0x00461A30`, then
`0x00461AC2 -> 0x00461640`. Both catch bodies are inside the 768-byte extent,
which ends at `RET 16`. The ordinary build below replays all 23 body
relocations. Separate replay covers the 41-byte unwind action and GS handler
at `0x006BAF30`, and 148 bytes at `0x006E0B50` containing FuncInfo, the unwind
map, two try records and both catch descriptors. The loader stays exact at
3,885 bytes plus 215 EH bytes. The insertion is compiler generated.

The intermediate `_Assign_n` at `0x00461A30` also matches all 187 bytes
(`RET 8`), including its call into the recovered insertion. Its 44-byte GS
handler and unwind action at `0x006BAFD0` and 44-byte EH table span at
`0x006E0C4C` match separately. Assignment preserves the value in a local
across the erase before filling the vector again.

Reports: `build/fighter-pat-work/next-formal-pat-assignment.json` and
`build/fighter-pat-work/next-pat-assignment-eh.json`.

## Exact match

The two post-append deque reads reuse one freshly loaded head offset for
both bounds of the checked decrement. They read the head again for the
following dereference check, as the target does. A narrow, offset-checked
view of the deque at `Fighter+0x65C` expresses this without changing the
actual appends, the pre-append `back()` or any of the guards. Merely reversing
the addition in source does not fix the loads.

The ordinary VC8 SP1 COFF build matches **3,885/3,885 bytes**, including 94
relocations and the alignment LEA at `0x004621DD`. There are **3,882 authored
bytes** after excluding the LEA. Separate relocation replay matches all
**123 EH code bytes** at `0x006BB000` and **92 EH data bytes** at `0x006E0C78`.
The seven unwind parents are `[-1, 0, 1, 2, 2, 2, 2]`. The exact fighter
resource initializer at `0x00463070` and the placement-copy provider at
`0x00461940` also replay unchanged.

```sh
scripts/repo-python scripts/build.py --unit exact-first-fighter-pat-resources --compare --json
```

See `sol-cont11-formal-root.json` and `sol-cont11-formal-eh.json` under
`build/fighter-pat-work/`. The earlier comparisons below describe the
rejected sources.

## Observed target closure

Only original Japanese 1.06a SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`
was used. Fresh target/ledger preflight passed; IDA again rejected the different
GUI executable. No IDA session, Ghidra process or target patch was used.

The complete `461B70..462A9D` body is 3885 bytes, SHA-256
`8705c5b085b7e7c1977252b79929296687a251f1e22216c9521d02143f934d42`.
All 1227 instructions decode;1226 are reachable. The sole unreachable operation
is the pinned three-byte LEA alignment at 4621DD. RET 0 is 462A9C, followed by
three INT3 bytes before an independent five-byte thunk. There are no indirect
jumps. The one outgoing E9 at 461F30 targets vector range-error provider 40C350.
Exact 333-byte Fighter resource initializer 463070 calls the root at 46308A
(`e8e1eaffff`). This establishes the actual member-call entry independently of
retained source names or disassembler ownership.

The public audit reuses the existing target-pinned range-error evidence from
`linked_noreturn.py`: full 123-byte helper, full 74-byte C++ throw routine, terminal
throw call, three catchable exception layouts, error message, noncontinuable
exception record and actual kernel32 RaiseException IAT identity. It qualifies
this external exit without extending the root or granting new exclusion/credit.
The helper SHA is
`a02adc82307ea7507f3024cd6bb4d30229469d2464a73be1c15b8955745445e2`.
It is not an import thunk and is not an accepted source helper match.

The target aligns ESP to 8, allocates 3A8 bytes and uses GS/EH. Its static call
census includes 60 reader virtual calls at vtable+4, three wsprintfA calls,
33 invalid-parameter checks, two raw 16 vector assignments, one independent
PatGroup constructor, two PatGroup destructors and one inlined group constructor.

## Observed application policy

- Character id comes from Fighter+330 through 43BF80. PAT path is
  `data/character/%s/%s.pat`; failed open skips parsing and destroys the reader
  owner. The first byte is consumed without a version check. Signed 16 texture
  count controls assignment of the texture vector pointed to by Fighter+130.
- Signed palette byte+335 selects `data/character/%s/palette%03d.bmp`.
  Receiver 7028D8 loads palette config 6FA258 in format 16. Each texture entry
  reads 128 filename bytes, forms `data/character/%s/%s`, and calls texture
  service 702798/404C90; vector access retains its range-error path.
- Signed 32 entry keys use commands-1 and-2. Ordinary keys erase an existing
  mapping if present, append a32-byte group to deque Fighter+65C, initialize
  its links and insert into the map pointed to by Fighter+160. Command-2
  appends a continuation, connects the previous group's next link and the
  new group's previous/root links, using one actual back operation after append.
  Command-1 reads an alias key/target pair into two real lists and skips group
  contents. Alias pairs are resolved from the backs of both lists after parsing.
- Each group reads WORD+10, WORD+12, BYTE+14 and a signed 32 frame count. Its
  vector is assigned count copies of an actual 136-byte frame temporary.
  Frame constructor 460F90 and destructor 45FFD0 are independently accepted
  providers; no new credit is assigned to them here.
- Each frame consumes a32-bit texture index but stores its low WORD at+A.
  It then reads WORDs at+C,+E,+10,+12,+4,+6,+8 and tag BYTE+14.
  Tag 2 allocates 32 bytes at+18. Mode WORD0/1/2 maps to DWORD1/2/3; other
  modes leave that allocation's mode uninitialized. Bytes+7,+6,+5,+4 are read
  in that order. A signed WORD divided by 100.0 initializes FLOATs+8,+C,+10;
  three further signed WORDs become FLOATs+14,+18,+1C.
- Frame WORDs+1C..+38, two signed WORDs scaled by 100.0 into FLOATs+3C/+40,
  WORDs+44/+46, two bytes at+48, a further byte at+49 and DWORDs+4C/+50 follow.
  A flag controls an optional owned 16-byte allocation at+54. Two signed byte
  counts assign 16-byte value vectors+58/+68 and a pointer vector+78. The first
  read loop retains the observed second checked access after each callback.
  The second optionally allocates/reads one 16-byte payload per pointer slot.
  Flag 01000000 copies the second value vector into the first.

The complete character-resource/format/chain/alias policy and exact caller
establish authored ownership separately from STL/CRT implementation provenance.

## Inferences and finite source controls

The new root uses existing physical PatRecord88/PatGroup contracts and ordinary
checked STL operations. Its four-byte reader-owner view declares the actual
constructor/open/destructor providers; original nominal owner identity remains
unknown. Mutable pointer members are reloaded at their actual use sites after
reader callbacks. Complete owner objects are used for actual local lifetimes;
Fighter itself is only accessed through its established pointer and fields.

The source includes the genuine existing `PatGroup.cpp` definition. That
visibility naturally reproduces the target's selective constructor inlining;
no noinline attribute, compiler-profile change or fabricated helper is used.
The texture path buffer lives only in the texture loop. This permits its stack
storage to be reused by the later frame temporary, as observed in the target.
It does not prove a unique original spelling or every buffer's declared extent.

Every row below is a complete compiling body with full relocation replay.
Counts compare the whole candidate-sized target address range, including bytes
beyond the main target when the object is oversized; they are diagnostic only.
They neither enlarge the root boundary nor define a similarity score.

| Complete trial | Bytes | Unequal positions | Result |
| --- | ---: | ---: | --- |
| First complete source |3898 |3645 | Immediately compared; initial strict stop was unqualified EH, then all providers/data qualified |
| Callback member reloads |3898 |3324 | Removes prematurely cached texture/map pointers |
| Normal group first |3898 |3339 | Recovers physical default-path ordering |
| Signed command switch |3898 |3338 | Recovers command order and EH lexical context |
| Root-local eight-WORD frame view |3898 |3338 | Byte-neutral; private only, discarded |
| Named frame lifetime with that view |3914 |2561 | Changes constructor-result use and grows code; rejected |
| Texture-loop path scope |3898 |3332 | Recovers stack sharing, frame 3A0 |
| Genuine PatGroup visibility |3978 |3439 | Recovers frame 3A8 and native selective inlining |
| One continuation back |3914 |2388 | Removes three extra checks; native 33 remain |
| Explicit frame member references |3914 |2388 | Byte-neutral |
| Local group receiver expression |3898 |3143 | Recovers derived receiver formation; no long-lived alias |
| Member references in the new phase |3898 |3143 | Byte-neutral again; finite reference lane closed |

The word-array view and named-lifetime negative control are not copied into public
source. Final full-section SHA is
`7ab0c272d2f58c47e071d1b51edbd43f70a550ed529b87f0f186cfd9dc2471e2`. The public
ledger-sized comparator hashes its first 3885 bytes as
`b73d385728e8133defc28ae520fd3f616bb101c3ac8dd562f852642d6c6bf855`. Within the
actual main there are 3130 unequal positions; all 3898 diagnostic positions
contain 3143 differences. Remaining size, stack homes, vtable-call scheduling and
pointer-vector erase register allocation remain nonexact. No source-selection or
exact claim follows from recovered size/frame/guard counts or local operation
alignment.

## Reproduction and remaining limits

```bash
scripts/repo-python scripts/build.py --unit exact-first-fighter-pat-resources --compare --json
```

The initial build and object audits reported nonexact. Their receipts are
historical; use the exact replay above for the current source.
All actual REL32 targets, initialized format objects, palette receiver and EH
entry are qualified through the ordinary comparator. There are no relocation
masks, extent waivers, copied target code, assembly, inert locals or padding.
Shared headers, accepted providers and previous relocation rows are unchanged.

Original scalar/local identity, nominal field/container types, original source
spelling, final scheduling and TU/EH context remain unknown. The finite reference
controls are closed; further spelling/type/flag grids need independent evidence.

The full `scripts/repo-python scripts/verify-exact-units.py --all` replay passes
525 cold accepted units/all1413 functions; `cold-all.log` is retained in that
same build directory. Exact authored totals remain 1413 functions/382816 bytes.
The target-backed floating relocation audit passes all 1999 references.
The final `scripts/repo-python scripts/function-origins.py --check` read-back
passes all 4024 rows; its receipt is `origins-check.log` in the build directory.

## Earlier load-order diagnosis

The former complete comparison had 3,885 bytes and exactly four unequal
positions: +866/+869 and +1169/+1172. The canonical candidate remains
`9e978b66bcfec49e27e802dc9ac4285608a43ba327ab15822a99afde07b38baa`.
Each pair reverses the `_Myoff`/+0x0c and `_Mysize`/+0x10 loads in a deque
iterator dereference check. All branches, calls and other bytes agree.

Read-only hardware breakpoints in the pinned SP1 C2 locate the first reversal
at `FactCanonSort` (`0x10B26860`). The source expression at the default arm's
`back()` initially has the +0x0c operand first. `OptBuildTree` rebuilds the
expression, then `FactCanonSort` invokes `MscMergeSort` with `OptCmpHashVal`
(`0x10BB6490`). The two keys immediately before sorting are:

| Operand | Packed key |
| --- | --- |
| `_Myoff` | `0x0102F449` |
| `_Mysize` | `0x0102F451` |

The comparator orders these keys descending. The write at `0x10B269E6`
therefore puts `_Mysize` first. Lowering already emits that reversed load/add
pair; later register allocation preserves it. `OptNodeComplexity` and
`OptHashNode` (`0x10BB6670`/`0x10BB6720`) construct the keys, with complexity in
the high half and a hash in the low half. This identifies a concrete expression
ranking decision rather than a register-choice or final-scheduler residual.
It does not by itself establish which original source or link context produced
the target's opposite order. The related Sakuya source-lifetime example is in
[the source-shape notes](VC8_SOURCE_SHAPE_PATTERNS.md).

Two checked receiver views—one covering all resource members and one limited
to the +0x65c deque—retain both reversals and add a commuted LEA encoding at
`0x462748` (five unequal bytes). A used double intermediate for the observed
percentage division produces that same candidate. These controls are rejected;
no source/header/profile changes are retained.

`build/fighter-pat-work/` retains `baseline.json`, the complete `diff.py` replay,
`source-watch.txt`, `sort-keys.txt`, and the small C2 disassemblies. `trace.py`
and `keys.gdb` reproduce the sorting keys from the selected source. The traced
native object also replays to the unchanged four-byte candidate. Later traces
(`sol-cont11-keys-coff.txt`, `real-cont11-keys.txt` and the corresponding
`regorder` logs) show that both COFF and CIL initially sort the memory operands
size-first. The linked control already has the final off-first operands after
`Lower`, before register coloring or instruction scheduling. The checked
head lifetime in the exact COFF source avoids relying on the linked context.

## LTCG load order and the real placement copy

The loader's stock `/O2 /GL` control resolves against the current CSV reader,
palette and texture providers. Its two post-append checks load `_Myoff`
before adding `_Mysize`, as at `0x00461ED0` and `0x00461FFF` in the target.
This confirms the load order in the **full** root, not just a minimal deque
probe. The control emits 4,123 bytes with a `0x3C0` frame instead of 3,885
and `0x3A8`: LTCG inlines the texture load, both placement copies and both
PatGroup initializers. Compiling the real reader/texture providers as COFF
keeps the texture load and reader destructor out of line. A separate COFF
placement copy then restores its two calls. The `/Ob1` control calls both PatGroup initializers
instead of one and does not retain both off-first dereferences. The trial
commands and instruction listings are under `build/fighter-pat-work/`
(`sol-ltcg.py`, `SolPatLtcg-real.*`, `SolPatLtcg-opaque-csv-copy-root-reader-ob1.*`).
No linked variant replaces the selected source.

Both native appends call `std::_Construct<PatGroup, PatGroup>` at
`0x00461940`. `src/library/PatGroupPlacement.cpp` explicitly instantiates
that unmodified VC8 template; it copies the real frame vector and then the
five group fields. `vc8-pat-group-placement-origin` compares **123/123**
with the vector-copy call and the shared handler relocation. The 27-byte
handler, 36-byte FuncInfo, 8-byte unwind table and 17-byte unwind funclet
also match after relocation replay (`sol-copy-eh.json`). This is a reusable
native provider for the loader, not new authored credit.
