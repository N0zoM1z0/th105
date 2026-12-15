# Bitmap texture fallback and pixel upload source

## Exact: reload the RLE 8 base before advancing `bits`

`TextureFileLoading::upload` at `0x0041AE60` matches all 954 callable bytes
and the full 1,041-byte payload in `exact-first-csv-file-loading`. Both
four-entry jump tables, both 25-byte index maps, their alignment, and all
four dispatch address fields compare. The exact 1,106-byte loader at
`0x00409080` witnesses the private call at `0x0040946D` and retains its
cleanup EH.

RLE 8 copies the incoming locked base after the height check (`0x0041AEC3`),
then advances the by-value `bits` argument as the pixel cursor. The volatile
read preserves that second load; the saved base is used to start each row.
Reloading without reusing `bits` did not recover the native stack homes.
With both in place, setting the word stride at the start of the case gives
`shr ecx,1` before `xor edi,edi` without changing the other arms. No caller,
ABI, layout, or comparison settings changed.

Replay with `scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json`,
then `scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0041AE60 --address 0x00409080 --json`.
The report is `build/gpt-6.2-sol-bitmap-upload/exact-upload-loader.json`.
The same build rechecked the other 24 accepted comparisons in the unit;
the CNumber unit that shares `ScriptFileLoading.cpp` also remains exact.

## Earlier: isolate the four-byte RLE 8 index-clear residual

With plain `count` and `index` in RLE 24/32 (index before the height test,
count after it), the pixel pointer can go back to `destination + y *
dword_stride`. The strength-reduced row is then stored after the doubled
stride, as in the target, and the index still gets EDI. The uploader differs
only at `0x0041AEAE..B1`: RLE 8 emits `xor edi,edi` before `shr ecx,1`.
The explicit row pointer of the previous section is no longer needed, and
sharing the index with RLE 8 is neutral.

A trace of `SchComputeStaticPriority` (`c2.dll:0x10c71f00`, probe at
`0x10c720af`) shows that in the RLE 8 entry block the index clear and
`shr ecx,1` have the same height (4) and priority (5120), so the ready list
keeps IR order. Emitting the native order needs the index assignment after
`word_stride`, but every such placement (declaration early or late, any
type, any order of the other initializers, RLE 16 written either way)
renumbers the symbols and changes the interference of the RLE 8 and RLE 16
index webs, costing about 200 listing lines.

RLE 8 now reads its run and palette index bytes directly (`source[0]`,
`source[index]`) instead of through the `bitmap_buffer_field` copy helper;
the bytes are unchanged. With direct reads, all 180 initializer orders that
put `word_stride` before `index` still cost 200 to 218 lines. Some variants merge the index into a shared zero web. Moving only `int index = 0`
after the pitch division is a different case: both zero definitions reach
`Color`, the index stays in EDI, and the shift precedes the clear as in the
target. The shorter index lifetime leaves EDI available during the initial
palette reads. The same trial colors `destination` to EBP instead of ESI and
moves the RLE 16 index from EBX to ESI. See
`build/gpt-6.2-sol-bitmap-upload/trace/{baseline,late-index}.log` and
`late-index.diff` in its parent directory.

The late-index trace shows why the change crosses format arms. The
`destination` web now interferes with the initial RLE 8 run and index,
losing ESI to the run and EDI to the index. Its ESI/EDI copy preferences
still exist, but neither register is allowed when `Color` reaches the
RLE 16 index. That index therefore picks ESI instead of EBX. Forcing only
the RLE 16 pick back to EBX does not restore the destination web. Typed
per-format pointers and inlined case helpers still generate the same
interference when the stride is shared. Moving the real bitmap module to
its own CIL input also leaves both index placements unchanged. See
`late-color-control/` under
`build/gpt-6.2-sol-bitmap-upload/` for the two mask traces and the forced
pick control. `current-baseline.json` checks the selected 954-byte body,
both switch maps and the exact loader witness.

### The destination split happens while spilling the shared zero

Both index placements reach global allocation with a single incoming `bits`
web feeding all six format arms. In both builds, RLE 8's run and index take
ESI and EDI from that web. The next spill is for the shared constant zero
(`OPENTERLOAD` of 0), not for `bits`. In the early-index build, the spill
rewrite at `c2.dll:0x10B132F4` also replaces the incoming pointer's allocation
record and reloads its RLE 8 use from the original stack argument. That split
restores ESI as a choice for the pointer in the other arms. The late-index
build spills the same zero but leaves the pointer web intact. Reading `bits`
through a reference or a size-four `memcpy` makes no difference. Neither does
reading the first palette pointer or initial height earlier.

Initializing a real column cursor before the first palette lookup and
resetting it on the row back edge brings the ESI destination split back with
the late index. It keeps `shr ecx,1` ahead of the index clear, but uses ESI for
X, EDI for the run, and EBX for the index inside RLE 8. All three reset
placements still change the loop. The useful distinction is the live range
across the first palette load, not whether the branch reads from `bits` or
`destination`. The target does not keep X live across that load.

`build/gpt-6.2-sol-bitmap-upload/trace/{baseline,late-index,late-first-column-at-count}.destination.log`
records the split. `destination-split-baseline.json` in the parent directory
rechecks the unchanged upload body, both switch tables and the exact caller
at `0x00409080`.

## Start the RLE 24/32 index after `destination` dies (8 bytes, 2026-12-15)

Only **8 of 954 body bytes** now differ once the two `jmp [table+edx*4]`
operands are rebased: RLE 8 clears its index before `shr ecx,1`, and RLE 24/32
stores the row pointer before the doubled stride instead of after it. Every
register and spill home matches.

The cost trace (`c2.dll:0x10b14b70`) showed why RLE 24/32 kept the index out
of EDI: its index web interfered with the `destination` web, whose copy
preferences for ESI and EDI added one to each. The target's index therefore
starts after the row pointer has taken `destination`. The arm now reads:

```cpp
const unsigned *source = reinterpret_cast<const unsigned *>(bitmap->buffer_1c);
dword_stride = pitch / 4;
int index = 0;
int run = source[0];
unsigned color = source[1];
int y = 0;
if (y >= bitmap->field_0c) break;
int count = 0;
unsigned *row = static_cast<unsigned *>(destination);
do { ... unsigned *pixel = row; ... ++y; row += dword_stride; } while (y < bitmap->field_0c);
```

with plain `count` and `index` instead of `RlePosition`. The order matters:
of the 24 orders of the stride, index, run and color setup, only this one
reaches 8 bytes (others 8 to 14 listing lines against 6), and of 54
placements of count, index and row around the height test, only count and
row after it, index before it, keep the loop body exact. Putting the row
before `count` or writing `row = row + dword_stride` is neutral; advancing it
before `++y` is worse.

The RLE 8 clear is harder. On this base, every initialization order that puts
`word_stride` before `index` costs 200 or more listing lines: the index then
shares the zero with `count` and `y`, and the RLE 16 index moves to ESI. An
`unsigned`, `long` or `size_t` index does not keep the zeros apart. RLE 8 also
needs the shared `word_stride`: a local stride shuffles all its homes (52) and
an inline `pitch / 2` is worse (135). Rewriting RLE 8 like RLE 24/32, with an
explicit row and `count` after the height test, costs more than 200.

## Index every RLE row from `destination` (31 differences, 2026-12-15)

The uploader now differs in **31 of 954 body bytes** (23 after rebasing the
two switch-table operands). All three RLE arms
compute their pixel pointer as `destination + y * stride`, as the 8-bit arm
already did, so VC8 strength-reduces it into the native row cursor that is
stored after the stride doubling. The 16-bit arm uses the function-scope
`word_stride`, and the 24/32-bit arm now uses the function-scope
`dword_stride` shared with the raw 16- and 24/32-bit arms; the shared
`rle_row` is gone. RLE 16 is now exact, and every RLE 24/32 spill home
matches. A local `stride` or `word_stride` in RLE 24/32 leaves its homes
shifted (50 lines of listing difference against 26).

Two clusters remain: RLE 8 clears its index before `shr ecx,1` instead of
after, and RLE 24/32 swaps index and pixel between EBX and EDI. Function-scope
`x` or `y` across the arms, an unsigned run, and memcpy instead of typed run
reads leave the same or worse state. Moving the RLE 8 `index` initialization
or the `word_stride` assignment changes the whole allocation (190 to 210).

