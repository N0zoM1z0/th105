# TH105 reconstruction handoff

Use only the original Japanese TH10.5 v1.06a at `resources/th105.exe`, SHA-256
`56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The project aims for byte equality across the entire executable. The
[authored-function progress](PROGRESS.md) and `config/matches.csv` are not a
whole-image comparison.

## Resume here

Read [AGENTS.md](../AGENTS.md) and the relevant section of
[BUILD_MATCHING.md](BUILD_MATCHING.md). [ARTIFACTS.md](ARTIFACTS.md) explains
which local inputs are private and how to regenerate missing trial outputs.
For reconstruction or ledger changes, start from the live checkout:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Use the pinned PE or a freshly attested analyzer session. Compile serially
with `timeout` and `nice -n 19`. Replay the affected scopes, including their
owned alignment, tables, relocations and EH. Run `python3 scripts/ci.py`
before committing; use the subject prefix `gpt-6.2-sol: `.

## Start with the Design loader at `0x0040B000`

[`CDesignBase::load`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) has **53 differing
stack displacements across 2,696 bytes**. Storing number spacing before
columns recovers the native spill reuse without moving the instruction
sites or changing the 104-byte standalone initializer. The tied map-pair,
column/list-receiver and width/list-entry colors still need to change order.
The stack-sort model now reproduces all native homes with two reference
count changes plus seed-tie reordering. Every solution adds one reference
to the plain insertion pair; testing the pair's key leaves its reference
count unchanged. A global-class link matches the native type descriptors
as well as the vtable, but leaves the same loader residual. Keep the [exact map insertion](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#checked-node-insertion-is-exact-in-the-loader-link),
the 360-byte gauge callee, and the accepted CSV peers intact.

```sh
timeout 100s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

The second command is expected to report a mismatch. The retained full-link
comparison is `build/design-current/goal-spacing-csv.json`. It includes all
seven switch destinations, 48 calls and 120 EH bytes.

