# TH105 reconstruction handoff

Reconstruct the original Japanese TH10.5 v1.06a executable only:
`resources/th105.exe`, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The goal is complete byte equality; source presence and diagnostic matches are
not exact credit. Get current totals from the [progress ledger](PROGRESS.md)
or the status command below.

## Resume from the live worktree

Read [AGENTS.md](../AGENTS.md) and the [matching contract](BUILD_MATCHING.md).
For reconstruction, start with:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Use the pinned raw PE unless your analyzer session has passed the target and
mapped-byte checks. Compile serially with `timeout` and `nice -n 19`. Replay
only the changed function and affected consumers, including owned tables,
relocations and EH. Run `python3 scripts/ci.py` before committing reconstruction
changes. Use `gpt-6.2-sol: <summary>` for new commits.

## Start with Scenario `0x00458440`

[`CScenarioData::update`](../src/battle/ScenarioCommandUpdate.cpp) is the
largest nonexact authored body. The selected COFF comparison has **seven
unequal bytes in 6,216**: 6,121 callable bytes plus dispatch alignment and
table. All 23 destinations, 280 relocation fields, 230 ordered calls and 250
EH bytes agree. Local proof: `build/scenario-next/cont6-coverage.json`.

```sh
timeout 90s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-scenario-command-update --compare --json
scripts/repo-python build/tools/canonical_diff.py exact-first-scenario-command-update 0x00458440 --list
```

The first command returns nonzero for the known mismatch. Two sites remain:

- **Result pop `0x00458A57`:** Move the capacity load below the zero-count
  branch while preserving EAX count, EDX capacity, ECX head and `ADD EAX,-1`.
  In the earlier SDK pop at `0x0045870E`, the capacity shift is still
  uncolored after `Color`. The second SDK pop reserves EDX for a shared
  zero. Trace that difference; the selected eager load is already above
  the branch before `Color`, so it is not a final scheduling issue alone.
- **Continuation upper sum `0x00458F4F`:** The converted length reference fixes
  the later `0x00458F8B` sum. The unchanged endpoint still adds into EAX instead
  of ESI. Preserve the checked wait and retreating endpoints while investigating
  that operand order.

