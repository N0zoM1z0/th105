# Text rendering: restore the observed packed input read

> [!NOTE]
> **Status update (2026-12-31):** `TextFont_parse_text_markup` (`0x00411FA0`,
> 1,744 bytes) is exact in `exact-first-text-font-renderer`. The note below
> keeps the results and names of its own date.

## Complete renderer match at `0x00412670`

The renderer now matches all **326 bytes** in `exact-first-text-font-renderer`.
An eight-byte-aligned record holds the text length and outline buffer. The
two lead-byte ranges share the single-byte decode without executing the
upper-range test for `0x81..0x9F`. This restores the four native branch
destinations, the packed DWORD read and the truncated-pair guard.

The separate, unexported COFF parser provides the real call at `0x0041276A`:
height output in ECX, font in EDX, and cursor and width output on the stack.
Both the actual parser body and its call from the renderer are present;
there is no ABI stub. The build compares the closed renderer with all eight
REL32 fields and reproduces SHA-256
`5609c1c997c0d979f17f0c9e529e3df3d6d36c52456280dfc6dd04da877c3e36`.
The parser itself and its EH remain open.

```sh
scripts/repo-python scripts/build.py --unit exact-first-text-font-renderer --compare --json
```

The combined color link still supplies its four exact private leaves, using
its own renderer only as their caller witness. The four exact COFF render
helpers and both exact text-texture entries also replay unchanged, including
the native caller of the renderer at `0x00409883`.
See `build/font-markup-work/sol-turn28-exact-first-text-font-renderer-final.json`
and the adjacent `sol-turn28-*-final*.json` reports.

## Earlier: native extent in the linked renderer

Initializing the cursor before measuring the string lets VC8 share the
zero register with the intermediate-buffer initialization and both output
stores. The explicit zero/markup/glyph dispatch restores the native
326-byte extent and the address of the markup call at `0x0041276A`.
After replaying all eight REL32 fields, differences fall from 297 to 80
and the first 169 bytes `[0x00412670,0x00412719)` match. The packed DWORD
read and the truncated-pair check are still present.

The first difference is the branch at `0x00412719`, where the linked code
starts the compressed upper lead-byte test. An explicit single-byte-first
test eliminates the compression but moves the later dispatch again. The
remaining private markup call still passes the cursor in EDX instead of
the font. The closest linked candidate is
`1f8225d252b9879029ead54e5ad41e175070e4a007cd5284500a67d054d6c254`.
See `sol165-render-{cross,switch}.txt` and `sol166-linked-formal.json` in
`build/font-markup-work/`. Both parser candidates and their EH are
unchanged, and the accepted font and texture entries replay exact.

An unsigned single-byte-first test ending in `lead >= 0xff` restores the
35-byte decode span `[0x0041271E,0x00412741)` in a 324-byte control. The
remaining differences in the glyph block are the comparison orientation
and its target. After the glyph call, the linked private markup ABI uses
a pushed font and an EDX cursor, two bytes shorter than the native setup.
Naming the receiver, cursor or consumed length at that call is byte-neutral
(`sol197-lead-dispatch.txt`, `sol200-common-decoder.txt`). Keep the selected
326-byte body until that private entry is recovered.

Reordering the typed parser parameters can change which output pointer is
in ECX and the order of the stack arguments, but every tested order still
passes the text cursor in EDX. A real private member, a static member and
an outlined private member all reproduce the full original 326-byte
candidate. Changing the C++ declaration alone does not recover the native
EDX font. See `build/font-markup-work/sol342-parser-call-order.txt` and
`sol343-parser-method.txt`.

## One remaining renderer byte with the native argument order

A diagnostic export of the markup parser preserves its observed ABI:
ECX receives height, EDX receives the font, and cursor and width are on
the stack. Combine that call with the single-byte-first test and the
explicit `length < offset` guard before drawing a glyph. The linked
renderer then has the native 326-byte extent, its call at `0x0041276A`,
and one unequal byte after replaying all eight REL32 fields. The short
branch at `0x0041271C` lands at the `0xff` check instead of skipping to
`0x00412726`. The extra check cannot change the result for `0x81..0x9F`.

The strict-partition expression moves the call two bytes past its native
site; explicit dispatch labels also regress the decode. An unexported
namespace-scope definition still passes the cursor in EDX. A separate COFF
object with the real parser keeps the native argument locations without an
export, but reschedules the caller from its prologue and shortens it to
320 bytes. Keep the selected private parser and renderer.

`build/font-markup-work/sol493-renderer-decode-and-parser-call.txt` and
`sol494-coff-parser-provider.txt` record the trials. The one-byte candidate is
`SolFont491-params-hfcw+export-fastcall+leadtest-single-max+glyph-bound.bin`.

The current standalone `/Ob1` COFF renderer naturally passes EDX font,
ECX height and the two native stack arguments to its own parser. It emits
322 bytes and uses EBP for the text rather than as the aligned frame pointer.
This reproduces the argument assignment without an export but not the linked
caller's frame. See `build/font-markup-work/GptWeb_TextFontRender.compiled.txt`.

An eight-byte-aligned local holding the text length and outline buffer,
initialized after the cursor, gives `/Ob1` COFF the native `AND ESP,-8`,
12-byte frame and both stack homes. Holding the newly allocated pixels in
a branch-local pointer until after `memset` gives a 326-byte body with 98
differences. The first 50 bytes match, as do the complete markup call and
function exit. COFF still merges `new[]` and `memset` stack cleanup and
compresses the lead-byte tests. The same aligned record in CIL keeps the
wrong parser argument roles, so neither form replaces the selected source.
See `build/font-markup-work/sol-turn13-render-frame-ordered.txt` and
`sol-turn13-render-linked-frame.txt` in the same directory.

