# Actual CTile owner and inherited interface

## Exact renderer with native caller and angle lookups

`gpt-web-design-number-render` matches all 756 bytes of `CTile::render`
(`0x004099F0`), replaying three calls and nine absolute fields. Named scalar
rounds for the corner coordinates and left U share the native x87 scratch
slot. Keep the real `CNumber::render` caller and the angle lookups in COFF:
the caller retains ECX, while the angle lookups no longer propagate their
64-byte alignment into the tile frame. Together those boundaries give the
native 12-byte frame without an extra local or a changed signature.

The same link preserves all four design-number bodies. Its native inputs
also match the 312-byte integer caller and all four angle helpers, including
quantized sine and cosine at 100 and 94 bytes. A separate two-caller link
also matches the 57-byte `CFileList::render_item`; it passes the checked
deque result in ECX. The accepted FileList unit is unchanged. The shared
CSV/FileLoading replay retains 22 exact functions and its three known
nonexact roots.

```sh
scripts/repo-python scripts/build.py --unit gpt-web-design-number-render --compare --json
```

Local evidence under `build/ctile-render-work/`: `sol-two-callers-selected-formal.json`,
`sol-tile-native-{number,angle}-*.json` and
`SolTileTwoCallers-merged-nativenumber-cofffile-singleindex-anglepragma-public-defaultfp-ancestors.two-caller.json`.
The history below records the controls that separated rounding, alignment
and calling convention.

## Scope and native identity

`src/ui/design/Tile.hpp` declares the actual global CTile, directly derived from the
existing CSpriteBase and IColor, with nine float fields at 80..A0 and sizeA4.
Native vtable 6C0718 has exactly four inherited slots: scalar 40AE80,
set_color40AC50, vertex_colors40AC70 and multiply_color40AC90. The word at
6C0728 belongs to the following COL, not a fifth tile virtual method.
Texture setters and render are nonvirtual. The seven-argument setter uses
signed x/y/width/height/pivots, already independently established by the
canonical 266-byte implementation; its ABI is unchanged here.

The complete source-emitted RTTI graph matches 247 unique native bytes,
including CTile, CSpriteBase and IColor. The emitted deleting weak external
resolves to the actual 31-byte scalar body, also canonical. These supporting
regions do not earn authored bytes.

## Source consolidation

- FileListFinalize now constructs a real CTile and uses its normal implicit
  copy through the existing deque operation. It no longer declares a local
  FileListRenderTile surrogate.
- UiTileTexture now implements actual CTile::set_texture directly, forwarding
  two zero pivots. Whole 37 bytes at 4098B0 remain exact.
- UiTileRender now implements actual CTile::render over the inherited vertex
  array; physical/raw vptr render view removed. No frame/register forcing.
- The old CTileCopyLifetime.cpp artificial copy-only probe is removed. Existing
  `gpt-web-ctile-copy-lifetime` now compiles the real FileListFinalize owner,
  ordinary /O2 and GS enabled, selecting its implicit 164-byte copy 4396A0.
- Legacy CNumberTileA4, UiTileA4 and FileListTile views elsewhere remain. This
  scope does not claim those owners are unified or their TU partition recovered.
- Existing shared EffectSprite/IColor headers are unchanged; no wide include
  closure invalidation. Only the three owner sources and new Tile header change.

The private actual-owner comparison preserved exact wrapper 37, copy 164 and
Growmap341. The ordinary complete page root stays 1155/native1106. Native copy
call 43A914 and one real source call select the same canonical implicit body.
Full page remote EH equality is not claimed.

The strict-FP render source is 756 bytes both before and after, byte-identical
SHA256 `d07d00e4dd3183071fce35c2fd4567568b1edf70a5629763248c5caeac38a3cf`.
Target SHA256 remains
`c521a6318217f285e593bff562969f8b7b7ef4687b7e26884df446cb476416eb`.
At the owner-consolidation checkpoint the target reserved 12 bytes and the
source reserved eight; COM scheduling also differed. The former standalone
`exact-first-ctile-render` unit covered the strict-FP comparison. A preliminary default-FP build emitted
728 bytes for both forms and was not used as evidence. The selected source
has since recovered the frame and COM schedule, as described below.

## Shared rounding samples

Reusing the two corner samples for cosine and sine recovers the native
12-byte frame and the rotation spills. Once a sample has been published
in a vertex, read it back from that vertex and reuse the sample for the
next edge or UV. Using this path for bottom and left U leaves **six unequal
bytes in 756**, down from 54. The three remaining store/reload pairs round
top, right and top V through `ESP+0x10`, `+0x08` and `+0x08`, respectively;
the target rounds all three through `+0x0C`. The entire suffix from
`0x00409AC6` matches, including the rotation and D3D submission.

The complete COFF replay checks all 246 instructions, 3 REL32 and 9 DIR32
fields. The four exact number-render functions and 17 accepted CSV peers
still match. The Design and bitmap loader payloads are unchanged. See
`build/ctile-render-work/sol298-{ctile,ctile-bytes,number,csv-peers}.json`.
Grouping left and top without sharing the rotation samples left 14 unequal
bytes. Reusing the same sample for top as well changes the x87 schedule:
VC8 drops the live left value before evaluating top. Keep the current
shape while examining that lifetime. See `sol297-rotation-state.txt`.

Keeping a separate `const float left` while reusing the first sample for
top recovers the top store/reload but moves the left pair to `ESP+0x08`.
The two diffs move rather than disappear; right and top V are unchanged.
Adding the real angle helpers before or after the renderer and explicitly
enabling `fenv_access` both leave the selected payload unchanged. See
`sol299-sample-lifetimes.txt` and `sol300-{angle,fenv}.txt`.

