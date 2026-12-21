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

`GameConfig+0x00/+0x1c` now name the two saved profile filenames, and
`save_config` names the serializer at `0x00427390`. Both views of the VC8
union and the emitted cleanup are unchanged. See [the slot evidence](SEMANTIC_HISTORY.md#gameconfig-saves-the-two-selected-profile-filenames)
and `build/semantic/config-filenames-*`.

Config now names the persisted fullscreen selection and the menu's
setting rows, value cursor, and meters. See [the display evidence](SEMANTIC_HISTORY.md#config-separates-setting-rows-value-selection-and-live-fullscreen-mode)
and `build/semantic/config-display-{exact,eh}.log`.

Sakuya's signed time-stop counters at +0x7A4/+0x7A6 now distinguish the
continuous and alternating paths. The complete action envelope and shared
round initialization unit remain exact; see [the timer evidence](SEMANTIC_HISTORY.md#sakuya-has-continuous-and-alternating-time-stop-counters)
and `build/semantic/sakuya-time-stop-*`.

Alice's orbit phase, pending doll command and summon/release actions now
read together across the fighter, input policy, and objects. See
[the orbit doll evidence](SEMANTIC_HISTORY.md#alices-summoned-orbit-dolls-respond-to-two-distinct-commands)
and `build/semantic/alice-orbits-*`.

Alice's placed dolls now name their count, slot, positions and consumed
flags separately from orbiting dolls. See
[the placed-doll evidence](SEMANTIC_HISTORY.md#alices-placed-dolls-register-positions-for-a-chain-projectile)
and `build/semantic/alice-placed-*`.

Marisa's orbiters now name their summon lifetime, attack window, command
word and shared travel angle. See
[the orbiter evidence](SEMANTIC_HISTORY.md#marisas-orbiters-have-a-lifetime-an-attack-window-and-a-shared-angle)
and `build/semantic/marisa-orbit-*`.

Youmu's phantom now names its command, follow-target timer, and delayed
mimic state. See [the phantom evidence](SEMANTIC_HISTORY.md#youmus-phantom-receives-commands-and-copies-a-delayed-pose)
and `build/semantic/youmu-phantom-*`.

Next, name Youmu's separate pose at +0x7F0–+0x7FC by tracing what object
930's two sequences publish and read. Use
`scripts/repo-python scripts/report-semantic-debt.py` to find other
high-debt owners and protocols.
The [completion audit](SEMANTIC_RECONSTRUCTION.md#milestone-audit) covers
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
