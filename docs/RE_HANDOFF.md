# TH105 reconstruction handoff

Work against the original Japanese TH10.5 v1.06a only: `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The objective is executable-wide byte equality, not just the current authored
matches. Use [PROGRESS.md](PROGRESS.md) and `config/matches.csv` for the exact
ledger.

## Resume from the live worktree

Read [AGENTS.md](../AGENTS.md) and [BUILD_MATCHING.md](BUILD_MATCHING.md).
For reconstruction work (not prose edits), start with:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Use the pinned raw PE or a freshly attested analyzer session. Compile serially
with `timeout` and `nice -n 19`. Replay only affected units, including owned
alignment, tables, relocations and EH. Run `python3 scripts/ci.py` before
committing reconstruction changes. Commit subjects start with `gpt-6.2-sol:`.
See [ARTIFACTS.md](ARTIFACTS.md) for local inputs and rebuild instructions.

## Active frontier: Design loader `0x0040B000`

[`CDesignBase::load`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) is the largest
nonexact authored body: **53 differences in 2,696 bytes**. Direct gauge
publication restores both memory dependencies and the complete 65-byte
position/flip read without moving the gauge call. The remaining differences
are stack displacements. Work on the number spill groups and the ordering of
the equal-weight map and scalar colors. Preserve the 360-byte gauge callee,
the 104-byte CNumber initializer and the shared CSV peers. The loader's
[checked map insertion](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#checked-node-insertion-is-exact-in-the-loader-link)
now matches all 562 bytes and 79 EH bytes. Its inside rotations remain
outlined; the outer rotations are part of the fixup. This leaves the
loader's 53 differences unchanged.

```sh
timeout 100s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

The comparison returns nonzero for the known mismatch. The latest full link
receipt is `build/design-current/cont38-linked-csv.json`; the 27 exact
entries and the Design, bitmap upload and package opener candidates are
unchanged from the previous replay. Recheck the separate gauge or CNumber
units if their own source inputs change.

## Other difficult roots

| Root | Current baseline and next question |
| --- | --- |
| [Font markup `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#borrow-the-stock-deque-count-for-the-two-argument-taking-tags) | **31 / 1,744**. Borrowing the count for both argument-taking tags fixes the deque `LEA` with the stock constructor. The remaining differences begin at `<br>` register allocation, `0x004121AE`. The [deque growth and both throw paths](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#replay-the-parsers-complete-deque-growth-chain) now match in the actual renderer link. |
| [UDP request `0x00415560`](NETWORK_UDP_REQUEST_2026_10_16.md#load-the-admission-slot-from-the-checked-vector-storage) | **23 / 1,355**. The [checked multimap insert and fixup](NETWORK_UDP_REQUEST_2026_10_16.md#match-the-checked-multimap-insertion-and-its-red-black-fixup) now match **686 callable bytes plus 79 EH bytes**. The node builder and allocator remain nonexact. In the request itself, resolve interference between the admission pair and final send size. |
| [UDP initializer `0x00412E10`](NETWORK_UDP_INITIALIZE_2026_10_16.md#compare-the-full-initializer-with-the-native-vector-call-and-thread-addresses) | The 441-byte candidate still differs in owner/initial-state register allocation. The separate mixed worker link now matches the assignment, range erase and complete growth chain. |
| [Bitmap upload `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md) | **65 / 1,041**. Both switches and raw direct-color arms match. The shared direct-format row takes the incoming `bits` slot before the WORD index or DWORD stride can use it. Splitting declaration scopes did not change that choice. |
| [Control worker `0x004081E0`](APPLICATION_CONTROL_WORKER_2026_10_16.md) | Separate linked controls recover the 118-byte startup or the catch/continuation. The exact EH-table control adds two unwanted state stores. |
| [Package opener `0x0041BFA0`](PACKAGE_FILE_ENTRY_2026_10_19.md) | Keep the CRC, the exact 117-byte `find` and the registration chain; recover the output offset reload around `SetFilePointer`. |

## Recent exact checkpoints