## Scalar rounding isolates the frame size

Keeping the corner and UV samples in independent scalar locals, and using the
pair only for cosine and sine, makes VC8 reuse one slot for all six early
round trips. The 756-byte trial has the same 246 instruction boundaries as
native. Its only differences are the 8-byte instead of 12-byte frame at entry
and exit, and 52 ESP displacements that are all exactly four bytes lower.
The selected six-difference build remains unchanged.

The read-only SP1 stack-packing trace groups all six scalars with `_samples`
at `-8`; the selected source instead assigns `_right` and `_v_top` to a separate
`-12` home. Grouping rotation state into a 12-byte record adds a separate
scalar color and grows the frame to 16 bytes. RTM and SP1 `/Z7` leave the
8-byte trial unchanged. See `build/ctile-render-work/sol402-rounding-locals.txt`,
`SolTile402-scalar-constused-ltbu.{cpp,bin}`, and the two stack traces
`sol400-{base,scalar-constused-ltbu}.txt`. The native instructions address
only the two upper local words: the first is shared by the early round
trips and cosine, and the second holds sine. The lowest of the three
reserved words is never addressed. Reusing the actual column and row
arguments for their increments is byte-neutral; adding a used cell index
to the sample record grows the frame to 16 bytes and reschedules UV
evaluation (`sol498-tile-sample-cell.txt`).

With the six early rounds expressed as scalars, moving the cosine/sine pair
inside the rotation branch, constructing it directly, or using two separate
locals gives the same eight-byte frame. A record that also carries the actual
phase into either trig call instead reserves 16 bytes and spills the phase
before copying it to the outgoing argument. Using the third member for the
texture handle or final U value also reserves 16 bytes, without changing the
instruction sequence apart from stack displacements. These controls rule out
trig-pair scope as the source of the missing word; keep the existing register
and rotation sequence while investigating coalescing across the early rounds.
See `sol-next-phase-samples.txt` and `sol-next-tile-pack.txt` under
`build/ctile-render-work/`.

A `/fp:strict` LTCG build in the real `DesignNumberRender` context preserves
all four exact number-render entries but emits a 754-byte tile with an
aligned EBP frame. The scalar-rounding trial in the same context also has
that frame and extent. Splitting cosine and sine into separate locals
also keeps the aligned frame. Enabling `fenv_access` under `/fp:precise`,
with or without `/arch:IA32`, does not restore the native frame either.
Keep the six-difference COFF shape. See
`SolTile499-strict{,-scalar}-compare.json` and
`sol-turn40-cil-tile-context.txt` in `build/ctile-render-work/`.

A pair of real cell indices for the next UV edges also recovers the 12-byte
frame. Its initializer spills the incremented column and row before the
geometry writes; the target keeps them in EAX and ECX until UV evaluation.
Moving that initialization later returns to the eight-byte frame. Three-field
geometry records can reserve 12 bytes, but they move the early round-trip
slots and both trig spills. None beats the six-difference candidate. See
`build/ctile-render-work/sol-turn10-{geometry-records,cell-registers,geometry-triplets}.txt`.

## Private LTCG separates the frame from the receiver register

In the `DesignNumberRender` link, omit the forced export of `CTile::render`
and build the independent scalar rounding version with VC8 `/fp:strict`.
The private body now has the native 12-byte frame and all six early round
trips use the same slot. After replaying 3 REL32 and 9 DIR32 fields, only
`0x004099F9` differs in 756 bytes: VC8 emits `mov esi,eax` for the private
receiver, but the target emits `mov esi,ecx`.

The native `CNumber::render` passes `this` in ECX at all three tile calls
(`0x00414F89`, `0x00414FE9`, `0x0041503E`). The CIL integer caller changes
those calls and no longer matches its own body. Linking the same integer
source as ordinary COFF instead recovers all 312 caller bytes, but the tile
is then called through its public ABI and uses the 754-byte aligned EBP
frame again. The private one-byte result is a diagnostic, not a replacement
for the selected COFF unit. See
`build/ctile-render-work/SolTilePrivate-strict-scalar.private-readback.json`
and `SolTileNativeCaller-strict-coff-number.private-readback.json`.

## Separate the angle lookups from tile LTCG

`CFileList::render_item` passes the checked deque result in ECX at
`0x00439A51`. With that real caller in ordinary COFF, all 57 caller bytes
and both calls match in the strict-FP link. Keeping the quantized angle
lookups in CIL gives the tile a 754-byte aligned EBP frame, just as with the
integer number caller. Moving either quantized lookup to COFF removes the
aligned frame without changing the caller. Moving both to COFF reproduces
the standalone result: scalar rounding uses an eight-byte frame and differs
at 54 bytes; the selected sample reuse gives the 12-byte frame and six
unequal bytes. Each tile comparison covers the full body, three REL32 and
nine absolute references. Moving the texture lookup alone does not remove
the alignment. The next issue remains coalescing the three round-trip slots
without losing the extra frame word, not making the caller private.
See `build/ctile-render-work/sol-tile-angle-boundary.txt` and
`SolTileFileList-nativecaller-{scalar,selected}-angle.readback.json`.

## Owner-consolidation checks

The wrapper (37 bytes), implicit copy (164) and SDK Growmap (341) matched
with the real owner. `audit-ctile-real-owner.py` also checked the 247-byte RTTI
closure, 16-byte table and 31-byte deleting fallback. The page and renderer
remained nonexact. See [generated progress](PROGRESS.md) for current totals.
