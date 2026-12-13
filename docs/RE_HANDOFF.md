# TH105 reconstruction handoff

Work against the original Japanese TH10.5 v1.06a at `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Authored progress](PROGRESS.md) counts accepted function comparisons, not
whole-PE placement, folding, or global-data layout.

## Resume from the live inventory

Read [AGENTS.md](../AGENTS.md) and the relevant part of
[BUILD_MATCHING.md](BUILD_MATCHING.md), then choose one scope:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

The last command lists each remaining address and its configured match unit.
Use pinned PE bytes or a freshly attested analyzer, and build serially with
`timeout` and `nice -n 19`. For one COFF unit, use
`scripts/repo-python scripts/build.py --unit UNIT --compare --json`. For a
linked unit, build with `--unit UNIT --json`, then use
`scripts/repo-python scripts/compare-linked-unit.py UNIT --address ADDRESS --json`.
An existing linked image can be reused if its provenance is current. Rebuild
and compare only the changed extent and affected accepted consumers, including
owned switch and EH bytes. Run `python3 scripts/ci.py` before committing with
`gpt-6.2-sol: `. See [local artifacts](ARTIFACTS.md) for rebuild instructions.

## Where to resume

Finish boundary and origin review before tuning the remaining authored bodies.
The [candidate review notes](FINAL_CANDIDATE_REVIEW.md) record the evidence for
resolved batches. Start with the live `--category review` list and the raw PE
boundary audit; don't treat a RET scan as proof of switch or EH ownership.
Most remaining review entries already have a bounded body; the open question
is whether the small wrappers were authored or emitted from SDK calls. The
review also found one source-missing authored entry, the GameConfig defaults
constructor `0x00427700`. Include it in the matching phase.

**Design loader `0x0040B000`.** The complete selected CSV link differs in 53
stack displacements, starting at the rectangle seed store `0x0040B0BA`.
Its seven switch entries and 120 EH bytes agree. Start at map insertion in
the plain-object arm (`0x0040B5B8`): keep the list argument independent of
the map pair. The [color trace and inverse model](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#the-native-number-spill-membership-is-reproducible)
point to color creation order and reference counts, not merely declaration
order. Preserve the exact number initializer, gauge callee and CSV consumers.
For shared CSV evidence, `scripts/repo-python scripts/compare-csv-range-insert.py
--build-merged` rebuilds the range-insert image and its donor graph.

**Smallest residuals.** For the [collision reply `0x0046C930`](FAMILY1_PAIR_RESPONSE_2026_10_20.md#where-vc8-widens-a-matching-word-copy),
the ordinary 164-byte build differs only in the WORD-load opcode. The real
dispatch chain changes nothing. `Sizeext` widens two same-register WORD
loads in the exact geometry preparation but sees only one DX write here.
A promoted reference gets the width but not the register; retain the native
frame reload after the debit. The sibling `0x0046CA80` is already exact.
The [bootstrap `0x00407DA0`](APPLICATION_BOOTSTRAP_2026_10_16.md) has six
bytes left in two virtual calls; preserve the real RTTI, thread entries and
timestamp-store order. The [opener `0x0041BFA0`](PACKAGE_FILE_ENTRY_2026_10_19.md#reload-the-offset-output-after-createfilea)
has seven register differences; keep the exact private `find` and separate
the second filename load from size/offset publication. The [Arcade finalizer
`0x00473110`](ARCADE_ROUND_FINALIZE_SOURCE_2026_11_01.md) has nine register
encodings left across its 308-byte comparison; keep the shared stage/BGM
publication and full switch payload.

| Other scope | What to preserve and investigate |
| --- | --- |
| [Font parser](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md) and [accent draw](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md) | Parser: line cursor, Ruby save and signed divide. Accent: raster preheader and row lifetimes. Replay the accepted font owners if their shared source changes. |
| [Bitmap upload](BITMAP_TEXTURE_LOADING_2026_10_30.md) | Keep both switch tables, the direct-color paths and global bitmap RTTI. Isolate the raw cursor and WORD spill homes. |
| [Control worker](APPLICATION_CONTROL_WORKER_2026_10_16.md) | 769 bytes against 771 in the real merge. First 118 bytes and 139 EH bytes agree; the catch matches only when rebased from two bytes early. Preserve the two waits and one notification. |
| [System-effect pool](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md) | Late recycled-slot read restores the register roles but leaves 22 bytes. The exact weather pool explains why the early read loses EDI in the system pool. |
| [Server publisher](SERVER_INPUT_PUBLICATION_SOURCE_2026_11_02.md) | Real VC8 short-deque insertions restore both tail calls in CIL and reproduce the 407-byte COFF candidate against 409 native. Work on the masked sample and stack homes, not merged send sites. |
| [Pair predicates](GROUP_A_PAIR_COLLISION_2026_11_01.md) and [primary box](GROUP_A_PRIMARY_COLLISION_2026_10_29.md) | Keep ECX and both stack arguments. Pair predicates need the ESI save/load between the count comparison and branch; the primary traversal needs its stack-index lifetime. |
| [Rectangle draw](RECTANGLE_PRIMITIVE_2026_10_26.md) | The real binder chain gives both native register saves. The remaining 22 positions come from one extra four-byte frame pad; do not replace the vertex storage with the miscompiled array cast. |
| [Fighter sequence advance](SEQUENCE_ADVANCE_DEQUE_CONTROL_2026_10_31.md) | Keep the actual SDK pop and the ECX entry. The exact rotation neighbor is the control for the immediate zero encodings. |
