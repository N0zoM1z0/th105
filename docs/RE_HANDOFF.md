# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The source retains `76709d8a`'s direct number-handle interface and early width
lifetime. The player2 getter now returns the existing `BattleInputGate` view,
consistent with its scenario/battle consumers. Both six-byte accessors and all
64 accepted functions in the 36 affected input-header units pass. Loader
controls from `c4b142a4` were temporary and restored.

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

A private graph now reuses the real CSV/texture/sprite CIL context plus native
scenario, input and lifetime providers. Its unresolved count falls from 46 to
22 code symbols after ten attested data bindings; it still stops before code
generation. The native-provider replay preserves 29 accepted functions. The
current command and failure list are
`build/scenario-command-work/WithInputProviders.commands.json` and `.link.log`;
`native-provider-replay.json` and `input-consumer-replay.json` are beside them.

Continue connecting the actual source interfaces, starting with the remaining
value-return texture view in `SystemEffectManagerSpawn.cpp`, font owner/rebuild
and audio methods. The getter's observed +0x104/+0x124 uses are in
`player2-input-target-uses.txt`. Do not bind unmatched local helpers to similar
functions. Complete EH ownership, semantics and full payload equality remain
required; the native probe's six unbound helper forms are still unresolved.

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