In the target the RLE 24/32 run and color loads use EBX as scratch because
the index already holds EDI; in our build the index web avoids EDI (a
neighbor prefers it) and takes EBX. Run, color and source element types
(`int`, `unsigned`, `long`, `unsigned long`) are all neutral. Taking the
index out of `RlePosition`, whether local, function-scope or shared with the
RLE 8 index, does give it EDI but moves the source to EBX and the pixel to
EBP (72 listing lines); sharing the whole position with RLE 8 is worse (98).

All 120 orders of the RLE 8 `count`, `index`, `color`, `word_stride` and `y`
initializations leave the early index clear: three keep the current 26
listing lines and the rest give 78 to 208. Typed `const unsigned *` reads in
the raw 16- and 24/32-bit arms are neutral; indexing their rows from
`destination` like the RLE arms costs 158 to 210.

## Separate raw row cursors bring the uploader to 47 differences (2026-12-15)

The uploader now differs in **47 of 954 body bytes** (39 after rebasing the
two switch-table operands); both switch tables still match after rebasing. Two changes do it together:

- The raw 8- and 16-bit arms copy `destination` into a row pointer before
  their loops and advance that pointer, as the raw 24/32-bit arm already did.
  In raw 8 the copy precedes the source load and the height test, which gives
  the native `mov edi,esi; mov esi,[eax+1Ch]` and leaves `destination` in ESI
  for every arm.
- The RLE 16-bit arm uses the same guarded `do`/`while` row loop as the
  RLE 24/32-bit arm.

Either change alone is worse (60 to 137 differences), because the
`destination` web then loses ESI to the raw 8-bit source. What remains is the
early `xor edi,edi` in RLE 8, the RLE 16 spill homes for Y and the row
(`[esp+10h]`/`[esp+28h]` swapped), and in RLE 24/32 the index/pixel EBX/EDI
swap plus the row and stride homes. Plain `count`/`index` locals, a local row
pointer instead of the shared `rle_row`, a `for` loop in RLE 24/32, and moving
`++y` around the row step leave 50 to 185 differences. All 31 functions in
`exact-first-csv-file-loading` and the CNumber initializer unit keep their
results.

The RLE 24/32 residual does not depend on declaration order or scope. All 24
orders of its stride, position, run and color setup, and every combination of
moving its Y, X, stride, pixel and position to function scope, stay at 47
bytes. Typed `const unsigned *` run reads are also neutral. A local RLE 16
row instead of the shared `rle_row` gives RLE 16 the native Y/row homes but
moves the row store above the height test and shifts every RLE 24/32 home
(52 lines of listing difference against 50).

## Recover the bitmap class used by the texture loader

`CBitmapData` is a global class in the target. Keeping `th105::CBitmapData`
as a source alias gives the loader's array callbacks the native vtable and
type descriptor, instead of a namespaced RTTI string. The five-slot table at
`0x006D6E10` and its full RTTI graph match **116 bytes with 12 HIGHLOW
fields**, including the locator at `0x006DCFB0` and the type descriptor
at `0x006FA678` with its writable cache. The complete array callbacks still
match 23 and 21 bytes. All five virtuals in the real CSV merge also match:
scalar-deleting destructor 47 bytes, aligned BMP payload 2,277, PNG loader
703, encoded loader 448 and buffer copy 196. The three loader cleanup
graphs match another 246 bytes. See `build/bitmap-global/merged-bitmap-slots.json`.

The uploader remains at 65 differences. Sharing the 16-bit output cursor
between WORD RLE and raw indexed output is neutral if raw indexed reloads
it each iteration. Carrying the shared cursor around that loop changes the
common-entry register and gives 121 differences, even when the capture
follows the height guard. Both switch tables still match. See
`build/bitmap-live/word-output-roles.log`.

The raw direct-color arms now read each DWORD from the byte buffer with a
typed copy. The raw 16-bit arm still reads one DWORD per pair of pixels;
both arms retain their exact instructions and leave the uploader's canonical
payload unchanged. The WORD RLE reads remain separate because converting
them shifts the dispatch boundaries.

## Indexed upload: color assignment and cursor setup

A trace of the linked uploader reproduces all 1,041 selected bytes. C2
already places both indexed RLE zero initializations before the pitch shift
on exit from `Color`; the target inserts `SHR ECX,1` between them at
`0x0041AEAE`. Typed palette loads and pitch/initial-index spellings did not
fix that order (`build/bitmap-current/goal-upload-trace/order.log`). Moving the first palette
lookup ahead of the counter initializations and selecting a stride between
them shortens the payload to 1,037 bytes and moves both dispatch regions.
Delaying the stride until after the height guard keeps the extent but still
moves case destinations. Keep the existing preheader
(`build/goal-21/bitmap/indexed-stride-birth.log`). Moving only the pitch
calculation between the two counter declarations also emits 1,037 bytes.
An independent local pitch preserves both switches but increases the
residual to 88 bytes without fixing the zero/shift order. Initializing
both run counters after the height guard changes the dispatch layout.
An aggregate owning both counters and the stride also emits 1,037 bytes.
Keeping only the counters in the aggregate retains both dispatch tables,
but still puts the two clears before `SHR`. See
`build/final-review/bitmap-indexed-{setup-order,after-height,run-cursor-pitch}.log`.
Keeping the D3D locked rectangle's signed `int` pitch at the private upload
boundary and converting before division reproduces the complete payload,
including both tables. Using `long` at that boundary is also neutral. The
shift order is not explained by the signed ingress type
(`build/final-review/bitmap-locked-pitch-abi.log`). Starting the byte index at
`-2` and advancing it through the first length read preserves both switches
and all four setup differences. Advancing it through the color lookup or
reading the first length and color as a two-byte record loses the native
preheader and shifts the switches. Keep the separate initial reads
(`build/goal-100/bitmap-first-run.log`).

Reordering the indexed count, offset, row and stride initializers after
an early palette read still shortens the payload to 1,037 bytes and moves
case destinations. Local swaps that preserve the tables reproduce the
original 65 differences, including both clears before the shift. See
`build/goal-100/bitmap-indexed-rle-preheader-orders.log`.

For raw indexed input, moving the source initialization before the height
check makes C2 load it first, not after the compare alongside the output
copy as in the target. That increases the differences from 65 to 72 without
changing other arms. Giving raw indexed input its own output cursor can
recover the loop's register roles, but also changes the common entry and
both RLE arms. Track the cursor split and its common-entry lifetime together
(`build/bitmap-current/goal-raw-entry-order.log`). Grouping the raw source
and destination as a typed pair causes the same common-entry changes:
121 differences if initialized after the height check, 128 before it.
The byte-pointer row increment alone is neutral. Both switches still match
(`build/bitmap-current/cont44-indexed-stream-pair.log`).
Sharing the actual byte source variable between raw and encoded indexed
arms is neutral (65 differences); moving its raw initialization before
the height test still gives 72. Pairing that shared source with a distinct
raw row cursor leaves the 128-difference regression, including the common
entry. All tested forms retain both switches. See
`build/bitmap-current/goal-bitmap-shared-source-lifetime.log`. Sharing the
output cursor between the two indexed arms, or between raw indexed and raw
DWORD, still pulls EDI into the common entry. Moving the indexed cursor copy
after the height guard does not prevent that. The 121-difference controls
retain both tables but lose bytes in both raw direct-color arms
(`build/bitmap-live/{indexed-path-ownership,raw-pair-cursor}.log`).

The target's WORD row index and DWORD byte stride both reuse the incoming
`bits` slot. They are compatible with each other in the selected C2
interference graph, but the shared direct-format row pointer takes that
slot first and conflicts with both. Moving that pointer into the switch or
sharing a scalar or union between the index and stride is byte-neutral;
those source forms don't change which value takes the incoming slot.
For indexed raw, splitting the destination lifetimes by dispatch does not
undo the common-entry register change caused by a distinct typed cursor.
A four-byte union passed by value also keeps the selected body when used
only for the pointer. Actually reusing its incoming slot for both the
WORD row index and DWORD stride moves the destination load from ESI to
EDI and regresses the RLE arms. Scoping the row pointers separately does
not restore it. Keep the 65-difference baseline; see
`build/bitmap-current/goal-upload-{input-slot-reuse,argument-branch-scope}.log`. See `build/bitmap-current/cont21-rle-{stack-order,scratch}.log`
and `cont21-raw-cursor-entry.log` in the same directory. Sharing only the
indexed and DWORD `y` counters raises the residual to 74; the DWORD arm
keeps its six original differences. Splitting the typed rows while sharing
the WORD and DWORD `y` counters makes the WORD latch match, but again moves
the DWORD spills. The two fixes cannot be selected independently
(`build/bitmap-live/row-lifetime.log`). Sharing the element-stride local
between WORD and DWORD within either dispatch is byte-neutral. Sharing it
across both dispatches instead changes the previously exact raw direct-color
arms and raises the residual to 79 (`build/final-review/bitmap-shared-element-strides.log`).

