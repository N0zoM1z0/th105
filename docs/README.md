# Documentation

Start with the [handoff](RE_HANDOFF.md) for the current state and open work.
Counts come from the ledgers: see [PROGRESS.md](PROGRESS.md) or run
`scripts/repo-python scripts/report-reconstruction-status.py --summary`.

## Current guides

| Topic | Documents |
| --- | --- |
| Finding code and owners | [Semantic index](SEMANTIC_INDEX.md), [action ids](ACTION_IDS.md), [architecture](ARCHITECTURE.md) |
| Building, playing and checking the game | [Native runtime](NATIVE_RUNTIME.md), [position independence](POSITION_INDEPENDENCE.md), [shared tools and Wine](SHARED_TOOLS.md), [local files](ARTIFACTS.md) |
| Naming and readable source | [Method](SEMANTIC_RECONSTRUCTION.md), [history](SEMANTIC_HISTORY.md), [follow-up](SEMANTIC_FOLLOW_UP.md) |
| Exact matching | [Workflow](RE_WORKFLOW.md), [VC8 build and matching](BUILD_MATCHING.md), [source shapes](VC8_SOURCE_SHAPE_PATTERNS.md), [linked PE units](LINKED_PE_MATCHING.md), [giant roots](GIANT_ACTION_ROOT_PLAYBOOK.md), [owner audits](GIANT_OWNER_AUDIT.md) |
| Large character roots | [Reimu](REIMU_EVIDENCE.md), [Aya](AYA_EVIDENCE.md), [Youmu](YOUMU_ACTION_STATE.md), [Iku](IKU_ACTION_STATE.md) |
| Analysis tools and references | [Tool routing](TOOLS.md), [IDA attestation](IDA_MCP.md), [VC8 manual](VC8_REFERENCE.md), [RTM compiler comparison](VC8_RTM_PROBE.md) |
| Closed reviews | [Final candidates](FINAL_CANDIDATE_REVIEW.md), [scene timeline entry copy](SCENE_TIMELINE_ENTRY_COPY.md) |

## Dated notes

Files named `*_YYYY_MM_DD.md` record one investigation each. Their target
observations (addresses, bytes, control flow and failed trials) still hold. Names,
paths, unit names, counts and "pending" or "nonexact" statuses are those of the
date, unless a status update at the top says otherwise.

To get from a note to the current code, search by address:

```sh
rg -n "0x00412345" src config
```

`config/matches.csv` gives the current unit of each exact function, and
[former names](SEMANTIC_INDEX.md#former-names) maps the older class names. A file
that a note cites but the tree lacks can usually be recovered from Git history.
