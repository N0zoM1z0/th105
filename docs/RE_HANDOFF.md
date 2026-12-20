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
  batch by batch in [SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md).
  Use `scripts/repo-python scripts/report-semantic-debt.py` to select work.
  Replay only affected exact units with
  `scripts/repo-python scripts/semantic/replay_changed.py --jobs 2`.
  Owner/binding changes also need the native link and audits; use
  `scripts/repo-python scripts/probe-game-link.py --jobs 2` and a
  `--variant reloc --relocatable` relink to compare against
  `build/semantic/base.exe`. Do not edit sources during a replay or link.
  Commit with the `gpt-6.2-sol:` prefix.

  The [Connect menu fold](SEMANTIC_HISTORY.md#the-connect-menu-owns-its-state--2026-12-20)
  moved the menu views onto `CMenuConnect`. Its `host` is a `std::string`,
  and the [profile file workflows](SEMANTIC_HISTORY.md#profile-file-workflows-use-vc8-strings)
  now use the same VC8 string type. Connect calls `CNetworkUDP` directly
  for initialization, status and connection start.

  The [replay control-word batch](SEMANTIC_HISTORY.md#replay-control-words-separate-fighter-input-from-menu-keys)
  names the fighter-input mask and offline menu bits and uses the real session
  and filename owners. The [fighter transform calls](SEMANTIC_HISTORY.md#fighter-actions-call-their-real-animation-base)
  now use `AnimationObjectBase` at `+4`. The [match mode names](SEMANTIC_HISTORY.md#match-modes-and-replay-options-are-separate)
  now distinguish local VS Player (3) from host, client and watch (4–6),
  and keep those modes separate from replay options 0–2. Next, retire the
  old Aya object action scaffold now that the exact root is in production.

  Open, roughly in order of reach:
  - **Object spawn calls:** Aya's object update now uses the shared spawn
    helper everywhere except action 811, whose call form preserves the x87
    load order in action 817. Reimu retains eight word-slot calls for action
    869's x87 schedule (see the index).
  - **Weather:** the [weather IDs](SEMANTIC_HISTORY.md#weather-ids-connect-practice-the-hud-and-fighter-rules)
    are named at their producers and consumers. ID 17 has a HUD group and a
    first-hit boost gate, but no observed gameplay producer.
  - **Texture handle containers**: callers of
    `TitleResourceManager::load_texture` that still spell its hidden result
    include the spell parsers and scene timeline loader. The filtered spell
    parser now uses the real containers, but still passes the returned token
    address directly to the deque. In the unfiltered parser, a typed token
    accessor left only two reversed `back()` displacement bytes at
    `0x0043458F` and `0x00434592`. Fighter portraits, cut-ins, spell backgrounds,
    the PAT loaders and background constructors already use the value return.
    `PatGroupDequeReadView` remains local to its two checked reads after
    append; the stock `back()` reverses the two loads in VC8 COFF.
  - Collision preparation uses the real frame, bounds and shape types.
    Moving the receiver onto `AttackObject` still swaps the SIB operands
    at `0x0045C7C3`; the receiver view stays for exact comparison.
  - Then the translation-unit merge (see the index's file layout note).

- **Runtime:** every mode has been played, including a story ending and
  spectating. Playing one replay in both executables, or a native-host vs
  original-client network match with patch data, is the strongest gameplay
  check; desync shows within seconds. Keep runs silent: route Wine's audio
  to an ALSA null device (disabling the audio drivers makes TH105 exit).
  Rerun it, and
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
  - BGM lifetime comparisons compile the production `BgmService` and
    `BgmStreamManager` definitions through `BgmServiceLifetime.cpp` and
    `BgmStreamAllocationLinked.cpp`. Keep those linked contexts for the
    private acquire/release calls and VC8 container cleanup.
- **Exactness:** the [package opener](PACKAGE_FILE_ENTRY_2026_10_19.md)
  `0x0041BFA0` remains non-exact at `0x0041C04C` and `0x0041C04E` in its
  356-byte body. The note has the replay command and compiler controls. The
  playable VS Com run is not evidence that this residual caused a runtime bug.

## Integration details worth retaining

- `src/engine/SceneFactoryRuntime.cpp` allocates the concrete scene classes and
  returns `IScene *` to the scene-creation worker.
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
  constructors. `CNetworkBase`/`CNetworkServer`/`CNetworkClient` in
  `src/network/NetworkOwners.hpp` have 17 primary slots; the six UDP
  callbacks are ordinary overrides of `INetworkUDPEventProc` (at +0x6DC),
  which VC8 compiles with `this` at that base. The network-base
  constructor EH replay is `scripts/audit-network-base-constructor-eh.py`;
  menu/runtime evidence is in `build/game-link/network-owners/` and
  `build/game-link/menu-link/`.
- `TextureLoaderRuntime.cpp` includes `SpriteTextureSetup.cpp` via
  `DesignBaseLoadLinked.cpp`; do not add a second copy to the game link.
  Keep narrow, address-backed ABI bindings rather than linker stubs or code
  tied to the original executable's preferred addresses.
