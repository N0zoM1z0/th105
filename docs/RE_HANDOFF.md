# TH105 reconstruction handoff

The `semantic-readable` branch targets only the pinned Japanese TH10.5
v1.06a `resources/th105.exe`. Start with [AGENTS.md](../AGENTS.md), then
[the semantic index](SEMANTIC_INDEX.md) for current owners and
[semantic reconstruction](SEMANTIC_RECONSTRUCTION.md) for the workflow.
[Semantic history](SEMANTIC_HISTORY.md) records completed batches; it is
not a list of remaining work.

## Resume from the current checkout

```sh
git status -sb
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

`config/matches.csv` is the exactness ledger, `config/implemented.csv`
records source presence, and `config/match-units.toml` tells you how to
rebuild the comparisons. A native link or playtest is not exact credit.
`CProfileDeckEdit::show_record` (`0x00448B40`) now uses the same shared
profile font as the constructor. The old partial Aya object scaffold is
retired; both production and the exact unit use
`src/characters/aya/AyaObjectActionState.cpp` at `0x0061A290`.

## Where to pick up

The deck editor now names its filter pages, card-image dimensions and
card-name atlas. The old spell texture scaffold is retired; the three SDK
string witnesses rebuild from `src/library/Vc8CStringCompareOrigin.cpp`.
Match-end rewards now name the CSV tier and the shared number of draws.
`ScoreData::grant_card_reward` (`0x0042E990`) increments the stock before
formatting the reward name. Reimu's eight fighter range calls now use
`AnimationObjectBase` directly, and obsolete battle-object-manager and
Yukari/Yuyuko bindings are gone. The text renderer names the ruby state and
uses `TextFontOwner194` directly. `CScenarioData` now owns the same
`TextFontConfig128` at `+0x1FC` and passes it directly to its dialogue font at
`+0x68`. The dialogue window ramp, markup pages, speaker key and texture
layers are now named across update and render. The ending's `StaffRoll`
request and timeline `Notify` now expose how the script waits and resumes.
The scenario actor map now distinguishes portrait placement and focus from
pending fighter commands. Next, trace the separate `Background`, `Cg`, and
result resource layers before naming their remaining state.

Keep these exact boundaries unless new evidence changes the source shape:

- **Spawn calls:** Aya action 811's word-slot call preserves action 817's x87
  order. Reimu's eight owner spawn calls preserve the action 869 schedule.
  The specific operands and tried forms are in [Aya's evidence](AYA_EVIDENCE.md)
  and [Reimu's evidence](REIMU_EVIDENCE.md).
- **Texture results and PAT deque:** the spell CSV parsers, deck constructor
  and scene timeline loader still have explicit texture-result boundaries.
  The filtered parser passes the loader's result address to the real deque.
  The unfiltered value-return trial reverses the two `back()` displacement
  bytes at `0x0043458F` and `0x00434592`. Fighter PAT's two checked reads after
  append still need `PatGroupDequeReadView`; stock VC8 `back()` swaps the loads
  at `0x00461ED2`. Don't repeat the same trials without a new hypothesis.
- **Collision:** the geometry uses real frame, bounds and shape types. A real
  `AttackObject` receiver still swaps the SIB operands at `0x0045C7C3`.
- **Other open work:** weather ID 17 has a HUD group and first-hit boost gate
  but no observed gameplay producer. TU consolidation should be incremental;
  some split files preserve real COFF/CIL boundaries. In particular, keep the
  BGM lifetime and allocation comparison contexts sharing production owners.
  The [package opener note](PACKAGE_FILE_ENTRY_2026_10_19.md) records the
  separate non-exact function at `0x0041BFA0` and its retained context.

## Verify a batch

Use `scripts/repo-python scripts/semantic/replay_changed.py --list` to see
potential consumers. Replay the affected accepted units with at most two
workers (`verify-exact-units.py --units FILE --jobs 2`). If an enum or declaration
change touches a shared header, distinguish real consumers from unrelated
include-only dependents and record why scope can be narrowed. Include owned
switch data, relocations and unwind regions. Do not run a full cold replay for
an ordinary batch or edit sources while a replay or link is running.

For ownership or binding changes, verify the native links and compare the
relocatable image against the previous accepted baseline:

```sh
nice -n 8 scripts/repo-python scripts/probe-game-link.py --jobs 2
nice -n 8 scripts/repo-python scripts/probe-game-link.py --variant reloc --relocatable --jobs 2
scripts/repo-python scripts/semantic/compare_game_code.py \
  build/semantic/base.exe build/game-link/variants/reloc/th105-game.{exe,map}
scripts/repo-python scripts/audit-native-pi.py reloc
scripts/semantic/gate.sh
```

Use the **new** link map in the comparison and inspect changed call targets
when LTCG moves a boundary. Keep `base.exe` and `base.map` together; refresh
both from the verified relocatable build after accepting the batch. Run
`python3 scripts/ci.py` before committing with `gpt-6.2-sol:`. Prose-only edits
need only a diff review and do not invalidate exact receipts.

## Local build and runtime

The production launcher uses `build/game-link/application/th105-game.exe`:

```sh
scripts/repo-python scripts/run-game.py --data-dir build/game-link/local-data
```

Use Linux-local `th105a/b/c.dat`; missing patch data makes both builds fail on
some Youmu actions. Use the
existing game-specific Wine prefixes and ALSA null routing for headless runs.
Choose a Wine path that exercises the changed behavior; use a recorded replay
or a loopback match when checking battle or input changes. [Native runtime
smoke](NATIVE_RUNTIME.md) describes earlier coverage, not fresh checks of all
modes after each commit.

See [local artifacts](ARTIFACTS.md) for what to regenerate. A stage's
`th105.exe` is disposable: recreate it from the pinned original or the new
native link as appropriate, keeping the native map from that same link.
Game data, saves, private worktrees and analysis projects are not scratch.
