# Animation render x87/EDI scheduling

Both shared AnimationObject render methods now match Japanese TH10.5 v1.06a:
`0x00435360` at **439/439 bytes** and `0x00435740` at **456/456 bytes**.
Bind each signed frame pivot to a const float reference. With the converted
float temporaries, VC8 emits the first `FILD DWORD PTR [ESP+8]` before
`PUSH EDI`, at `0x0043537C` and `0x00435769`. A plain float local puts the
save first and needs `[ESP+0xC]` instead. Those five bytes per function were
the only differences. The same change independently matches the [shared
Fighter renderer](FIGHTER_RENDER_2026_10_29.md).

```sh
scripts/repo-python scripts/build.py --unit gpt-web-animation-render-transforms --compare --json
```

The full comparison in
`build/fighter-render-work/pi-animation-pivot-reference-formal.json` replays
the direct call and global relocations, including the battle-scene renderer's
tail jump at `0x004358FE` to `CSpriteEx::finalize_render` (`0x00407AD0`).
The native CFG covers 117 and 119 reachable instructions respectively.
The roster vtable anchors in `config/roster-character-object-vtable-origin-anchors.toml`
and `config/roster-fighter-vtable-origin-anchors.toml` identify both shared
entries.

Changing pivot order instead reverses the signed-short loads. A long-lived
sprite reference changes receiver allocation; `fenv_access(on)` grows the
frame. Real-provider LTCG with the transform helpers in COFF keeps the
plain-float mismatch. Moving those helpers into CIL changes the call or
register boundaries instead. None of those changes is needed for the
selected COFF match.
