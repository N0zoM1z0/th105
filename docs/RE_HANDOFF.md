# TH105 reconstruction handoff

Work only on the original Japanese TH10.5 v1.06a at `resources/th105.exe`
(SHA-256 `56350024879199861579c11b0e1c67b9590e10a8d40cd5996b109deec9afca7e`).
Follow [AGENTS.md](../AGENTS.md); use the [canonical progress report](PROGRESS.md)
for function counts, not as a measure of whole-game link coverage.

## Resume here: game linkage

```sh
scripts/repo-python scripts/probe-game-link.py
```

The latest VC8 SP1 `/GL` compile succeeded. LTCG failed with `LNK1120: 27
unresolved externals`; **no rebuilt game EXE exists**. The probe regenerates
`build/game-link/application/{compile,link}.log`; use the fresh link log as the
working list. This is a WinMain-rooted application link, not a comparison DLL:
add real providers and do not force unresolved symbols. See the README for
pinned PNG/zlib/Xiph inputs and short COFF Direct3D imports. `TextureLoaderRuntime.cpp`
already includes `SpriteTextureSetup.cpp` via `DesignBaseLoadLinked.cpp`; do not
add a second copy. Following TH20's link approach, the application binds the
Ending timeline views to the same native owner as Opening, and the Watch
constructor's network lookup to the live network session getter. The three
scene constructor, lifetime and render comparison units still pass. Ending
itself still needs a unified scene class and Story page owner.

The nearby reference checkouts are `../../th08-reconstruction/th08` (native
Windows build and `docs/WINDOWS_I386_RUNTIME.md`) and
`../../th20-reconstruction/th20` (`scripts/build-game.py`, `docs/GAME_LINK.md`).
Follow their useful split: link the real runtime first, then prove gameplay
with the rebuilt binary separately from exact comparisons.

### Next integration slice

1. **Select actors.** `CSelect`/SV/CL share one layout and the real PAT loader,
   but `CEffectManager<CSelectObject>` still lacks its live constructor and
   destructor in the application link. Its primary vtable at `0x006C08E0`
   names nine slots; the `CSelectObject` vtable at `0x006C0954` has 16 slots.
   Start in `src/battle/EffectManager{Lifetime,Virtuals,Spawn}.cpp` and
   `EffectHandlePoolAcquire.cpp`. Replace mismatched comparison-only views
   with shared definitions before linking them. The actor vtable's `+0x28`
   advances frames, `+0x2C` renders, and `+0x34` uses Select's transform.
   Exercise spawn, animation, render and release through the actual manager.
2. **Local-match path.** `src/ui/SharedScene{Bootstrap,Teardown}.cpp` preserve
   the recovered shared startup/shutdown flow but still need live battle
   owners. `AsyncSceneLoad.cpp` dispatches real requests; request 1 preloads
   indexed audio and calls shared startup, request 2 prepares scene managers
   by mode, and requests 3–5 need story/battle providers. Wire their storage
   and consumers into `SceneFactoryRuntime.cpp`, then the `CBattle` scene
   family. Keep Title/Select menu constructors and the remaining scene
   factories on the live link list; their declarations are not implementations.
3. **Full Wine test.** Stage the rebuilt EXE with private links to the original
   DATs (`th105b.dat`, `th105a.dat`, optional `th105c.dat`), and create private
   `profile` and `Replay` directories. Existing DAT symlinks live under
   `build/game-link/installed-data/`. Use this game's isolated
   `.analysis/game-link-smoke-wine` with `scripts/shared_runtime.py --prefix`;
   the fixtures use `xvfb-run` and `LIBGL_ALWAYS_SOFTWARE=1`. Verify boot to
   Title, actual input, character selection, stage selection, and an
   interactive local battle. Do not substitute the installed EXE or write to
   its directory.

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
