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

In the current 756-byte probe, all 54 unequal bytes are frame displacements
or the reservation/release. The texture binding and D3D submission now
match from `0x00409C60` through the final register restores. Grouping just
left and top as a coordinate pair gives the native 12-byte reservation,
but leaves 14 unequal scratch displacements: the aggregate uses both of
its fields where the target rounds through one word. This control stays
unselected. The real inlined texture binder, pinned RTM and `/Ob1` all
reproduce the existing 8-byte frame. The CSV link still emits an aligned
EBP prologue. See `build/ctile-render-work/sol248-{target,base}.asm` and
`sol249-pairs.txt`; the native extra word still has no observed access.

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
