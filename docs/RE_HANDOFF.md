# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The bounded work remains `CScenarioData::update` at `00458440`. Its complete
ordinary COFF and closed-source LTCG comparisons now resolve every root
relocation and report a real byte mismatch at +81. No authored function or
byte is newly accepted in this checkpoint.

Preserve the unrelated, pre-existing changes in
`src/characters/SuikaControlMode.cpp`, `src/characters/SuikaControlMode.hpp`,
`build/suika-control-work/` and `build/suika-control-current.json`, if present.
Other worktrees and analyzer projects remain untouched; see
[ARTIFACTS.md](ARTIFACTS.md).

## Current scope: CScenarioData::update at 0x00458440

Both ordinary COFF and the closed source graph now recover frame `288` and
first differ at +81 (`458491`): saved receiver displacement `30`, target `40`.
The strict target remains 6,121 callable / 6,216 switch-payload bytes. Ordinary
source emits a 6,232-byte section; CIL has 6,154 callable bytes, two alignment
bytes and all 23 destinations, totaling 6,248. The root remains unselected;
no authored function or byte is newly accepted.

The source now preserves the true VC8 string/iterator call boundaries. New
compiler-only unit `vc8-scenario-string-operations-origin` reproduces three
concatenations (179/186/165), C-string compare45 and const-iterator advance89
from unchanged headers. The concatenation handler address witness covers its
27-byte entry, without extending the comparison to remote exception metadata.
All five addresses were already excluded compiler code.

External template ownership selects the genuine native concatenation and
160-byte growth objects. A checked eight-byte call view keeps actual iterator
storage in the real std types and calls the real thiscall `operator+=` through
a linked alias. Both root calls and the final 89-byte method body are verified,
including its two call relocations. The actual selected iterator body comes
from the real CSV CIL input; do not infer selection from provider presence.
Event cleanup now uses ECX and reproduces the ten-byte remote fragment426080.
It is not added as an independent candidate.

Seven map scans have local iterator lifetimes; the four finds stay local.
Source cases appear in the observed native order. Typed `ShortDeque8` input
reads preserve both range checks and ring-block indexing, removing four
unwanted native-COFF front calls. Keeping the synchronized input object's base
also removes the extra deque-address adjustments. Explicit empty/nonempty
branches and all three comparisons now follow the observed branch direction
and operand order.
The linked call census is 216 direct / 14 indirect, with 1,697 reached
instructions versus native1,690.

Next recover actual stack lifetimes/spills at +81. Source retains THIS in EBX,
but saves it at `esp+30` rather than `40`. The first iterator is `18/1C` rather
than `14/18`; its end-node spill is `4C` rather than `40`. Event and outgoing
string cleanup slots are `ebp-254` / `ebp-290`, native `25C` / `288`; two
concatenation slots remain swapped. All nine parent states and the two render
cleanup slots agree. Source RET0 / dispatch remain +1689 / +823 rather than
native +525 / +83F. Do not add padding to relocate these roles.

All seven native scans pass `esp+14` to tree advance. Sharing one scan iterator
in source reproduces that reuse but gives frame `270`, iterator `10`, and wrong
event/string cleanup slots. Keep this rejected control in mind when recovering
the remaining stack lifetimes; matching reuse alone does not close the root.

Current evidence under `build/scenario-command-work/`:

- `string-operations-origin-compare.json`, `current-standalone-compare.json`;
- `build-current-root.py`, `RootCompleteRelocations-commands.json`,
  `RootCompleteRelocations-compare.json` and `-eh-actions.json`;
- `current-cil-facts.json`, `current-case-shapes.txt`,
  `current-container-callee-comparisons.json`,
  `current-linked-container-bodies.json`;
- `check-current-iterator-boundary.py`, `current-linked-iterator-boundary.json`
  and `current-event-cleanup-fragment.json`.

```bash
scripts/repo-python scripts/build.py --unit vc8-scenario-string-operations-origin --compare --json
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/build-native-text-map-provider.py
scripts/repo-python build/scenario-command-work/build-current-root.py
scripts/repo-python build/scenario-command-work/check-current-iterator-boundary.py
```

The compiler-only probe and iterator readback pass; both root attempts report
+81. See the [interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) for ABI
contracts and failed controls. Shared headers and accepted consumers did not
change; preserve their previous receipts. Use hash-attested raw PE evidence,
or attest a fresh Factory-native IDA session. No compiler/analyzer job remains
running.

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