## Which spill groups change when the RLE rows are split (2026-12-10)

The selected link still has 65 differences across the complete 1,041-byte
payload. The strict byte counts by arm are 4 in indexed RLE, 31 in WORD
RLE, 6 in DWORD RLE and 24 in indexed raw. Neither raw direct-color arm
nor either switch table differs.

In WORD RLE, reading either color through the same byte-copy helper used in
DWORD RLE reproduces the selected payload. Reading either run length through
the helper does not: the switch destinations change. Even with direct WORD
loads, keeping the run length in a WORD local instead of promoting it to
`int` moves the dispatch destinations. Keep the promoted length while
investigating the shared row spills. See `build/goal-21/bitmap/word-{fields,run}.log`.

C2 puts the shared RLE row pointer in the incoming `bits` slot together
with the indexed RLE pixel pointer and the raw DWORD stride. The local
at settled `ESP+0x10` holds indexed and WORD RLE `y`. A WORD-only typed
row moves the WORD row to `+0x10` and its `y` to the `bits` slot (`+0x28`),
as in native, but also moves the DWORD row and color. The stores in the
WORD prologue and row latch still run in the wrong order. The best split
control has 78 differences. Splitting either WORD or DWORD produces the
same pre-sort groups, so moving the other declaration does not fix that
trade-off. See `build/bitmap-current/row-trials.log` and `*.stack` there.

Putting the typed WORD row after the height guard gives the row and `y`
their native stack homes, but puts the source in EBX instead of EBP and
moves later switch destinations. Changing only the DWORD step to a rounded
byte pitch leaves both switches intact but moves `SHR ECX,2` below the
height guard and still uses the old stride and row homes. Keep the shared
row and element strides until a change preserves both arms. The source
controls are `build/bitmap-live/{guarded-word-row,dword-byte-stride}.log`.

Making indexed RLE's row advance explicit preserves both dispatches but
swaps two stores just before the row loop (69 differences); it does not
fix the early zero/shift order. A typed indexed-raw row fixes the loop's
source/destination register roles but changes the common entry. Keep the
selected source and preserve the common entry when testing that cursor
split. See `build/bitmap-current/{indexed-rows,raw-trials}.log`.

Moving the entire indexed RLE arm into an inlined member keeps both switch
tables, but a private local stride raises the residual from 65 to 88 and
also changes the WORD RLE arm. Borrowing the uploader's existing stride
and dividing it inside the helper instead reproduces the 65-difference
payload. Computing the stride in the caller did not preserve the loop
padding. See `build/goal-100/bitmap-indexed-rle-owner.log`.

An explicit row-cursor type also confirms that sharing the storage, not
whether it is spelled `void *`, drives the two direct RLE arms. One cursor
borrowed by both arms reproduces all 1,041 bytes of the selected build.
Separate typed cursors leave the tables intact but increase the WORD and
DWORD residuals to 35 and 17 bytes respectively. See
`build/goal-100/bitmap-direct-row-cursor-owner.log`.

## Upload stack homes in the RLE cases (2026-12-09)

The remaining `0x0041AE60` differences are register and stack-home choices in
the two RLE cases. The target keeps the row pointer at `[esp+0x10]` in both;
case 16 has `y` at `+0x28`, the doubled stride at `+0x24`, the run index in
EBX and the pixel pointer in EDI, while case 24/32 has `y` at `+0x24`, the
stride at `+0x28`, index in EDI and pixel in EBX. Our build swaps the row
pointer and `y` homes in case 16 and both pairs in case 24/32. A case-local
row pointer declared after `y` fixes case 16's homes but moves case 24/32's
(92 changed instructions instead of 76); naming `y` first while keeping the
function-scope `rle_row` changes nothing. The cases share slots, so test
any declaration change against both, and against Design `0x0040B000`, which
links in the same image (unchanged at 130 in these trials). Replacing the
`RlePosition` struct with two scalars is far worse (479). Also tried on 2026-12-09
(instruction-level diff, 39 changed instructions at baseline): case-local row
pointers in case 16 (after `y`) combined with case-local pointers before or
after `y` in case 24/32, 49 or 50; case 24/32 local pointers alone, 49 or 50;
moving case 8's `index = 0` or the `word_stride` computation, 39 to 116. The
first difference in case 8 (`xor edi,edi` after `shr ecx,1`) does not move.

## Bitmap loader exact at `0x00409080`

Naming the `LockRect` result puts the mip index in EDI and the texture
cell in EBX without changing the advancing ESI cursor. That change alone
merges the two creation arms nine bytes early. Comparing the 16-bit arm's own
dimension copies keeps the arms separate and restores the native branch and
assignments. The two changes together match all **1,106 bytes**.

Build `exact-first-csv-file-loading`, then run
`scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x00409080 --json`.
The strict comparison follows the exact Title caller at `0x00404CBC`, verifies
both array callbacks, replays all relocations, and matches all 112 bytes of
cleanup handler, funclet, FuncInfo and unwind map. All 17 previously accepted
peers in the same build, including the 696-byte DDS loader, still match.
This checkpoint left the upload payload unchanged. See
`build/bitmap-texture-work/sol-next-formal-0x00409080.json` and
`sol-next-exact-loader-peers.json` in that directory.

## Read the indexed run length as a byte field

Use the same typed byte-buffer copy as the DWORD arm for both indexed
run-length reads, then promote the byte to `unsigned`. VC8 still emits
`MOVZX`, but now keeps the active run in ESI, the source and color in EBX,
and the byte index in EDI, as the target does. This fixes 26 bytes without
losing any. Only the order of `SHR ECX,1` and `XOR EDI,EDI` at
`0x0041AEAE` differs in the indexed RLE arm. Moving the index declaration
below the stride calculation shortens that arm and moves switch entries.

The full upload drops from 91 to **65 differences in 1,041 bytes**.
Both selector maps and all eight switch destinations match. The private
caller remains 1,106/1,106 with 112 matching EH bytes, and all 23 accepted
entries in the link replay exact. See `build/bitmap-current/byte-run-unit.json`
and `seed.txt` in the same directory.

## Compare both upload switches in the linked unit

`exact-first-csv-file-loading --address 0x0041AE60` now compares the complete
1,041-byte upload payload rather than stopping at the first return. It follows
both guarded switches through six returns, replays four dispatch-operand and
eight jump-word relocations, and compares the 50 selector bytes and all
alignment. At the 91-difference baseline, the first difference was
`0x0041AE97`; the canonical payload hash agreed with the independent raw replay. Use the
linked comparison for future upload changes. Both raw direct-color arms
and all eight case destinations still match.

Further cursor controls did not improve the 65-byte residual. In indexed
raw, borrowing the palette or cursors is neutral; moving only the source
load before the height guard raises the residual to 72 and leaves both
switches intact. In indexed RLE, using the zero index for the first header
fetch is neutral, while moving its initialization after the pitch divide
shrinks the arm by four bytes and moves a switch destination. Separating
the encoded source/index from the consumed count also leaves the direct
RLE arms unchanged. See `build/bitmap-current/cont49-{indexed-row-lifetime,indexed-zero-stride,direct-run-cursor}.log`.

The indexed-raw cursor split changes register allocation without changing
stack packing. In the selected VC8 SP1 link, the WORD/DWORD row pointer and
indexed RLE pixel pointer share the incoming `bits` slot at settled
`ESP+0x28`. Giving indexed raw its own typed row and loading its source before
the height branch selects the native raw-loop registers, but pulls EDI into
the common entry and raises the payload to 128 differences. C2 traces show
the same six stack color groups in both images. Keeping one destination
cursor per dispatch instead of one for the whole function is byte-neutral.
The raw handoff and the RLE row slot need separate fixes. See
`pi-upload-transport-color-{base,raw-by-rows-before}.txt` and
`pi-upload-case-state.txt` under `build/bitmap-texture-work/`.

