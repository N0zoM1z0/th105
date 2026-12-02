# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The reconstruction checkpoint is `8a7d53b9`, which recovers mixed COFF/CIL
runtime boundaries for `CDesignBase::load`. The subsequent shared object-type
experiment was rolled back for handoff because its affected-consumer replay
was unfinished. Its private recipe and best candidate remain available.

Preserve these unrelated, pre-existing changes:

- `src/characters/SuikaControlMode.cpp`
- `src/characters/SuikaControlMode.hpp`
- `build/suika-control-work/` and `build/suika-control-current.json`, if present.

Other private worktrees and analyzer projects remain untouched. Storage and
retention guidance is in [ARTIFACTS.md](ARTIFACTS.md).

## Resume CDesignBase::load at 0x0040B000

The target owns 2,666 callable bytes and a complete 2,696-byte switch payload.
The selected unit is `exact-first-csv-file-loading`. Its current source produces
2,504 callable bytes / 799 instructions and a 2,532-byte switch payload. Strict
comparison reaches the real EH-handler mismatch, with source frame offsets
`-3FC/-400` versus native `-3F4/-3F8`.

Checkpoint `8a7d53b9` preserves texture load `404C90` at 99/99, handle assignment
`40C2E0` at 105/105, and the seven-argument tile call. Its 64 affected accepted
functions and basic CI passed. Current totals come from the canonical ledgers:

```bash
scripts/repo-python scripts/report-reconstruction-status.py --summary
```

The next useful input is the **unretained** owner-lifetime experiment:
`build/design-load-work/ScenarioContextActualObjects*`. A real COFF scenario
result destructor, ordinary base-pointer containers and the observed float
spacing temporary produce 2,654 callable bytes / 851 instructions and a
2,684-byte switch payload. All four native map-insert call sites are present.
The complete 224-byte map insertion helper and 82-byte right rotation match.
EH storage still differs, and the shared-header experiment has not passed its
80-unit / 137-accepted-function consumer replay. Do not treat it as selected
source or an accepted loader. The detailed findings, commands and remaining
questions are in [the loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).

Start by reviewing that recipe and the map/frame evidence. If promoting the
actual object-pointer model, reconcile the existing lookup/render views and
mangled STL bindings, then replay its affected accepted consumers. Continue
this bounded function before choosing another reconstruction frontier.

## Validation and other work

Before new reconstruction changes, run the three preflights in AGENTS.md.
For the selected loader context:

```bash
scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

The second command currently fails EH-handler equality. Acceptance still needs
complete code, switch data, relocations, handler, funclets and metadata equality.
Use hash-attested raw PE evidence, or attest a fresh Factory-native IDA session
before using its semantics. No reconstruction compiler job remains running.

For other frontiers, consult the individual [Alice](ALICE_OBJECT_UPDATE_2026_10_28.md),
[Youmu](YOUMU_OBJECT_UPDATE_2026_10_25.md), [Reimu](REIMU_EVIDENCE.md) and
[Udonge](UDONGE_OBJECT_UPDATE_2026_10_28.md) notes, and the
[source-shape findings](VC8_SOURCE_SHAPE_PATTERNS.md). Exact status belongs in
`matches.csv` and generated [PROGRESS.md](PROGRESS.md), rather than duplicated
handoff tables.
