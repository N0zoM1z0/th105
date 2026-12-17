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
- **Link audit:** the game link had dropped Youmu's exact `0x00539B70`
  override from Fighter vtable +0x40, though every link step succeeded. A
  check of all 316 RTTI vtables against the original found no other slot that
  changes behavior. The linker does not type-check `/ALTERNATENAME` bindings
  or C-linkage names, so run `scripts/repo-python scripts/audit-link-aliases.py`
  after changing `LINK_ALIASES` or an `extern "C"` declaration; it needs
  `llvm-undname` and exits 1 on an ABI error. All 1,595 bindings and 275
  C names pass. 1,008 bindings also resolve view and owner to the same target
  address through `match-units.toml` and `reccmp-relocations.csv`; the other
  587 views have no exact caller, so only their ABI is checked. Width and
  layout differences that are safe only because of a downstream truncation are
  listed with the reason in the script's `REVIEWED` table.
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
