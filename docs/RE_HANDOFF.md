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
libraries (see `--dx-lib-dir`). The current 59-source selection compiles, but
LINK ends with 252 unresolved references and produces no game EXE. Adding the
real timeline providers exposed more transitive dependencies. Use
`build/game-link/application/link.log` as the working list.

Use TH08's native Windows bring-up as the integration model: one real
source owner per object and a gameplay smoke separate from exact comparison.
As in TH20, the linker now gets the original icon, icon group and manifest
from the hash-checked target, as an ignored `.res` file. A VC8 smoke link
reproduced all three resource payloads (`build/game-link/resources/resource-check.log`).

The window callback now uses `ApplicationState` at `0x00702820` rather than
its own undefined view. All six comparisons in
`exact-first-application-window-messages` still match, including the handler's
switch payload (`build/game-link/window-messages-exact.json`).
`src/platform/ApplicationStartupData.cpp` supplies the startup strings, GUIDs
and zero-initialized path/window cells missing from the comparison-only graph.
Its native object matches all 25 constant payloads and four zero-storage
symbols against the original PE (`build/game-link/startup-data-check.log`).

Scene ID 1 now constructs the real `Opening`: one type owns construction,
update, render, teardown and the timeline cluster. The factory's Opening
constructor reference resolves, `CSceneBase` reads the live application fade
pointer, and the startup callback interfaces no longer reference undefined
base implementations. Focused reports are under `build/game-link/scene-owner/`,
including the six Opening vtable slots, the shared constructor/destructor EH
and both complete timeline switch payloads.

The original Japanese installation is available locally. The standalone
VC8-built archive smoke mounted `th105b.dat`, `th105a.dat` and `th105c.dat`
under Wine and read the opening script entry (`opening.cv0`, 10,587 bytes;
`build/game-link/scene-owner/installed-run.log`). The DAT links are staged
privately under `build/game-link/installed-data/`. Use them after the game
links; do not run the shipped executable in place of the rebuilt game or
commit the assets.

Next, resolve one startup provider group at a time. The link still has missing
owners in render/input/audio, and VC8 reports conflicting `CSelect` RTTI from
the constructor and derived-scene views. Unify that type before treating any
linked image as runnable. For the first end-to-end smoke, launch the rebuilt
EXE under Wine, wait for the title menu, and enter one local match.

## Paused: last function match

[`open_package_file_entry` (`0x0041BFA0`)](PACKAGE_FILE_ENTRY_2026_10_19.md)
is still non-exact. The current strict replay reproduced the two differences
at `0x0041C04C` and `0x0041C04E` across 356 bytes; its four selected peers
remain exact (`build/gpt-6.2-sol-package-opener/frontier-lifetime/baseline.json`).
RTM and a separate real CRC provider did not improve the retry allocation.
See the opener note for where to resume if per-function matching is reopened.