Giving the three RLE formats one position record changes only the base/index
encoding at `0x0041AF11`; it does not restore the indexed arm's register
allocation. Giving just the direct-color formats that record is byte-neutral.
Packing the active palette color into the indexed record grows the frame
from `0x10` to `0x1C`. Keep the color separate. See
`pi-bitmap-shared-run-lifetimes.txt` and `pi-bitmap-indexed-run-state.txt`
under `build/bitmap-texture-work/`.

The upload now takes `const CBitmapData *`. The loader supplies the palette
before calling it; all six upload arms read the bitmap and write only the
locked destination. The full upload payload is unchanged, and the 1,106-byte
loader, its cleanup EH, and the other 19 accepted linked entries still match
(`sol-turn37-const-peers.json` under `build/bitmap-texture-work/`).

## Recover the uploader as a private call

With the ordinary source order `upload(bitmap, bits, pitch, format)` and
no export, VC8 lowers the `__stdcall` definition to the observed private
ECX pitch / DL format / two stack arguments / `RET 8` entry. The exact
bitmap loader proves the call at `0x0040946D`; its own caller is the exact
Title loader. The comparison follows those two edges before checking both
upload switches and all 12 relocations. The complete 1,041-byte upload
payload is unchanged (91 differences), and all 21 accepted functions in the
CSV link still match, including the loader's 112 EH bytes.
See `build/bitmap-texture-work/sol-private-upload-selected-formal.json`.

Leaving the existing fastcall declaration unexported, or changing only its
convention spelling, changes the common entry. Putting the bitmap and bits
first restores it without changing any later arm. This gives the upload a
real caller boundary instead of an export constraint. For indexed raw, sharing
the typed source across the three raw formats or changing the common
destination's pointee type leaves the payload unchanged. The open question
remains how the raw arm ends the destination's ESI lifetime after the common
entry, not how the pointer type is spelled.

The complete 1,041-byte payload is also unchanged when the uploader is a
nonvirtual `CBitmapData` member, takes the bitmap by const reference, or is
compiled in a separate CIL input. Passing the real locked rectangle by
reference instead gives `RET 4`; passing it by value keeps `RET 8` but moves
pitch onto the stack and grows the frame. Keep the scalar boundary and work
on the cursor lifetimes inside the body. See `sol-upload-native-owner.txt`
and `sol-upload-separate-cil.txt` under `build/bitmap-texture-work/`.

## Recover the indexed raw height test

Testing the height before binding the indexed source and using a posttest
row loop restores the first seven bytes of the indexed raw arm at
`0x0041B0D2`. The following branch still precedes the source load, and VC8
keeps the destination in ESI and source in EDI instead of the reverse.
Binding a typed row pointer before the loop regresses the common entry;
keep the guarded loop with its per-row view.

The complete upload comparison drops from 98 to **91 differences**. All
changes are within the 97-byte indexed raw arm. Its entry and the seven
other switch destinations stay at their native addresses, and all 12
switch relocations replay. All 18 accepted peers, including the bitmap
loader and its cleanup, still match. See
`build/bitmap-texture-work/sol-next-raw-indexed-upload-proof.json` and
`sol-next-upload-peers.json`.

Giving just the raw 16-bit arm an independent typed row changes the indexed
RLE registers even though its source is untouched. Its indexed RLE arm drops
from 30 to four differing bytes, but the common entry and previously exact
raw 16-bit arm regress. Sharing only the source cursor across raw formats
is byte-neutral. The useful discriminator is the destination lifetime, not
which branch owns the input cursor. See
`build/bitmap-texture-work/sol-turn14-upload-raw-ownership.txt`.

The native indexed-raw preheader compares the height at `0x0041B0D6`, then
copies the destination from ESI to EDI and loads the source into ESI before
branching. Giving the scan its own destination, whether a typed pointer or
a field in a row record, instead changes the common entry to load EDI. The
best of these controls leaves 20 differences in indexed raw but raises the
whole payload to 121. An early source load through the shared destination
keeps the common entry yet still assigns the source to EDI. Factoring out
one inline scanline or giving the input a one-pointer surface record is
byte-neutral. Keep the shared destination and look for what lets the native
raw arm release ESI *after* the common entry. See
`sol-turn37-raw-indexed-snapshots.txt` and `sol-turn37-upload-scanline-helpers.txt`
in the same directory.

Reusing the RLE row variable in raw WORD reproduces the four-difference
indexed RLE arm, but also moves the incoming destination to EDI and breaks
both raw direct-color comparisons. Reusing it in raw DWORD is byte-neutral.
Caching the bitmap source ahead of dispatch also changes the common entry;
keep the per-arm reads. The complete selected payload is byte-identical with
`/Ob1` and in an RTM control that recompiles both CIL inputs while retaining
native COFF and library inputs. The register differences are not specific to
the SP1 CIL backend. See `sol-upload-scan-ownership.txt`,
`sol-upload-source-snapshots.txt` and `sol-upload-rtm.txt` under
`build/bitmap-texture-work/`.

Naming the indexed raw height predicate is byte-neutral when the source
bind remains after it. Binding the source before the branch makes only the
raw arm worse; binding a separate destination changes the common-entry
register and the RLE arms too. Replacing every arm-exit `break` with `return`
also leaves the baseline unchanged, while reordering the case bodies moves
switch destinations. The common exit does not account for the cursor handoff.
Mutable cursor references and naming the indexed color are byte-neutral. Updating the raw
source before the destination instead loses four matching bytes. Keep the
observed destination-first row step. See `pi-upload-indexed-cursor-refs.txt`
and `pi-upload-dispatch-ownership.txt` under `build/bitmap-texture-work/`.

## Earlier: restore the indexed RLE extent and switch destinations

Advancing the row index before the indexed row pointer restores the
206-byte indexed RLE arm and puts the WORD RLE destination at `0x0041AF64`.
Advancing the column index before the pixel pointer restores its inner
loop's cursor-update order. The full 1,041-byte payload drops from 183 to
**105 differences**. Both selector maps and all eight switch destinations
match, as do the two raw direct-color arms.

Deriving the indexed RLE pixel row from `y * word_stride` still lets VC8
emit an advancing pointer, but restores the order of the stride and row
spills at `0x0041AEC9`. Computing the WORD stride before initializing the
run position restores the shift ahead of the index clear at `0x0041AF75`.
The two changes lower the full comparison to **98 differences**; only
those eight bytes change, and seven become exact.

At that checkpoint the differences were 30 in indexed RLE, 31 in WORD RLE,
six in DWORD RLE, and 31 in indexed raw. Indexed RLE first differs at `0x0041AE97`:
VC8 puts the source in ESI and the run length in EDI instead of EBX and ESI.
The bitmap loader, Design loader and all 17 accepted peers retain their
canonical body hashes. See `build/bitmap-texture-work/sol477-{upload-proof,peers}.json`
and the cursor controls in `sol470-indexed-rle-position.txt`,
`sol473-word-rle-guard-and-update.txt` and `sol476-rle-row-induction.txt`.

The indexed RLE register mismatch is coupled to the raw destination's
lifetime. An inline helper for indexed raw that takes the destination by
value leaves the indexed RLE operations unchanged before VC8's `Color`
pass. After coloring, the helper trial keeps the incoming destination in
EDI instead of ESI and gives indexed RLE its native EBX source, ESI run
length and EDI index. The 206-byte arm then differs only in the order of
`SHR ECX,1` and `XOR EDI,EDI` at `0x0041AEAE`. The full payload is worse
(128 differences), including regressions in both raw direct-color arms.
Passing the destination by reference is byte-neutral. Keep the selected
source and look for a lifetime split that preserves ESI at entry. The
read-only traces `sol484-{base,raw-context-value}.txt` reproduce both
ordinary payload hashes and their switch layouts.

## Match the DWORD RLE inner loop

