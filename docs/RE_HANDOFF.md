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

`ResultList::populate` (`0x004478B0`) now names the two string deques by
what the target does with them: the base rows feed display textures, and
the derived deque holds copies with no observed selection or render reader.
Selection uses the opponent, difficulty, and signed card ID to start spell
practice. See [the Result row evidence](SEMANTIC_HISTORY.md#result-rows-pair-display-text-with-spell-practice-setup)
and `build/semantic/result-rows-*.log`.

The shared `CFileList` now names its browsing paths, directory flags, and
label trimming settings. See [the formatter and browser evidence](SEMANTIC_HISTORY.md#file-list-browsing-and-label-trimming-are-separate-policies)
and `build/semantic/file-list-{exact,eh}.log`.

The Replay menu's action and delete states are named, including the parent
row stack used on directory ascent. See [the Replay evidence](SEMANTIC_HISTORY.md#replay-separates-the-action-menu-from-file-and-delete-navigation)
and `build/semantic/replay-menu-*.log`.

The shared message-box response codes now distinguish cancel, acknowledge,
and the two confirmed choices. See [the response evidence](SEMANTIC_HISTORY.md#shared-message-responses-distinguish-cancellation-from-the-second-choice)
and `build/semantic/menu-message-{exact,eh}.log`. The Battle menu update's
shared handler selects a different unwind table than the probe's; both
the accepted callable/switch payload and the probe's emitted EH are unchanged.

The Battle pause menu now uses the actual battle result and replay-save
configuration fields. Its action and prompt states are named. See
[the pause-menu evidence](SEMANTIC_HISTORY.md#the-battle-pause-menu-publishes-the-battles-exit-result)
and `build/semantic/battle-menu-*exact.log`.

`save_recorded_replay` (`0x0043BAF0`) now names the shared helper called
by Pause, Continue and End. See [the save-path evidence](SEMANTIC_HISTORY.md#the-shared-pause-and-end-helper-saves-the-recording)
and `build/semantic/save-recorded-replay-{exact,eh}.log`.

`PlayerSlotRecord+0x98/+0xB4` now distinguish the persisted filename from
the shortened display name. See [the profile-name evidence](SEMANTIC_HISTORY.md#the-player-slot-keeps-a-filename-and-a-display-name)
and `build/semantic/profile-names-{exact,eh}.log`.

The slot's `name_texture`, `name_sprite` and `set_name_color` now describe
the same name rendering used by Profile, Select and the battle HUD. See
[the sprite lifetime evidence](SEMANTIC_HISTORY.md#the-player-slot-owns-the-name-texture-used-by-its-sprite)
and `build/semantic/profile-name-sprite-*.log`.

Next, trace the two saved filename slots in `GameConfig`, keeping their
pair/array union lifetime intact. More broadly, use
`scripts/repo-python scripts/report-semantic-debt.py` to
select a coherent family, then review weak names, old aliases and stale
signatures against the source and target. The
[completion audit](SEMANTIC_RECONSTRUCTION.md#milestone-audit) describes the
remaining repository-wide review.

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
