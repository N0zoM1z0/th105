# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The bounded work remains `CScenarioData::update` at `00458440`. Its complete
ordinary COFF and closed-source LTCG comparisons now resolve every root
relocation and report a real byte mismatch at +22. No authored function or
byte is newly accepted in this checkpoint.

Preserve the unrelated, pre-existing changes in
`src/characters/SuikaControlMode.cpp`, `src/characters/SuikaControlMode.hpp`,
`build/suika-control-work/` and `build/suika-control-current.json`, if present.
Other worktrees and analyzer projects remain untouched; see
[ARTIFACTS.md](ARTIFACTS.md).

## Current scope: CScenarioData::update at 0x00458440

The complete target contract remains 6,121 callable / 6,216 switch-payload
bytes. The linked source now emits 6,122 callable bytes, two alignment bytes
and 23 destinations, also totaling 6,216. Its first mismatch is still +22:
frame `270` versus target `288`. Ordinary COFF emits a 6,000-byte section and
has the same first mismatch. Authored exact accounting is unchanged.

The source keeps checked map/list operations inline without extracting their
loops. Find iterators have local lifetimes; the stand record is borrowed before
path construction. Render commands read their filename before selecting the
last entry and loading a texture. Their caller-owned temporary cleanup slots
now have the target's state-7/state-8 order (`ebp-CC` / `ebp-168`). All nine EH
parent relations agree, but other slots and receiver transport still differ.

The linked root has 216 direct / 14 indirect calls. All 23 cases have the native
direct-call counts after subtracting shared continuations; instruction shapes
remain different. Preserve the target's callable boundary, alignment and table
in every full comparison.

The existing map-find probe is now also compiled as a native provider. That
object passes find 122/122 and lower-bound 153/153 and restores normal ECX find
calls in the root. Readback of the actual linked bodies is essential:
lower-bound153, tree advance126 and node allocation100 are exact, but linked
find122 differs at +2 in its local frame, and linked growth165 differs from the
separately exact native growth160. A passing input provider or map-file label
alone does not establish the final selected body.

Next preserve the actual public string/template boundaries before tuning more
stack allocation. Earlier generated string comparison used RET0 rather than
native RET4, and concatenation helpers privately moved arguments/results into
registers. Keep the genuine code providers and avoid binding those private
forms to public native entries. The current interpreter note records useful
failed controls and the earlier ordinary-COFF 137/139-byte prefix controls.

Current evidence under `build/scenario-command-work/`:

- `build-native-text-map-provider.py` and
  `scenario-text-map-native-provider-compare.json`;
- `build-current-root.py`, `RootCompleteRelocations-commands.json`,
  `RootCompleteRelocations-compare.json` and `-eh-actions.json`;
- `current-cil-facts.json`, `current-case-shapes.txt`,
  `current-container-callee-comparisons.json`,
  `current-linked-container-bodies.json` and `target-eh-actions.json`;
- `current-standalone-compare.json`.

```bash
scripts/repo-python scripts/audit-scenario-command-update-target.py
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/build-native-text-map-provider.py
scripts/repo-python build/scenario-command-work/build-current-root.py
```

Both root comparisons remain nonexact. Details are in the
[interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md). This checkpoint changes
only the interpreter CPP, ledger/unit notes and documentation. No shared header
or accepted consumer changed; previous accepted-consumer receipts remain valid.
Use hash-attested raw PE evidence or attest a fresh Factory-native IDA session.
No compiler/analyzer job remains running.

## Retained CDesignBase::load frontier at 0x0040B000

The selected source still emits 2,644 callable bytes / 860 reachable instructions
and a 2,672-byte payload against native 2,666/2,696. Both cleanup funclets, the
rectangle-vector destructor and EH data are exact; the GS handler reflects an
eight-byte frame shortfall. Receiver allocation and list-tail sharing remain
open. The current [loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) records
precise stack roles and reproduction commands.

New controls exclude the texture result-pointer view and separate CIL input
alone as explanations. In the split, matching the constructor COMDAT's FP
context restores the selected shape regardless of input order. An explicit
handle copy constructor leaves initialize nonexact and regresses the independent
728-byte caller to 744. That model is rejected. No source or exact ledger change
is retained from these controls.

Current selected evidence remains under `build/design-load-work/`:
`direct-number-current-compare.json`, `direct-number-current-diagnostic.json`,
`native-cleanup-regions.json`, `direct-number-instruction-order.json` and
`direct-number-consumer-replay.json`. The earlier 80-unit / 137-function replay
remains evidence for the unchanged container refactor. Generate exact totals
from the canonical ledgers with
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.
