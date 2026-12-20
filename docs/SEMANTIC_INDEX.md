# Semantic index

Where the current declarations and their evidence live. The batch records in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md) are dated; the sources linked here
are current. For method and acceptance rules see
[SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md).

| Subsystem | Declarations | Evidence | Key distinction |
| --- | --- | --- | --- |
| Animated objects | [AttackObject.hpp](../src/battle/animation/AttackObject.hpp) (`AnimationObjectBase`, `AnimationObject`, `AttackObjectState`, `AttackObject`), [AnimationSpriteState.hpp](../src/battle/animation/AnimationSpriteState.hpp) | [Animation and attack object state](SEMANTIC_HISTORY.md#animation-and-attack-object-state--2026-12-17); [flat animation state](SEMANTIC_HISTORY.md#flat-animation-state-named-attack-state--2026-12-18) | Animation fields are plain members; fighter [transform and polar-velocity calls](SEMANTIC_HISTORY.md#fighter-actions-call-their-real-animation-base) use the same base. Attack fields stay in `attack_state` because its inlined constructor orders the vptr store first. |
| Collision | [Collision.hpp](../src/battle/collision/Collision.hpp), [CollisionPreparation.cpp](../src/battle/collision/CollisionPreparation.cpp), [CandidateFighterResolver.cpp](../src/battle/collision/CandidateFighterResolver.cpp) | [Collision boxes](SEMANTIC_HISTORY.md#collision-boxes-hand-and-object-manager--2026-12-18); [invulnerability timers](SEMANTIC_HISTORY.md#fighter-invulnerability-and-guard-timers--2026-12-18) | Attack boxes carry rotation descriptors; hurt boxes do not. Collision result 6 is a graze. |
| Fighter | [Character.hpp](../src/characters/Character.hpp), [CharacterEx.hpp](../src/characters/CharacterEx.hpp), [RosterFighters.hpp](../src/characters/RosterFighters.hpp) | [Gauges and combo](SEMANTIC_HISTORY.md#fighter-gauges-combo-and-weather-copy--2026-12-18); [cards](SEMANTIC_HISTORY.md#card-gauge-hand-and-spirit-orbs--2026-12-18); [input](SEMANTIC_HISTORY.md#fighter-input-landing-slide-and-category--2026-12-18); [work slots](SEMANTIC_HISTORY.md#fighter-work-slots-and-the-weather-seal--2026-12-18); [skills](SEMANTIC_HISTORY.md#skill-levels-and-skill-card-levels--2026-12-18) | `Character` is the one declaration of the fighter (the RTTI name). Concrete fighters own their specialized policies and action states, including [Aya's action state](SEMANTIC_HISTORY.md#ayas-action-state-belongs-to-aya); several slots still share or fold identical bodies. The work slots are per-action scratch kept as scalars. |
| Character objects | [CharacterObject.hpp](../src/characters/CharacterObject.hpp), [RosterObjectBase.hpp](../src/characters/RosterObjectBase.hpp) (`CharacterObjectEx<FighterType, ObjectType>`), `characters/<fighter>/<Fighter>Object.hpp` | [Object links](SEMANTIC_HISTORY.md#character-object-links--2026-12-18); [owner typing](SEMANTIC_HISTORY.md#objects-know-their-fighters-class--2026-12-18); [spawn facing](SEMANTIC_HISTORY.md#spawn-facing-is-a-signed-char-patchouli-object-update--2026-12-18) | `CObjectBase` sits at +0x330 behind the polymorphic `AttackObject`. `owner_character` is a `FighterType *`. Object entry and update run on their own classes, including [Reimu's update](SEMANTIC_HISTORY.md#reimus-object-update-uses-the-real-object-and-fighter). |
| Effect objects | [EffectObjectHierarchy.hpp](../src/battle/effects/EffectObjectHierarchy.hpp), [EffectManager.hpp](../src/battle/effects/EffectManager.hpp) | [Effect object state](SEMANTIC_HISTORY.md#effect-object-state--2026-12-18); [effect PAT loader](SEMANTIC_HISTORY.md#effect-pat-loading-belongs-to-the-manager-template) | Effects derive from `AnimationObject` only; their `CObjectBase` sits at +0x158. The manager template owns the texture handles, effect groups and action map. |
| Weather | [WeatherIds.hpp](../src/battle/WeatherIds.hpp), [PairEmbeddedMode.cpp](../src/battle/PairEmbeddedMode.cpp), [BattleManagerEventTimer.cpp](../src/battle/BattleManagerEventTimer.cpp), [FighterSharedUpdate.cpp](../src/battle/fighter/FighterSharedUpdate.cpp) | [Weather state](SEMANTIC_HISTORY.md#weather-state--2026-12-18); [weather IDs and their consumers](SEMANTIC_HISTORY.md#weather-ids-connect-practice-the-hud-and-fighter-rules) | Sunny (0) is active weather, not None (16). The timer forecasts 0–14; Random (14) keeps its display ID but resolves to active weather 0–13. Practice uses a separate row number. |
| Battle camera | [BattleCamera.hpp](../src/battle/BattleCamera.hpp), [BattleSetupStateHelpers.cpp](../src/battle/BattleSetupStateHelpers.cpp) | [Battle camera](SEMANTIC_HISTORY.md#battle-camera--2026-12-19) | One object at 0x006FBCC0: target, eased view, forced values, shake, tracked fighter positions and viewport. World y grows upward. |
| Battle HUD | [InfoManager.hpp](../src/battle/info/InfoManager.hpp) (`CInfoManagerBase`, Normal, Story) | [HUD owner](SEMANTIC_HISTORY.md#the-battle-hud-owns-its-effects-and-counters--2026-12-19); [story countdown](SEMANTIC_HISTORY.md#story-card-timing-follows-one-countdown) | `g_info_manager` is a `CInfoManagerBase *`. The story fighter owns the timer in frames; its HUD binds the remaining seconds. |
| Battle setup | [GameMode.hpp](../src/battle/GameMode.hpp), [GameConfig.hpp](../src/config/GameConfig.hpp) | [Match modes and replay options](SEMANTIC_HISTORY.md#match-modes-and-replay-options-are-separate); [difficulty and stage](SEMANTIC_HISTORY.md#battle-difficulty-and-stage--2026-12-17) | Local VS Player is mode 3; host, client and watch are 4–6. Replay recording/playback is a separate option. Difficulty comes from the configuration. |
| Story block | [BattlePhaseBlock.hpp](../src/battle/BattlePhaseBlock.hpp) | [Story block members](SEMANTIC_HISTORY.md#the-story-blocks-own-members--2026-12-19) | Two outcome-code lists (the working one and the copy a continue restores); `page_count` is the first value of the character's story.csv. |
| Scenario dialogue | [ScenarioData.hpp](../src/battle/scenario/ScenarioData.hpp), [TextFontOwner.hpp](../src/assets/TextFontOwner.hpp) | [Shared font configuration](SEMANTIC_HISTORY.md#scenario-dialogue-uses-the-shared-font-configuration); [window and page state](SEMANTIC_HISTORY.md#scenario-dialogue-window-and-page-state); [portrait and fighter state](SEMANTIC_HISTORY.md#scenario-actors-carry-portrait-state-and-fighter-commands) | The font produces the dialogue textures. `Face` selects an actor by map key; the actor's resource directory and fighter slot are separate. |
| Font rendering | [TextFontOwner.hpp](../src/assets/TextFontOwner.hpp), [TextFontRender.cpp](../src/assets/TextFontRender.cpp) | [GDI handle lifetime](SEMANTIC_HISTORY.md#text-rendering-restores-the-previous-gdi-font); [font gradients](SEMANTIC_HISTORY.md#font-settings-name-both-ends-of-the-gradient); [drawing and output pixels](SEMANTIC_HISTORY.md#the-font-draws-into-typed-pixels) | Restore the selected font before deleting the render font. Outlined glyphs use a scratch surface before compositing into the borrowed texture. |
| Story results | [ScenarioData.hpp](../src/battle/scenario/ScenarioData.hpp), [BattleManagerStory.hpp](../src/battle/BattleManagerStory.hpp) | [Rank rows and presentation](SEMANTIC_HISTORY.md#story-results-carry-three-ranks-from-battle-to-presentation) | Damage, time and spell adjustments choose three rank-font columns. Dismissing the result gives each row one chance to add a card reward draw. |
| Script commands | [ScriptCommandRuntime.hpp](../src/battle/scenario/ScriptCommandRuntime.hpp), [SceneTimelineCommands.hpp](../src/ui/scene/SceneTimelineCommands.hpp), [ScenarioCommandIds.hpp](../src/battle/scenario/ScenarioCommandIds.hpp) | [Timeline vocabulary](SEMANTIC_HISTORY.md#commands-own-their-dispatch-id); [battle scenario vocabulary](SEMANTIC_HISTORY.md#battle-scenario-scripts-have-their-own-command-ids); [ending handoff](SEMANTIC_HISTORY.md#ending-resumes-its-scenario-on-a-staff-roll-timeline-notification) | Factories set the ID on `CCommandBase`; the payload starts at `+0x08`. Ending starts its timeline from the scenario's `StaffRoll` command and resumes the scenario on timeline `Notify`. |
| Network session | [NetworkOwners.hpp](../src/network/NetworkOwners.hpp) (`CNetworkBase`, `CNetworkServer`, `CNetworkClient`) | [Session fold](SEMANTIC_HISTORY.md#the-network-session-is-cnetworkbase-cnetworkserver-and-cnetworkclient--2026-12-19); [its users](SEMANTIC_HISTORY.md#the-sessions-users-call-its-members--2026-12-19) | A real `MatchSetup` at +0x20c; scene packets [0] server, [1] client; input and replay words are `unsigned short`. Its `CNetworkUDP` is embedded at +0x3b4. |
| UDP transport | [NetworkWinsockOwner.hpp](../src/network/transport/NetworkWinsockOwner.hpp), [NetworkWinsockTrees.hpp](../src/network/transport/NetworkWinsockTrees.hpp) | [UDP owner and peer queries](SEMANTIC_HISTORY.md#udp-owner-and-peer-queries--2026-12-20); [peer removal and shutdown](SEMANTIC_HISTORY.md#udp-peer-removal-and-shutdown--2026-12-20); [UDP send queue](SEMANTIC_HISTORY.md#udp-send-queue-and-worker--2026-12-20); [probe and acceptance](SEMANTIC_HISTORY.md#udp-probe-and-acceptance--2026-12-20); [connection startup](SEMANTIC_HISTORY.md#the-udp-transport-starts-its-own-connection--2026-12-20); [receive loop and admission](SEMANTIC_HISTORY.md#udp-receive-and-admission); [socket initialization](SEMANTIC_HISTORY.md#udp-socket-and-worker-initialization) | The base holds the socket and three endpoints. `CNetworkUDP` initializes the socket and owns its peers, send queue, probe counters and workers. |
| Bitmap upload | [CBitmapData.hpp](../src/assets/CBitmapData.hpp), [BitmapTextureLoading.cpp](../src/assets/BitmapTextureLoading.cpp) | [Dimensions, stride and pixel formats](SEMANTIC_HISTORY.md#bitmap-data-distinguishes-pixel-stride-from-rle-byte-count) | Row stride counts source pixels; locked texture pitch counts bytes. A nonzero RLE byte count selects run decoding. |
| D3D texture capabilities | [D3DBackend.hpp](../src/engine/D3DBackend.hpp) | [Shared `TextureCaps`](SEMANTIC_HISTORY.md#texture-creation-uses-d3d9-texturecaps) | Bitmap, DDS, and text textures use square-only bit `0x20` of the same `GetDeviceCaps` result. |
| Render state | [RenderModeManager.hpp](../src/engine/RenderModeManager.hpp), [D3DRenderStates.hpp](../src/engine/D3DRenderStates.hpp) | [Depth, cull, alpha, and stencil](SEMANTIC_HISTORY.md#the-render-cache-names-its-d3d9-states-and-stencil-passes); [sampler and blend modes](SEMANTIC_HISTORY.md#rendering-selects-named-sampler-and-blend-modes) | The cache restores device state; game stencil passes and blend modes are separate from D3D state IDs. |
| Resource pools | [ResourceHandleManagerLifetime.hpp](../src/assets/ResourceHandleManagerLifetime.hpp), [NetworkUdpPacketPool.hpp](../src/network/transport/NetworkUdpPacketPool.hpp) | [UDP lock](SEMANTIC_HISTORY.md#the-udp-packet-pool-uses-the-real-critical-section); [pointer-resource locks](SEMANTIC_HISTORY.md#pointer-resource-pools-use-the-same-critical-section); [texture token lookup](SEMANTIC_HISTORY.md#texture-size-queries-use-the-service-lookup) | Packet, texture, sound and wave managers hold `CriticalSectionWrapper` at `+0x48`. Texture-size queries use the service's own token lookup. |
| BGM | [BgmService.hpp](../src/audio/BgmService.hpp), [BgmStreamRuntime.hpp](../src/audio/BgmStreamRuntime.hpp) | [Service and stream manager](SEMANTIC_HISTORY.md#bgm-lifetime-and-handle-allocation-use-the-production-owners); [Vorbis callbacks](SEMANTIC_HISTORY.md#vorbis-callback-comparisons-use-the-games-source) | One service at `0x007026E0` owns the playback and loading threads. Its manager pairs 16-bit token slots with 16-bit generations; the free list stores slot indices, not tokens. |
| Menu and device input | [InputManager.hpp](../src/input/InputManager.hpp), [MenuInputRuntime.cpp](../src/input/MenuInputRuntime.cpp) | [Input record copies and lifetime](SEMANTIC_HISTORY.md#the-input-vector-copies-real-device-records) | `CInputManager` owns one `HoldCounters`; menus bind to its axes or buttons. The gamepad vector at `0x006FCA2C` holds 0x68-byte `CInputManagerEx` records. |
| Fighter commands | [FighterCommandBits.hpp](../src/characters/FighterCommandBits.hpp), [FighterInputHistory.hpp](../src/characters/FighterInputHistory.hpp), [FighterCommandFlagsRuntime.cpp](../src/characters/FighterCommandFlagsRuntime.cpp) | [Movement and motion flags](SEMANTIC_HISTORY.md#fighter-command-words-name-their-motions-and-buttons); [packed input history](SEMANTIC_HISTORY.md#fighter-input-history-and-command-tokens-use-separate-bits) | The matcher reads a 90-sample history. Its output is two words: movement and motion. The secondary word has one A/B/C/D nibble per motion; values 700–799 are tested as action requests before motion bits. |
| Replay storage | [ReplayStorage.hpp](../src/input/ReplayStorage.hpp), [BattleControlWord.hpp](../src/input/BattleControlWord.hpp) | [Replay storage](SEMANTIC_HISTORY.md#the-replay-storage--2026-12-19); [recorded control words](SEMANTIC_HISTORY.md#replay-control-words-separate-fighter-input-from-menu-keys) | Both sides carry ten fighter-input bits. Only the first side's offline recording carries the six menu-key bits. |
| Decks | [GameMode.hpp](../src/battle/GameMode.hpp), [PlayerSlotRecord.hpp](../src/ui/profile/PlayerSlotRecord.hpp), [SpellData.hpp](../src/battle/spell/SpellData.hpp) | [Short decks](SEMANTIC_HISTORY.md#decks-hold-short-card-ids--2026-12-19); [filtered spell CSV](SEMANTIC_HISTORY.md#filtered-spell-csv-uses-the-decks-real-containers); [deck filter pages](SEMANTIC_HISTORY.md#deck-filter-pages-are-not-card-record-categories) | Decks hold short card IDs. The loader fills the texture deque and spell-record map; filter page numbers are not the card CSV categories. |
| Menus | [Menu.hpp](../src/ui/menu/Menu.hpp), [ProfileMenu.hpp](../src/ui/profile/ProfileMenu.hpp), [ProfileDeckEdit.hpp](../src/ui/profile/ProfileDeckEdit.hpp) | [Message box helpers](SEMANTIC_HISTORY.md#spell-card-records-the-message-box-helpers-are-menu-members--2026-12-19); [deck editor](SEMANTIC_HISTORY.md#the-deck-editors-own-members--2026-12-19); [profile file workflows](SEMANTIC_HISTORY.md#profile-file-workflows-use-vc8-strings) | The shared message box helpers are non-static `Menu` members whose bodies ignore `this`. Profile names, paths and prompts use the VC8 `std::string`. |
| Connect menu | [MenuConnect.hpp](../src/ui/connect/MenuConnect.hpp), [ConnectConfigFile.hpp](../src/ui/connect/ConnectConfigFile.hpp) | [Connect menu owner](SEMANTIC_HISTORY.md#the-connect-menu-owns-its-state--2026-12-20) | The menu owns the cursor array, endpoint and profile prompts. The network session owns the transport; `GameConfig` owns persistent connection history. |

## Open structure

[RE_HANDOFF.md](RE_HANDOFF.md#where-to-pick-up) lists the open groups:
the character roots below, the PAT loaders' texture-handle containers,
and a few single files.
Use `scripts/repo-python scripts/report-semantic-debt.py` for current counts.

- **Remaining character call boundaries**:
  - Aya's object update uses the shared spawn and effect methods. Only the
    action 811 spawn keeps an `int`-slot view, to preserve action 817's x87
    load order.
  - Reimu's object update is owned by `ReimuObject`, but the eight
    word-slot calls to the fighter's spawn method still preserve an x87
    load order in action 869.
- The bindings in `scripts/probe-game-link.py` pair each remaining view
  method with its owner's symbol, which tells the owner to fold into. A few
  bindings still express a known compiler boundary: some
  `TitleResourceManager::load_texture` callers keep a named result local
  to preserve the target's instruction order.
- Generic member stems (`color`, `cursor`, `config`, ...) keep offset
  suffixes where a base class or local makes the plain name unsafe.
- **File layout:** the target's Rich header records 42 VC8 C++ LTCG objects
  (prodid 0x72, build 50727); it does not tell us which functions originally
  shared a translation unit. Many current files are small because the exact
  units isolate a function or family. Before merging or deleting one, check
  the production source list, exact-unit providers, and `.cpp` includes and
  `TH105_*_ELSEWHERE` guards. The [retired Aya scaffold](AYA_EVIDENCE.md#object-action-state-0x0061a290-exact)
  was neither a production source nor an exact-unit provider.

## Former names

Dated notes from the exact phase use the names of their time. The views
folded on 2026-12-19 map as follows; earlier renames are in
SEMANTIC_HISTORY and `config/functions.csv` keeps every address.

| Former name | Current owner |
| --- | --- |
| `BattleInputGate`, `ReplayStorageLifetime`, `NetworkInputSinkView`, `ReplayFilenameView`, `ReplayHeaderServiceView` | `ReplayStorage` |
| `SynchronizedInputState`, `FixedSlotEnvelope(View)`, `FixedBattleSetupSlotView` | `ReplayStorageSlot` |
| `NetworkStateRecord4C`, `NetworkQueuePair48`, `NetworkQueueSlot20` | `MatchSetup`, `MatchSetup::Side` |
| `CNetwork{Server,Client}*View`, `ClientPacingView`, `ClientImportView`, `DispatchOwner`, `NetworkSessionResultView` | `CNetworkServer`, `CNetworkClient`, `CNetworkBase` |
| `ScenarioTransitionView`, `BattlePhaseStoryView` | `BattlePhaseBlock` |
| `SpellRecordView` | `SpellCardRecord` |
| `BgmServiceLifetime`, `BgmAllocationServiceView`, `BgmAllocationManager50` | `BgmService` and `BgmStreamManager` |
| `PaletteDataView`, `CBitmapSourceView`, `CsvReaderLifetimeView` | `PaletteData`, `BitmapSource`, `CsvContext` |
| `DirectInput8View`, `DirectInputDevice8View` (and `*VtableView`) | `IDirectInput8`, `IDirectInputDevice8` (`*Vtbl`) |

## Lookup

    rg -n "0x00702A1C|g_main_window" src config docs

The address disambiguates names; `config/functions.csv` keeps every function
address after a rename.
