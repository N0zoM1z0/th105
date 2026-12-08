# TH10.5 reconstruction handoff

Work against the original Japanese TH10.5 v1.06a `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
See [generated progress](PROGRESS.md) for accepted authored bytes and
[local artifacts](ARTIFACTS.md) for evidence that is not tracked in Git.

## Resume

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
For reconstruction, confirm the worktree, target and live ledgers:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Use the pinned raw PE unless the chosen analyzer session passes the target
and mapped-byte checks. Run VC8 serially with `timeout` and `nice -n 19`.
Replay the edited unit and affected accepted consumers, including their
relocations, dispatch data and EH. Run `python3 scripts/ci.py` before committing
source or ledger changes. Use `gpt-6.2-sol: <summary>` for commits.

## Two LTCG patterns from 2026-12-08

Four UDP functions became exact (`0x004130D0`, `0x00413170`, `0x00416990`,
`0x00416B60`) by moving them into LTCG units and fixing two source details.
Check these first for any network function that is still a COFF probe:

- **Aligned frames:** `and esp,-8` in a UDP stack frame comes from an
  eight-byte-aligned packet object. Use the shared `NetworkUdpPacketStorage`
  (0x420 bytes, payload at +0x1C). The COFF compile of these helpers keeps a
  4-byte-aligned frame. See the
  [shutdown note](NETWORK_UDP_PREPARE_SHUTDOWN_2026_10_16.md#match-through-ltcg-with-eight-byte-aligned-packet-storage-2026-12-08).
- **Out-of-line STL members:** a small LTCG unit inlines template members
  that the whole-program target calls. Declare them `extern template` in the
  authored TU and instantiate them in a COFF file under `src/library/`; see
  the [sender note](NETWORK_WINSOCK_SEND_SERVER_2026_10_16.md#both-senders-are-exact-2026-12-08).
  Shared lock destructors folded at `0x00401870` must be exported
  (`preserve_public_members`) so LTCG keeps their ECX entry.

Open in the same family:
- Probe worker `0x00416F40`: one SIB byte.
- Packet acquire `0x00417660`: 418/410; the STL helpers' private ABIs differ.
- Peer lookup `0x00412A60`: LTCG inlines `_Inc`.
- Send loop `0x00416DB0` and scene commit `0x00408080`: the target does not
  shrink-wrap the callee saves.
- UDP initialize `0x00412E10`: the vector `_Assign_n` ABI differs.

## Operand-order diagnostics (2026-12-08)

When the only differences are base/index order or `add a,b` operand order,
read the `OptLeftWeightTree` weights before trying spellings. In `c2.dll`
the sort key is `OptNodeComplexity << 16 | OptHashNode`:

| Leaf | Low word |
| --- | --- |
| Type-3 temporary | `(symbol << 6) & 0xFFFF` |
| Named local | `(symbol & 0x7FF) << 5` |
| `*local` load | `(((symbol << 6) << 8) + 8) & 0xFFFF` (only the symbol mod 4 matters) |

Tracers:
- COFF: `build/scenario-next/trace_suffix_sort.py`.
- LTCG link: `build/udp-probe-linked/ltcg_sort_trace.py`. It replays a
  unit's `.link.json` under gdb.

Use the logged sorts to compute which renumbering would flip only the
differing sites, then look for a source shape that produces it:
- Scenario sums: 120–296 more named symbols are needed before the
  continuation. See the
  [Scenario note](SCENARIO_COMMAND_UPDATE_2026_10_25.md#the-continuation-sums-need-120296-more-named-symbols-2026-12-08).
- Probe worker: the `slot_10` `_Myfirst` copy must be ≡ 3 (mod 4). See the
  [probe note](NETWORK_UDP_PROBE_WORKER_2026_10_16.md).

## Start with Scenario `0x00458440`

[`CScenarioData::update`](../src/battle/ScenarioCommandUpdate.cpp) is the
largest nonexact authored function. Its selected COFF object has **9 differences
in 6,216 bytes**: 6,121 callable bytes plus dispatch alignment and table.
All 23 destinations, 250 EH bytes and 230 ordered calls match.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
```

A mismatch is expected. The local full EH and ordered-call witness is
`build/scenario-command-work/sol-scenario-coverage.py`; the retained result is
`build/scenario-next/result-remaining-coverage.json`.