Reuse the row pointer between the WORD and DWORD RLE arms and compute the
DWORD stride before initializing the run state. The DWORD color and run
length now occupy `ESP+0x14` and `ESP+0x18`, and the row index is at `+0x24`.
All **85 bytes** at `0x0041B040..0x0041B095` match, including the width guard,
run transitions and inner back edge. The DWORD row pointer and stride
homes are still wrong in the preheader and outer loop.

The shared-row change reduced the complete payload from 227 to 204
differences. Testing the height before binding the DWORD row, then advancing
the row index first, recovers another 21 bytes. The whole DWORD arm now has
just six differing operand bytes, all in the row/stride setup and outer
update. No byte outside that arm changes. The complete payload has **183
differences**, with all 12 switch relocations replayed. The exact raw spans,
loader payload and all 17 accepted peers are unchanged. See
`build/bitmap-texture-work/sol468-{upload-proof,peers}.json` and
`sol467-dword-rle-row-join.txt` for the guard and join controls.

The DWORD RLE arm now reads the run count and color from the byte buffer
with typed field copies. VC8 folds the four copy sites into the same signed
count and unsigned color loads. All 1,041 upload bytes, the dispatch tables
and the other 24 entries in the CSV unit keep their canonical hashes. Using
the same copies for WORD runs changes the frame's slot use and shifts
several destinations; keep the existing WORD source. See
`sol-upload-dword-field-copy-formal.json` and `sol-upload-run-record.txt`
under `build/bitmap-texture-work/`.

The remaining DWORD row is in the candidate's `ESP+0x28` instead of
`+0x10`, and the stride is in `+0x1C` instead of `+0x28`. The first two
preheader stores also exchange order. Expressing the DWORD row as `base +
y * stride`, or accumulating a pixel offset, makes VC8 put those stores
back in native order. With the typed WORD row and its step in the `for`
increment, the resulting DWORD arm differs only in 15 stack displacements:
C2 reuses the incoming bits slot for both row counters, moves the DWORD
row to `+0x14`, and moves the color and run spills as well. The WORD arm
improves from 31 to 27 differences, but the full payload rises from 65 to
70. Making the WORD row counter and DWORD stride one source variable does
not change that payload. Compare the stack groups before changing either
loop again. The traced links reproduce both untraced payloads; see
`row-color-*.txt` and `joint-colors.txt` under `build/bitmap-current/`.

Reusing `pitch` for the stride is
byte-neutral, while pairing the row and stride grows the frame from
`0x10` to `0x14`. The byte-stride form also changes the otherwise matching
inner loop. Sharing the stride across the RLE arms is byte-neutral. Sharing
it with the raw DWORD-pixel loops moves ten bytes in the previously exact
raw arms without recovering the DWORD RLE spills. Keep the typed row step
(`sol515-upload-row-stride.txt` and `sol-turn8-upload-dword-stride.txt`).

In the current 91-difference payload, sharing a pixel cursor or the x index
between WORD and DWORD RLE is byte-neutral. Sharing the y index changes
stack homes without fixing either arm. Grouping row and stride into one
record preserves the switch destinations but grows the frame to `0x14`
and raises the count to 153. Keep the row and stride separate and keep the
inner pixel increment rather than indexing from the row start
(`sol-turn21-upload-cursors.txt`).

The native WORD row and DWORD row both use settled `ESP+0x10`. The native
WORD y and DWORD stride share `+0x28`, which the candidate assigns to the
row instead. Using one C++ local for the WORD y and DWORD stride does not
change the emitted homes. Giving just the WORD arm its own row preserves
all destinations but raises the payload from 91 to 106 differences.
A shared union of the two typed row pointers or one shared byte pointer
reproduces the selected payload byte for byte. Using a byte pointer in only
one arm raises the count to 106, like an independent typed row. The shared
lifetime, not the pointer type, accounts for this change. See
`sol-turn27-row-ownership.txt` and `sol-turn32-row-union.txt`.

Moving the WORD row step into `for`'s increment, after `++y`, matches
all register operands and the instruction order at `0x0041AFE9..0x0041B005`.
The four stack displacements there are still exchanged: the target puts
`y` at `ESP+0x28` and the row at `+0x10`. This change trades four matching
bytes for four others and leaves the full 1,041-byte payload at 91
differences, with all 12 relocations and eight destinations intact. Keep it
as a control for the stack-home work. Grouping the row and `y` in a local
record instead grows the frame to `0x14`; deriving the row from `y * stride`
loses the separate inner cursor and moves the DWORD entry one byte early.

Combining the reordered step with an independent typed WORD row also
restores both stack homes and makes the outer update at
`0x0041AFE9..0x0041B005` byte-exact. Its preheader still saves the row before
the height branch. The WORD arm drops from 31 differences to 27, but DWORD
rises from six to 17: its row now takes `ESP+0x14` and the row index takes
`+0x28`. The trace confirms the two row indices now share the incoming
`bits` slot. Typing the DWORD row separately produces the same bytes;
delaying the WORD row initialization moves the DWORD entry one byte early.
Keep this control for the WORD loop, not as the selected payload. See
`pi-upload-transport-color-word-typed-row-and-step.txt` and
`pi-upload-word-tail-coupling.txt` under `build/bitmap-texture-work/`.

Using the same scalar storage for WORD y and DWORD stride, and reciprocally
for WORD stride and DWORD y, leaves all 1,041 bytes unchanged. A record with
both pairs instead grows the frame to `0x14`. Overlaying the indexed row
counter with the direct-color row pointer keeps the `0x10` frame but worsens
all three RLE arms. Keep the independent loop variables: their observed native
stack-slot reuse does not require a shared source object. See
`sol-upload-row-variant.txt` and `sol-upload-reciprocal-row.txt`.

## Separate the RLE pixel cursor from the row cursor

For the WORD and DWORD RLE arms, pair the consumed-pixel count with the
source index in `RlePosition`. After the width test, advance a typed pixel
pointer separately from the row pointer. Together these changes preserve
VC8's native `0x10` frame and reduce the complete 1,041-byte comparison from
458 to **227 differences**. Bundling the run length and color into the
record instead caused larger stack frames. Applying the new shape only to
DWORD RLE recovered the raw dispatch but left 354 differences.

The entire raw dispatch, both selector maps and seven of eight destinations
now match at native addresses. The two raw direct-color arms remain exact.
The DWORD RLE arm has the native 172-byte extent: its inner loop at
`0x0041B040..0x0041B095` has only five differing stack operands. The outer
row update still orders the loads and stores differently. The indexed RLE
arm is two bytes too long, so WORD RLE still starts two bytes late. The
first difference is at `0x0041AE97` in the indexed arm's source register.

`build/bitmap-texture-work/sol462-upload-proof.json` replays all 12 switch
relocations and the complete payload. All 17 accepted peers, the bitmap
loader and Design loader payload hashes, and the CSV parser comparison are
unchanged. See `sol459-rle-run-pair.txt` through `sol461-word-dword-rle-pair.txt`
for the field and arm controls.

## Restore the loader's native extent and DDS setup

Pairing the output cell with the level index, in that order, makes VC8 keep
the native level guard and emit 1,106 bytes. This reduced differences from
143 to 89. Placing the level first instead puts it in EBX and merges the
creation arms. Adding a bitmap pointer to the record does not recover the
native loop (`sol450-upload-array-cursor.txt` through
`sol452-upload-cursor-order.txt`).

The selected unexported `__stdcall` declaration takes output, path, width
and height. In the actual Title call context, LTCG infers the native ECX
height, EDX path and two stack arguments. This recovers the DDS argument
spills and leaves **83 differences in 1,106 bytes**. The first is now
`0x0040942D`: the target initializes ESI to `format_04` after the guard and
advances it by `0x20`, while the source scales the level inside the loop.
There are 81 differing bytes in the mip loop and two in the destructor setup.

The linked proof starts at the complete exact 99-byte Title caller and
follows its call at `0x00404CBC`. From the loader's complete CFG it then
checks `0x004090D8` and replays the exact 696-byte DDS body and all 88 cleanup
bytes. All 112 loader EH bytes and all 17 accepted peers match. Bitmap upload
and the CSV parser comparison are unchanged. The same private declaration
recovers the nine-byte loader-call setup in Design's texture loop without
changing its other bytes. See `build/bitmap-texture-work/sol501-peers.json`,
`sol501-bitmap-replay.txt`, `sol501-upload-proof.txt`, and
`sol501-design-replay.txt`.

