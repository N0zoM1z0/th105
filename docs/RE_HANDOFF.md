# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The current work retains the actual design-object containers from `986e59ad`,
shares the real number initializer body, and recovers native rectangle cleanup.
The initializer now takes the shared four-byte handle directly. Passing the
existing handle in CMenuConnect preserves its complete exact constructor; the
earlier scalar-to-class temporary was the cause of its failed control.

Preserve these unrelated, pre-existing changes:

- `src/characters/SuikaControlMode.cpp`
- `src/characters/SuikaControlMode.hpp`
- `build/suika-control-work/` and `build/suika-control-current.json`, if present.

Other private worktrees and analyzer projects remain untouched. Storage and
retention guidance is in [ARTIFACTS.md](ARTIFACTS.md).

## Resume CDesignBase::load at 0x0040B000

The target owns 2,666 callable bytes / 860 instructions and a 2,696-byte switch
payload. `exact-first-csv-file-loading` now produces 2,644 callable bytes /
860 reachable instructions and a 2,672-byte payload. The former unreachable
alignment obstacle is gone; the full comparator reaches GS-handler inequality.

The selected source reuses the record-count word and directly calls the shared
`CNumber::initialize` body. Computing its real width difference before field
writes replaces the local adapter and recovers the initializer instruction order.
The initializer remains 102/104: the target retains PUSH/POP ECX and a four-byte
shift in ESP-relative operands. Ordinary COFF tile/render providers preserve their 266/312-byte boundaries. A native
rectangle-vector destructor restores the ECX cleanup receiver. Both 11-byte
funclets, the 42-byte destructor, 36-byte FuncInfo and 16-byte unwind map compare
exactly. The handler still uses `-3EC/-3F0`, versus native `-3F4/-3F8`: the frame
is eight bytes too small. The previous 46-byte handler match is not the current
source result.

Resume receiver and stack lifetimes. Native stores `this` at ESP+1C and caches
its handle-vector address at +18; source uses +14 for `this` and recomputes the
vector address. Native keeps first-loop index +20 and coordinate +14 distinct;
source reuses +10. Moving the coordinate declaration or changing loop-index
signedness has not recovered those roles. The [loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md)
records the closed source/FP/interface controls and current commands.

Current evidence is under `build/design-load-work/`:
`direct-number-current-compare.json`, `direct-number-current-diagnostic.json`,
`native-cleanup-regions.json`, `direct-number-instruction-order.json` and
`direct-number-consumer-replay.json`. The 22 header consumers preserve all
66 accepted functions, including the 728-byte constructor and its two getters.
The previous 80-unit / 137-function replay remains evidence for the unchanged
container refactor. Exact totals come from the canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

## Validation and other work

Before new reconstruction changes, run the three preflights in AGENTS.md.
For the selected loader context:

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

The second command currently rejects the complete cleanup handler. Acceptance
still needs complete code, switch data, relocations, handler, funclets and
metadata equality.
Use hash-attested raw PE evidence, or attest a fresh Factory-native IDA session
before using its semantics. No reconstruction compiler job remains running.

For other frontiers, consult the individual [Alice](ALICE_OBJECT_UPDATE_2026_10_28.md),
[Youmu](YOUMU_OBJECT_UPDATE_2026_10_25.md), [Reimu](REIMU_EVIDENCE.md) and
[Udonge](UDONGE_OBJECT_UPDATE_2026_10_28.md) notes, and the
[source-shape findings](VC8_SOURCE_SHAPE_PATTERNS.md). Exact status belongs in
`matches.csv` and generated [PROGRESS.md](PROGRESS.md), rather than duplicated
handoff tables.
