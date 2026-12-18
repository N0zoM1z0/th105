# Scenario rendering, JP1.06a

`CScenarioData::render @0x00457F90` is canonically exact at 930/930 bytes in
`exact-first-scenario-render`, accepted in commit `d33c8651`. Source is
`src/battle/scenario/ScenarioRender.cpp`; the former 33-byte residual is resolved.
The native callable SHA-256 is
`4a83363d0de8a6689f8e0e5200af816aec5118290412f001c64a9186aca3a848`.

## Ownership and flow

Vtable cell `0x006C299C` identifies this member. Its complete body ends at
`0x00458331` with RET0. It uses the shared `CScenarioData`, `ScenarioTextEntryDC`,
render-entry, sprite and result types.

After selecting blend mode 1, lists `338` and `344` render sprites at `(0,0)`.
Two checked map passes render nonzero-resource text entries, first with flag
`0D7 == 0`, then with `0D7 != 0`. Both call `render_dynamic @0x00454DA0`.
System effects render through the actual member pointer and virtual thunk
`0x00454F40`; blend mode 1 is restored afterward.

With nonzero `field_324`, a nonzero `field_328` draws the colored rectangle
`(8,392,632,float(double(field_324)*2+392))`. If `state_50d` is set, list `350`
uses scale `(1,float(double(field_324)/40))` and position `(0,394)`. With zero
color and `state_50d` set, its scale is `(1,1)` and position `(0,392)`.
Every path finishes with the result renderer on member `390`.

## What made it exact

Acquire the checked sprite pointer before evaluating window scale, preserving
the target's access order. One default-constructed map iterator is then assigned
`begin()` and reused across both passes. That real iterator lifetime resolves
the remaining receiver/map/end allocation and stack-word ordering differences.
Two separate loop-local iterators had left the complete body nonexact.

This is a useful lifetime example for the
[command interpreter](SCENARIO_COMMAND_UPDATE_2026_10_25.md), whose seven native
scans also reuse a physical slot. Its own full comparison still fails; the
render result does not establish the interpreter's original source lifetimes.

```bash
scripts/repo-python scripts/build.py --unit exact-first-scenario-render --compare --json
```