See the [Scenario note](SCENARIO_COMMAND_UPDATE_2026_10_25.md) and
[VC8 operand-order tracing](VC8_SOURCE_SHAPE_PATTERNS.md#operand-order-tracing).
The `/EHs` option that matches Boost does not help here: it leaves both
residual sites and increases the Scenario payload from 6,216 to 6,248 bytes.

## Other high-priority roots

| Root | Baseline and next action |
| --- | --- |
| [Design `0x0040B000`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) | **88 / 2,696**. Recover seed/map stack groups, number spacing/column spills and the gauge's delayed indexed load. The range-error helper `0x0040C350` matches in a mixed COFF/CIL witness; it does not fix the loader. Gauge is separately exact at 360 bytes; [CNumber](CNUMBER_INITIALIZER_FRAME_2026_10_21.md) is exact at 104 bytes in its own link. |
| [Font markup `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#compare-the-private-parser-through-its-renderer) | **32 / 1,744** in `exact-first-text-font-renderer`, with all EH, the renderer, and both compared deque entries exact. C2 sorts count before head in the post-`_Growmap` sum. The three tag residuals diverge independently at register allocation; changing the final schedule or swapping SP1 for RTM did not fix them. |
| [UDP request `0x00415560`](NETWORK_UDP_REQUEST_2026_10_16.md#load-the-admission-slot-from-the-checked-vector-storage) | **23 / 1,355** in the local replay of the real `exact-first-network-rejection` link, not a formal linked descriptor for the request. The checked slot SIB and entry `/GS` copy order match. Narrowing the callback's response-code scope recovers the peer-lock unwind and groups the send size with the loop counters, but still leaves the insertion pair separate and worsens the body. Trace the pair's interference with the final send size. The COFF unit separately verifies the thread entry. |
| [Bitmap upload `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md) | **65 / 1,041**. Both switch tables and the raw direct-color arms match. Work on indexed/RLE row and cursor placement without changing the private loader edge. |
| [Control worker `0x004081E0`](APPLICATION_CONTROL_WORKER_2026_10_16.md) | Separate links reproduce the 118-byte startup or the native-sized catch/continuation. A link with exact EH tables still emits two unwanted state stores. Preserve these separate observations; neither alternate build is the full match. |
| [Package opener `0x0041BFA0`](PACKAGE_FILE_ENTRY_2026_10_19.md) | The same CSV link keeps the exact 117-byte `find` and the registration match. Recover the opener's output-pointer lifetime around `SetFilePointer`. |

Design, opener and bitmap share `exact-first-csv-file-loading`; build the
link once, then compare changed addresses with
`scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address ADDRESS --json`.
The exact receive-loop and four helpers have their own comparisons in
`exact-first-network-rejection`. The diagnostic request replay recipe is
`build/receive-next/verify_slot_backing_25.py`; rebuild the formal link and
COFF receive unit before using it.

[Rectangle](RECTANGLE_PRIMITIVE_2026_10_26.md),
[bootstrap](APPLICATION_BOOTSTRAP_2026_10_16.md),
[UDP init](NETWORK_UDP_INITIALIZE_2026_10_16.md) and
[effect pool](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md) summarize the remaining
frame and lifetime work. The reusable alignment, register and sort findings
are in [VC8 source-shape notes](VC8_SOURCE_SHAPE_PATTERNS.md#ltcg-call-graph-diagnostics).
[ARTIFACTS.md](ARTIFACTS.md) tells which local tools and inputs to keep.
Rebuild missing generated units; do not use `--reuse` on removed outputs.

## Origin census (separate from matching)

The original Boost release sources match both large `append_set` overloads
(`0x006AB3F0`, `0x006AAC70`) and the narrow Windows traits construction chain
under `/EHs`, including full cleanup and both local-static string lifetimes.
The existing `/EHsc` units keep their own profiles. The bracket-set chain
from `0x006ADCD0` through `0x006AAA00` to the collation lookup at `0x006A6D20`
now also replays with all EH. `create_startmap`, `unescape_character`, and
`parse_set` match as [complete switch payloads](BOOST_COMPACT_SWITCH_PAYLOAD_2026_10_31.md#three-more-complete-payloads-under-ehs).
The same unit now matches [basic escapes, Emacs classes and primary collation](BOOST_COMPACT_SWITCH_PAYLOAD_2026_10_31.md#basic-escapes-emacs-classes-and-primary-collation),
including complete switch data and EH. The CSV link now matches [package
registration](PACKAGE_INDEX_UPDATE_2026_10_19.md#match-the-private-registration-through-the-exact-archive-loader)
**628/628** through the exact 629-byte archive loader. An inline collision-chain
update gives the append arm the common return. `push_back` at `0x0041C270`
also matches in that link. The separate archive context [matches the 786-byte single-iterator map erase](PACKAGE_MAP_ERASE_ORIGIN_2026_11_01.md#the-single-iterator-erase-matches-in-the-existing-archive-link)
at `0x0041CE40`, including its unwind and throw records; range erase still
emits 270 versus 199 bytes. The downstream [checked vector insertion](PACKAGE_ARCHIVE_LOADER_CONTEXT_2026_10_19.md#keep-the-stack-receiver-and-the-cdecl-allocation-call)
now matches through the 177-byte `insert` and 812-byte `_Insert_n`, including
both catches. The game's alignment context restores the stack receiver;
the real COFF `_Allocate` restores the slow-path call. The [PAT collision
vector](FIGHTER_PAT_RESOURCE_LOADING_2026_10_26.md#four-words-recover-the-raw-collision-vector-insertion)
and [fixed-slot vector](FIXED_SLOT_COPY_LIFETIME_2026_11_01.md#byte-pairs-recover-both-vector-helpers)
also match their insertion bodies and EH. The [CScript map erase chain](SCRIPT_MAP_TIDY_ORIGIN_2026_11_04.md#both-checked-erase-overloads-match-through-the-destructor)
matches both the 199-byte range erase and the 756-byte single erase. COFF
rotations retain their member ABI; the visible cdecl `_Max` keeps the
header pointer live. Keep Scenario and Design as the largest nonexact
authored priorities.

The last full audit reported stale anchors for the select-base constructor,
two receive-link allocator lists and network tree erase. This did not block
focused comparisons. Do not run `scripts/function-origins.py --check` for
ordinary reconstruction; it takes 15–20 minutes and several GB. If working
on origins, run it alone. The pending SDK identities `0x0040DC40`,
`0x0040DC80` and `0x0040DD60` have their direct edges from the exact
`0x0040D3F0` caller at `0x0040D505`, `0x0040D50F` and `0x0040D519`.
