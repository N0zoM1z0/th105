# TH105 reconstruction handoff

Work only on the original Japanese TH10.5 v1.06a at `resources/th105.exe`
(SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`).
Follow [AGENTS.md](../AGENTS.md). The [progress page](PROGRESS.md) counts exact
functions, not whole-PE placement, global storage or playable builds.

## Resume here: game linkage

```sh
scripts/repo-python scripts/probe-game-link.py
```

This compiles a WinMain-rooted selection of real providers with VC8 SP1 `/GL`
and tries a Windows executable link. It never uses comparison bindings or
forces unresolved references. It expects the x86 MinGW DirectX import
libraries (see `--dx-lib-dir`). The current 46-source selection compiles, but
LINK reports 241 unresolved externals and produces no game EXE. The next
linker's `build/game-link/application/link.log` is the working list, not an
inventory of missing game functions.

The window callback now uses `ApplicationState` at `0x00702820` rather than
its own undefined view. All six comparisons in
`exact-first-application-window-messages` still match, including the handler's
switch payload (`build/game-link/window-messages-exact.json`).
`src/platform/ApplicationStartupData.cpp` supplies the startup strings, GUIDs
and zero-initialized path/window cells missing from the comparison-only graph.
Its native object matches all 25 constant payloads and four zero-storage
symbols against the original PE (`build/game-link/startup-data-check.log`).

Start the next ownership pass with scene ID 1: the factory wants `Opening`,
but the constructor/update, lifetime and render files use separate class
views. Join the actual constructor, destructor, virtual slots and embedded
render cluster before binding the other scene shells. Keep using exact
comparisons for every affected unit; do not fill the runtime link with stubs.

A separate VC8-built package-reader EXE ran under the repository's private
Wine smoke prefix and passed mount, collision head/retry, decoded reads and
missing-entry checks on synthetic data (`build/game-link/package-run.log`).
For a title/menu smoke with the game EXE, stage the original `th105b.dat` and
`th105a.dat` beside it; `th105c.dat` is optional. No local installation with
those archives was found. Do not use the target executable in place of the
rebuilt game or commit any game data.

## Paused: last function match

[`open_package_file_entry` (`0x0041BFA0`)](PACKAGE_FILE_ENTRY_2026_10_19.md)
is still non-exact. The current strict replay reproduced the two differences
at `0x0041C04C` and `0x0041C04E` across 356 bytes; its four selected peers
remain exact (`build/gpt-6.2-sol-package-opener/frontier-lifetime/baseline.json`).
RTM and a separate real CRC provider did not improve the retry allocation.
See the opener note for where to resume if per-function matching is reopened.
