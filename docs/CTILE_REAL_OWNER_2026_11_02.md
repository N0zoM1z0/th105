# Actual CTile owner and inherited interface

## Scope and native identity

`src/ui/Tile.hpp` declares the actual global CTile, directly derived from the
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
Native 12/source8 frame and COM scheduling remain unresolved. The renderer is
now reproducible in `exact-first-ctile-render`, not newly source-present or
exact. A preliminary private build accidentally selected default FP and
emitted 728 for both forms; it was not used as the strict-FP proof. Corrected
before/after provenance explicitly records the strict profile.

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
`SolTile402-scalar-constused-ltbu.{cpp,obj,bin}`, and the two stack traces
`sol400-{base,scalar-constused-ltbu}.txt`. The native instructions address only the two upper local words: the first
is shared by the early round trips and cosine, the second holds sine. The
lowest of the three reserved words is never addressed. Reusing the actual
column and row arguments for their increments is byte-neutral; adding a
used cell index to the sample record grows the frame to 16 bytes and
reschedules UV evaluation (`sol498-tile-sample-cell.txt`).

A `/fp:strict` LTCG build in the real `DesignNumberRender` context preserves
all four exact number-render entries but emits a 754-byte tile with an
aligned EBP frame. The scalar-rounding trial in the same context also has
that frame and extent. Keep the six-difference COFF shape; switching this
unit to the linked profile alone does not recover the unaddressed word.
See `build/ctile-render-work/sol499-strict{,-scalar}-compare.json`.

## Verification and accounting

- Fresh formal wrapper 37/copy164/Growmap341 comparisons pass.
- Full page 1155/1106 and render 756/756 comparisons remain explicit mismatches.
- `audit-ctile-real-owner.py`: full RTTI247, table 16, weak fallback/scalar31,
  copy 164, wrapper 37 and actual native/source copy ownership pass.
- Existing unchanged generic implicit-lifetime gate freshly validates 17 roots,
  1434 bytes; source pins now point to the actual owner/Tile/base/color headers.
- Existing unchanged Growmap gate freshly validates 341, with actual CTile
  decorated symbols. Thresholds, matching rules and origin policy unchanged.
- Five table tests reject extra slots, wrong roles, hidden addends and each
  of 16 one-byte native-slot mutations.
- No matches.csv or function-origins.csv changes. Exact 1429/443911,
  source 1636/authored1655/mapped1823/review300/excluded2072 stay. Units 812.

Native work serial CPU 0/nice10, original pinned target, no IDA semantics or push.
