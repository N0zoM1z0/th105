# Shared Fighter render transform, JP1.06a

45E6E0 now has complete selected 570-byte C++ source. All fifteen roster primary
vtable slot 34 anchors independently identify the shared authored body; see
config/roster-fighter-vtable-origin-anchors.toml. Ownership is unchanged.

Native SHA256:
1f3cbc48a0cc641a0472d763622a87eeeb5e3a3a35c80e9659d7c5d4feffcca3.
Source SHA256:
da3c9faddd8a05f8c2d9a9d4723065608c163a0e7b60cb70a4c080532c4d127a.
Only five bytes differ at offsets 28..32. Target loads signed frame X to x87
before saving EDI; source saves EDI then loads the same value from its adjusted
stack displacement. All bytes from+33 through the complete RET agree. This is
not an exact function and contributes no exact-byte credit.

## Complete behavior and actual types

The method-facing view contains the real CEffectSprite at+4; its base CSpriteEx
is the receiver for all transforms. Signed frame offsets at frame 158+4/+6 are
converted to float. Transform order is reset, facing X scale, pivoted X/Y scale,
three-angle rotation, negative frame pivot translation, then world translation.
Every required float 32 rounding and signed facing conversion is retained.

Positive signed hitstop 186 in the actual state 32..95 hexadecimal gate adds
2-4*(hitstop%2) to world X. Branch-local translate calls naturally share their
native call suffix. No ternary/artificial precomputed world coordinate is used.
When own hitstop and peer `+0x48C` are both zero, append the sprite to the
real `FighterPhaseRenderState` at `+0x674` with blend 2. A nonpositive
countdown at `+0x670` pops twice. The 0x14-byte history owns the checked list,
period, divisor and color fields. The renderer now names the same history
methods as the verified 0x0045AD40 enqueue and 0x0045AC30 pop bodies. The final
step calls the battle-layout singleton at `0x006FBCC0` to transform the sprite.

After replacing the duplicate history declaration, the complete renderer
replays to the same 570 bytes, including all 12 REL32 and one DIR32 fields.
All six `cross-v106a-fighter-phase-render-state` entries still match.
Making just the actual `CSpriteEx::reset_transform` definition visible with
inlining off leaves those five differences unchanged; exposing the real
state gate instead changes its later call setup, not the opening save.
See `build/fighter-render-work/sol-fighter-real-owner-proof.json` and
`sol-fighter-real-owners.txt` in the same directory.

## Reproduce

scripts/repo-python scripts/build.py --unit exact-first-fighter-render --compare --json

Source: [`src/battle/FighterRender.cpp`](../src/battle/FighterRender.cpp).
