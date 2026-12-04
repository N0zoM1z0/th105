# CBitmapData BMP loader: exact match

`CBitmapData::load_bitmap` at `0x00419FF0` matches **2,230 callable bytes,
2,277 switch-payload bytes, and 88 cleanup/EH bytes** in the original Japanese
TH10.5 v1.06a. The target executable has SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.

```sh
scripts/repo-python scripts/build.py --unit exact-first-cbitmap-bmp --compare --json
```

The comparison recipe uses `src/assets/CBitmapDataLinked.cpp`, a narrow VC8
SP1 LTCG input containing the actual reader and bitmap sources. Its receipt
is `build/bmp-work/sol48-formal.json`. All five accepted COFF siblings and
sixteen accepted CSV linked peers still replay exactly (`sol48-coff-siblings.json`
and `sol48-csv-accepted.json`).

## What closed the match

Explicit four-entry groups in the 32-bit palette conversion recover the
native red and blue delta spills. With the scalar B/G/R reference loop,
VC8's own unrolling kept red in EDX for the third entry and spilled blue;
the target does the reverse. The read-only C2 trace shows six address delta
candidates, each with benefit 86. Local channel references alone recover the
fourth entry but leave the first three candidates in the same order. The
full four-entry body gives the native mapping in both groups. Inlining a
packing helper instead changes the induction loop (`Sol48-bmp-fourcall-ref+black-bgr`).

The explicit groups also make the ordinary indexed black test compile in
native channel-load order. Keeping the previous pixel pointer gives seven
mismatches there even with the palette loop exact. Source and destination
palette-entry references retain the native SIB at `0x0041A4E4`. These
changes preserve the bytewise black test and the zero-alpha write for the
first packed palette entry.

The visible reader lifetime lets LTCG inline the ordinary cleanup without
reloading the receiver after virtual calls. Preserving the public
`FileReaderOwner` destructor retains its ECX entry in the separate unwind
funclet. A wider CSV link supplies an exact `open` but gives the bitmap
root a `0x438` frame; the narrow link produces the native `0x430` frame. Its
`open` is the real provider but is not itself selected for exact comparison
here. The original translation-unit boundary is unknown.

## Complete byte ownership

The callable ends at `0x0041A8A6` (exclusive); `ret 4` starts at `0x0041A8A3`.
Ten direct calls and four absolute code fields are replayed. The linked PE
must carry HIGHLOW relocations for both dispatch operands and all five
jump words. The two bytes of alignment and 25 index bytes are compared
unaltered. The jump table at `0x0041A8A8` reaches `0x0041A42B`, `0x0041A493`,
`0x0041A60C`, `0x0041A77C` and `0x0041A84B`.

The closed CFG reaches 666 of 672 decoded instructions. Five unreachable
alignment runs total 21 bytes; they are compared but excluded from the
**2,209 authored bytes**. The entire compact payload has SHA-256
`202e6627e36cbac6554aa366b53570c913e099afdedf82ec39c6bd8bd2886c25`.

| EH region | Native address | Compared bytes |
| --- | --- | ---: |
| Cleanup funclet | `0x006BDC30` | 11 |
| GS/EH handler | `0x006BDC3B` | 33 |
| Unwind map | `0x006E42AC` | 8 |
| FuncInfo | `0x006E42B4` | 36 |

The sole action is `lea ecx, [ebp-0x428]` followed by a tail jump to the
15-byte reader destructor at `0x0040CF20`. The handler checks the cookie
and dispatches through `___CxxFrameHandler3`. The unwind map has one state
with parent `-1`; the normal exit inlines cleanup.

## Allocator interface

All seven array allocations call `0x00665B8A`, a five-byte entry forwarding
to scalar allocation at `0x00689DCB`. Including `<new>` gives the real x86
array allocation relocation `??_U@YAPAXI@Z` instead of a scalar name. The
pinned VC8 `libcpmt.lib` member `newaop.obj` corroborates that forwarding
body. The independently matched reader opener uses the scalar allocator.
See the [initial boundary audit](CBITMAP_BMP_2026_10_19.md) for earlier
standalone COFF and reader-lifetime controls.