## Packed load correction

The selected `TextFontOwner194::render_text @ 412670` source now loads a
32-bit packed word on its multibyte path, then exchanges the low two bytes.
The preceding source read the lead byte and trail byte separately. Both gave
the same character on padded input, but the old read footprint did not match
the executable at a readable-page boundary. This is a source correction, not
new exact-match credit: the complete caller remains nonexact at entry.

All observations use original Japanese TH10.5 v1.06a, SHA256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
IDA preflight rejects the wrong open image and contributes no semantics.

## Target observations and selection

The complete 326-byte target contains a byte lead read at 412713. Its
81..9F/E0..FE multibyte path then executes `mov eax,[edi+ebx]` at 412726:
**four bytes are read from the current input address**, including bytes beyond
the two-byte character. `movzx ecx,ah; mov ch,al; mov eax,ecx` forms the
character code. The single-byte path still sign-extends AL. The new source
models this actual load and byte packing without an ABI facade, assembly,
copied instructions, padding or a comparison exception. The original nominal
C++ load type/expression remains unknown.

The new native source emits a DWORD read followed by the observed AH/AL packing
operations. It remains 324 bytes /116 instructions, canonical SHA256
`1daa6415e2c57413e20351792f7df526c42849c7c20536a1bcc8d4714a61f25d`,
versus target 326 /120, and still first differs at+0 on frame/register context.
The preceding selected caller was 323 /115, canonical 99116ccc. A private
two-byte packed-load control happens to be 326 bytes but emits a WORD read;
it fails the page-boundary observations below and is not selected. Target size
alone would have selected the wrong read behavior.

Public source SHA256 after selection is
`76e86737670ca41893c2b1940ae77e9f4254e863ae2424971a273634be3f66ca`.
Only this caller changes in the 12-function font-render unit. All other 11
complete canonical hashes/extents remain identical, including glyph 624/a1f0b4e5,
markup 1728/a3c2e09c and accepted surface 45/hex45/blend289. The byte-equal
checked-character33 still has origin review and no authored credit. No shared
header, public layout, compiler profile, relocation binding, accepted match
row or authored-byte total changes.

## New guarded input evidence

The input audit (since removed) executed the actual
target and canonical source caller instructions through first glyph/end entry
or an input read fault. It uses a flat font, null output pointers, a single
readable input page and checked begin/leaf ABI boundaries. The begin provider
returns through its observed RET 0 contract; glyph and GDI are not executed.
Hook failures are raised outside the emulator callback. Fresh fault engines
are collected after each execution.

There are 57 cases: representative boundaries in both multibyte ranges,
three trails, five single-byte leads, a truncated pair and empty input, at
aligned, unaligned and page-ending positions. Target fixture outcomes are
asserted so that an observer accidentally skipping decoding cannot yield a
vacuous pass.

| Source | Value/stop differences | Input-read trace differences |
| --- | ---: | ---: |
| Pre-correction selected 323-byte caller |13 /57|39 /57|
| Two-byte packed-load326-byte control |13 /57|39 /57|
| Selected DWORD-load324-byte caller |0 /57|0 /57|

For example, `81 40 00` occupies the last three readable bytes. Target observes
its one-byte lead read and a four-byte packed read, then encounters the unmapped
next page at 412726. The new source does the same at its DWORD instruction.
The old source instead reads the second byte and reaches glyph with 8140.
Target and selected source have 13 matching read-fault cases. These are actual
x86 instruction observations under Unicorn, not a Windows exception/unwinding
or whole-game execution claim.

## Full caller replay and retained providers

A separate fresh replay runs 13,100 complete caller cases per side: all 256
leads with five trails, flat/outlined modes, optional/aliased output dimensions,
and explicit post-end destination changes, plus mixed/tag/empty/truncated
strings. All outputs, ordered observer events, font/surface bytes and normal
ABI restoration agree. Each side executes the actual 289-byte blend 6,550 times.
All normal inputs in this replay are padded; the guarded read evidence is the
separate 57-case audit, not an extrapolation from final output equality.

Begin/end/glyph/markup/CRT remain explicit observers in the caller replay.
The current private markup contract is used on both sides. The missing-close
observer returns the remaining strlen, matching the independently observed
parent branch; actual markup, real GDI, allocation failure, EH and arbitrary
aliasing are not qualified by this caller replay. Previous 160/280/13,100-case
receipts retain their own source epochs.

The fresh public build reproduces the tested candidate's complete 12 canonical
bodies, including the new caller hash above. Its three previously accepted
leaves persist. The source/runtime bridge therefore uses full emitted-body
equality, not source resemblance or a selected instruction window.

## Reproduction and retained evidence

```bash
taskset -c 0 nice -n 10 python3 scripts/build.py \
  --unit gpt-web-text-font-render --compare --json
# Expected mixed comparison: caller324/+0, glyph624/+89, markup1728/+16.
```

The frozen pre-correction COFF is `pre-packed-render.obj`; running the same input
audit on it exits 1 with 13 value/stop and 39 read differences. All
compilation/execution is serial at CPU 0/nice10. Only the affected font unit is
rebuilt; no aggregate cold replay is claimed.

The associated [markup stack/context audit](FONT_MARKUP_STACK_HOMES_2026_10_22.md)
retains the 8-byte frame question. The input correction does not make glyph,
markup or the full caller exact, or establish an original TU/compiler profile.