## Earlier: recover the advancing mip cursor

Keep the two texture-creation arms separate when advancing the upload
bitmap pointer. With the same inlined helper in both arms, VC8 puts the
width and height in the same registers and merges their argument pushes
nine bytes early. Writing the 16-bit arm with its own dimensions and doing
its square-size test height-first (`width >= height`) gives the arms
opposite register assignments. The pushes, shared D3DX call and both branch
boundaries then agree with the target.

At this checkpoint the 1,106-byte loader still differed in 11 bytes. Three are in the
16-bit square test at `0x004093AE`, `0x004093B1`, and `0x004093B5`: the
condition and its two equivalent assignments are reversed relative to the
target. The other eight exchange EBX (candidate level) and EDI (candidate
texture cell) throughout the upload loop. ESI advances from `format_04`
with the native bias and stride, and the final destructor uses EAX. The
11 REL32 and 28 DIR32 fields and all 112 cleanup bytes match. The 17
accepted functions in this aggregate retain their exact hashes, including
Title and DDS; the upload, Design and CSV parser comparisons are unchanged.
See `build/bitmap-texture-work/sol504-private-callers.json` and
`sol504-peers.json`.

A separate height-first helper for the 16-bit creation path still merges
its pushes with the 32-bit arm when both test `width < height`. Moving the
DDS success return before bitmap setup, sharing the final status return,
or reusing the base level for uploads all reproduce the same 1,106-byte
body. The register choice is not sensitive to those scope changes.
`build/bitmap-texture-work/sol514-creation-upload-lifetimes.txt` records the
controls.

### Earlier: isolate the register exchange

An inline loop over actual `CBitmapData*` values advances ESI from
`format_04` and uses EAX for the array destructor argument. In this build
VC8 exchanges EBX and EDI: the upload index is in EBX and the texture cell
in EDI. The earlier width and height also exchange those registers, and
merging the two format creation arms takes nine bytes out of the loader.
The 101-byte guarded loop agrees after rebasing and exchanging those two
registers for diagnosis; the 73-byte cleanup tail needs only rebasing.
Grouping the creation dimensions in either field order reproduces the same
1,097-byte body. An explicit byte view of the format field does not recover
the earlier creation arms either.

Putting the cell, level and advancing pointer in a constructed cursor
preserves the original creation arms and EDI level, but places the cursor
LEA before the level guard and bases it at the object, not `format_04`. The
result is 1,104 bytes. A separate array-owner wrapper keeps the normal
cleanup schedule but adds an outlined destructor to the unwind path.
The remaining question is which lifetime allows EBX to carry the cell and
EDI the level with the advancing pointer, not another spelling of the format
address. See
`build/bitmap-texture-work/sol502-mip-publish-cursor.txt` and
`sol502-mip-register-exchange.txt`.

## Earlier: recover the upload index and its level test

Keeping the upload level and bitmap pointer together in a local cursor lets
VC8 clear EDI before comparing the level count at `0x00409425`. The previous
nested guard with separate locals chose EBX and merged the two creation arms
early. The cursor keeps both creation arms, the 168-byte mip-load span, and
the lock call through `TEST EAX,EAX` at `0x00409449` byte-exact.

The complete loader comparison improves from 175 to **143 differences**
(1,104 linked bytes versus 1,106 native). The conditional branch and cursor
LEA are still in the opposite order: VC8 points ESI at the bitmap base,
while the target points it at `format_04`. The resulting field accesses
and the shorter argument setup displace the cleanup tail. The earlier DDS
parameter spills also still differ.

All 112 cleanup EH bytes and all 17 accepted peers still match, including
the 99-byte Title caller and the 696-byte DDS loader reached at `0x004090D8`.
Bitmap upload and Design loader payload hashes are unchanged. See
`build/bitmap-texture-work/sol449-{bitmap-envelope,peers,upload-proof}.json`
and `sol449-0x00409080.json` in the same directory.

The private output/path/width/height trial with the cursor reaches 137
differences. Using a reference to the format byte gives 135 but reorders the
load and comparison. Keep the existing fastcall declaration for now. See
`sol446-upload-range.txt` and `sol447-upload-range-bias.txt`.

## Match the guarded mip load

Testing for more than one level before initializing the mip cursor, then
using a posttest loop, recovers all 168 bytes at `[0x00409278, 0x00409320)`.
The 1,107-byte candidate now differs from the 1,106-byte target at **175
bytes**, down from 185. The creation arms and all 112 EH bytes still match.
The existing fastcall declaration stays selected; the private stdcall trial
below only improves the DDS parameter spills further.

`build/bitmap-texture-work/sol385-*` records the complete loader replay, all
17 exact linked peers (including the 99-byte Title caller and the 696-byte
DDS child with EH), and the unchanged upload and Design payload hashes.
Within the private trial, using `bitmaps + i` or a `for` loop with separate
index and pointer produces the same 1,097-byte body as the nested guard.
VC8 strength-reduces the array subscript, but still chooses EBX for the index
and merges the creation arms early. See `sol384-upload-cursor.txt`.

## Match both texture creation arms

Passing the dimensions by const reference into `create_file_texture_with_caps`
and copying them there restores the register-copy order in both format arms.
The 127-byte span `[0x004093A4, 0x00409423)` now matches, including both
argument lists, their join at the device load, and the lock/create/unlock
sequence. Only four bytes changed, reducing the complete loader from 189 to
**185 differences** at 1,107 bytes versus 1,106 native. The 112 EH bytes,
88-byte DDS creation helper, and 17 linked peers all still match; the upload
and Design payloads are unchanged.

The remaining instruction changes are the three DDS parameter spills, the
placement of the mip cursor LEA around the mip-load guard, and the initial
upload-index clear versus the level-count comparison. The last guard still
shifts the upload loop by one byte. Nesting the count test shares a zero
register with the loop but chooses EBX for the index instead of EDI, and
merges the format arms too early. Binding the output cell before the guard
is neutral in that variant. See `build/bitmap-texture-work/sol377-bitmap-formal.json`,
`sol377-peers.txt`, and `sol376-combined-tail.txt`.

## Private loader and mip loop trial

With `TextureFileLoading::load` left unexported, a normal `__stdcall`
declaration in DDS order (output cell, path, width, height) lets LTCG infer
the native argument registers and `RET 8`. The three parameter spills and
the full 99-byte `TitleResourceManager::load_texture` caller match. A guarded
posttest mip-load loop matches the cursor LEA at `0x00409288` after the guard;
calculating `bitmaps + i` inside the guarded loop produces the same bytes.

The combined trial has 169 differences at 1,107 bytes. Its only unmatched
instruction group, apart from shifted branches and call operands, is the
upload preheader at `0x00409425`: it compares `levels` with immediate zero
before clearing EDI. The target clears EDI first and compares against it.
The nested guard puts the clear before the comparison but allocates EBX to
the index and merges the format arms before the dimension pushes. The C2
trace shows this register choice is already made at the end of coloring, not
introduced by late instruction lowering. Moving the initialization into the
condition has the same problem. Keep the selected source until the guard
and the existing DDS child comparison both close.

The 1,107-byte trial predates the selected advancing-cursor source. For the
current private ABI and cleanup, build `exact-first-csv-file-loading` and
replay its linked image; the older standalone trial is not required.

Reusing the base-level, mip-load, or palette loop index for uploads does not
recover the guard without the EBX allocation. See `sol393-upload-index-reuse.txt`
and the before/after coloring trace in `sol380-s-opwh+upload-nested.txt`.

## Earlier: recover the upload loop's register assignment

A guarded `do` loop with separate mip and index cursors keeps the output cell
in EBX and the level index in EDI. All 89 bytes of the loop, including both
virtual texture calls, its back edge, and the relocated upload call, match
`[0x00409431, 0x0040948A)` one byte later in the candidate. The remaining byte
of displacement starts at the level-count guard: VC8 compares `levels` with
an immediate zero before clearing EDI, while the target clears EDI first.

The full loader is **1,107 bytes versus 1,106 native**, with **189 differences**
(down from 288). The existing 409-, 175- and 33-byte spans, all 112 EH bytes,
and the 17 accepted linked peers still match. The DDS helper is still exact
and the upload routine's own switch payload is unchanged. See
`build/bitmap-texture-work/sol289-bitmap.json`, `sol289-bitmap-spans.json`,
`sol289-peers.json`, and `sol289-upload-proof.json`.

