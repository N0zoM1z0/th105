# TH105 reconstruction handoff

Work against the [pinned Japanese 1.06a executable](../README.md#exact-target)
at `resources/th105.exe`. Follow [AGENTS.md](../AGENTS.md). Read the
[canonical progress report](PROGRESS.md) or run
`scripts/repo-python scripts/report-reconstruction-status.py --summary` for
current counts. A successful game link or playtest does not add exact matches.

## Current checkpoint

The VC8 SP1 build links a native PE32 game that plays every mode in Wine,
including a story ending and spectating, and stays in lockstep with the
original executable in network play. The
vtable and binding audits pass. [Native runtime smoke](NATIVE_RUNTIME.md)
lists the modes, the evidence directories and the data requirement below.

```sh
scripts/repo-python scripts/probe-game-link.py
scripts/repo-python scripts/run-game.py --data-dir build/game-link/local-data
```

Skip the build if the verified EXE is already present. Replace the data path
with your own local directory if the private copies are not available. On WSL,
use Linux-local DATs: a run from `/mnt/d` was still waiting on file I/O after
28 seconds, not stuck in game logic. Stage the patch
archive `th105c.dat` (the launcher does when present): on 1.00 character data
both the original and the rebuild crash when Youmu's input checks action 311.

The build uses the [pinned inputs in the README](../README.md#build-and-run-the-native-game)
and the original executable for game resources. It produces the EXE, map,
compile log, and link log in `build/game-link/application/`. See
[local artifacts](ARTIFACTS.md) for which caches can be rebuilt.

## Where to pick up

- **Semantic readability (current phase, branch `semantic-readable`):**
  replace `*View` overlays and link bindings with the real owners while
  every exact unit stays byte-identical. Method, tools and the per-batch
  checks are in [semantic reconstruction](SEMANTIC_RECONSTRUCTION.md); what
  is done and what is open is in the [semantic index](SEMANTIC_INDEX.md),
  batch by batch in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md). All
  fighter and character-object roots are folded into their classes except
  the ones the index lists as open; the remaining views are battle,
  network, UI and input overlays. Before the first batch, build the game
  once and copy `build/game-link/variants/reloc/th105-game.exe` to
  `build/semantic/base.exe` (the relocatable relink is
  `scripts/repo-python scripts/probe-game-link.py --variant reloc
  --relocatable`); `scripts/semantic/check_same_code.sh` compares against
  it. Pass the branch point, `git merge-base main semantic-readable`, to
  `scripts/semantic/gate.sh` when an edit leaves anchored source pins
  stale. The translation-unit merge waits
  until the views are gone.
  Open structural items, roughly in order of reach:
  `prepare_collision_geometry_from_frame`, still on its view (see its
  history entry); the callers of `TitleResourceManager::load_texture` that
  still spell its hidden result (most of them read an `unsigned`
  container that is really `DesignTextureHandle`: the effect and fighter
  PAT loaders through `effect_member`/`pat_member` offsets, the spell
  parsers, the background constructors); the replay storage behind `BattleInputGate` (it is
  `ReplayStorageLifetime`: 0x00 the two link managers, 0x08 two injected
  `CInputManagerEx`, 0xd8 two `PlayerInputLink`s, 0xf0 the link mask,
  0xf4 the saved `ReplayStorageSlot`s (character, palette, category and
  player index bytes per side, the decks, combo buttons, stage, music,
  seed and the control words), 0x104 the selected slot, 0x124 the lock,
  0x140/0x141 the last saved and the loaded slot; `SynchronizedInputState`
  is the slot); the `CNetworkUDP` transport (0x3b4 in the session, still
  a family of views whose thread-handle and critical-section twins model
  LTCG inlining); `MenuString`, a hand-written `std::string` twin used by
  the profile and connect menus; and the connect-menu views. The network
  session and the replay storage are folded (see their history entries).
  `fold_view.py Alice AliceFighterActionStateView` folds Alice's root to
  four mismatching sites: 0x7a4 needs a union (`doll_counter_pair`, one
  dword store clears two counters), and the four `SPAWN(821, facing *
  packet[0] + position_x, ...)` calls load `packet[0]` before `facing`;
  the spawn signature is not the cause (tested), so bisect the fold's
  other changes in that function.
- **Runtime:** every mode has been played, including a story ending and
  spectating. Playing one replay in both executables, or a native-host vs
  original-client network match with patch data, is the strongest gameplay
  check; desync shows within seconds. Rerun it, and
  the vtable audit, after a change to shared battle, input or link code.
  Test the rebuilt EXE, not the original control or a fixture.
- **Position independence:** [the PI notes](POSITION_INDEPENDENCE.md) describe
  `scripts/audit-native-pi.py` and the reordered, rebased link that plays the
  recorded replays like the original. Rerun them after changing shared data
  declarations or `reccmp-relocations.csv`.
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
    `llvm-undname`). It also resolves both sides of every binding to a
    target address and fails on a mismatch; all of them agree. A symbol gets
    its address from a unit's `symbol_base`, from the unit REL32 tables
    (resolved like `compare-function.py`: decorated name, `Class_method`,
    then the bare method only for units that name the class), from
    `reccmp-relocations.csv`, or, for a virtual view, from the matching slot
    of its class's target vtable (directly or through a register-only
    adjustor). The vtable step reads the native build. Safe width and layout
    differences carry their reason in `REVIEWED`.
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
  `src/ui/scene/AsyncSceneLoad.cpp` drives match loading. Request 3 calls the live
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
