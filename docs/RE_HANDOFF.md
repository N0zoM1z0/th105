# TH10.5 reconstruction handoff

Target: original Japanese TH10.5 v1.06a, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
Follow [AGENTS.md](../AGENTS.md) and [shared tools](SHARED_TOOLS.md).
Commit subjects use `gpt-6.1-sol: <summary>`. Keep compiler/analyzer jobs serial.

## Working-tree state

The current checkpoint retains the actual `CDesignObjectBase *` list/map and
shared cleanup owner for `CDesignBase::load`. The previously unretained object
model is now reconciled with lookup/render views and native STL bindings. Its
80 affected units / 137 accepted functions replayed exact.

Preserve these unrelated, pre-existing changes:

- `src/characters/SuikaControlMode.cpp`
- `src/characters/SuikaControlMode.hpp`
- `build/suika-control-work/` and `build/suika-control-current.json`, if present.

Other private worktrees and analyzer projects remain untouched. Storage and
retention guidance is in [ARTIFACTS.md](ARTIFACTS.md).

## Resume CDesignBase::load at 0x0040B000

The target owns 2,666 callable bytes and a complete 2,696-byte switch payload.
The selected unit remains `exact-first-csv-file-loading`. Actual cleanup and a
native `ScenarioResultResource` destructor recover all four map-insertion calls.
A shared coordinate temporary now reproduces the complete 46-byte GS handler
at `6BE6A6`, including the native `-3F4/-3F8` frame offsets.

Current source: 2,639 callable bytes / 851 instructions and a 2,668-byte payload.
The strict whole-root comparator first rejects unreachable alignment before
the texture loop. File/vector cleanup homes remain `-3A4/-3D8` instead of
`-3A8/-3D0`, and vector cleanup still uses ESI instead of ECX. The target keeps
`this` in ESI at entry; source keeps zero there across both loops. Investigate
that lifetime and the resulting list-tail sharing. Merely moving the real
texture-loop index initialization earlier produces identical code.

The selected context preserves texture loading at 99/99, handle assignment at
105/105, map insertion at 224/224 and right rotation at 82/82. The latter
compiler-helper diagnostics add no authored credit. Current source and evidence,
closed controls and the remaining number-initializer boundary are described in
[the loader note](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md).

The full affected replay is `build/design-load-work/owner-consumer-replay.json`;
its selection and empty failure list are beside it. The one discovered stale
weather-initializer binding now names the actually emitted unsigned-vector
specialization; its full 941-byte caller passes. Canonical exact totals remain
in the ledgers:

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

The second command currently rejects source unreachable bytes before reaching
its EH comparison. Acceptance still needs complete code, switch data,
relocations, handler, funclets and metadata equality.
Use hash-attested raw PE evidence, or attest a fresh Factory-native IDA session
before using its semantics. No reconstruction compiler job remains running.

For other frontiers, consult the individual [Alice](ALICE_OBJECT_UPDATE_2026_10_28.md),
[Youmu](YOUMU_OBJECT_UPDATE_2026_10_25.md), [Reimu](REIMU_EVIDENCE.md) and
[Udonge](UDONGE_OBJECT_UPDATE_2026_10_28.md) notes, and the
[source-shape findings](VC8_SOURCE_SHAPE_PATTERNS.md). Exact status belongs in
`matches.csv` and generated [PROGRESS.md](PROGRESS.md), rather than duplicated
handoff tables.