The embedded [global CNumber](DESIGN_NUMBER_LIFETIME_2026_10_21.md#keep-cnumber-at-global-scope)
now matches its 168-byte vtable/RTTI graph in the configured CSV link.
The main loader's 53 stack displacements are unchanged. The same compiler
inputs can now also retain the [complete map erase chain beside insertion](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#retain-the-exact-erase-chain-beside-insertion)
through the real Scenario destructor. The CSV merge retains that chain and
keeps the stock Design node allocator inlined, so the 56-byte node builder
matches beside the 562-byte insert and 695-byte node erase.
`compare-design-map-insert.py --merged-image build/csv-range-merged/merged.dll`
replays both paths in the same image as the CSV range proof.
The [native render providers](GAGE_RENDER_CONTEXT_2026_10_21.md#preserve-the-real-renderers-in-the-design-loader)
also close the five substantial sprite and gauge vslot bodies in the
configured link. The merged CSV proof now includes the real Scenario
caller graph to recover the 107-byte texture binder and keep both range
catches in place. The sprite's [196-byte checked lookup](RESOURCE_HANDLE_TOKEN_2026_11_10.md#use-the-same-unwind-abi-in-the-design-link)
and its 79-byte cleanup also match in both links after preserving the
ordinary ECX lock destructor. Its 95-byte pointer accessor and 117-byte
range failure now match too. The byte-vector input unit uses `/GS` and
matches the same range failure in the merged image. The merged proof now
also checks both 123-byte aligned Design range instantiations called at
`0x0040B3D5` and `0x0040B3DA`. They match the native `0x0040C350`, not
the 117-byte body. The configured link keeps `/OPT:NOICF`; the merge uses
exports only to recover the aligned frames for comparison. The same merged
image now also keeps the [font renderer and its shared string/deque growth](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#share-the-font-and-csv-string-providers-in-one-link).
The renderer and helpers match, while the 1,744-byte parser retains its
31-byte residual.

## Other open comparisons

| Scope | Where to resume |
| --- | --- |
| [Font markup `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#the-remaining-tag-registers-diverge-before-final-scheduling) | **31 / 1,744**. Start with the `<br>` registers at `0x004121AE`; Ruby's cursor save and height divide are separate. The deque and string growth chains already match. |
| [UDP peer tree](NETWORK_UDP_REQUEST_2026_10_16.md#reproduce-the-private-positive-count-node-allocator) | The receive link matches the 56-byte value node builder and 81-byte allocator; the constructor link matches both instances of the 55-byte head builder. A merge keeps the receive side exact but changes constructor unwind state 11's pending-tree receiver from EAX to EDI. |
| [Bitmap upload `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md) | **65 / 1,041**; both switches and the raw direct-color arms match. The unresolved parts are the indexed raw entry and the RLE spills. |
| [Control worker `0x004081E0`](APPLICATION_CONTROL_WORKER_2026_10_16.md#a-local-notifier-reference-restores-the-running-test-in-a-control) | The local notifier matches the 122-byte prefix in a separate control. The [merged application link](APPLICATION_SCENE_LIFECYCLE_2026_10_16.md#link-the-real-application-singleton-and-worker-callees-together) now has the actual singleton and exact worker callees. Its control body is still 790/771; recover the shared notification call, EBX clears and native catch offset. |
| [UDP packet acquire `0x00417660`](NETWORK_UDP_PACKET_ACQUIRE_2026_10_16.md#exact-acquisition-in-the-configured-sender-link) | Closed in the configured sender link: 410 bytes and 88 EH bytes. `compare-network-token-erase.py --packet-allocation` also proves the 95-byte packet append and 80-byte allocator with all six sender peers unchanged. |
| [UDP initializer `0x00412E10`](NETWORK_UDP_INITIALIZE_2026_10_16.md#compare-the-full-initializer-with-the-native-vector-call-and-thread-addresses) | The 441-byte candidate still differs in owner and initial-state register allocation. The separate mixed link closes the vector assignment, erase and growth. [UDP owner destruction](NETWORK_UDP_PACKET_POOL_2026_10_16.md#keep-the-sdk-cleanup-visible-to-ltcg-with-its-ecx-entry) now matches 333 bytes and 289 EH bytes in the lifetime link. |
| [Pointer-vector growth `0x00404530`](VECTOR_INSERT_SHARED_BODY_2026_11_08.md#checked-pointer-vector-support-in-the-sender-link) | The 502-byte growth body matches in a control whose append is 110 bytes. The configured sender keeps the native 100-byte append. To join them, retain the in-buffer source reloads and loop alignment with the exact append. |
| [Package opener `0x0041BFA0`](PACKAGE_FILE_ENTRY_2026_10_19.md#reload-the-offset-output-after-createfilea) | The output-pointer reload restores all 356 bytes of extent. Seven register-encoding differences remain in the collision comparison and output publication; the private `find` stays exact. |

## Recent reproducible helper proofs

- [Scene timeline entry construction](SCENE_TIMELINE_ENTRY_COPY.md): independent color fields restore the 263-byte implicit copy. The exact 1,676-byte loader witnesses the checked list append, construction and both typed deque copy/insert chains in one COFF object (4,863 body and 846 EH bytes). The six affected units remain exact.
- [CSV row append and growth](CSV_FILE_LOADING_2026_10_29.md#the-parsers-nested-row-append-and-growth-match): the exact parser calls `0x0040F840` (152 body and 88 EH bytes), and that exact append calls SDK `_Growmap` at `0x0040FC50` (347 bytes, seven REL32 fields). The same link matches the row copy constructor at `0x004104A0`, its catch and metadata, and the 95-byte range-forwarding wrapper at `0x004105A0`. A separate [split-CIL link](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md#a-split-cil-input-recovers-all-2071-bytes-and-both-rollbacks) reproduces the 2,071-byte insert, 217 EH bytes and both checked copy chains. A larger CIL control crosses the inliner’s 100,000-IL threshold and also matches both string pushes, their constructor and string `_Growmap` in that same image. The merged image also matches CSV load, parse, row append, row growth and row copy through the exact forwarder. `scripts/compare-csv-range-insert.py --build-merged` now rebuilds that context from the tracked units; all 28 exact CSV peers retain their results. The same merge keeps all 26 accepted donor entries exact, including the input update through the real static CRT throw. The configured links have not changed; the native placement and remaining whole-image regions are open.
- [Scene retirement `push_back` `0x004089C0`](APPLICATION_SCENE_LIFECYCLE_2026_10_16.md#call-the-stock-checked-list-append-directly): the stock SDK method matches all 53 bytes through the exact scene commit, without a wrapper or alignment annotation. The control worker's candidate and EH are unchanged in that link.
- [Raw PAT vector assignment `0x00460AD0`](FIGHTER_PAT_RESOURCE_LOADING_2026_10_26.md#copy-assignment-identifies-the-shared-16-byte-allocator-path): `exact-first-fighter-pat-resources` reproduces the 317-byte assignment, clear and unchecked copy. Its call identifies `_Buy` at `0x0040C860`; that body still differs in the zero-capacity return.
- [Tracked-key `_Insert_n` `0x0040A920`](INPUT_TRACKED_KEY_2026_11_04.md#recover-the-one-word-growth-frame-without-shrinking-the-register-saves): `scripts/linked_byte_allocator_origins.py` verifies all 462 bytes, alignment, fill, checked insert and allocator in the exact input context. The COFF `_Xlen` removes outgoing alignment without losing the inherited register saves.
- [UDP peer insertion `0x00416220` and `0x004163A0`](NETWORK_UDP_REQUEST_2026_10_16.md#match-the-checked-multimap-insertion-and-its-red-black-fixup): `scripts/compare-network-peer-insert.py` checks 686 callable bytes, 79 EH bytes and the inside right rotation after building `exact-first-network-rejection`.
- [Archive vector construction rollback](PACKAGE_ARCHIVE_LOADER_CONTEXT_2026_10_19.md#keep-placement-delete-visible-to-the-vectors-rollback): `scripts/check-package-vector-insert.py` checks the insert chain, fill, swap-move and placement delete after building `gpt-web-package-archive-store`. Keep placement delete outside CIL to retain the unwind actions' saved pointers.

These are compiler-owned scopes; leave them out of the authored exact ledger.
