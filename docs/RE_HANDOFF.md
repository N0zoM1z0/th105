# TH105 reconstruction handoff

This checkout targets the original Japanese TH10.5 v1.06a `resources/th105.exe`.
Start with [AGENTS.md](../AGENTS.md). The [semantic index](SEMANTIC_INDEX.md)
locates code and owners, the [method](SEMANTIC_RECONSTRUCTION.md) states the
rules and tools, and the [history](SEMANTIC_HISTORY.md) records evidence and
rejected trials.

## State (2026-12-23)

Work is on branch `semantic-readable`. Check `git status -sb` against its
remote, and push only when asked.

- **Exact:** 1729 of 1730 authored functions compare exact. The exception is
  the package opener at `0x0041BFA0` ([note](PACKAGE_FILE_ENTRY_2026_10_19.md));
  its scratch probes are in `build/gpt-6.2-sol-package-opener/`.
- **Native game:** builds from the same sources and plays under Wine.
- **Readability:** held to TH08's standard. `report-semantic-debt.py` is zero in
  every category apart from its listed justifications (19 link bindings and
  three narrow views). The [source cleanup](SEMANTIC_HISTORY.md#source-cleanup-to-the-th08-standard--2026-12-23)
  covers comments, headers, names, SDK imports and formatting; the
  [completion audit](SEMANTIC_HISTORY.md#readability-completion-audit--2026-12-23)
  and [alias meaning pass](SEMANTIC_HISTORY.md#alias-meaning-verification)
  cover names, the
  [name census](SEMANTIC_HISTORY.md#name-census-and-the-six-closures--2026-12-23)
  records the last renames and the six closures, and
  [neutral items](SEMANTIC_HISTORY.md#neutral-items-and-why-they-stay) says what
  stays `work_*`, `unread_*` or numeric on purpose.

The debt report does not judge names. A slot alias is a reading of the code:
one that agrees with a wrong reading would survive every check so far and can
only be caught by following the statements again or watching the move in game.
Treat a suspicious alias as a hypothesis, read every sequence of that action,
and check both the entry and the update function.

## Possible next work

None of these is required by the finished readability stage.

- `apply_matched_guard` (`0x0046D3F0`) calls the selector again on
  nonprojectile guards with a spirit cost. Trace the second selection with a
  bounded case before caching the first result.
- Weather 17 has a HUD and boost consumer but no confirmed gameplay producer.
  Komachi's story-card threshold has only a confirmed reset writer.
- Merge sources towards class-sized translation units
  ([architecture](ARCHITECTURE.md#current-gates)).
- Not established by the windowed Wine checks: a successful fullscreen Reset,
  Japanese IME, physical gamepads and VSync. Fullscreen also fails in the
  original under the tested Xvfb mode.

## Resume from the checkout

```sh
git status -sb
git log -5 --oneline
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
```

`config/implemented.csv` tracks source presence, `config/matches.csv` records
strict exactness, and `config/match-units.toml` defines the reproducible units.
A link, normalized comparison or playtest does not replace the strict unit
comparison.

## Check a source change

```sh
git diff --check
nice -n 8 scripts/repo-python scripts/semantic/replay_changed.py --jobs 12
nice -n 8 scripts/repo-python scripts/probe-game-link.py --jobs 12    # ends "link: 0"
git add -A src docs config scripts
scripts/semantic/gate.sh "$(git rev-parse --short HEAD)"              # then commit
```

- The relink matters because no exact unit compiles some sources.
- `replay_changed.py` compares the working tree with `HEAD`; a shared header
  selects every consuming unit.
- Do not edit sources while a replay or link runs; they compile the tree as
  they find it.
- `scripts/repo-python scripts/semantic/replay_smoke.py` plays five recorded
  battles in the original and the rebuild and compares frames. Run it when
  non-exact code can have changed, with no TH105 build running. An isolated
  one-frame difference under load is a torn sample; rerun that replay.
- A rename must not change code. To settle that independently of machine load,
  link the old and new sources with `--relocatable` under two `--variant`
  names and run `scripts/semantic/compare_game_code.py OLD.exe NEW.exe
  NEW.map`.

## Boundaries to retain

- **Roster spawns:** Aya action 811 keeps the word-slot call to preserve 817's
  x87 order. Reimu's eight owner spawn calls preserve 869's schedule. See
  [Aya's evidence](AYA_EVIDENCE.md) and [Reimu's evidence](REIMU_EVIDENCE.md).
- **Texture results and PAT:** keep the texture-result boundaries in the CSV,
  deck and timeline callers. The by-value trial reverses operands at
  `0x0043458F`/`0x00434592`. Stock `back()` in the fighter PAT loader swaps
  loads at `0x00461ED2`; keep `PatGroupDequeReadView` when not working on that
  owner.
- **Collision and DirectInput:** a direct `AttackObject` geometry view changed
  the SIB operands at `0x0045C7C3`. The gamepad vector's checked subscript
  emits a separate call at `0x0040D990`; checked `begin()` adds a guard.

## Working preferences

- Reply to the user in Simplified Chinese. Repository documents and commit
  messages are in English, with plain commit subjects (see AGENTS.md).
- Never play sound on the host during game runs. Route Wine's ALSA output to a
  null device, as the smoke script does.
- Parallel compiles and replays may use about two thirds of the machine.
- Drop reproducible outputs after each checkpoint; see
  [local artifacts](ARTIFACTS.md) before deleting anything else.
