# Semantic follow-up

The audit at `ee5226605` found a few naming gaps outside the debt scanner and
one weakness in the replay smoke check. These are follow-ups to the completed
readability pass, not new gaps in implemented function coverage. Work in the
order below; keep gameplay investigations separate from source renames.

## 1. Name the remaining shared action inputs

- [FighterSharedUpdate.cpp](../src/battle/fighter/FighterSharedUpdate.cpp#L97):
  the seal aura passes `parameters[0..2]` to object action 980.
  [The receiver](../src/characters/ObjectCommonParticleAction.cpp#L11) uses
  `SpawnParamHeading`, `SpawnParamSpeed` and `SpawnParamVariant` for those
  words. Use the same names at the producer without changing the random draws
  or the zero variant. Compare `gpt-web-fighter-shared-update-40` (`0x00476D10`).
- [MarisaActionState.cpp](../src/characters/marisa/MarisaActionState.cpp#L4244):
  `FighterStoryEntrance` ends with `set_action(0)`. Spell it `FighterStand`.
  The adjacent alternate entrance uses `FighterStoryIdle` (700), a different
  action. Compare `exact-first-marisa-action-state` (`0x004A3710`), including
  the switch data.

## 2. Type the startup options

[WinMain](../src/platform/WinMain.cpp#L54) puts a `CSceneManager` and a `CFade`
into two `void *` fields; [bootstrap](../src/platform/ApplicationBootstrap.cpp#L75)
casts them back and uses `initial_state` as the first scene ID. Try concrete
pointer types and role names in `ApplicationStartupOptions`, and rename
`initial_state` to `initial_scene_id`. In the pinned original, both required
archive failures go to the cleanup at `0x00665A1E`; it closes the mutex and calls
the same deallocator for each pointer, with no separate destructor call.
Preserve that path and the 40-byte options layout. Compare
`cross-v106a-winmain`, `cross-v106a-application-startup-options`, and the
bootstrap consumers selected by `replay_changed.py --list` (including
`exact-first-application-bootstrap-linked`), then relink the game. Keep only
changes that remain exact.

## 3. Check replay coverage before calling the smoke green

[The frame comparator](../scripts/compare-battle-frames.py) intentionally
compares shared samples, but it ignores the run's field names. A two-frame
reference and a one-frame run with a different field name and one equal value
exit 0. [The smoke runner](../scripts/semantic/replay_smoke.py#L109) also sends
short logs to it after a timeout or early tracer exit. At the smoke call site,
require matching field names and enough shared samples for the selected
fixture; report truncation or insufficient coverage as inconclusive, not as a
pass. Keep partial comparison for ad hoc diagnostics. In the
[tracer](../scripts/trace-battle-frames.py#L34), rename `hits` at `+0x178` to
`round_damage`; the value is accumulated damage, not a hit count.

Check a valid partial comparison and a short or mismatched trace, then try
one recorded battle with the stricter smoke check. If it passes, run the other
four silent fixtures on the same build. The five fixtures have not been
replayed since the second naming census.

## Gameplay questions

- **Weather 17.** A scan of direct references in the pinned PE found writes
  to `g_weather`, `g_weather_forecast` and `g_announced_weather` in
  `0x00435CE0`, `0x00434E40` and `0x00434E90`, but no write of a literal 17.
  Follow the arguments to these generic setters. Normal forecast and Practice
  choices do not establish a route to 17; do not conclude that it is unreachable.
- **Komachi's story-card threshold.** The only confirmed write to
  `Character+0x648` is zero at reset. The
  [existing probe](SEMANTIC_HISTORY.md#komachi-checks-a-damage-threshold-before-the-stopped-frame-gate)
  injected a threshold to verify the consumer. A bounded trace of an unmodified
  original story encounter should look for a non-reset write and the arming of
  the work flag before `0x005E20E0` reads them.

The audit verified the target hash, tracking and basic CI. It also rebuilt
`exact-first-match-mode-preparation` after the stage-include fix: `0x0043B8F0`
matched all 286 bytes. No full exact replay or new gameplay run was performed.