Expanding both creation branches into direct calls changes their argument
schedule but still merges the two arms before the dimension pushes. Splitting
the 16-bit arm's square test into two guards gives 141 differences at the
native extent, but repeats the capability/size tests and loses the recovered
upload register assignment. Keep the guarded loop and isolate the creation
arms' register assignments instead. See `sol288-creation-order.txt`.

## Cache the texture-capabilities DWORD

`TextureFileLoading::load` now passes the raw capabilities DWORD to the
shared creation routine instead of reading the square bit independently at
both levels. VC8 keeps `caps & 0x20` in ESI across both format branches and
matches all 33 bytes at `[0x0040936B,0x0040938C)`. Passing the already-masked
integer or a bool instead produced 1,125 or 1,127 bytes and shifted the tail.
The DDS-only entry still reads one byte and its outlined helper at
`0x00409020` matches all 88 bytes.

The complete bitmap body remains 1,097 bytes; differences fell from 294 to
288 at this stage. In that build the creation arms merged after pushing the
format constant, rather than at the device load `0x00409404`. The guarded
upload loop later
restored the native join, and the const references above fix the last four
bytes in the two dimension copies.

See `build/bitmap-texture-work/sol274-bitmap.json` for the body and all 112
exact EH bytes. `sol274-dds-helper.json` and `sol274-peers.json` confirm the
helper and all 17 accepted linked entries; `sol274-upload-proof.json` is
unchanged from the previous 1,041-byte upload comparison.

## DDS fallback result and scope

An unsupported bitmap format leaves the DDS failure status in place. Let
that path reach the common status test instead of returning separately.
With the DDS error checked directly in the `if`, VC8 preserves `CMP EAX`,
the saved status at `ESP+0x14`, and the long `JNE` after the call at
`0x004090D8`. Changing only the `if` let VC8 discard that status home and
shifted the loops; changing only the format path retained the extra `SETE`
and byte test. The bitmap array stays scoped to the fallback branch.

That change brought the 1,097-byte body to 294 differences against the
1,106-byte original, including nine missing bytes. The 409-byte span
`[0x004090E9,0x00409282)` now matches in place, as do the next 175 bytes from
`0x0040928C`. The first difference is still `0x004090CD`: the target spills
output, width, then height, while the candidate spills height first.
Grouping the output pointers did not change those stores.

`build/bitmap-texture-work/sol255-bitmap.json` compares the complete linked
body and all 112 exact cleanup bytes. `sol255-peers.json` confirms all 17
accepted entries, including the real DDS loader. `sol255-upload-proof.json`
confirms that the 1,041-byte upload envelope is unchanged. The two result
controls and the rejected mip and capability variants are in
`sol255-format-status.txt` and `sol255-branch-controls.txt` in the same directory.

## Mip cursor and base-variant check

The bitmap loader `0x00409080` now advances a `CBitmapData *` through the
additional mip images. The native loop advances ESI by `0x20` at `0x0040935C`
and makes an indirect load call at `0x0040934E`. Indexing the concrete array
in the previous source let LTCG turn that call into two direct calls. The
explicit cursor restores a single indirect call. The loader also compares
its selected base level before publishing the dimensions, as the target does
at `0x0040924E`. Format and dimensions remain fields of the first bitmap, not
separate snapshots across later virtual reads.

The 46-byte handler, 22-byte array cleanup, 36-byte FuncInfo and eight-byte
unwind map all match. The loader passes the actual `CBitmapData` constructor
and destructor to the VC8 array helpers. The comparator checks both complete
callback bodies (23 and 21 bytes) in the same image before replaying their
addresses on `PUSH`. It verifies the primary class RTTI and all five vtable
slots for the vptr stores, and checks the full `%s_%d.bmp` literal separately.

```sh
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x00409080 --json
```

The palette override uses a counted `do` loop. The pretest `for` unrolled
into three stores; the `do` loop restores all ten bytes at
`[0x00409160,0x0040916A)` and uses the native address and count initialization,
though loop alignment still differed before the fallback scope change.
Changing the upload loop to a pointer walk did not change its caller's
bytes.

All 17 accepted CSV peers stayed exact and the upload body and switch tables
are unchanged. See `sol114-formal.json`, `sol114-peers.json`,
`sol114-palette-cursor.txt` and `ExactFirst_CsvFileLoading-upload-proof.json`
in `build/bitmap-texture-work/`.
The five standalone bitmap runtime entries also passed after adding the
callback proof (`sol113-bitmap-runtime.json`).

## BMP palette reader

`PaletteDataView::load_bmp_palette` at `0x00419A60` matches all 1,047
callable bytes and its complete 88-byte EH graph. The real palette dispatcher
at `0x00408F70` keeps the loader reachable without exporting it. This restores
the native entry order: VC8 loads the format byte into BL before saving
`this` in ESI. Exporting the loader reverses the two moves, accounting for
all five former differences. Source and calling convention did not change.

Both images skip the same six-byte `lea ebx,[ebx+0]` at `0x00419BAA` and
`0x00419D4A`, each immediately before a reachable aligned loop instruction.
The comparator verifies the padding shape and compares all twelve bytes
in place. Replay with `scripts/repo-python scripts/compare-linked-unit.py
exact-first-csv-file-loading --address 0x00419A60 --json`. The exact caller
edge is `0x00408FF6`; `build/bmp-work/sol101-selected-compare.json` includes
that witness, the EH regions and the 16 unchanged exact peers.

## Share the DWORD row stride between the raw formats

The raw 16-bit arm copies two source pixels per DWORD, and the raw 24/32-bit
arm copies one expanded pixel per DWORD. They now share the destination
stride variable but assign it inside each arm, where the target divides
`pitch` by four. Hoisting the calculation itself before the switch changes
the dispatch and is worse.

This first change reduces the 1,041-byte payload from 479 to 467 differences
and closes all 89 bytes of raw 24/32-bit (`0x0041B1B7..0x0041B210`). Sharing
an independent WORD stride between the indexed raw arm and the two WORD RLE
arms puts the 16-bit raw row index at its native `ESP+0x18`. That closes all
132 bytes of raw 16-bit (`0x0041B133..0x0041B1B7`) and reduces the full payload
to **458 differences**. The indexed RLE pixel spill changes away from its
native home; that arm remains open.

Both selector maps, all eight destination words and the 954-byte callable
extent are unchanged. All 17 accepted peers replay exact; the bitmap loader
and Design loader payload hashes are unchanged. See `sol439-upload-proof.json`
and `sol439-peers.json` under `build/bitmap-texture-work/`.

## Bind the 8-bit RLE pixel after the width guard

The `jle` at `0x0041AED6` now precedes the `ESP+0x28` pixel spill, as in the
original. Its destination is still two bytes early because of the inner
loop's cursor update. Nothing else changes in the 1,041-byte payload, which
falls from 484 to **479 differences**. `sol395-*` in
`build/bitmap-texture-work/` records the switch/relocation replay, the 17
exact peers, and the unchanged bitmap and Design loader payloads.

## Keep the raw 24/32-bit row cursor across rows

Binding the typed row once, before the outer loop, recovers the native
format extension and loads the destination into ESI before saving EDI.
The first 27 bytes match; the displacement at `0x0041AE7B` still sends the
raw branch one byte early. The callable extent is now the native 954 bytes.
Across the full 1,041 bytes, differences fall from **600 to 484**, and six
of eight switch destinations and both selector maps match.

The raw 16-bit arm has ten differences, all in spill operands. Raw 24/32-bit
has five, all on stack homes for the stride and row index. The separate RLE
bodies and the one-byte raw dispatch shift still differ. Lifting the raw
switch into an inline helper instead delays the destination load; lifting
the RLE switch alone is byte-neutral. See `build/bitmap-texture-work/sol38{7,8}-*.txt`
for those controls and `sol389-*` for the full replay, 17 exact linked peers,
and unchanged bitmap and Design loader hashes.

## Guard the indexed RLE row cursor

In the 8-bit RLE arm of `TextureFileLoading::upload`, initialize the row
index before testing the height, then bind the destination row only after
that test. The guarded `do` loop restores the order of the row-index spill,
height branch and output-pointer load seen at `0x0041AEB9..0x0041AEC7`.
Testing height before initializing the row index puts its spill on the wrong
side of the branch. The stack homes and the EBX/EDI assignment still differ.