- **Result pop `0x00458A57`:** Move the capacity load after the zero-count
  branch while keeping EAX for count, EDX for capacity, ECX for head and
  `ADD EAX,-1`. The earlier SDK pop at `0x0045870E` is the native reference.
  Substituting the same helper at the result site changed one switch
  destination and the exit codegen; keep the selected snapshot and staged word.
- **Continuation upper sums `0x00458F4F` and `0x00458F8B`:** Both follow
  symbol numbering only. A diagnostic probe with 255–285 inline parameters at
  the top of `update()` fixes both and changes nothing else, leaving only the
  pop. Look for a natural source shape that adds a similar number of inline
  symbols before the continuation; the probe itself is inert and not
  selectable. See the
  [Scenario notes](SCENARIO_COMMAND_UPDATE_2026_10_25.md#a-probe-with-about-270-inline-parameters-fixes-both-sums-2026-12-08).

## Other high-priority roots

| Root | Selected baseline and next action |
| --- | --- |
| [Design loader `0x0040B000`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#let-ltcg-see-the-rectangle-fill-without-changing-its-abi) | 88 differences / 2,696 bytes; seven switch destinations and 120 EH bytes match. Keep the genuine cdecl rectangle fill visible to LTCG and the 39-byte gauge setup. Start with the number arm's stack groups: converted spacing shares a word with the list entry, and columns with the list receiver in the target. |
| [Font markup `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#a-typed-parser-call-preserves-the-abi-but-loses-inherited-alignment) | 208 differences / 1,744 bytes in the native-ABI COFF parser linked into `exact-first-text-font-renderer`. The configured linked comparison checks the exact 326-byte renderer; the parser itself is a separate body/EH diagnostic. Preserve the surface row and Ruby range split. Same-input CIL can recover early `new[]` cleanup, but the typed call restores the ABI at the cost of inherited stack alignment. The [accent rasterizer](TEXT_FONT_ACCENT_LIFETIMES_2026_10_22.md#recover-the-gdi-prefix-and-pixel-stores) has 68 differences / 417 bytes. |
| [UDP request `0x00415560`](NETWORK_UDP_REQUEST_2026_10_16.md#capture-the-promoted-payload-size-before-the-callback) | 53 differences / 1,355 COFF bytes; all 38 calls and 39 relocations replay. Keep typed case 5 in the exact receive loop. A direct CIL call restores the `0x468` frame reservation but moves the owner into EDX; do not select it. Trace COFF stack-group sharing and the callback EH-state store. |
| [UDP worker `0x00415D60` and start `0x00415340`](NETWORK_UDP_CONNECTION_2026_10_16.md#give-each-handshake-packet-its-own-aligned-storage) | Worker: 75 differences / 1,009 bytes; preserve the separate aligned packet owners and COFF TU. Focus on the final frame word, WORD reload and first vector check schedule. Start: 272 differences / 542 bytes, all 79 EH bytes match. Start-call changes must preserve receive and MenuConnect. |
| [Bitmap uploader `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md#read-the-indexed-run-length-as-a-byte-field) | 65 differences / 1,041 bytes; both switch tables and direct-color raw paths match. Recover indexed-raw cursor and row stack homes without changing the loader's private call ABI. |

Design and bitmap share the CSV link; build it once, then compare the
selected address (use `0x0041AE60` for bitmap):

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

`exact-first-network-rejection` verifies the already exact receive loop
`0x0041D7C0` (1,424 callable bytes, 14 destinations and 158 EH bytes) and
its accepted linked helpers. Endpoint-list `0x00415C10` is still nonexact;
443 linked bytes vs. 315 native. Do not alter its caller ABI to shape the body.
The CSV deque [range-insert parent `0x00410600`](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#complete-range-insert-parent-2026-12-02)
is compiler-generated, not another authored root.

Other leads: [application worker FP cleanup](APPLICATION_CONTROL_WORKER_2026_10_16.md#the-two-startup-cleanups-merge-in-late-stack-optimization),
[scene commit ESI saves](APPLICATION_SCENE_LIFECYCLE_2026_10_16.md#keep-the-native-outlined-list-insertion),
[bootstrap helpers](APPLICATION_BOOTSTRAP_2026_10_16.md),
[system-effect pool](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md), and
[archive registration](PACKAGE_INDEX_UPDATE_2026_10_19.md).
