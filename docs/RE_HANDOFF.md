# TH105 reconstruction handoff

Reconstruct only the original Japanese TH10.5 v1.06a at `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Authored progress](PROGRESS.md) counts accepted function comparisons, not
whole-PE placement, folding, or global-data layout.

## Resume from the live ledgers

The remaining authored functions are listed below. The
[bitmap uploader](BITMAP_TEXTURE_LOADING_2026_10_30.md#exact-reload-the-rle-8-base-before-advancing-bits)
matches all 1,041 bytes of its linked payload, including both dispatches.

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Read [AGENTS.md](../AGENTS.md) (including its commit-subject prefix) and
[BUILD_MATCHING.md](BUILD_MATCHING.md). Build serially with `timeout` and
`nice -n 19`. For a COFF unit, run
`scripts/repo-python scripts/build.py --unit UNIT --compare --json`. For a
linked unit, build with `--unit UNIT --json` and run
`scripts/repo-python scripts/compare-linked-unit.py UNIT --address ADDRESS --json`.
Replay the changed body, owned switch/EH extents and directly affected exact
peers. The opener shares `exact-first-csv-file-loading` with the newly exact
bitmap uploader and other accepted functions. Regenerate progress on
promotions and run `python3 scripts/ci.py` before committing.

Historical scratch directories under `build/` keep their scripts, logs and
sources but no longer their DLLs, maps or objects; rebuild a context from its
recipe when needed (see [local artifacts](ARTIFACTS.md)). The c2 tracers in
`build/tools/` (`c2_trace.py`, `link_trace.py`, `ltcg_trial.sh` and the
probes) are the fastest way to see why VC8 picks a register or an order.

## Remaining work

| Target | Unit | Current comparison and next useful question |
| --- | --- | --- |
| [`0x0041BFA0` package opener](PACKAGE_FILE_ENTRY_2026_10_19.md#the-named-loop-needs-only-its-loop-filename-web-in-ecx) | `exact-first-csv-file-loading` | 2 of 356 bytes: the tail filename is in EAX instead of ECX. A volatile first successor read supplies the missing rotation and matches the last 196 bytes, but replaces the memory compare with a load and test. Look for source that preserves the native guard while advancing the rotation, or leaves ECX available after the checked `_Ptr` load. |
| [`0x00411DF0` accent draw](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md#the-width-and-surface-reads-separate-the-scalar-row-updates) | `gpt-web-text-font-render` | 14 of 417 bytes: the origin subtraction and ascent addition are swapped. Separating the real width and surface reads keeps a scalar row in EBX through both updates, but still loads pitch into a temporary. The widening intrinsic keeps a memory operand but fixes the result in EAX. The remaining question is how to keep the two-operand product in the same EBX row. |
| [`0x004012A0` rectangle](RECTANGLE_PRIMITIVE_2026_10_26.md) | `exact-first-rectangle-primitive` | 22 positions in 395 bytes from a four-byte frame pad. The Scenario chain also pads the native `0x28` line frame to `0x2c` when the line is in CIL. A by-value line record keeps both entry saves without Scenario, but adds outline temporaries. Look for eager saves without changing the scalar calls or either native frame. |

The exact [pair predicates](GROUP_A_PAIR_COLLISION_2026_11_01.md) and
[primary-box traversal](GROUP_A_PRIMARY_COLLISION_2026_10_29.md) are useful
controls for early reference binding without early memory reads. A Microsoft
runtime update is not a compiler update; keep the pinned VC8 SP1 toolchain.
