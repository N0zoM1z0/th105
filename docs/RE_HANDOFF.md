# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The bounded work remains `CScenarioData::update` at `00458440`. Its real source
graph now completes linkage and LTCG code generation. The source retains two
separate temporary render entries, an event handle with its stored timeout,
and inline helpers for character value arguments and suffix removal. No new
function is accepted as exact in this checkpoint.

Preserve these unrelated, pre-existing changes:

- `src/characters/SuikaControlMode.cpp`
- `src/characters/SuikaControlMode.hpp`
- `build/suika-control-work/` and `build/suika-control-current.json`, if present.

Other private worktrees and analyzer projects remain untouched. Storage and
retention guidance is in [ARTIFACTS.md](ARTIFACTS.md).

## Current scope: CScenarioData::update at 0x00458440

The canonical comparison owns the 6,121-byte callable and complete 6,216-byte
switch payload. The current linked source emits 5,838 callable / 5,932 payload
bytes, with all 23 switch destinations and two alignment bytes before its table.
Its stack allocation is `280`, versus native `288`. The full strict comparison
stops at the list iterator arrow; no difference percentage or exact credit is
claimed. The ordinary COFF payload is 5,608 bytes and stops at the same helper.

The source graph now supplies actual text-texture, BGM load/stream/link,
BGCommon/BG02/BG04/BG16 and final render providers. All previously missing
services are resolved. Current commands and evidence are under
`build/scenario-command-work/`:

- `build-current-root.py` and `RootInlineCommandOperations-commands.json`;
- `RootInlineCommandOperations.generated.obj` and `-compare.json`;
- `current-inline-cil-facts.json` and `inline-command-inventory.txt`;
- `RootInlineCommandOperations-eh-actions.json`;
- `entry-header-consumer-replay.json`: 21 units / 48 accepted functions exact.

The target and generated root have nine cleanup states with the same parent
relations. The temporary-entry change recovers distinct 156-byte stack areas;
current helper inlining assigns those areas in reverse order. String slots,
event cleanup receiver convention and the remaining frame difference are still
open. The event timeout reproduces native adjacent handle/`0x10` writes.

The character and suffix helpers remove three formerly unqualified forms:
string copy constructor, `end()` and iterator subtraction. The linked forms still unbound
are list arrow 36 bytes, list push_back 46 and iterator-range string erase 243.
Ordinary COFF also outlines a 30-byte entry constructor; its complete 89-byte
const-iterator advance independently matches and is now bound in the unit.
The native suffix calls the 89-byte const-iterator advance at `410360` and
257-byte erase at `40FAE0`. LTCG currently inlines the advance as well. Its
compiler origin is already excluded. Do not map the three
remaining helpers to similar bodies.

Continue with the list inlining boundaries and the string-erase call contract.
An entire-loop inline helper incorrectly removes native iterator checks and
was discarded. A local stand-record reference and moving root CIL before native
providers did not resolve the helper problem. The
[interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) records the provider
recipes, target observations, useful controls and current source hypotheses.

```bash
scripts/repo-python scripts/audit-scenario-command-update-target.py
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/scenario-command-work/build-current-root.py
```

Both full source comparisons remain blocked at the list arrow. Use
hash-attested raw PE evidence, or attest a fresh Factory-native IDA session
before using its semantics. No reconstruction compiler job remains running.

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
