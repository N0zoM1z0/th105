# TH105 reconstruction handoff

Work against the [pinned Japanese 1.06a executable](../README.md#exact-target)
at `resources/th105.exe`. Follow [AGENTS.md](../AGENTS.md). Read the
[canonical progress report](PROGRESS.md) or run
`scripts/repo-python scripts/report-reconstruction-status.py --summary` for
current counts. A successful game link or playtest does not add exact matches.

## Current checkpoint

The VC8 SP1 build links a native PE32 game. The rebuilt EXE was tested under
Wine with both original base DATs: opening, title, character selection, Hakurei
Shrine stage selection, a live VS Com battle with movement and attacks,
pause/resume, and a clean exit. A later Youmu vs Marisa match checked her
linked +0x40 history override. Other modes, online play, and match teardown
back to selection were not verified by these smokes.

```sh
scripts/repo-python scripts/probe-game-link.py
scripts/repo-python scripts/run-game.py --data-dir build/game-link/local-data
```

Skip the build if the verified EXE is already present. Replace the data path
with your own local directory if the private copies are not available.
[Native runtime smoke](NATIVE_RUNTIME.md) has the checkpoint hash, controls,
and evidence. On WSL, use Linux-local DATs: a run from `/mnt/d` was still
waiting on file I/O after 28 seconds, not stuck in game logic. Leave
`--include-c` off for the Japanese baseline.

The build uses the [pinned inputs in the README](../README.md#build-and-run-the-native-game)
and the original executable for game resources. It produces the EXE, map,
compile log, and link log in `build/game-link/application/`. See
[local artifacts](ARTIFACTS.md) for which caches can be rebuilt.

## Where to pick up

- **Runtime:** try one additional mode, such as Practice, and check that
  returning from a battle to selection and starting another match works.
  Reuse the VS Com smoke if a change touches shared startup, loading, input,
  or rendering. Test the rebuilt EXE, not the original control or a fixture.
- **Link audit:** a successful link does not prove the right code is bound.
  After `scripts/probe-game-link.py`, run both audits; each exits 1 on a defect:
  - `scripts/repo-python scripts/audit-native-vtables.py` resolves every slot
    of the 316 target RTTI vtables to the native function built from the exact
    source for that target address. It found Youmu's +0x40 history override,
    the Result menu's +0x04 scene-mode reset (`0x00446F60`) and Ending's +0x14
    menu cleanup (`0x0041FB70`) missing from the game; all three are now bound.
    ICF-folded bodies, adjustor wrappers and the `CharacterObjectManager<T>`
    forwarders into `CharacterObjectManagerRuntime` are accepted by code or by
    the reason recorded in the script.
  - `scripts/repo-python scripts/audit-link-aliases.py` checks the ABI of all
    `/ALTERNATENAME` bindings and `extern "C"` declarations (needs
    `llvm-undname`). 1,008 bindings also resolve view and owner to the same
    target address; the other views have no exact caller, so only their ABI
    is checked. Safe width and layout differences carry their reason in
    `REVIEWED`.
  - 80 exact functions have no exact-unit source in the game link. The game
    compiles the same text through another file for 67 of them. The rest are
    hand-copied twins that match the exact logic: the BGM service lifetime and
    stream allocator in `BgmService.cpp`, `BgmServiceLookup.cpp`,
    `BgmLoadingWorker.cpp` and `BgmStreamRuntime.cpp` (`BgmServiceLifetime.cpp`
    and `BgmStreamAllocation.cpp`), and the four Ogg callbacks in
    `BgmStreamRuntime.cpp` (`DirectSound.cpp`). Change both copies together.
- **Exactness:** the [package opener](PACKAGE_FILE_ENTRY_2026_10_19.md)
  `0x0041BFA0` remains non-exact at `0x0041C04C` and `0x0041C04E` in its
  356-byte body. The note has the replay command and compiler controls. The
  playable VS Com run is not evidence that this residual caused a runtime bug.

## Integration details worth retaining

- `src/engine/SceneFactoryRuntime.cpp` owns scene allocation;
  `src/ui/AsyncSceneLoad.cpp` drives match loading. Request 3 calls the live
  battle manager's setup path for the chosen mode. Normal and Arcade use the
  real battle and Info managers, and Story has a separate phase block. The
  live battle-pair state at `0x006FBCC0` owns the camera and viewport operands.
- The roster factory (`0x004642F0`) uses `const MatchSetup::Side *` to
  construct the native classes. `Character.hpp` and `CharacterEx.hpp` own the `0x730` and `0x7A4`
  layers respectively; their concrete object managers and pools are linked.
  See `build/game-link/roster-owners/` for the focused comparisons.
- For deterministic match fixtures, mount the DATs before seeding the RNG:
  mounting advances the shared state. See `build/game-link/match-runtime/`.
- Replay, Result, Profile, Profile Deck and Connect all have linked menu
  constructors. The network owners in `src/network/NetworkOwners.hpp` have
  17 primary slots and six UDP callbacks. The callback receiver is at
  `+0x6DC`; keep that adjustment when binding a secondary call. Full
  network-base constructor EH replay and menu/runtime evidence are in
  `build/game-link/network-owners/` and `build/game-link/menu-link/`.
- `TextureLoaderRuntime.cpp` includes `SpriteTextureSetup.cpp` via
  `DesignBaseLoadLinked.cpp`; do not add a second copy to the game link.
  Keep narrow, address-backed ABI bindings rather than linker stubs or code
  tied to the original executable's preferred addresses.
