# Semantic follow-up

The audit of `ee5226605` found naming gaps outside the debt scanner and a weak
pass condition in the replay smoke check. This follow-up closes those items
without changing the exact function count.

## Source changes

- [FighterSharedUpdate.cpp](../src/battle/fighter/FighterSharedUpdate.cpp):
  the seal aura now uses the same `SpawnParamHeading`, `SpawnParamSpeed` and
  `SpawnParamVariant` indices as [object action 980](../src/characters/ObjectCommonParticleAction.cpp#L11).
  The draws and zero variant are unchanged. In
  [Marisa's entrance](../src/characters/marisa/MarisaActionState.cpp#L4244),
  `FighterStand` names the old `set_action(0)`; the alternate entrance still
  requests `FighterStoryIdle` (700). Cold replay passed both affected units,
  including Marisa's switch payload.
- [ApplicationStartupOptions](../src/platform/ApplicationStartupOptions.hpp)
  now has a `CSceneManager *`, a `CFade *` and an `initial_scene_id`, at the
  original offsets in the 40-byte value. In the pinned original, both required
  archive failures go to `0x00665A1E`: close the mutex and deallocate the two
  objects, with no separate destructor call. The typed deletes preserve that
  byte sequence. All 192 affected accepted units (382 functions), including
  `cross-v106a-winmain`, `cross-v106a-application-startup-options`, and
  `exact-first-application-bootstrap-linked`, cold-replayed exact. The native
  link passed with `build/game-link/application/link.rsp` after the wrapper's
  first link timed out.

The audit also rebuilt `exact-first-match-mode-preparation` after the stage
include fix: `0x0043B8F0` matched all 286 bytes.

## Replay coverage

The [smoke runner](../scripts/semantic/replay_smoke.py) requires 1,000 samples
per launch and at least 900 common frames with matching field names and complete
rows. It reports an inadequate capture as inconclusive. The
[frame comparator](../scripts/compare-battle-frames.py) still defaults to partial
comparison for ad hoc traces. Focused cases covered a valid partial trace, a
short trace, a mismatched header, a truncated row and a real value difference.
The tracer now calls `+0x178` `round_damage`, not `hits`.

Two loaded-machine runs of Reimu–Marisa disagreed on different isolated frames.
The local counter advances before simulation (`0x00472B20`); presentation
increments `g_battle_frames` at `0x0046B1C1`, after the fighter steps. The
[tracer](../scripts/trace-battle-frames.py) uses their offset within each phase to
reject a snapshot taken after the local counter advances but before presentation
completes it, even if the sampled fighter values appear stable.

With that check, the first fixture passed and the other four ran on the same
linked image. All 5,166 common frames (1,002–1,116 per fixture) and all 268,632
sampled values agreed. These counts cover the sampled windows, not whole
battles.

## Gameplay investigations

- **Weather 17: no producer in the recovered call paths.** The pinned PE has
  9 direct calls to the active setter (`0x00435CE0`), 16 to the forecast setter
  (`0x00434E40`), and 40 to the announcement setter (`0x00434E90`). The Practice
  menu and VS hotkeys select a fixed weather or clear it. The timer and weather
  card activate the forecast; the roster story commands only announce, except
  for Tenshi's explicit finale weather (15).
  [The RNG helper](../src/battle/collision/OutcomeRandom.cpp) at `0x004067D0`
  divides by `0xffffffff / limit`, not by taking a remainder. The forecast roll
  can yield 15 at `0xffffffff`; resolving Random can yield 14 at
  `0xfffffffc` through `0xffffffff`. Neither can yield 17. Keep its HUD and
  first-hit consumers; no observed call path supplies that ID.
- **Komachi's story-card threshold.** The direct-store scan found the zero of
  `Character+0x648` at `0x0046051C` and the clears of the arming byte `+0x752`
  at `0x004777A8`, `0x005E21E1` and `0x005E2298`. It found no nonzero writer
  to either field in ledger-bounded disassembly. The
  [earlier probe](SEMANTIC_HISTORY.md#komachi-checks-a-damage-threshold-before-the-stopped-frame-gate)
  injected a threshold to verify the consumer. In the pinned original's
  built-in Story Spell Practice, Reimu fought Komachi with front records 1
  and 5, covering both branches. Real hits produced `remaining = -3936` at
  3,936 damage and `remaining = -3804` at 3,804 damage, respectively. The
  threshold and arming byte stayed zero through the sampled spell phases and
  knockouts. A regular Reimu Easy route also reached Komachi: the opening
  health record (248) advanced to record 0, and both fields stayed zero through
  the declaration and subsequent hits. At fight frame 1,200, cumulative
  damage was 7,880 and the remainder was −7,880. The original was driven with
  normal inputs and the probe only read memory. The trace is local at
  `build/semantic-follow-up/original-story/trace.log`.
