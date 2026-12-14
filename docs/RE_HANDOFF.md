# TH105 reconstruction handoff

Reconstruct only the original Japanese TH10.5 v1.06a at `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Authored progress](PROGRESS.md) counts accepted function comparisons, not
whole-PE placement, folding, or global-data layout.

## Resume from the live ledgers

The [boundary and origin review](FINAL_CANDIDATE_REVIEW.md) is complete.
The collision predicates at `0x0046B940`, `0x0046BB10`, and `0x0046BCA0`
were already exact when the latest pass began. That pass promoted the
[server publisher `0x0044F9A0`](SERVER_INPUT_PUBLICATION_SOURCE_2026_11_02.md)
in `bf318c74`. Later checkpoints recorded diagnostics, not new matches.
Use the live ledgers below for the remaining scope.

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Read [AGENTS.md](../AGENTS.md) and [BUILD_MATCHING.md](BUILD_MATCHING.md).
Use pinned PE bytes or a freshly attested analyzer. Build serially with
`timeout` and `nice -n 19`. For a COFF unit, run
`scripts/repo-python scripts/build.py --unit UNIT --compare --json`. For a
linked unit, build with `--unit UNIT --json` when needed and run
`scripts/repo-python scripts/compare-linked-unit.py UNIT --address ADDRESS --json`.
Reuse a linked image only while its provenance is current. Replay the changed
body, owned switch/EH extents and directly affected accepted peers. Regenerate
progress on promotions, run `python3 scripts/ci.py` before committing, and use
`gpt-6.2-sol: ` for commit subjects.

Start with one complete comparison. For the two-byte collision reply, use
`cross-v106a-object-responses`; for bootstrap, use
`exact-first-application-bootstrap-linked`. The package opener, bitmap upload
and Design loader share `exact-first-csv-file-loading`; compare the affected
addresses and their exact consumers rather than rebuilding every unit.

The status command lists configured units. The control worker's configured
unit is a COFF probe; its closest known comparison uses the merged
CSV/application image. See its note and [local artifacts](ARTIFACTS.md) for
rebuilding scratch contexts. Local historical reports may not be present in
another checkout.

## Remaining work

| Target | Current comparison and next useful question |
| --- | --- |
| [`0x0046C930` collision reply](FAMILY1_PAIR_RESPONSE_2026_10_20.md#remaining-0x0046c930-interaction) | Two differences in 164 bytes: `MOV DX` vs `MOVZX EDX`. The analogous TH123 leaf at `0x0047B660` reproduces the same two-byte residual in ECX with adapted natural source. The hitstop field identity and offsets are now recovered in source. A bound effect WORD supplies a second AX definition across the event call, causing Sizeext to widen the debit instead of the hitstop; the extra conversion remains. A read-only trace of the adapted TH123 leaf confirms the same count-gate failure (one CX and one DX definition); checked packing, template access and remaining processor options preserve the residual. The pre-reset 2008 ledger also records the same offset-0x52 residual for the older 164-byte reply at 0x0046BF20, and its archived source reproduces the current residual under RTM/SP1. Prioritize a shared source explanation or an authentic pre-September-2008 compiler revision rather than attributing the pattern to 2011-only changes. The ordinary source and all directly affected exact peers remain verified. |
| [`0x00407DA0` bootstrap](APPLICATION_BOOTSTRAP_2026_10_16.md) | Six differences in 472 bytes at two virtual calls. Early table capture gives the native registers but moves the timestamp store; keep the native IAT calls and store order. |
| [`0x0041BFA0` package opener](PACKAGE_FILE_ENTRY_2026_10_19.md#reload-the-offset-output-after-createfilea) | Seven differences in 356 bytes. Keep the exact private `find`, the second filename load, and the offset-pointer reload after `CreateFileA`. |
| [`0x00473110` Arcade finalizer](ARCADE_ROUND_FINALIZE_SOURCE_2026_11_01.md) | Nine differences across 270 callable and 38 switch bytes. The list/round view is recovered. The remaining choices are costume, rolled-stage and switch registers. |
| [`0x00456B70` system-effect pool](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md) | 22 differences in 499 bytes. The earlier slot read loses EDI; the later read keeps EDI but crosses the generation update. Both checked list lookups and the unwind remain relevant. |
| [`0x004012A0` rectangle](RECTANGLE_PRIMITIVE_2026_10_26.md) | 22 positions in 395 bytes from an extra four-byte frame pad. Scenario supplies the eager saves; the exact Loading Watch and Profile callers do not. The same linked chain pads the otherwise exact line renderer too. |
| [`0x0045D040` sequence advance](SEQUENCE_ADVANCE_DEQUE_CONTROL_2026_10_31.md) | 190 emitted vs 198 native bytes. After the first index push, the instructions and call targets agree when aligned. Both functions share zero after global coloring, but VC8 rematerializes it only in the exact rotation at `0x0045DDA0`. Keep the SDK pop and look for a source-backed change to that lifetime. |
| [`0x004081E0` control worker](APPLICATION_CONTROL_WORKER_2026_10_16.md) | 769 vs 771 in the real merge; the first 118 and all 139 EH bytes agree. Keep the two waits and one `SetEvent`; the target loads its handle separately on each path. |
| [`0x00411FA0` markup parser](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md) | 16 differences in 1,744 bytes, all in the `<br>` cursor update. Both Ruby arms, the renderer and 170 parser EH bytes now agree. |
| [`0x00411DF0` accent draw](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md) | 68 differences in 417 bytes. Work on the raster preheader and the lifetime of Y through the second GDI query. |
| [`0x0041AE60` bitmap upload](BITMAP_TEXTURE_LOADING_2026_10_30.md) | 65 differences across 1,041 compared bytes. Keep both switch tables, direct-color paths and bitmap RTTI. Focus on indexed shift order and WORD spill homes. |
| [`0x0040B000` design loader](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#the-native-number-spill-membership-is-reproducible) | 53 stack displacements across 2,696 compared bytes. The seven switch entries and 120 EH bytes agree. Prioritize a real change to the plain-map pair's lifetime around `0x0040B5B8`; keep the list argument independent. |

The exact [pair predicates](GROUP_A_PAIR_COLLISION_2026_11_01.md) and
[primary-box traversal](GROUP_A_PRIMARY_COLLISION_2026_10_29.md) are useful
controls for early reference binding without early memory reads. A Microsoft
runtime update is not a compiler update; keep the pinned VC8 SP1 toolchain.
