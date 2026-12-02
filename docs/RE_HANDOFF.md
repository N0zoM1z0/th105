# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The source retains the direct number-handle interface and early width lifetime.
Scenario font configure, text rebuild and BGM calls now use their actual shared
source interfaces. System-effect spawn uses a real inline texture-value API;
its full 125-byte body and the underlying 99-byte loader remain exact. The
player2 getter uses the established `BattleInputGate` view. No new exact
function or byte credit is added by this checkpoint.

Preserve these unrelated, pre-existing changes:

- `src/characters/SuikaControlMode.cpp`
- `src/characters/SuikaControlMode.hpp`
- `build/suika-control-work/` and `build/suika-control-current.json`, if present.

Other private worktrees and analyzer projects remain untouched. Storage and
retention guidance is in [ARTIFACTS.md](ARTIFACTS.md).

## Next bounded scope: CScenarioData::update at 0x00458440

Resume the 6,121-byte command interpreter and its complete 6,216-byte switch
payload. The current unselected hypothesis emits 5,400 bytes including its
table and fails strict relocation replay at a 37-byte string copy constructor.
The [interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) records six unbound
helper forms, real string-destruction evidence and the failed incomplete CIL
link with 46 unresolved game/data symbols.

The private graph now includes real CSV/font CIL and native scenario, audio,
input, graphics and lifetime providers. Five code interfaces remain unresolved:
text-texture creation `404D00`, BGM play/allocation/link `4036E0/4036C0/4039E0`
and background dispatch `467380`. All data references use 23 attested bindings,
with no duplicate definitions. The link still stops before code generation.
The live command/failure are
`build/scenario-command-work/WithScenarioServices.commands.json` and `.link.log`.
The [interpreter note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) records the bounded
source recipes and external call-view routing.

Continue with the actual text-texture and BGM stream/service sources, then the
BGCommon/BG02/BG04/BG16 factory providers. Existing BGM CIL contexts overlap
CSV's reader definitions; resolve that ownership before combining them. The
actual native BGM service now supplies schedule/stop/fade/set-level to this
private control; its canonical unit still uses CIL. The unrelated result render
member was removed from this graph, avoiding the Profile UI chain. All five
remaining result runtime methods and bounded music publication remain exact.

Recent source-provider results are `leaf-provider-replay.json`,
`graphics-provider-replay.json` and `result-score-provider-replay.json` beside
the command. `shared-interfaces-root-identity.json` verifies all 5,400 raw root
bytes and 266 relocation sites/targets after the source-interface changes.
Do not bind the six unqualified string/list forms. Complete EH, semantics and
full payload equality remain required.

```bash
scripts/repo-python scripts/audit-scenario-command-update-target.py
scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

The second command currently fails at the unbound string copy constructor.
Use hash-attested raw PE evidence, or attest a fresh Factory-native IDA session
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
