# TH105 reconstruction handoff

This checkout targets the original Japanese TH10.5 v1.06a `resources/th105.exe`.
Start with [AGENTS.md](../AGENTS.md). The [semantic index](SEMANTIC_INDEX.md)
locates code and owners, the [method](SEMANTIC_RECONSTRUCTION.md) states the
rules and tools, and the [history](SEMANTIC_HISTORY.md) records evidence and
rejected trials.

## Current state

Work is on branch `semantic-readable`. Check `git status -sb` against its
remote, and push only when asked. Both planned stages are finished: exact
reconstruction, apart from one function, and the semantic readability pass.

- **Exact:** 1729 of 1730 authored functions compare exact. A cold replay of all
  810 units passed at `f821c1ce`. The second census after it changed only
  spelling and signatures: every source that compiles alone still gives the same
  object, the units covering the changed symbols were replayed, and the game
  links. The [follow-up](SEMANTIC_FOLLOW_UP.md) replayed the units affected by
  the action and startup changes; no later full exact-unit replay has run.
- **Open function:** the package opener at `0x0041BFA0` is two bytes off (EAX
  for ECX). Read [where it stands](PACKAGE_FILE_ENTRY_2026_10_19.md) before
  trying more spellings; about 3,500 have been linked.
- **Native game:** the current default build links and plays under Wine. The
  five silent replay fixtures passed the completed-frame smoke check on that
  build. The earlier relocatable build also passed its link checks.
- **Readability:** held to TH08's standard. `report-semantic-debt.py` is zero in
  every category apart from its listed justifications (19 link bindings and
  three narrow views). The [source cleanup](SEMANTIC_HISTORY.md#source-cleanup-to-the-th08-standard--2026-12-23)
  covers comments, headers, names, SDK imports and formatting; the
  [completion audit](SEMANTIC_HISTORY.md#readability-completion-audit--2026-12-23)
  and [alias meaning pass](SEMANTIC_HISTORY.md#alias-meaning-verification)
  cover names, the
  [name census](SEMANTIC_HISTORY.md#name-census-and-the-six-closures--2026-12-23)
  records the renames and the six closures, the
  [second census](SEMANTIC_HISTORY.md#second-census-what-the-scanners-do-not-see)
  covers what the scanners miss, and
  [neutral items](SEMANTIC_HISTORY.md#neutral-items-and-why-they-stay) says what
  stays `work_*`, `unread_*` or numeric on purpose.

The debt report does not judge names. A slot alias is a reading of the code:
one that agrees with a wrong reading would survive every check so far and can
only be caught by following the statements again or watching the move in game.
Treat a suspicious alias as a hypothesis, read every sequence of that action,
and check both the entry and the update function.

## Where to read

| Need | Document |
| --- | --- |
| Rules for all work | [AGENTS.md](../AGENTS.md) |
| Where code and owners are | [semantic index](SEMANTIC_INDEX.md), [action ids](ACTION_IDS.md) |
| Naming and replay method | [semantic reconstruction](SEMANTIC_RECONSTRUCTION.md) |
| Matching techniques | [workflow](RE_WORKFLOW.md), [VC8 matching](BUILD_MATCHING.md), [source shapes](VC8_SOURCE_SHAPE_PATTERNS.md), [giant roots](GIANT_ACTION_ROOT_PLAYBOOK.md), [linked PE](LINKED_PE_MATCHING.md) |
| Native build and play | [native runtime](NATIVE_RUNTIME.md), [position independence](POSITION_INDEPENDENCE.md) |
| Local files not in Git | [artifacts](ARTIFACTS.md) |

Files named `docs/*_YYYY_MM_DD.md` are evidence notes from the exact phase. Their
target observations hold, but names, paths, counts and "pending" statuses are of
that date, and some cite scratch files that have been removed. Find the current
code by address: `rg -n "0x00412345" src config docs`.

## Known broken checks

On 2026-12-24 the origin census ran to completion for the first time in a while:
77 of the 380 rules in `config/function-origin-rules.toml` report errors. The
ledger counts are unchanged, but those rules cannot currently be replayed.
Earlier runs stopped at their first error and hid the rest.

| Rules | What is wrong |
| --- | --- |
| 41 | The rule selects a function that has since become an exact authored one |
| 23 | A probe or anchor refers to a source that was renamed or removed |
| 7 | An expected symbol or current name is no longer emitted or present |
| 6 | Separate proof mismatches: CSprite parent, tree erase, replay range helper, record cleanups and two allocator links |

Three unit tests fail for the same reasons: two in
`test_csprite_lifetime_origins` and one in
`test_linked_network_tree_erase_origins`.

## Possible next work

The [semantic follow-up](SEMANTIC_FOLLOW_UP.md) records the completed naming,
startup and replay work, and the evidence on weather 17 and Komachi's threshold.
The remaining items below are independent of that pass.

- `apply_matched_guard` (`0x0046D3F0`) calls the selector again on
  nonprojectile guards with a spirit cost. Trace the second selection with a
  bounded case before caching the first result.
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

Two slower checks cover the ledgers' origin decisions and the tools. Basic CI
runs neither; each takes tens of minutes, and neither is clean (next section).

```sh
scripts/repo-python scripts/function-origins.py --check
scripts/repo-python -m unittest discover -s tests
```

The scalar-wrapper rule reads receipts that
`scripts/scalar_wrapper_origins.py --unit NAME` builds for each unit named in
`config/vc8-scalar-wrapper-origin-anchors.toml`. Without them the census reports
a missing file for that rule.

## Check a source change

```sh
git diff --check
nice -n 8 scripts/repo-python scripts/semantic/replay_changed.py --jobs 12
nice -n 8 scripts/repo-python scripts/probe-game-link.py --jobs 12    # ends "link: 0"
git add -A src docs config scripts
scripts/semantic/gate.sh                                             # then commit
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
- Do the reconstruction yourself; do not spawn subagents for it.
- Never play sound on the host during game runs. Route Wine's ALSA output to a
  null device, as the smoke script does.
- Parallel compiles and replays may use about two thirds of the machine.
- Drop reproducible outputs after each checkpoint; see
  [local artifacts](ARTIFACTS.md) before deleting anything else.
