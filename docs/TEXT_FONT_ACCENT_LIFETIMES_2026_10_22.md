# Accent clipping bearing and coverage lifetime

## Exact: read the measurement DC before copying Y

`TextFont_draw_text_accent_dot` (`0x00411DF0`) matches all 417 bytes in
`gpt-web-text-font-render`. Read the measurement DC through a volatile
reference to the actual member and copy its value before saving incoming Y.
After the query, save height in the old Y slot before reading width. The fetch
still reloads the DC and overwrites the same metrics buffer; the destination
row uses the fetch origin in `(row - origin + ascent) * pitch`.

In the pinned VC8 COFF build, `HshInsertEntry` assigns a temporary to the
ordinary DC load, but not to the volatile load. The ascent address moves
from `0x105` to `0x104`; its additive sort key drops from `0x14008` to
`0x10008`. The final list is `[-origin, Y, ascent]`, so `OptFinalPeeps`
subtracts origin from Y and the multiply keeps the memory pitch. Putting
the Y copy after the measurement call emits the same instructions apart
from the incoming-Y load, which lands after the call instead of in the
prologue. Reading the DC into a local first and saving height before width
keeps both query sequences, the entry loads and the drawing loops exact.

See `build/gpt-6.2-sol-accent/final/` for the read-only ascent trace and the
strict COFF report, including the six exact peers. The accepted entries in
`exact-first-text-font-renderer` and `gpt-web-text-font-color-linked` also
replayed exactly. The sections below document earlier controls.

## Earlier near-match: add the ascent, then multiply the origin difference

The near-match wrote

```cpp
int &vertical = top_y;
vertical += font->font_ascent_13c;
vertical = (vertical - metrics.gmptGlyphOrigin.y) * font->surface_pitch_dwords_150;
vertical -= static_cast<int>(metrics.gmBlackBoxX >> 1);
vertical += center_x;
```

and checks the bounds with the plain `height + bearing_top + top_y` expression,
using `center_x` and `top_y` directly. The `AccentPosition` copy and the
step-by-step `bottom` were removed. That left **14 differences in 417
bytes** (from 68): the target subtracts the origin before adding the ascent,
and everything else matches, including the in-place `imul ebx,[esi+0x150]`.