- [Tracked-key vector growth `0x0040A920`](INPUT_TRACKED_KEY_2026_11_04.md#recover-the-one-word-growth-frame-without-shrinking-the-register-saves): **462 callable bytes plus two alignment bytes**. Keep inherited alignment for the register saves, but remove the outgoing alignment edge by compiling the length failure in COFF. The checked insert, fill, allocator and input roots remain exact.
- [Archive vector construction rollback](PACKAGE_ARCHIVE_LOADER_CONTEXT_2026_10_19.md#keep-placement-delete-visible-to-the-vectors-rollback): the fill and swap-move helpers, checked forwarder and SDK placement delete add **523 callable bytes plus 314 EH bytes**. Keep placement delete outside CIL to retain the rollback's saved pointers. The complete vector insertion and archive lifecycle proofs stay exact.
- [Markup string growth `0x00402430`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#string-growth-retains-its-allocation-retry-and-rethrow): **315 callable bytes and 167 EH bytes** match, including both catches and the retry continuation. The checked allocator must keep its ordinary call boundary while inlining the SDK `_Allocate<char>` behind it.
- [Boost collation erase `0x006AA6F0` and range erase `0x006B1640`](BOOST_REGEX_LIBRARY_ORIGINS_2026_10_31.md#match-the-complete-collation-erase-chain-in-ordinary-coff): **707 and 201 callable bytes** match. Keep the stock helpers visible in the range instantiation; outline only the pair destructor. The ten bodies total 1,440 callable bytes, plus both 79-byte EH graphs.
- [Archive map insertion `0x0041C690`](PACKAGE_INDEX_UPDATE_2026_10_19.md#match-the-complete-node-insertion-and-constructor): **576 callable bytes and 79 EH bytes** match, along with the 99-byte node constructor. The native right rotation is outlined only for an inside child. The allocating wrapper at `0x0041CDB0` is still 130/140 bytes including its catch.
- [UDP endpoint-vector growth `0x004165F0`](NETWORK_UDP_RECEIVE_HELPERS_2026_10_30.md#endpoint-vector-growth-and-range-erase): **567 callable bytes and 177 EH bytes** match. The checked append, insert, range erase and small move/copy/fill bodies bring the chain to **1,204 callable bytes** plus alignment. All five authored receive peers stay exact.
- [UDP peer-vector growth `0x00413EC0`](NETWORK_UDP_INITIALIZE_2026_10_16.md#exact-peer-vector-growth-through-the-mixed-worker-link): **590 callable bytes**, two alignment bytes and **177 EH bytes** match. Reallocation uses const sources; the two mutable in-place moves remain outlined.
- [Boost parser's alternate-jump vector `0x006A6160`](BOOST_REGEX_LIBRARY_ORIGINS_2026_10_31.md#alternate-jump-vector-growth): **560 callable bytes plus 131 EH bytes** match in the checked `/EHs` build, through the exact `parse_alt` → `push_back` → `insert` chain. The parser uses `vector<long>`; the earlier pointer-vector signatures match the shared code shape.
- [Pointer-vector support in the sender link](VECTOR_INSERT_SHARED_BODY_2026_11_08.md#checked-pointer-vector-support-in-the-sender-link): append, checked insert, fill and in-buffer move match **308 callable bytes plus 44 alignment bytes**. The 502-byte growth `0x00404530` still needs both fill calls without an extra frame word.
- [Scalar vector growth `0x0040E060`](VECTOR_INSERT_SHARED_BODY_2026_11_08.md#complete-scalar-growth-at-0x0040e060): **475 bytes** and all 12 calls match in the BGM stream link. Keep the allocator forwarding member inline and use the ordinary COFF `_Allocate` entry.
- [Gamepad vector growth `0x0040E240`](DIRECT_INPUT_SHUTDOWN_SOURCE_2026_10_31.md#exact-gamepad-growth-through-the-bootstrap-link): **715 callable bytes**, five alignment bytes and **177 EH bytes** match in the configured bootstrap link. Keeping the length failure out of CIL restores the two separate fill calls.
- `90695ece`: [Scenario `0x00458440`](SCENARIO_COMMAND_UPDATE_2026_10_25.md),
  **6,121 callable bytes**, **6,216 with switch data**, and **250 EH bytes**.
  Reusing the storage-pointer local fixes both continuation additions.
- `8317ddc5`: [Package registration `0x0041BCF0`](PACKAGE_INDEX_UPDATE_2026_10_19.md#match-the-private-registration-through-the-exact-archive-loader),
  **628 bytes plus 130 EH bytes**, through its exact 629-byte archive loader.
  The archive context independently verifies the vector insertion chain.
- Compiler/library exclusions are separate from authored matches. Use the
  relevant rule in `config/function-origin-rules.toml`; do not run the full
  origin audit as a routine reconstruction gate.
