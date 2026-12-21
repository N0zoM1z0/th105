# TH105 reconstruction handoff

`semantic-readable` targets the pinned Japanese TH10.5 v1.06a
`resources/th105.exe`. Start with [AGENTS.md](../AGENTS.md), use the
[semantic index](SEMANTIC_INDEX.md) to find owners, and use
[semantic history](SEMANTIC_HISTORY.md) for the evidence behind accepted names.

## Resume from the checkout

```sh
git status -sb
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

`config/implemented.csv` records source presence; `config/matches.csv` records
exactness; `config/match-units.toml` specifies how to reproduce the comparisons.
A successful link, normalized native comparison or playtest is not exact credit.
The TH08 semantic-readability milestone remains open; exactness totals alone do
not measure it.

## Where to pick up

Story clear and roster availability are now named from the ending through
score storage, selection, Result, arcade, and card rewards.
See [clear bits and availability](SEMANTIC_HISTORY.md#score-data-separates-clear-badges-from-roster-availability)
and `build/semantic/story-score-*`. The [semantic index](SEMANTIC_INDEX.md)
links earlier roster and selection batches. The selection-to-battle run is in
`build/semantic/select-character-smoke/`.

Both PAT loaders now name block and alias entries. Fighter group words
follow their [command and clash consumers](SEMANTIC_HISTORY.md#pat-action-chains-keep-command-gates-and-clash-ranks-distinct).
Both loaders' owned EH regions matched in `build/semantic/pat-gates-*`.

The shared PAT render options now name the tint channels, scale axes,
and rotations. See [custom tint and transforms](SEMANTIC_HISTORY.md#pat-custom-frames-store-a-tint-and-three-rotations-not-three-extra-scales)
and `build/semantic/pat-frame-*`.

The focused Aya trial still swaps the x87 loads in action 817; the
existing exact root was restored. See [Aya's evidence](AYA_EVIDENCE.md).
Suika's [spell timers](SEMANTIC_HISTORY.md#suikas-spirit-drain-and-giant-form-run-on-separate-timers)
are now named and exact.

Udonge's [shroud, shot timer, and cone](SEMANTIC_HISTORY.md#udonges-waves-govern-two-independent-effects)
now have names across fighter and object paths. See
`build/semantic/udonge-waves-*`.

Yukari's stockpile and paired-orb skills now have separate state, with
typed X/Y reads in the object root. See
[shot credits and orb positions](SEMANTIC_HISTORY.md#yukaris-stockpile-and-paired-orbs-are-separate-skills)
and `build/semantic/yukari-gap-*`.

Yukari's story controller now names the ambush, edge barrage and finale
clocks alongside the recovery latch. See [story clocks](SEMANTIC_HISTORY.md#yukaris-story-controller-uses-independent-attack-clocks)
and `build/semantic/yukari-story-*`.

Yuyuko's [story hover](SEMANTIC_HISTORY.md#yuyuko-emits-spiral-waves-only-during-the-story-hover-barrage)
now names its wave cadence, count, and emitter separately from the aura.
See `build/semantic/yuyuko-spiral-*`.

The five CPU roots now use [typed button writes](SEMANTIC_HISTORY.md#cpu-policies-write-through-the-fighters-typed-buttons).
The scoped native comparison also includes Yukari's story and Yuyuko's
hover changes. See `build/semantic/cpu-typed-input-*`.

The [CPU input plan protocol](SEMANTIC_HISTORY.md#cpu-input-plans-are-not-fighter-action-ids)
now names the selector at `CharacterEx+0x766` and its resets. See
`build/semantic/cpu-plan-member-*` for the 37 direct consumers.

[Background presentation](SEMANTIC_HISTORY.md#background-fades-tile-resources-and-rgb-adjustments-are-separate)
now distinguishes fades, tile/detail ownership, draw offsets, and RGB
adjustments. The complete switch and EH comparisons are in
`build/semantic/background-fade-*`.

[Stage requests and weather color](SEMANTIC_HISTORY.md#stage-requests-carry-fade-deltas-weather-supplies-rgb-targets)
now name queued fade deltas and the RGB targets/adjustments. See
`build/semantic/background-weather-*`.

The [battle screen overlay](SEMANTIC_HISTORY.md#the-battle-overlay-samples-two-fighter-textures-on-a-screen-quad)
now names its texture slots, UV pairs and transparency. See
`build/semantic/battle-overlay-*`.

[Fighter spell backgrounds](SEMANTIC_HISTORY.md#fighters-own-spell-background-handles-and-a-signed-overlay-timer)
now name the resource deque, signed index, and timer. The scoped native
link also covers the stage/overlay changes. The original and rebuilt
spell replay traces are in `build/semantic/spell-overlay-smoke/`.

[Wave playback storage](SEMANTIC_HISTORY.md#loaded-sound-handles-are-separate-from-prepared-wave-buffers)
now distinguishes loaded handles from the two preallocated buffer arrays.
The focused receipts are in `build/semantic/wave-service-storage-*`.

[Scene BGM transitions](SEMANTIC_HISTORY.md#scene-bgm-fades-distinguish-milliseconds-from-target-gain)
now distinguish duration, delay, and target gain. The complete title
switch and EH comparisons are in `build/semantic/bgm-scene-*`.

The [scheduler timing loop](SEMANTIC_HISTORY.md#the-audio-scheduler-paces-registered-event-listeners)
now names the accumulated wait, correction, and listener events. The
scoped native relink also covers the wave and BGM changes; see
`build/semantic/audio-scheduler-*`.

The [application render handshake](SEMANTIC_HISTORY.md#the-graphics-wake-event-retries-a-pending-presentation)
now names pending presentation, the graphics wake event, and the
startup options. The current native build reached battle in
`build/semantic/application-present-smoke/`.

Next, trace the active, pending, and retired scene pointers through
`ApplicationSceneLifecycle.cpp` and the control/graphics workers.
Check ownership through enter, fade midpoint, and disposal before
renaming the scene fields. Use
`scripts/repo-python scripts/report-semantic-debt.py` to find other
high-debt owners and protocols. The
[completion audit](SEMANTIC_RECONSTRUCTION.md#milestone-audit) covers
the remaining repository-wide review.

## Boundaries to retain

- **Roster spawns:** Aya's action 811 word-slot call preserves action 817's
  x87 order. Reimu's eight owner spawn calls preserve action 869's schedule.
  See [Aya's evidence](AYA_EVIDENCE.md) and [Reimu's evidence](REIMU_EVIDENCE.md).
- **Texture results and PAT:** keep the explicit texture-result boundaries in
  the CSV parsers, deck constructor and scene timeline loader. The unfiltered
  value-return trial reverses the displacements at `0x0043458F`/`0x00434592`.
  The fighter PAT loader's `PatGroupDequeReadView` retains two checked reads;
  stock `back()` swaps the loads at `0x00461ED2`.
- **Collision and DirectInput:** the direct `AttackObject` geometry receiver
  swaps the SIB operands at `0x0045C7C3`. The checked gamepad vector subscript
  emits a separate call at `0x0040D990`; checked `begin()` adds a guard.
- **Unresolved behavior:** the base reset is the only confirmed writer of
  Komachi's story-card damage threshold; `Character+0x654` stays opaque.
  Weather ID 17 has a HUD group and boost consumer but no observed gameplay
  producer. The separate non-exact package opener at `0x0041BFA0` has a retained
  compiler context in [its evidence note](PACKAGE_FILE_ENTRY_2026_10_19.md).
- **TU boundaries:** consolidate incrementally. In particular, keep the BGM
  lifetime and allocation comparison contexts tied to their production owners.

## Verify only the affected scope

Use `scripts/repo-python scripts/semantic/replay_changed.py --list` to find
potential consumers. Narrow shared-header changes to real consumers and relevant
emitters. Include owned switch payloads, relocations and unwind regions. Use
`nice -n 12 scripts/repo-python scripts/verify-exact-units.py --units FILE --jobs 2`
for focused comparisons. Do not edit live build inputs or run a full cold
replay for an ordinary batch.

For native ownership or behavior changes, run the smallest affected build and
runtime check. The full production build command, if incremental objects aren't
available, is `nice -n 12 scripts/repo-python scripts/probe-game-link.py --jobs 1`.
To relink its objects relocatably and compare against the accepted baseline:

```sh
nice -n 12 scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable --jobs 1
scripts/repo-python scripts/semantic/compare_game_code.py \
  build/semantic/base.exe build/game-link/variants/reloc/th105-game.{exe,map}
scripts/repo-python scripts/audit-native-pi.py reloc
scripts/semantic/gate.sh
```

Use the new link map and check changed call targets when placement moves. Once
accepted, copy both the new EXE and map to `build/semantic/base.{exe,map}`.
Run `python3 scripts/ci.py` or the semantic gate before committing source or
ledger changes with the `gpt-6.2-sol:` prefix. Prose-only edits need a diff review,
not a replay.

## Local runtime and storage

The production launcher uses `build/game-link/application/th105-game.exe`:

```sh
scripts/repo-python scripts/run-game.py --data-dir build/game-link/local-data
```

Keep the local DATs and the game-specific Wine prefixes. Missing patch data
makes both builds fail on some Youmu actions. [Native runtime](NATIVE_RUNTIME.md)
records prior coverage; rerun just the path relevant to the current change.
See [local artifacts](ARTIFACTS.md) before cleaning. Smoke-stage executables and
trial binaries are expendable, but saves, maps paired with retained historical
traces, private worktrees, and analyzer projects are not.