The other arrangements break something else. In the early sort, a font-field
read is heavier than the referenced `vertical`. Reversing that sort alone
[does not change the emitted arithmetic](#reusing-the-incoming-y-slot-for-height-restores-the-entry-registers):

- `-= origin; += ascent; *= pitch` (any multiply spelling, a pitch local or a
  pitch reference) loads the pitch into EAX first: 71 bytes.
- `-= origin; vertical = (vertical + ascent) * pitch` commutes the add, which
  ends Y's EBX web early and gives EBX to the byte count: 79 bytes.
- One `((vertical - origin) + ascent) * pitch` tree, through the reference, a
  pointer or the plain parameter, no longer loads Y into EBX at entry: 373.
- Dropping the reference and updating `top_y` directly also loses that EBX
  home, whatever the arithmetic order.

These were measured in `gpt-web-text-font-render`, which builds in seconds.

## Grouping alone does not recover the native order (2026-12-15)

A generated sweep wrote the native order (subtract origin, add ascent,
multiply pitch, subtract half width, add `center_x`) in all 16 groupings into
statements, each single-operation group as a compound or a plain assignment,
through a local reference, a pointer or the plain parameter (87 distinct
sources). The best are 68 differing bytes (reference or pointer, the last two
operations in one statement); a plain parameter is far worse. Keeping the
ascent-first order (14 bytes) was the best result of that sweep. The same
forms in the LTCG renderer unit behave alike.

A single `((y - origin) + ascent) * pitch` tree is reassociated to
`ascent - origin + y` with Y read from its parameter slot, in COFF (373) and
in the LTCG renderer (152 listing lines). Copying Y into a local declared
before the metrics, after them or just before the bounds check gives 347 to
373: the operand order comes from c2's canonicalization, not from Y's symbol
number.

A small standalone COFF function with the same shape (a struct field `a`, an
address-taken local `m.y`, a parameter `y`, bounds `m.x + bt + y` and
`bt + y` with `bt = a - m.y`) reproduces the native code exactly when Y keeps
a register: both bounds and `sub y,[m.y]; add y,[a]; imul y,[p]` in place,
whether written as one tree or as plain `y -= ...; y += ...; y *= ...`
statements. Written through `int &v = y`, the same statements commute the
multiply (`mov reg,[p]; imul reg,y`). So the reference in the selected
source is what costs the multiply order; plain statements are the native
shape. In the full accent they fail only because VC8 merges them into one
tree, Y keeps three references, and the bytes (EBX) and width (EBP) webs
outrank it, leaving Y in its parameter slot. The target's Y must therefore
outrank the width web some other way. Local copies of Y, or a single local
for the whole chain, do not.

Growing the standalone function toward the accent shows what flips the order.
An early `return` after the first query and before the first use of Y (the
`bytes == 0xffffffff` test, or the same test as a nested `if`) makes VC8
emit `ascent - origin + y` with Y as the last operand; without it, or when
`bearing_top` is computed before that test, the order stays `y - origin +
ascent` in place. So the order depends on where Y's register web starts. In
the target Y is loaded into EBX in the prologue, before the first
`GetGlyphOutlineA`, which is what the selected reference produces. A const
reference used only in the bounds check, a reference only around the final
offset, and plain statements with one step through a reference all leave Y
loaded late (340 to 380 differing bytes).

The reordering is c2's `Factoring` pass. `FactVarSort` (`0x10b26490`) merge-sorts
the operands of each `+`/`-` chain with `FactCmpUseCount` (`0x10b265b0`),
which puts operands with more occurrences (counted by `FactUseCounts` in a hash
of identical leaves, times a weight) first. A probe at `0x10b26668` shows every
operand of the standalone chain with count 1, in both the early-return and the
straight-line version, so the stable sort keeps whatever order earlier passes
produced; the early return changes that incoming order, not the counts. An
operand that occurs twice within the same chain would sort first, but the
native expression has no repeated leaf.

Printing the list at `0x10b264ec` (just before `MscMergeSort`) shows the
incoming order directly: the straight-line function and the one that computes
`bearing_top` before the early return pass `[-origin, y, ascent]`; the
early-return version and a register-passed Y pass `[-origin, ascent, y]`. The
source spelling of the chain does not change this (six orders tried), and Y's
SSA definition (a register copy or the preceding call) does not decide it
either.

The incoming order comes from `FactCanonSort` (`0x10b26860`), which sorts the
keys at operand `+0x10` in descending order. The extra `0x4000` is **not**
a dependency flag: `[sym+0x14]` is null for both Y and the ascent-address
symbol in these cases. The fallback at `0x10bb6803` shifts a compiler
temporary's number left by six, and the based operand at `0x10bb67bd`
shifts that result left by eight before truncating to 16 bits and adding the
operand tag. The `font + 0x13c` temporary is `0x80` in `v1.cpp` and `0x81`
in `w5.cpp`, giving `0x10008` and `0x14008` respectively. Y stays
`0x10020`. The full plain accent's temporary is `0x105`, also giving
`0x14008`. Equivalent source can change this key without changing Y's own
symbol number. For example, `bytes + 1u == 0` changes the factoring trace,
but VC8 emits `lea; test` rather than the native first `cmp`, and Y still
lacks its early EBX home. See the `MASKRAW` lines under
`build/gpt-6.2-sol-accent/`.

Spelling the ascent through `const int &ascent = font->font_ascent_13c`, or
through a second `font` pointer in the chain or in `bearing_top`, leaves the
plain accent at 373 bytes. The probe script is
`build/tools/probes/factoring_sort.gdb` (run through `build/tools/c2_trace.py`
with `GDBSCRIPT`); `build/tools/accent/` holds the standalone sources and a
fast COFF compiler wrapper.

The grouped `(vertical + ascent) * pitch` trial loses the in-place add
before register allocation. `Color` gives Y priority `0x60`; the glyph
byte count stays at `0x6e`, takes EBX, and leaves Y in EBP. The selected
build gives Y priority `0xc8`, ahead of the same byte-count web. Merely swapping EBX and
EBP in the grouped form would leave the extra ascent load and the product
in EAX. Aim to keep the add in the Y web. Zeroing the real `GlyphMetrics`
with `memset` is byte-neutral in the selected form and does not change either
failed product shape. See `{baseline,native-ref,compact}.color.log` and
`baseline-memset.json` in `build/gpt-6.2-sol-accent/`.

### Reusing the incoming Y slot for height restores the entry registers

The target loads Y into EBX on entry, then saves the first query's height
in Y's incoming stack slot. A scratch version makes that lifetime explicit:
copy Y on entry, assign the first height to the old parameter, and bind a
reference to that height. With the native-order grouped product, this keeps
Y in EBX and the byte count in EBP. The comparison is exact through the
second query and the origin subtraction, then differs at `0x00411EA6`:
VC8 loads the ascent into EAX and uses EAX for the sum and product. The
remaining 66 differences in the complete body include the shifted loop
preheader. A height value rather than a reference loses the entry allocation.

The `Color` trace puts Y ahead of the byte count (`0x76` versus `0x72`),
reversing their order in the plain grouped trial (`0x60` versus `0x6E`).
The ascent still loads into EAX after global allocation. That separates the
entry-lifetime problem from the add's operand order: raising Y's priority
alone cannot fold the ascent load into `add ebx,[esi+0x13c]`. Using the
pinned SDK's actual `GLYPHMETRICS`, `MAT2` and GDI declarations gives the
same results as the corresponding private-layout trials.

See `compact-height-uses-y-home-borrow-early.{json,height-owner.log}` and
`height-owner-selected.json` in `build/gpt-6.2-sol-accent/`. The selected
source is unchanged at 14 differences; the 624-byte glyph caller is exact.

Changing the early operand order is not enough. In the height-slot variant,
reversing the two leaves of the grouped add at `OptLeftWeightTree` puts Y
first all the way into lowering at `c2.dll:0x10BB5F60`. Exchanging the weights
there as well still produces the same 417-byte payload after relocation
replay. The same diagnostic on the multiply in the separate-statement form
also leaves the payload unchanged. Before `Color`, lowering has already
loaded the ascent (grouped form) or pitch (separate form) into an arithmetic
temporary. An inline helper returning an updated row reference preserves the
in-place add but still uses that temporary for the multiply; the by-value
helper preserves the grouped form's extra ascent load. Look for a source
shape that keeps the arithmetic destination tied to Y, rather than another
way to reverse the early sort. See `{add,mul}.row-late-weight.{log,json}`
and `row-lowering-selected.json` in `build/gpt-6.2-sol-accent/`.

### A scalar row can keep the native entry registers

An ordinary scalar row does not inherently lose EBX. Starting the coverage
loops at the rebased row and ending at `first_row + height` raises that
scalar's allocation priority to `0x90`, ahead of the GDI byte count at
`0x76`. Without the absolute range, the byte count takes EBX at `0x6e`.
After relocation replay, the range variant agrees through the second GDI
call except for the four early branches to its relocated epilogue.

The range is not a replacement: it emits 433 bytes, retains absolute
row comparisons instead of the native height countdown, and still starts
the second-query arithmetic with `ascent - origin` in ECX. A by-reference
three-operation helper retains the native origin subtraction but still
loads pitch into EAX; by-value helpers return to the scalar entry problem.
An early volatile Y read changes the prologue without repairing either
arithmetic form. Look for a real row use that raises its allocation priority
without adding an absolute range to the loops.

See `build/gpt-6.2-sol-accent/row-range/` for the two read-only `Color`
traces and `selected-replay.json`. The selected source remains 14 bytes off
in the 417-byte body; all six exact peers in `gpt-web-text-font-render`,
including the 624-byte glyph caller, replay unchanged.

### The width and surface reads separate the scalar row updates

With the first height in the incoming Y slot, a distinct read of the second
query's width between the origin subtraction and ascent addition keeps a
plain scalar Y in EBX through both GDI calls, without changing the loops.
In the diagnostic this width read is volatile. It keeps the subtraction in
EBX, but VC8 loads ascent into ECX and uses ECX for the sum and product.
Qualifying the surface-base read as well keeps both row updates in EBX;
the multiply then loads pitch into a separate register. These variants
add no data reads, but schedule the existing ones differently from the
target.

The `__emul` control on the referenced row agrees up to and including the
in-place ascent addition. Its trace shows a one-operand `imul` with an
explicit EAX input before allocation, not the native two-operand
`imul ebx,[esi+0x150]`. Extracting the low half by a four-byte copy does not
change that choice. Conversely, ordinary multiplication in a separate CIL
helper inlines back to the same pitch-load and register-multiply sequence.
The controls narrow the problem to folding the two-operand product into
the same live row, without changing the query or loop code.

See `build/gpt-6.2-sol-accent/scale-lowering/` for the allocation traces
and the pre-fix replay, and `scale-cil/` for the separately compiled helper
trials. The ascent-first body differed at 14 of 417 positions; the glyph
caller and the other five accepted entries in the COFF unit were exact.

### The last additive sort can recover the complete row setup

For the grouped `(row - origin + ascent) * pitch`, the decisive sort is
immediately before `OptFinalPeeps`. That pass turns `-origin` into a
subtraction from the next term in the sorted list. In the height-slot
control the ascent address is temporary `0x105`, giving key `0x14008`;
Y's `0x10080` sorts behind it. Earlier permutations are sorted again.
Changing just the ascent key to `0x10008` in the debugger puts Y next to
`-origin` and reproduces all 417 bytes, including the entry loads. The
unmodified compiler's different entry allocation is a consequence of the
arithmetic tree in this control.

There is also an unmodified compiler control: expressing the GDI error
as a widened `bytes + 1` comparison and aligning the scan width by
subtracting its remainder moves the ascent address to `0x108`. The
ascent key is now `0x10008`, and 50 consecutive bytes from the origin
subtraction through the drawing setup match. The wide check and width
calculation change the first-query sequence, and the full 433-byte result
does not match. The exact source instead moves the ascent address back one
slot by qualifying the measurement DC read.

The two controls and the pre-fix replay are in
`build/gpt-6.2-sol-accent/scale-phases/`.

### Instruction legalization chooses the pitch load

The ordered, referenced row already reaches `Lower` with Y first and
memory pitch second, just like the selected build. `LoOkInstr` reverses
the ordered variant anyway: the input Y is an unassigned global-register
candidate, the destination is a different temporary, and pitch is a based
operand. The branch at `0x10C43D16` sets `0x80` to swap the sources;
legalization then loads pitch into a register. In the selected build the
product consumes the one-use result of the origin subtraction. Both that
input and the output have temporary definitions, so the same routine
chooses `0x20` and keeps pitch in memory.

Exchanging the operands again immediately before `Lower` does not help.
Clearing only the `0x80` action in the debugger, leaving the copy action
`0x04`, lets the referenced height-slot variant match all 417 bytes after
relocation replay. The compiler coalesces the copy with EBX and schedules
the width and base reads correctly. The source task is therefore to get
that ordinary legalization result: keep the rebased row as a one-use
arithmetic value, or avoid the based-operand swap without changing the
address. Member pointers and byte-offset accessors normalize to the same
based operand.

The action traces and the debugger control are in
`build/gpt-6.2-sol-accent/scale-phases/`. The eventual source fix uses the
additive-sort route above rather than changing legalization.

## Destination offset order (2026-12-09)

The target builds the destination offset in place in EBX:
`sub ebx,origin; add ebx,ascent; imul ebx,[pitch]; sub ebx,half; add ebx,center_x`.
Writing `vertical -= width >> 1; vertical += center_x;` instead of
`vertical += center_x - (width >> 1)` reproduces everything in that block
except the multiply (71 byte positions against 68, because of a two-byte
shift). The multiply sorts the pitch load (weight `0x1020331`) ahead of the
dereferenced `vertical` reference (`0x10008`), so VC8 emits
`mov eax,[pitch]; imul eax,ebx`. Only a compound expression at the multiply
outranks the load, but folding the steps into one expression (or using a
plain local or the parameter itself) changes the frame and the early
registers (373 differences). Not applied: `TextFontRender.cpp` also feeds
three linked units with exact functions.

Returning the rebased row by reference from a helper or from the compound
assignment itself preserves the 71-difference control. VC8 still loads the
pitch into EAX before multiplying. Reusing the row variable as the
active-color loop count is equivalent to a separate countdown and does
not fix the preheader. See `build/goal-21/accent/{ascent-lvalue,active-row-counter}.log`.

Capturing the active-color pointer and row count together makes VC8 load
height before forming the destination address, as in the target. But it
also replaces the direct memory comparison with a pointer load and `TEST`.
Borrowing the pointer instead of copying it restores the selected comparison
and loses the height order. See `build/goal-21/accent/{active-raster-preheader,pass-row-fields}.log`.

The split offset control emits the same 417 bytes after converting the
multiply to unsigned or taking the low DWORD of a 64-bit product. Keeping
separate destination expressions in the two raster arms also converges to
that control. Dropping `AccentPosition` and using a separate row scalar does
recover a memory operand for `IMUL`, but in EDX, and adds a jump over the
active loop's alignment instruction. Grouping the first query's dimensions
and stride moves their stack homes. Keep the bound incoming Y and the
independent measurement fields (`build/goal-100/accent-{multiply-types,row-flow,raster-geometry}.log`).

Wrapping just X in a one-DWORD parameter preserves the prefix but moves
the half-width into ECX and the center into EDX, leaving 69 differences.
Splitting the two horizontal steps gives the same 71-difference result as
with plain scalar parameters. Wrapping just Y instead adds four bytes to
the frame and loses the prefix, even with the same four-byte parameter
width. Keep the scalar Y and its in-place rebase. See
`build/goal-100/accent-scalar-coordinate-split.log`.

Borrowing the second GDI metrics through a writable or read-only view is
byte-neutral. Copying the first metrics into a separate destination for
the second query adds 48 bytes. Template-specialized raster rows, or
whole passes that borrow both cursors, reproduce the selected body; a
single loop instead tests the color mode per pixel and emits 355 bytes.
Reassociating ascent to the left of the product still exchanges EBX and
EBP and multiplies through EAX. Keep the shared GDI buffer, independent
raster arms and scalar Y. See
`build/goal-100/accent-{metrics-query-ownership,raster-pass-owner,bearing-association}.log`.

## The pitch multiply needs an expression operand (2026-12-08)

At `0x00411EB5` the target multiplies in place, `imul ebx,[esi+150]`, and then
subtracts the half width and adds `center_x`. The selected source loads the
pitch into EAX first. A COFF `OptLeftWeightTree` trace shows why: the pitch
load sorts above `*vertical` (weights 0x1020331 against 0x10008, complexity 2
against 1). The target's in-place form needs the left factor to be an
expression rather than the referenced local.

- Writing the whole offset as one expression fixes the multiply, but `top_y`
  is no longer modified, so its early EBX home at `0x00411DF6` is lost (349
  differences).
- `vertical = (vertical + ascent) * pitch` keeps the modified parameter but
  swaps EBX and EBP between `top_y` and the glyph byte count (79).
- Splitting `-= half; += center` gives the native add order but leaves the
  multiply as it is (71).

Capturing the raster base or half-width earlier does not change VC8's
operand choice. Splitting the calculation into a row pointer and then
stepping by the two horizontal offsets still gives 71 differences. The
active-color loop reloads the width on the back edge in both builds; its
branch displacement differs because the destination setup moves its
preheader by four bytes. Keep the selected 68-difference source. See
`build/markup-next/cont47-accent-{diff,offset-state}.log`.

Grouping the origin subtraction, ascent addition and pitch product does
recover an in-place `IMUL`, but into EAX. The compiler no longer caches
incoming Y in EBX; it saves EBX for the GDI byte count instead. That build
also jumps over a seven-byte alignment LEA before the pixel loop, unlike
the target's fall-through. Borrowing the clip Y through the same reference
or changing the byte-count typedef does not avoid the gap. Work on the
live Y before the second query, not on the spelling of the multiply
(`build/font-live/accent-{pitch,row}.log`). Wrapping the first GDI byte count
in a one-field value or reference leaves the EBX/EBP allocation unchanged.
Using the mutable Y field of `AccentPosition` instead changes the frame and
loses the exact prefix (`build/goal-21/accent/coverage-length-owners.log`).
Passing the whole point by value, with either aggregate or constructor
initialization, also changes the helper to a `0x24` frame. Keep the two
scalar arguments. Capturing the raster base and half width before the
partial row expression keeps the native `EDX` base and `ECX` width but
still allocates the product to `EAX` instead of `EBX`. See
`build/final-review/accent-{coordinate-abi,pitch-pressure}.log`.

Scope: `TextFont_draw_text_accent_dot @ 0x00411DF0`, Japanese 1.06a target
SHA256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
## Keep the relative bearing until the upper clip has passed

Start the bottom coordinate with the first GDI height, add the relative
bearing, then add the incoming `top_y`. VC8 now adds into ECX for the
upper clip and keeps the bearing in EAX until `ADD EAX,EBX; JS`. This
fixes all five clipping bytes and leaves the other bytes unchanged:
**68 differences in 417 bytes**, first at `0x00411EA6` in the destination
setup. The complete glyph caller still matches at 624/624, and three
linked contexts emit the same accent body. The markup parser remains at
208 differences. See `build/markup-current/accent-complete.json`.

## Recover the GDI prefix and pixel stores

Value-initialize the metrics and rebase the incoming Y through a reference
after the second query. VC8 now promotes top Y to EBX on entry, saves EBP,
and writes all five zero DWORDs before the first GDI call. The initial
105 bytes match, and both GDI calls, allocation and deletion stay at their
native addresses. A direct reassignment of Y without the reference does not
promote it.

In the color arm, advance coverage in the pixel expression and advance the
destination after the store. In the fallback arm, compute and store the
pixel before stepping either cursor. Together with the coordinate change,
this makes the fallback and teardown `[0x00411F31,0x00411F91)` exact.
The complete body drops from 218 to **73 differences in 417 bytes**.
The remaining differences are five clipping bytes starting at `0x00411E59`,
the destination setup, and the active-color row preheader/back edge. The
inner active-color pixel loop matches in place.

The native glyph caller stays exact at 624/624. Three linked caller
contexts reproduce the same 417-byte accent body with two REL32 and four
data relocations. All eleven accepted entries in the four affected font
and texture units still match. See `pi-accent-complete-replay.json` and
`pi-accent-formal-*.json` under `build/font-markup-work/`.

## Earlier: coordinates kept together inside the helper

Constructing an `AccentPosition` from the two incoming scalar coordinates
reduces the 417-byte accent's differences from 308 to 218. The byte-array
allocation and second GDI call return to their native offsets. The 24-byte
span from the second call's metrics-address load through the call itself
(`[0x00411E89, 0x00411EA1)`) is exact. The selected COFF and both caller-linked
images replay to the same payload, with all 128 candidate instructions
reachable; the previously skipped LEA is gone.

Passing the position by value across the function boundary instead leaves
27 differences in the previously exact glyph caller. Keeping the scalar
interface and constructing the point in the helper preserves all 624 glyph
bytes. An aggregate initializer in the helper is byte-neutral; the constructor
is what changes VC8's lifetime. The early `top_y` load and pixel-loop
registers still differ. See `build/font-markup-work/sol109-selected-render.json`,
`sol109-selected-linked-accent.txt` and `sol109-local-point.txt`.

## Earlier relative bearing and coverage changes

The earlier complete native body was 417 bytes with a 32-byte frame, matching
the target's size and frame but differing at offset 6. The previous 433-byte
body remains a control.

## Target observations and the source correction

The hash-attested complete 417-byte target decodes 129 reachable instructions,
has one RET 8 at 411F8E and ends exclusively at 411F91. Its SHA256 remains
`1bfd2e56e3163f29c0574f58ee41be36149f5c4defc91d62e8a9039e586bda33`.
The actual glyph 411B80 caller at 411DA6 uses ESI font and two DWORD coordinates.
There is no ABI, owner 0x194/config0x128, header or calling-convention change.
IDA preflight rejects the other image; no IDA semantics or metadata writes
are used. Raw target bytes, actual call edges and instructions supply evidence.

At 411E4E..411E68, EAX initially holds `font.ascent - firstMetrics.originY`.
The upper-bound sum adds first height, then topY; EAX still contains that
relative bearing at the upper clipping comparison. Only after that branch
does ADD EAX,EBX form absolute top and JS test its sign. The predecessor source
instead constructed absolute top before both tests. Its normal outputs agree
in the tested range, but the target-observed live bearing is lost.

The earlier relative-bearing form retained `bearing_top` in both checks,
but VC8 still combined it with the incoming Y before the upper clip:

```cpp
const int bearing_top = font->font_ascent_13c - metrics.gmptGlyphOrigin.y;
if (bearing_top + height + top_y >= static_cast<int>(font->surface_height_148) ||
    bearing_top + top_y < 0 || bytes == 0)
    return;
```

The target next saves the allocated byte-array base for deletion and places
the real coverage cursor in EDI before the second GDI call, at 411E94. The same
cursor is passed as the raster destination and then advanced by pixel/row work.
The predecessor declared that cursor after GDI. The selected source establishes
`coverage = glyph` before GDI and passes the used cursor to it; array ownership
and eventual `delete[] glyph` remain separate. No inert variable or forced
register is added. This is the same kind of actual pointer lifetime that the
main glyph already required, now independently observed in accent itself.

These are reproducing source choices, not proof of original variable names or
spelling. First metrics still determine dimensions/stride/clipping; second
originY and unsigned half width determine destination. Real API results,
initial zero metrics, array size/release and per-pixel color reload policy stay
as recorded in the [original accent evidence](TEXT_FONT_ACCENT_2026_10_21.md).

## Complete contexts and controls

The existing genuine owner/render CIL image is first attested through its
ordinary accepted color comparison and actual renderer -> parser -> color
path. Its actual glyph 100019A0 calls private accent 100017E0 at 10001BC6. The
entire 433-byte CIL accent equals the predecessor native payload, after real
named call replay and address-field attestation. It does not recover the
target just by moving to that existing CIL context.

| Actual whole-source control | Full accent bytes / decoded | Canonical SHA256 prefix | Result |
| --- | ---: | --- | --- |
| Predecessor native and real CIL |433 /132|d0a47cc5|Nonexact+5|
| Relative bearing only, native and CIL |417 /129|ea76c99c|Nonexact+2; frame 28|
| Relative bearing + early used coverage, native and CIL |417 /129|5a5cbf13|Selected native; nonexact+6; frame 32|
| Also mutate the used topY coordinate explicitly |417 /129|5a5cbf13|Byte-neutral; spelling not selected|
| Positive remaining-count loops in the new lifetime phase |436 /136|e9a674ed|Unselected; not the target|

The countdown retest has a new independently observed clipping/cursor lifetime
phase; it is not a repetition of the older 433-byte-context result. No compiler
flag, type, padding, fake return, source ABI facade or private export is added.
All controls include the real glyph and render callers. CIL controls include
real owner definitions and export only the ordinary renderer.

The earlier bearing-and-coverage comparison emitted canonical SHA256
`5a5cbf13767ef9a3b4e4a951ac2fdc945161813eea135f78cee5f031d9cf8a1b`.
All 417 bytes remain in comparisons, including the skipped 3-byte LEA at+253.
It has 128 normally reachable instructions versus target 129. The old source
had 132 decoded/130 reachable and 8 skipped bytes. The strict linked comparator
still rejects unaccounted unreachable instructions; diagnostics preserve them
and confer no linked acceptance or exception to that rule.

The current render CPP SHA256 is
`c51921db3773dc926ec3c4cccf470d86677a67c419e0b7e8a34b4d2beae27ecf`.
The ordinary native font unit/profile remains selected. Its six other complete
bodies and all five configured linked bodies retain their previous complete
hashes/extents; only accent changes. The six accepted functions persist after
the two relevant units are rebuilt cold and compared in full.

## Actual-instruction lifetime checks

Fresh Unicorn runs use the complete actual target and source instructions,
with explicit GDI query/raster and byte-array allocation/release observers.
The fixture checks arguments, zero metrics, first/second metric differences,
ignored second status, array ownership, ordered pixel/owner writes, final pixels,
normal RET 8/ESP and callee-saved registers. The 948 complete cases retain the
original matrix of table/fallback, clipping, query failure, zero-byte results,
changed second metrics and real zero-height #DE behavior. Fault engines are
fresh; no allocation-failure or actual GDI implementation is substituted.

Another 112 prefixes vary originY/topY at INT32 limits. They execute the real
query and clipping instructions, then stop at the first actual new-array
entry or naturally return. No return from that allocation is fabricated,
and no out-of-range raster memory is accessed. These prefixes are not claimed
as full-RET coverage.

Two additional live snapshots are compared: EAX relative bearing, total and
six arithmetic flags immediately after the upper clipping CMP, and EDI coverage
immediately before the second GDI observer. All 1060 cases preserve ordinary
effects in every source stage; the snapshots discriminate the lifetimes:

| Full/prefix source stage | Normal effects agree | Both live snapshots agree |
| --- | ---: | ---: |
| Predecessor |1060 /1060|56 /1060|
| Relative bearing only |1060 /1060|720 /1060|
| Selected relative bearing + early coverage |1060 /1060|1060 /1060|

The expected execution digest is
`6576993851ac8830aab95024b2cae5c7f55b31e9b64bebc97677b75c3a02ae2e`;
input digest is
`c187bf12430c7eab89cc2f48c2c807d0c8ba58977a2e223c962f2b7e3467fb0c`.
The final run reads the fresh configured public native object's complete
accent body and checks that it equals the reviewed early-coverage control.
This is bounded actual-instruction evidence under the explicit observer/buffer
contracts. It is not real GDI, arbitrary alias/overflow execution, allocation
failure, EH, full parent behavior, original source identity or exact matching.

## Reproduction and remaining work

```bash
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-text-font-render --compare --json
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-text-font-color-linked --compare --json
```

The full accent is still nonexact at offset 6. The older bearing-and-coverage
comparisons and execution traces are under `build/font-accent-cil-20261022/`.
Next, recover the early top-Y load and the first-width spill before tuning
pixel-loop register allocation.
