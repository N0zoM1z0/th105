# TH105 reconstruction handoff

The target is the original Japanese TH10.5 v1.06a at `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
[Authored progress](PROGRESS.md) counts accepted function comparisons, not
whole-PE equality. The final link still needs native code placement, folding
and global data layout.

## Resume reconstruction

Read [AGENTS.md](../AGENTS.md) and the applicable part of
[BUILD_MATCHING.md](BUILD_MATCHING.md). Check the live scope before editing:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/report-reconstruction-status.py --summary
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Use pinned PE bytes or a freshly attested analyzer. Build serially with
`timeout` and `nice -n 19`, and replay only the affected extents and consumers.
Run `python3 scripts/ci.py` before committing with `gpt-6.2-sol: `.
[ARTIFACTS.md](ARTIFACTS.md) explains which inputs to preserve and how to
rebuild deleted trial outputs.

The CV3 reader `0x00419590` now matches its full 247-byte body and 79-byte
cleanup graph; the wave dispatcher, RIFF reader and wave-service consumers
still match. The gamepad enumeration callback `0x0040D9F0` also matches all
334 bytes with its private SDK call transport. See [wave resource dispatch](WAVE_RESOURCE_DISPATCH_2026_10_31.md#cv3-reader-exact)
and [gamepad bootstrap](DIRECTINPUT_GAMEPAD_BOOTSTRAP_2026_10_30.md#keep-the-first-checked-lookup-inline-and-the-later-four-out-of-line).
The [mouse initializer `0x0040D810`](DIRECTINPUT_MOUSE_SOURCE_2026_10_30.md)
also matches its 282-byte body, with the real bootstrap caller and exact
22-byte property-error reporter. The [UDP initializer `0x00412E10`](NETWORK_UDP_INITIALIZE_2026_10_16.md#preserve-the-shared-deque-cleanups-ecx-entry)
now matches 441 bytes by keeping the real deque cleanup's shared ECX entry.
Both MenuConnect callers still match. The [D3D listener removal `0x00414D50`](D3D_LISTENER_REMOVAL_2026_10_29.md)
now matches all 140 bytes with one private, typed entry shared by the effect
and application shutdown callers. Both callers and the SDK erase match in
the same link.

## First task: Design loader `0x0040B000`

[`CDesignBase::load`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) is the largest
remaining authored nonmatch: **53 differing stack-displacement bytes** in
2,666 callable bytes plus 30 bytes of alignment and switch data. The first
is the rectangle seed store at `0x0040B0BA`. All seven switch entries, 48
relative calls, 17 absolute operands and 120 EH bytes replay. The command
below should report `mismatch` and exit 1 on this baseline.

```sh
timeout 120s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

Start with map insertion in the plain-object arm (entry `0x0040B5B8`). Keep
its list argument independent of the map pair. The [C2 color trace and inverse
model](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md#the-native-number-spill-membership-is-reproducible)
point to color creation order and reference counts, assuming the current
memberships. A direct `push_back(value.second)` gains a pair reference but
loses the separate list slot; copying it back or outlining SDK `insert`
does not help. Test the lifetime before the color pass rather than shuffling
declarations or retuning the already exact resource acquisition.

Keep the standalone `CNumber::initialize`, 360-byte gauge callee and accepted
CSV entries exact. The unexported loader has the same residual through the
result-screen vtable and the four direct Profile calls. The 666-byte Profile
caller and five startup/cleanup pairs match in the CSV/wave link; its CIL
control grows the caller to 747 bytes without changing the loader. Keep the
selected native COFF caller for that proof.

## Next useful scopes

| Scope | Remaining differences or boundary |
| --- | --- |
| [Font parser `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#the-remaining-tag-registers-diverge-before-final-scheduling) | **31 / 1,744**. The real merge now reaches the exact CIL font owner and config constructors, configure and destructor from Ruby. The `<br>` register assignment, Ruby cursor save and signed height divide still differ. |
| [Bitmap upload `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md) | **65 / 1,041**. The loader now emits the exact global `CBitmapData` RTTI. Both uploader switches and the raw direct-color arms match; splitting the typed rows still trades WORD latch bytes for worse DWORD stack homes. |
| [Control worker `0x004081E0`](APPLICATION_CONTROL_WORKER_2026_10_16.md) | **769 emitted, 771 target** in the real merge. The first 118 bytes and 139 EH bytes match. The 78-byte catch and continuation match only after rebasing from two bytes early. Preserve both waits while recovering the BL lifetime and shared notification. |
| [Application bootstrap `0x00407DA0`](APPLICATION_BOOTSTRAP_2026_10_16.md) | **6 / 472**. Only the EAX/EDX encodings of the two virtual initialization calls differ. `WinMain` emits both native manager and fade RTTI graphs. Neither type correction changes the six bytes. |
| [System-effect pool `0x00456B70`](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md) | **22 / 499 bytes**. Borrowing the checked slot through the generation update restores the native register roles and both lookups. Only the DWORD slot load's position relative to the generation update still differs. |
| [UDP lifetime and tree erase](NETWORK_UDP_REQUEST_2026_10_16.md#keep-the-erase-boundaries-when-joining-receive-and-lifetime) | The configured owner constructor and destructor are exact. Outlining the actual SDK erase children restores the merged constructor's pending-tree EAX operand in a trial. Verify the complete joined graph before choosing it; the peer range erase still differs. |
| [Package opener `0x0041BFA0`](PACKAGE_FILE_ENTRY_2026_10_19.md#reload-the-offset-output-after-createfilea) | **7 / 356**, all register encodings. Separate the second filename's late lowering from the size/offset registers. The exact private `find` stays in place. |
| [Group A/B interaction `0x0046C930`](FAMILY1_PAIR_RESPONSE_2026_10_20.md) | **2 / 164**, both in the same WORD-load opcode. RTM and a small LTCG link retain the nonmatch. A promoted reference restores `movzx` but swaps ECX/EDX and alters scheduling. |
| [Arcade finalization `0x00473110`](ARCADE_ROUND_FINALIZE_SOURCE_2026_11_01.md) | **9 / 308**, all register encodings. Common stage and BGM publication restores separate cleanups and the native prologue and switch. Focus on the costume byte, rolled-stage result and switch index. |

For link integration, start from the [tracked CSV merge](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md):
`scripts/repo-python scripts/compare-csv-range-insert.py --build-merged` rebuilds
the 2,071-byte range insert and its real donor graph. Reuse that DLL for
Design tree, font growth and application replays when those scopes change.
