# TH105 reconstruction handoff

The target is the original Japanese TH10.5 v1.06a at `resources/th105.exe`,
SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`.
The goal is byte equality across the entire PE. [Authored progress](PROGRESS.md)
and the verified helper links do not measure final image equality. Native
placement, folding, global data and the final link still need work.

## Before editing

Read [AGENTS.md](../AGENTS.md) and the applicable part of
[BUILD_MATCHING.md](BUILD_MATCHING.md). Run these from the live checkout:

```sh
git status --short --branch
scripts/repo-python scripts/verify-target.py
scripts/repo-python scripts/validate-tracking.py --require-target
scripts/repo-python scripts/report-reconstruction-status.py --category authored --state non-exact --sort size
```

Use pinned PE bytes or a freshly attested analyzer. Build serially with
`timeout` and `nice -n 19`, and replay only the affected extents and consumers.
Run `python3 scripts/ci.py` before committing with `gpt-6.2-sol: `.
[ARTIFACTS.md](ARTIFACTS.md) explains which inputs to preserve and how to
rebuild deleted trial outputs.

## First task: Design loader `0x0040B000`

[`CDesignBase::load`](DESIGN_BASE_LOADER_SOURCE_2026_10_21.md) is the largest
remaining authored nonmatch: **53 stack displacements in 2,696 bytes**. The
fresh baseline matches the seven switch destinations, 48 call relocations
and 120 EH bytes; the first difference is the rectangle seed at `0x0040B0BA`.
Keep the standalone `CNumber::initialize`, the 360-byte gauge callee and the
accepted CSV entries exact.

```sh
timeout 120s nice -n 19 scripts/repo-python scripts/build.py --unit exact-first-csv-file-loading --json
scripts/repo-python scripts/compare-linked-unit.py exact-first-csv-file-loading --address 0x0040B000 --json
```

All four direct calls from `initialize_profile_ui` now use `CDesignBase`.
The 666-byte caller and the five Profile startup/cleanup pairs match in the
CSV/wave link; the unexported loader still has the same 53 differences
(`build/design-profile-cont18/{joined-profile-proof,loader}.json`).
Start with the lifetimes that create stack-color ties. Early token packing
and a direct copy to the output still give the token four presort references;
the existing group order does not move. The inverse
model can reproduce the target homes with a fourth plain-map pair reference
plus another count and seed-order change, but it assumes the existing color
membership. Native code uses a separate list argument. Passing the pair's
member straight to `push_back` loses that storage, while copying the pointer
back with `memcpy` still leaves three pair references in the presort trace.
Moving SDK `insert` to a separate CIL input is also neutral. The selected
`::CDesignBase` now emits the full native 216-byte vtable/RTTI graph through
the real result-screen constructor. Both the normal comparison and this
unexported loader link have the same 53 differences. Sharing the list
append across cases changes the extent; keep the separate appends.

The shared [resource acquisition](HANDLE_MANAGER_ACQUIRE_SOURCE_2026_11_04.md)
called from `0x0040B190` now matches all **364 bytes plus 79 EH bytes** in
the real merge. Wave passes its caller-owned return slot; the three texture
sites still pass locals. The four calls reach one implementation, and the
three smaller callers and the 167-byte release all replay exact. The
loader's next useful scope is its own frame, not acquisition scheduling.

## Next useful scopes

| Scope | Open question |
| --- | --- |
| [Font parser `0x00411FA0`](FONT_MARKUP_FRAME_LIFETIMES_2026_10_22.md#the-remaining-tag-registers-diverge-before-final-scheduling) | **31 / 1,744**. The real merge now reaches the exact CIL font owner and config constructors, configure and destructor from Ruby. The `<br>` register assignment, Ruby cursor save and signed height divide still differ. |
| [Bitmap upload `0x0041AE60`](BITMAP_TEXTURE_LOADING_2026_10_30.md) | **65 / 1,041**. The loader now emits the exact global `CBitmapData` RTTI. Both uploader switches and the raw direct-color arms match; splitting the typed rows still trades WORD latch bytes for worse DWORD stack homes. |
| [Control worker `0x004081E0`](APPLICATION_CONTROL_WORKER_2026_10_16.md) | **769 / 771 bytes** in the real merge. The captured scene gives the native `AND AL,1`. Startup and EH still match; catch and cleanup are two bytes early. Preserve both waits while recovering the BL lifetime and shared notification. |
| [Application bootstrap `0x00407DA0`](APPLICATION_BOOTSTRAP_2026_10_16.md) | **6 / 472**. Only the EAX/EDX encodings of the two virtual initialization calls differ. `WinMain` emits both native manager and fade RTTI graphs. Neither type correction changes the six bytes. |
| [System-effect pool `0x00456B70`](SYSTEM_EFFECT_POOL_SOURCE_2026_11_03.md) | **22 / 499 bytes**. Borrowing the checked slot through the generation update restores the native register roles and both lookups. Only the DWORD slot load's position relative to the generation update still differs. |
| [UDP lifetime and tree erase](NETWORK_UDP_REQUEST_2026_10_16.md#keep-the-erase-boundaries-when-joining-receive-and-lifetime) | The configured owner constructor and destructor are exact. Outlining the actual SDK erase children restores the merged constructor's pending-tree EAX operand in a trial. Verify the complete joined graph before choosing it; the peer range erase still differs. |
| [Package opener `0x0041BFA0`](PACKAGE_FILE_ENTRY_2026_10_19.md#reload-the-offset-output-after-createfilea) | **7 / 356**, all register encodings. Separate the second filename's late lowering from the size/offset registers. The exact private `find` stays in place. |

When working on link integration, start from the [tracked CSV merge](CSV_DEQUE_COPY_ORIGINS_2026_11_03.md):
`scripts/repo-python scripts/compare-csv-range-insert.py --build-merged` rebuilds
the 2,071-byte range insert and its real donor graph. The same DLL supports the
Design tree, font growth and application replays. These proofs retain compiler
ownership and native call roles, but do not close final PE placement.