The linked payload remains 1,041 bytes (953 callable, 88 alignment and
tables) and drops from 619 to **600 differences**. Both 25-byte selector
maps and the same four of eight destinations match. `sol315-upload-proof.json`
compares all 12 HIGHLOW fields and the full payload; `sol315-peers.json`
confirms all 17 exact peers. The bitmap loader and Design loader reproduce
their prior canonical payloads, including their cleanup comparisons. See
`build/bitmap-texture-work/sol315-bitmap-replay.json` and
`sol315-neighbor-replay.json`.

At the remaining entry mismatch `0x0041AE68`, native schedules the format
extension before saving EBP and reads the destination into ESI before saving
EDI; the source loads it into EDI after the saves. The raw 16-bit arm already
has the native 132-byte extent and copy loop, but its row registers and
stride homes are reversed. Byte-pointer stepping for the raw buffers is
byte-neutral. Guarded cursors in both remaining RLE arms add two reachable
instructions but move the case boundaries; keep those changes out of the
selected source. See `sol306-upload-branches.txt`, `sol310-upload-byte-steps.txt`
and `sol311-upload-cfg.txt`.

## Pixel upload frame and case boundaries

Advancing a typed pixel pointer in the 8-bit RLE loop and taking a typed row
view inside each raw copy loop restore the upload's native `0x10` frame and
1,041-byte envelope. The relocated mismatch count falls from 943 to 619,
including the old size difference. Both 25-byte index maps match; four of eight
jump table entries now land at native offsets. The callable itself is still
953/954 bytes. Its first difference is at `0x0041AE68`: the candidate saves
EBP before extending the format byte and loads the destination into EDI
instead of ESI.

`build/bitmap-texture-work/sol103-upload-proof.py` closes both switch graphs,
checks all 12 HIGHLOW fields, and compares the full body and switch payload.
The result is in `ExactFirst_CsvFileLoading-upload-proof.json`. Keeping the
selected upload unexported in the real parent's link does not fix the entry.
In the older source the same visibility change shortened the upload by 28
bytes, so keep export state fixed when testing row lifetimes.

## Target observations

The same fresh mapped-byte-attested Factory IDA session used for DDS supplied
provisional semantic output; raw PE independently establishes the final facts.
Loader 1106 contains 333 reachable instructions and no indirect jump table.
Upload 954 contains 313 instructions;311 are reachable. The two excluded CFG
operations are the native seven-byte LEA and one-byte NOP at 41B0F8/41B0FF.
They remain within the compared callable extent and are not masked.

The upload switches at 41AE8F and 41B0CB use actual four-destination tables at
41B21C/41B248 and 25-byte index maps at 41B22C/41B258. Every destination is a
verified instruction boundary. The full payload ends at 41B271, before 15 INT3
bytes and the next independently bounded function 41B280. The 87 bytes after
the callable comprise 82 table/index bytes plus 5 alignment bytes. Metadata
cannot inflate authored exact credit; source table equality is not claimed.

TitleResourceManager load 404C90 calls loader 409080 at 404CBC. The loader calls
DDS 4094E0 at 4090D8, then pixel upload 41AE60 at 40946D. The loader receives
height output/path in ECX/EDX and texture cell/width output on stack; the
uploader receives pitch/format in ECX/DL and bitmap/destination on stack.
Both pop 8, using compiler-private entries generated from ordinary typed
`__stdcall` declarations. The caller ignores upload EAX.

## Loader semantics

DDS is tried first. Only 8876086C triggers bitmap fallback; any other HRESULT
returns unchanged. Three real CBitmapData objects own their buffers and array
construction/unwinding. No padded replacement bitmap object is introduced.
The source uses a friend declaration to access the existing exact 32-byte class;
layout, virtual order and existing methods are unchanged.

The loader strips four path characters for the base stem, starts from the
configured base variant and searches downward. Variant 0 uses the original
path, other variants use %s_%d.bmp. Encoded mode replaces the final four bytes
with .cv2 and calls load_from_file; ordinary mode calls load_bitmap. It can
load at most three mip images, and tries extra levels only if the requested
base variant was found. Global palette propagation, format reset, and dimension
outputs follow the target. The three 261-byte path buffers are used path data,
not inert alignment storage; the observed 260/261 strcpy_s bounds are preserved.

The backend square-capability policy is observed before format dispatch and
again within the actual creation helper. Format 8/16 creates format 25;24/32
creates 21. Unsupported formats preserve the prior HRESULT. Every successful
level lock uploads using the lock pitch and that bitmap's format. The native
UnlockRect argument remains 0 even for nonzero levels. This is recorded, not
silently corrected. Lock failure skips that level without replacing the creation
HRESULT. Array destruction runs on every return.

## Pixel semantics

`CBitmapData::palette_18` is a borrowed pointer to 16-bit colors. The loader
copies the global palette address into this slot; the uploader indexes it
with a byte in both indexed arms. The bitmap destructor frees only the pixel
buffer at `+0x1C`. Typing the palette member leaves the constructor, BMP
loader, and the linked bitmap loader and its cleanup exact. The complete
upload and Design payloads are byte-identical to their previous candidates.
See `sol-turn27-palette-*.json` under `build/bitmap-texture-work/`.

Nonzero explicit_size selects run-length decoding. Eight-bit input uses byte
run lengths and palette-index colors;16-bit uses WORD runs/colors;24/32-bit
uses DWORD runs/colors. The indexed rollover assigns count=(run<count), which
is the observed unsigned comparison, rather than assuming zero-length runs
cannot occur. Other formats reset count to zero. Every arm avoids fetching a
new pair after the final pixel, and preserves live dimension/stride reads.

Uncompressed8-bit input expands palette colors to WORD output. Uncompressed
16-bit uses DWORD pairs and width/stride shifted right 1, preserving dropped odd
pixels.24/32-bit copies DWORD pixels. Destination pitch is divided by 2 or 4 as
observed, not substituted with image width. Unknown formats perform no copy.
No runtime guards or extra memory safety behavior absent from the target is
introduced. Original source spelling, nominal wrapper organization and full
exception-frame equivalence remain unknown.

## Validation and limits

The first complete loader compiled before tuning at 1153 bytes. Explicit pointer
use for the real bitmap receiver gives 1161 but retains nonexact virtual dispatch
and frame scheduling; same-size acceptance was never used. Upload's full source
build emits 1037 including switch data, differing at its frame allocation. A
shared destination-pointer control is byte-neutral. Neither gets partial credit.
The actual DDS/creation source is included, not replaced by mock functions.

Build `exact-first-csv-file-loading` and compare the loader as shown above.
The upload owns two compact switch tables and needs this separate replay:

```sh
scripts/repo-python build/bitmap-texture-work/sol103-upload-proof.py build/match-units/ExactFirst_CsvFileLoading
```

The selected loader still differs at 11 bytes and the upload at 98. Earlier
semantic evidence is in `build/frontier-bitmap-texture-20261030` and the
matching `.analysis` scope.

## Pixel-cursor source control, 2026-11-09

The native RLE loops advance separate destination cursors at `0x41AF2A`,
`0x41AFE1` and `0x41B08D`, while retaining the X index for the final-pixel guard.
A private ordinary typed-cursor version preserves that structure and recovers
the native 0x10-byte local frame. It does not close the function: the complete
payload grows from 1,037 to 1,069 bytes against the native 1,041 bytes, with its
first mismatch at +13. Widening the two WORD-color locals to unsigned integers
is byte-neutral and does not explain the native DWORD spill slots.

Both the baseline and cursor version were compiled independently and through
the actual ScriptFileLoading/bitmap/reader/PNG LTCG context, with its unchanged
exports, compiler settings and pinned libraries. In each case, all 12 internal
absolute relocations and the complete payload replay identically between COFF
and linked PE. Thus this real caller context does not recover the remaining
cursor allocation and scheduling. No source change was retained; further work
needs new target evidence rather than increment-order or register controls.

Baseline payload SHA-256 is
`005a66826248ca973621b01a5fd5286a61e098b941210d6e73aba423a66e4d57`; the cursor
control is `140d7e87975aaaf2b7c289f843a2d1cc399dd6d0dc8d96fc00a7a2b4ec1c872e`.
