# TH105 reconstruction handoff

Work only on the original Japanese TH10.5 v1.06a at `resources/th105.exe`
(SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`).
Follow [AGENTS.md](../AGENTS.md); use the [canonical progress report](PROGRESS.md)
for function counts, not as a measure of whole-game link coverage.

## Resume here: game linkage

```sh
scripts/repo-python scripts/probe-game-link.py
```

The VC8 SP1 WinMain-rooted link now produces a PE32 GUI executable at
`build/game-link/application/th105-game.exe` without unresolved symbols.
The full build and link both exited zero; the production image for this
checkpoint has SHA-256
`a9a6b711fd356fdad6266ec9f0e3552e4f7eadf444ea59cc9e7712de3db91967`.
The first linked image (SHA-256
`1c92ce41034d089bc47d31fed68b7e426e1ef6e951854508c85e3f9d28da1754`)
ran in Wine with the original `th105a.dat` and `th105b.dat`, reached the
opening, title and character selection, then remained at the loading screen
in the first scripted run. **Interactive local battle is not yet verified.**
The probe regenerates
`build/game-link/application/{compile,link}.log`; use the fresh link log as the
working list. This is a WinMain-rooted application link, not a comparison DLL:
add real providers and do not force unresolved symbols. See the README for
pinned PNG/zlib/Xiph inputs and short COFF Direct3D imports. `TextureLoaderRuntime.cpp`
already includes `SpriteTextureSetup.cpp` via `DesignBaseLoadLinked.cpp`; do not
add a second copy. Ending now uses one `0x98` scene class from allocation
through update, render, and teardown, with the same timeline owner as Opening.
Its Story page loader resolves through the live phase block and its result menu
at `0x00445100` now resolves to the native `CMenuEnd`. The Watch constructor uses
the live network session getter.
`CLoadingWatch`
now uses one `0xA4` class from the factory through construction, input,
rendering and teardown. Its affected comparisons pass, including all four
scalar wrappers in the lifetime unit. Its client replay-request pump at
`0x0044D880` now resolves.

The nearby reference checkouts are `../../th08-reconstruction/th08` (native
Windows build and `docs/WINDOWS_I386_RUNTIME.md`) and
`../../th20-reconstruction/th20` (`scripts/build-game.py`, `docs/GAME_LINK.md`).
Follow their useful split: link the real runtime first, then prove gameplay
with the rebuilt binary separately from exact comparisons.

Replay (`0x00446DE0`) and Result (`0x00447690`) now resolve through their
native menu classes. Result uses the real `CFileList` base and checked deque
members; its implicit destructor still matches. Replay uses the recording
loader at `0x0042C5C0` on the existing player-two input owner. The focused
comparisons and relink log are under `build/game-link/menu-link/`. Profile
(`0x0044D4F0`) now resolves too, with its editor, existing profile list, and
profile-file operations. Its string helpers share the checked VC8 string
providers rather than a second layout or a path-specific link alias.
Profile Deck (`0x0044AAC0`) now has one `0x6B0` owner from character-picker
allocation through teardown. The constructor, update, render, and destructor
compare exact with the real design, spell resources, and checked deque.
Connect (`0x00444190`) now uses one `0x118C` menu owner for construction,
rendering and teardown. Its endpoint text/search paths bind the pinned Boost
1.40 sources. The session calls listed in
`build/game-link/menu-link/connect-network-link.log` now resolve. The server
and client primary vtables at `0x006C16EC` and
`0x006C1754` have 17 slots. Their six-slot UDP callback tables at
`0x006C16CC` and `0x006C1734` receive `this` at `+0x6DC`; the C++ overrides
forward that adjusted receiver to the existing callback bodies. The base,
derived and UDP lifetimes share concrete owners. The full constructor EH
replay and affected exact comparisons are under
`build/game-link/network-owners/`; the first runtime screenshots are in
`build/game-link/run/rebuilt-n85ciwo_/`. Next: determine which request stalls
at the loading screen, then verify stage selection and battle input.

### Next integration slice

1. **Select actors.** The application now resolves the native Select manager's
   construction and teardown. `EffectObjectHierarchy.hpp` supplies the real
   `0x170` Select actor: its 16-slot vtable at `0x006C0954` advances frames at
   `+0x28`, renders at `+0x2C`, uses the Select transform at `+0x34`, and has an
   empty action-entry slot at `+0x3C`. The previously short `AnimationObject`
   view could not dispatch those slots. The four effect families now share
   the PAT sequence, render, pool, and tracked-list implementations. Sprite
   render effects use the live `BattleBaseEffect` pointer at `0x006FD394 + 4`
   rather than a separate global. Affected exact comparisons pass (the CSV
   unit still reports only the existing package-opener residual). The Info
   and battle effect emitters and fighter slot-reset now have live providers.
   The isolated Select actor fixture in `build/game-link/select-actors/`
   links the real Select specialization without the other three effect families.
   Under Wine with the base DATs it spawned a Reimu stand actor, advanced 162
   frames away from the initial index, rendered 16,035 nonuniform pixels,
   pruned and reused the slot with a new token, and released all 11 textures.
   Replay it with `build-select-only.py` after refreshing application objects;
   `smoke-run.log` records the result. The linked game has since rendered
   the title and character selection using the same assets.
2. **Local-match path.** `src/ui/SharedScene{Bootstrap,Teardown}.cpp` now
   allocate and release the real `0x54` fighter context, stage manager, weather
   state, battle effect pool and `0x30` pair-input settings; the bootstrap
   also owns the 23-entry stage BGM lookup. The fighter context uses the live
   thread handle and typed release queue. Its lifetime, shared bootstrap,
   teardown and render-phase comparisons pass. `AsyncSceneLoad.cpp` now
   reaches the real mode dispatcher: request 1 starts shared runtime,
   request 2 constructs the mode's battle and Info managers, and requests
   3–5 call the Story loading providers. Rooting these paths exposed new
   dependencies rather than closing the whole game link. The application
   includes `BattleObjectManager`'s real render workers, stage backgrounds,
   and event/weather effects. The stage manager embeds the same `BattleBaseEffect`
   type as the sprite service and gets its separate `0x4D0` D3DX program from
   the pinned PE. Its lifetime and render comparisons pass, and the Select
   fixture separately initialized and released that stage program under Wine.
   The factory allocates the real `CBattle` family (`0x08` local/Watch and
   `0x0C` SV/CL).
   The shared renderer pointer at `0x006FBCA4` now has one storage owner.
   Normal (`0x00438CC0`) and Arcade (`0x00438D80`) construct the same typed
   managers that implement their vtables, with the scenario at `+0x8C` and
   Arcade's opponent list at `+0x5B4`. The embedded scenario now owns the font
   it uses at runtime; its lifetime and complete command switch still match.
   The four renderer views and weather cosine reference now resolve in the
   application link. The `0x5B0` phase block now owns the real scenario and
   shares one pointer at `0x006FBCB4`; its lifetime, update and render match,
   and the render call resolves. Normal and Story match setup and the
   common fighter-pair initializer now address linked globals instead of
   reading or writing the original executable's fixed addresses. All four
   setup and stage-music comparisons pass. The fighter context also owns
   synchronous initialization and its native pending and release queues,
   including the slot swap used between rounds. The Normal and Story HUDs now
   use real Info manager lifetimes and vtables. The shared `0x498` base owns the
   combo and effect resources, and Story's second record at `+0x590` is `0x80`
   bytes, not another Normal record. The HUD providers compile in the application
   graph and their affected comparisons pass. The `0xA8` Story manager shares
   the real battle-manager base. Its two publishers, stage render reset,
   scenario row parser, and result resource constructor compare exact.
   Collision, fighter phase, and SystemEffect providers now resolve. The
   application uses the exact Group A/Group B pair tests; the older duplicate
   implementations were removed from `GeometryGroups.cpp`. The pause, practice,
   continue and end menus now have native owners and linked replay save and
   score display. The menu, continue reset, replay save, shared-event consumers
   and profile key-config comparisons passed; see `build/game-link/battle-menus/`.
   Scenario Select and the Select profile menu now reach their native constructors,
   update and render code. Scenario Select uses the checked VC8 vector, the linked
   `ScoreData` and the real player-profile sprite. The affected comparisons passed;
   see `build/game-link/select-menus/`. The profile character picker now reaches the
   unresolved deck-editor constructor at `0x0044AAC0`.
   The roster factory at `0x004642F0`, network replay and four Title menu
   constructors still need providers. All fifteen roster constructors forward their
   stack argument unchanged to `0x00462AB0`, which reads fields from
   `MatchSetup::Side`. All fifteen now declare that pointer type; their constructor
   units and the factory still compare exact (`build/game-link/roster-abi/`). The
   `src/characters/Character.hpp` now supplies one abstract `0x730` base for
   construction and destruction. It owns the spell queues, render history, and
   cut-in sprite; the destructor releases wave handles through the linked audio
   owner. Constructor `0x00462AB0`, destructor `0x00462CE0` (including its cold
   tails), and cut-in teardown `0x00465420` compare exact. The application now
   includes the base and the `0x7A4` `CharacterEx` layer, with the shared sequence,
   battle reset, movement, input flag and system-command providers. Their affected
   comparisons and both `CharacterEx` destructor entries pass; see
   `build/game-link/character-owner/`. `AttackObject` now owns the two exact action
   setters (`0x0045BFE0` and `0x0045C000`) and calls the roster's void `+0x3C`
   initializer directly. The `CharacterEx` system-command default at
   `0x004775F7` dispatches slot `+0x60`, just past the slots covered by the current
   roster-vtable audit. All fifteen mapped tables have their roster-specific event
   handler there (Reimu `0x004A3220`). The factory now constructs the fifteen
   native `CharacterEx` subclasses instead of allocation-sized views. Their
   constructors allocate the matching `0x68` object managers. Pooled objects
   now share the real `CharacterObjectEx` lifetime, including the parent/child
   deque and the manager callback at `+0x40`. Factory, ctor, teardown and pool
   comparisons pass in `build/game-link/roster-owners/`, including all fifteen
   instantiations of the folded release helper at `0x0056D8F0`. The application
   roots the concrete fighter and object vtables and the manager spawn and
   preallocation paths. Its next call, `Fighter::initialize_fighter_spell_resources`
   at `0x00463070`, resolves to the PAT, wave, filtered spell CSV, face and cut-in
   loaders (`build/game-link/fighter-resources/`).

   The roster now links through the common action and command entries,
   fighter-owned spawns (`0x00465190`), and parented/unparented object spawns
   (`0x004FCA60`/`0x0064CCB0`). The real VC8 checked-deque accessor compares
   94/94 at `0x004399C0`; the void phase-initializer ABI preserves exact command
   gate bodies, including Yukari's separate `0x0058C170` gate. Focused reports
   are in `build/game-link/shared-leaves/`. The shared action/render helpers
   now resolve, and secondary animation, collision geometry and roster objects
   read the live camera and viewport members at `0x006FBCC0`. All twelve affected
   comparison units passed (`build/game-link/live-camera/`). The Watch request
   pump (`0x0044D880`), replay value flush (`0x0044D800`) and conditional replay
   save (`0x0044E2C0`) now resolve through the native client packet owner and
   existing synchronized input and codec paths. The packet interface and its
   known comparison consumers passed (`build/game-link/network-watch/`).
   Continue with the five menu owners before testing local play.
3. **Full Wine test.** Run `scripts/repo-python scripts/run-game.py --data-dir
   build/game-link/installed-data` once the link succeeds. It stages the EXE,
   DAT links and private saves under `build/game-link/run/` and uses the
   repository's `.analysis/game-link-smoke-wine` prefix. With `xvfb-run` and
   `LIBGL_ALWAYS_SOFTWARE=1`, the explicit `--reference` control reached Title,
   accepted Down/Z to open VS Com, and entered loading after character and
   stage selection. Use the same path to verify the rebuilt EXE through an
   interactive battle. Leave `--include-c` off for the Japanese baseline.

### Verified pieces worth reusing

The application probe already includes the window/startup owners, Logo,
Opening, Title, Select and Loading providers, real DirectInput/D3D/audio,
profile/score/config persistence, native menu stack, PAT and archive readers.
These observations are from separate fixtures under `build/game-link/`:

- `opening-bgm/smoke-run.log`: original 54-second Opening timeline, 107 frames,
  advancing PCM cursor, all 70 textures released. `menu-input/key-run.log`:
  real X11 Down/Z through DirectInput into the menu cursor. Neither starts
  from the linked WinMain.
- `match-runtime/smoke-run.log`: local mode prepared both decks, assigned
  keyboard and selected an alternate palette for mirror characters. It did
  not enter battle. Mounting DATs advances the shared RNG; reseed *after*
  mounting when testing deterministic match setup. With DATs mounted,
  `FileReaderOwner::open` uses package lookup instead of loose-file search.
- `select-frame/`: `0x00436760` and `0x0041FAD0` use the loader's native
  `FrameData`. Five complete comparisons passed across four units. Wine
  rendered a real Reimu stand frame and a mode-2 effect frame, verified pivot
  and texture coordinates, and released all 314 textures. This covers the
  frame path, not the actor pool.
- `profile-menu-support/` and `music-room/`: profile selection and modal
  navigation, plus the original 31-entry music list and a score-backed track
  unlock. The rebuilt Title has not opened these menus. The Music Room's
  Profile submenu still references the unlinked `CProfileMenu` constructor.

## Paused: package opener exactness

[`open_package_file_entry` (`0x0041BFA0`)](PACKAGE_FILE_ENTRY_2026_10_19.md)
is still non-exact at `0x0041C04C` and `0x0041C04E` in its 356-byte body. The
note has the replay command and useful failed compiler controls. Leave this
residual alone during game integration unless new runtime evidence points to
an opener bug. Rebuild focused verification outputs as needed; see
[local artifacts](ARTIFACTS.md).
