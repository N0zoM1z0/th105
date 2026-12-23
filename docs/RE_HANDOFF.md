# TH105 reconstruction handoff

This checkout targets the original Japanese TH10.5 v1.06a `resources/th105.exe`.
Start with [AGENTS.md](../AGENTS.md). The [semantic index](SEMANTIC_INDEX.md)
locates code and owners; the [history](SEMANTIC_HISTORY.md) records evidence
and rejected trials. Every
`report-semantic-debt.py` category is zero apart from the recorded
justifications. That report does not judge names, so it is not the completion
test for readability: action, object, effect, sound, skill and platform values
are named ([ACTION_IDS.md](ACTION_IDS.md), "What stays numeric" in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md)). Work slots carry per-statement role
aliases; `work_*` only clears slots, and slots with no role are `unread_*` or
`reset_only_*` ([details](SEMANTIC_HISTORY.md#work-slots-and-spawn-parameters)).
The latest [completion audit](SEMANTIC_HISTORY.md#readability-completion-audit--2026-12-23)
cold-replayed every unit and compared five battles with no differing frame.

## Checking a readability change

Replay the affected units, relink with `scripts/probe-game-link.py` (no exact
unit compiles some sources), then run `scripts/semantic/gate.sh`.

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
Use the status script for current totals. A link, normalized comparison, or
playtest does not replace the strict unit comparison.

## Current checkpoint and next work

- [Ground dash and Yukari's wall crossing](SEMANTIC_HISTORY.md#ground-dash-permits-a-backward-only-window-bypass):
  only backward dash can bypass its PAT threshold. Both images crossed
  from X=40 to X=1240 through Yukari's wall sequence in Practice.
- [Guard start](SEMANTIC_HISTORY.md#starting-guard-checks-opponent-relative-input-not-facing):
  uses opponent-relative input, not facing. No setter beyond battle-init
  zero was found for `Character+0x4ED`. `PracticeSettings+0x0C` permits
  starting guard and does not gate an ongoing guard.
- [Prepared reaction actions](SEMANTIC_HISTORY.md#guard-reaction-actions-use-the-attackers-prepared-pat-offset):
  the signed PAT offset selects a ground guard variant; air guard and
  crush use fixed actions. The latest scoped link is
  `build/semantic/pat-guard-reaction-native/th105-game.{exe,map}`, with
  `compile.rsp` and `link.rsp` in that directory. Eight exact units, PAT
  loader/vector unwind checks, and focused emulation passed. Its normalized
  bodies match `guard-direction-native`, whose After Hit Practice trace is
  in `build/semantic/guard-direction-smoke/`.

A useful next question is why `apply_matched_guard` (`0x0046D3F0`) calls the
selector again on nonprojectile guards with a spirit cost. Trace the second
selection and cost with a bounded case; do not cache the first result without
proving the intervening reads and side effects. For other owners, use the
[TH08-style milestone audit](SEMANTIC_RECONSTRUCTION.md#milestone-audit).

## Boundaries to retain

- **Roster spawns:** Aya action 811 keeps the word-slot call to preserve 817's
  x87 order. Reimu's eight owner spawn calls preserve 869's schedule. See
  [Aya's evidence](AYA_EVIDENCE.md) and [Reimu's evidence](REIMU_EVIDENCE.md).
- **Texture results and PAT:** keep the texture-result boundaries in the CSV,
  deck and timeline callers. The by-value trial reverses operands at
  `0x0043458F`/`0x00434592`. Stock `back()` in the fighter PAT loader swaps
  loads at `0x00461ED2`; keep its `PatGroupDequeReadView` when not working on
  that owner.
- **Collision and DirectInput:** a direct `AttackObject` geometry view changed
  the SIB operands at `0x0045C7C3`. The gamepad vector's checked subscript
  emits a separate call at `0x0040D990`; checked `begin()` adds a guard.
- **Open evidence:** weather 17 has a HUD and boost consumer but no confirmed
  gameplay producer. Komachi's story-card threshold has only a confirmed
  reset writer. The source-present package opener at `0x0041BFA0` is not
  exact; preserve the small compiler contexts described in its
  [evidence note](PACKAGE_FILE_ENTRY_2026_10_19.md).
- **Runtime limits:** successful fullscreen Reset, Japanese IME, physical
  gamepads and VSync are not established by the windowed Wine checks. The
  fullscreen failure also occurs in the original under the tested Xvfb mode.

## Verify only the affected scope

Use `scripts/repo-python scripts/semantic/replay_changed.py --list` to find
candidates. Narrow shared headers to real consumers and emitters. Include
owned switch data, relocations and unwind regions. Use
`nice -n 12 scripts/repo-python scripts/verify-exact-units.py --units FILE --jobs 1`.
Finish replay before recompiling or relinking; do not edit active inputs.

Prefer a scoped native relink using the latest link's actual object providers
and `/MP1`. Keep each executable with its matching map. If those objects are
unavailable, `nice -n 12 scripts/repo-python scripts/probe-game-link.py --jobs 1`
regenerates the default application, and `--variant reloc --relocatable --jobs 1`
relinks the regenerated objects. The ordinary local gate is
`python3 scripts/ci.py`; commit with a plain subject (no model prefix or trailer). Prose-only edits need
no compiler, relink, analyzer or receipt refresh.

## Local runtime and storage

The default `scripts/run-game.py --data-dir build/game-link/local-data` uses
`build/game-link/application/th105-game.exe`, which may be older than the
latest scoped build. To exercise the latter, stage its EXE as `th105.exe`
and pass the matching map to the tracer. Restore a removed original-stage
executable from `resources/th105.exe`. Use `LP_NUM_THREADS=1` for software
rendering. Keep the local DATs (including patch data), saves, replay inputs,
Wine prefixes, private analysis and current native object providers. See
[local artifacts](ARTIFACTS.md) for safe cleanup and [native runtime](NATIVE_RUNTIME.md)
for historical coverage and fixtures.
