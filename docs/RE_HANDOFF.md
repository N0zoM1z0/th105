# TH105 reconstruction handoff

This checkout targets the original Japanese TH10.5 v1.06a `resources/th105.exe`.
Start with [AGENTS.md](../AGENTS.md). The [semantic index](SEMANTIC_INDEX.md)
locates code and owners, the [method](SEMANTIC_RECONSTRUCTION.md) states the
rules and tools, and the [history](SEMANTIC_HISTORY.md) records evidence and
rejected trials.

## Current state

Exact reconstruction is complete apart from one function, and the semantic
readability pass is finished. Check `git status -sb` before starting a new
batch, and push only when asked.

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

## Windows preview

The first preview is published as
[reconstruction-preview-2026.12.31](https://github.com/N0zoM1z0/th105/releases/tag/reconstruction-preview-2026.12.31),
a prerelease tagged at `04689f816`. `build/release/2026.12.31/` holds local
copies of its files. The executable
has SHA-256 `a34ae7b1…2fd099`, was built from `315a7770b`, and differs from the
build checked on 2026-12-29 only in the PE timestamp.

It is staged with [Play TH105.cmd](../scripts/windows/Play%20TH105.cmd) and the
Japanese `th105a.dat` and `th105b.dat`. With those alone, Story mode reached the
first battle under Wine and the five smoke replays matched the original on all
5,385 common frames, but a Windows playthrough as Sakuya crashed against Tenshi.
The original crashes there too: the 1.00 data lacks sequences and actions that
1.06a uses ([native runtime](NATIVE_RUNTIME.md#build-and-run)).

The local copy therefore also has a `th105c.dat` (SHA-256 `1a4ce26e…98ae836`)
written by [extract-patch-data.py](../scripts/extract-patch-data.py): the
fighter, effect and sound data of the fan-translated archive, without its text
and menus. The ZIP contains no game data.

[Practice TH105.cmd](../scripts/windows/Practice%20TH105.cmd) starts the game
through [practice-launcher.cpp](../scripts/windows/practice-launcher.cpp), which
skips player one's health write at nine sites outside network modes: scripted
damage, clean hits, both guard-chip paths, Komachi's health exchange, and the
Udonge and Yuyuko drains. In five replays player one stayed at 10000 health
through up to 7,761 damage; player two still lost health in the three where they
were hit. Emulating the patched sites for both sides and all nine game modes
gave the expected result every time.

[Practice Final Stage.cmd](../scripts/windows/Practice%20Final%20Stage.cmd)
passes `--final-stage`: Story setup then skips every `story.csv` opponent but
the last, on playback too, so its replays need the same command. Each page's
script switches to the next page's stage as it ends, so the launcher makes the
final switch itself from a per-character table.

The launcher pins the executable's SHA-256, the site addresses and
`g_game_mode`, plus the story setup call and the globals its stub reads. After a
relink, find each `+0x174` write again in the new map and
image, update the pins, and compile it with the pinned VC8:
`cl /MT /O1 /EHsc /D_CRT_SECURE_NO_WARNINGS practice-launcher.cpp /link /MANIFEST:NO AdvAPI32.Lib /OUT:th105-practice.exe`.

On Windows, Sakuya's Story final stage through the ending and eight Arcade
matches as Patchouli ran without a crash on Normal, using the practice launcher
and that patch data ([video](https://youtu.be/157QjBEtKts)). The recording stops
during the ninth match.

Each link writes a new timestamp, so a later release must reuse this executable
or repeat the checks on a new one.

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
runs neither. Both are slow and have the known failures listed above.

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
# Stage only the files changed by this batch.
scripts/semantic/gate.sh                                             # then commit
```

- The relink matters because no exact unit compiles some sources.
- `replay_changed.py` compares the working tree with `HEAD`; a shared header
  selects every consuming unit.
- Do not edit sources while a replay or link runs; they compile the tree as
  they find it.
- `scripts/repo-python scripts/semantic/replay_smoke.py` compares common
  completed frames from five recorded battles. Run it when non-exact code can
  have changed, with no TH105 build running. A short capture is inconclusive;
  rerun a difference before deciding whether it is a sampling issue.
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
