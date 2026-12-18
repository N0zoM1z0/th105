# UI tile renderer at `0x004099F0`

`CTile::render` is **756/756 exact** in `gpt-web-design-number-render`.
The accepted link keeps the integer number renderer and the angle lookups
in native COFF. See [the matching checkpoint](CTILE_REAL_OWNER_2026_11_02.md#exact-renderer-with-native-caller-and-angle-lookups)
for the rounding and frame changes that closed the standalone probe's gaps.

```sh
scripts/repo-python scripts/build.py --unit gpt-web-design-number-render --compare --json
```

## Observed target facts

Only the original Japanese TH10.5 v1.06a executable was inspected, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
`UiTileA4_render @ 0x004099F0` owns `[4099F0,409CE4)`, **756 bytes**,
body SHA-256 `c521a6318217f285e593bff562969f8b7b7ef4687b7e26884df446cb476416eb`.
A fresh recursive raw decode reaches all **246 instructions / 756 bytes**,
including **184 x87 instructions**, with one `RET 0x10` at `409CE1` and no
external direct jumps. The following bytes are INT3 alignment. The existing
authored-origin rule independently pins this body and its exact UI caller at
`454939` inside `ScenarioResultResource::render @ 454890`.

One direct Ghidra headless process reopened the existing private project,
attested the executable hash, image base, PE entry, external-entry marker,
x86 Windows analysis identity, entire mapped `.text`, and this callable's
bytes. It applied the four explicit arguments and saved the working signature.
A second sequential, read-only process independently checked the saved name,
756-byte extent, `__thiscall`, void return hypothesis, five parameters including
the implicit receiver, and 16-byte purge. Full mapped `.text` SHA-256 remains
`f5cb09ff0a54362356d8c4cce853cbcb14552499cce12cf7390d0868db9ebe97`.
Decompiler output is only a hypothesis; raw instructions establish the facts
below. Both runs used a 768 MiB Java heap limit and two active processors.
These observations came from Ghidra and pinned raw bytes. The legacy IDA
session then loaded a different executable (SHA-256 beginning `10350095`)
and was not used. Attest any new analyzer session separately.

The explicit stack arguments are **float x, float y, signed int column,
signed int row**. The first two are loaded by `FLD`; the latter by signed
`FILD`, with integer increments for the opposite UV edges. Receiver fields:

| Offset | Physical role established by access/dataflow |
| --- | --- |
| `04` | packed texture handle |
| `08..77` | four 0x1C vertices: x/y/z/rhw/color/u/v |
| `78/7C` | rectangle width/height |
| `80/84` | pivot x/y |
| `88/8C` | scale x/y |
| `90` | angle passed to the quantized orientation helpers |
| `94/98` | UV origin |
| `9C/A0` | UV step per column/row |

The renderer subtracts half a pixel after scaled-pivot displacement. It
materializes float left/top/right/bottom and UV edges, then shares those
rounded values across the four vertices. A nonzero or unordered angle takes
the rotation path: cosine call `409B32 -> 4063D0`, sine call
`409B44 -> 406360`, with each returned value stored as float. All four points
rotate about the original x/y arguments. Source keeps the target's observed
sum associations, including its final vertex's cosine-first y product.

Texture handle zero unconditionally invokes SetTexture(0, null); a matching
nonzero cached handle bypasses binding. A changed nonzero handle calls
`409C8F -> 417800`, dereferences the returned resource cell and binds it.
The manager is `702798`, its stage-zero cache is `7027FC = manager+64`, and
the texture-binding device pointer is at `7036C0`. The draw device is the
existing RenderModeManager member at `6FA220 = 6FA21C+4`. Calls at `409CC3`
and `409CDA` select FVF `0x144` and submit triangle strip type 5, two
primitives, four vertices at receiver+8, stride `0x1C`. COM slot offsets
`104/164/14C` agree with the existing SetTexture/SetFVF/DrawPrimitiveUP ABI.

## Source and strict comparison

[`src/ui/design/UiTileRender.cpp`](../src/ui/design/UiTileRender.cpp) implements the real
`CTile` from [`Tile.hpp`](../src/ui/design/Tile.hpp). Use the `(float, float, int, int)`
method, not the older unselected `UiTileA4` facade.

The former standalone strict-FP probe also emitted 756 bytes, but reserved
eight stack bytes instead of twelve and scheduled the final COM calls
differently. Normalizing ESP offsets in that probe localized the differences;
it was not the accepted comparison. Direct member rereads shortened the
body, and spelling the texture binder as an ordinary call left it outlined.
The linked unit above supersedes that probe.

## TH075 cross-check

TH075's math tables describe the same 3600-entry / tenth-degree / 900-phase family at
`41CAE0/41CB40/41CB70`. Its lookups convert to integer before integer abs;
TH105's float-phase helpers use floating abs before conversion. This supports
a shared engine-policy lead, not source identity, compiler-profile transfer,
or TH105 exactness. No TH075 files were modified.
