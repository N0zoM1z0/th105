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

Tenshi's fighter-owned orbiter, terrain, and story state now has named
producers and consumers. The latest batch covers the pillar-rain tick,
rotating pillar slot, and finale landing signal.
See [pillar slots and landing signal](SEMANTIC_HISTORY.md#tenshis-pillar-rain-and-finale-use-separate-fighter-state)
and `build/semantic/tenshi-story-*`. Earlier Tenshi, Reimu, and Youmu
batches are linked from the [semantic index](SEMANTIC_INDEX.md).

Iku's reveal backdrop and tint, melee ward, and storm scheduler are
now named across their fighter and object paths. See
[reveal, ward, and storm state](SEMANTIC_HISTORY.md#ikus-reveal-melee-ward-and-story-storm-have-separate-clocks)
and `build/semantic/iku-state-*`.

The shared story-effect cues at `CharacterEx+0x78C/+0x78E` now use typed,
distinct phase-done and resume members. See [phase and resume cues](SEMANTIC_HISTORY.md#the-two-shared-story-effect-cues-are-independent)
and `build/semantic/story-cues-exact.log`.

Sakuya's object entry and update use typed owner accesses and ordinary
inherited calls. The fighter and object roots also share named
time-stop effect and knife actions. See
[typed Sakuya object roots](SEMANTIC_HISTORY.md#sakuyas-object-roots-use-the-actual-fighter-and-motion-members)
and `build/semantic/sakuya-typed-objects-exact.log`.

Komachi's action 412 now names the burst order, its ten-tick window,
and the two object paths that consume it. See
[burst order window](SEMANTIC_HISTORY.md#komachis-burst-command-applies-to-her-existing-objects)
and `build/semantic/komachi-burst-*`.

Patchouli's element-orb phases, linked-shot redirect, skill pushback, and
story timers are named and exact. See
[orb and pattern clocks](SEMANTIC_HISTORY.md#patchoulis-element-orbs-answer-different-skill-families)
and `build/semantic/patchouli-state-*`.

Stage selection now names the stage and BGM tables, panel alpha,
and scroll state. See [stage list, music, and scrolling](SEMANTIC_HISTORY.md#stage-selection-keeps-stage-ids-and-bgm-ids-separate)
and `build/semantic/select-stage-*`.

Character selection now owns typed cursor pairs and uses the actual
effect-bank virtuals. The focused native link and a VS COM selection-to-battle
smoke passed. See [cursor pairs and input routing](SEMANTIC_HISTORY.md#character-select-owns-cursor-pairs-and-routes-input-after-confirmation)
and `build/semantic/select-character-*`.

The story selector now distinguishes its route cursor, difficulty cursor,
stand preview and clear badge. See [route list and difficulty](SEMANTIC_HISTORY.md#story-selection-uses-a-vertical-route-list-and-a-horizontal-difficulty-cursor)
and `build/semantic/select-scenario-exact.log`.

Next, trace the persisted story-clear and availability bytes through
`src/config/ScoreStoryProgress.cpp`, the ending, and selection consumers. Use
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
