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

The strict contract still owns the target's 6,121-byte callable and complete
6,216-byte switch payload. The linked source has 5,961 callable / 6,056 payload
bytes, all 23 destinations, three alignment bytes and no unbound root
relocations. Ordinary COFF emits 5,752 bytes. Both first differ at `458456`:
source allocates `280`, native `288`. Full root and EH equality remain open.

`ScenarioRenderEntry9C` now has real trailing compiler padding. The removed
`reserved_09a[2]` array had incorrectly added a word copy to its node constructor.
The checked size stays `9C`. Its short constructor is explicitly inlined;
append borrows a temporary by const reference, and a separate entry-fade
operation inlines checked dereference without moving the whole loop. The event
object still stores its timeout alongside the handle.

Two small canonical compiler probes now reproduce these dependencies:

- `vc8-string-range-erase-origin`: `40FAE0`, complete 257-byte public-thiscall
  iterator-range erase, including five call relocations.
- `vc8-scenario-render-node-origin`: `455BE0` node copy 100 and `455E50` growth
  160. The existing shared EH-handler address witness remains scoped to the
  ordinary growth body.

Only erase moves from origin review to compiler exclusion. Node/growth were
already excluded. Authored exact accounting remains unchanged. Progress is
regenerated from the ledgers.

The private source graph retains the erase public boundary and uses the real
native node/growth object before CIL code generation. This prevents private
receiver/constant-argument transformations from changing their call contracts.
All actual text, BGM, background, scenario, input and graphics providers remain
in the graph. Header-consumer replay preserves 21 units / 48 accepted functions;
the bounded result provider also preserves its five included methods.

Current evidence in `build/scenario-command-work/`:

- `build-current-root.py`, `RootCompleteRelocations-commands.json` and
  `RootCompleteRelocations.generated.obj`;
- `RootCompleteRelocations-compare.json` and `-eh-actions.json`;
- `current-root-inventory.txt`: zero unbound root REL32 forms;
- `current-cil-facts.json` and `current-prefix-instructions.txt`;
- `current-standalone-compare.json`, both `minimal-*-origin.json` witnesses,
  `entry-header-consumer-replay.json` and `result-update-provider-current-replay.json`.

Continue with actual stack lifetimes and case shapes. The prefix first changes
register assignment at +0x42. Native stand lookup initializes a scoped iterator;
source still copies its return temporary into the outer iterator. Fresh scoped
iterator/record controls remove copies but keep the same `280` frame. They were
not retained. The first two native scans share `esp+14/18`; all-independent
iterator scopes produce frame `290`, while four local find results keep `280`.
Adding a native 89-byte string advance provider changes no root
byte, and `/Ob1` introduces a new outlined lookup while leaving that frame
unchanged. Do not repeat those controls without new evidence.

```bash
scripts/repo-python scripts/audit-scenario-command-update-target.py
scripts/repo-python scripts/build.py --unit vc8-string-range-erase-origin --compare --json
scripts/repo-python scripts/build.py --unit vc8-scenario-render-node-origin --compare --json
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/build-current-root.py
```

The two compiler probes pass. Both complete-root commands report the +22
mismatch. Nine EH cleanup states have the native parent relations, but their
stack locations, receiver conventions and later instruction shapes still
differ. Details and provider recipes are in the
[interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md).
Use hash-attested raw PE evidence, or attest a fresh Factory-native IDA session
before using its semantics. No compiler/analyzer job remains running.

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
