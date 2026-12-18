# Semantic index

Where the current declarations and their evidence live. The batch records in
[SEMANTIC_HISTORY.md](SEMANTIC_HISTORY.md) are dated; the sources linked here
are current. For method and acceptance rules see
[SEMANTIC_RECONSTRUCTION.md](SEMANTIC_RECONSTRUCTION.md).

| Subsystem | Declarations | Evidence | Key distinction |
| --- | --- | --- | --- |
| Animated objects | [AttackObject.hpp](../src/battle/animation/AttackObject.hpp) (`AnimationObjectBase`, `AnimationObject`, `AttackObjectState`, `AttackObject`), [AnimationSpriteState.hpp](../src/battle/animation/AnimationSpriteState.hpp) | [Animation and attack object state](SEMANTIC_HISTORY.md#animation-and-attack-object-state--2026-12-17); [flat animation state](SEMANTIC_HISTORY.md#flat-animation-state-named-attack-state--2026-12-18) | Animation fields are plain members; attack fields stay in `attack_state` because its inlined constructor orders the vptr store first. |
| Collision | [Collision.hpp](../src/battle/collision/Collision.hpp), [CollisionPreparation.cpp](../src/battle/collision/CollisionPreparation.cpp), [CandidateFighterResolver.cpp](../src/battle/collision/CandidateFighterResolver.cpp) | [Collision boxes](SEMANTIC_HISTORY.md#collision-boxes-hand-and-object-manager--2026-12-18); [invulnerability timers](SEMANTIC_HISTORY.md#fighter-invulnerability-and-guard-timers--2026-12-18) | Attack boxes carry rotation descriptors; hurt boxes do not. Collision result 6 is a graze. |
| Fighter | [Character.hpp](../src/characters/Character.hpp), [CharacterEx.hpp](../src/characters/CharacterEx.hpp), [RosterFighters.hpp](../src/characters/RosterFighters.hpp) | [Gauges and combo](SEMANTIC_HISTORY.md#fighter-gauges-combo-and-weather-copy--2026-12-18); [cards](SEMANTIC_HISTORY.md#card-gauge-hand-and-spirit-orbs--2026-12-18); [input](SEMANTIC_HISTORY.md#fighter-input-landing-slide-and-category--2026-12-18); [work slots](SEMANTIC_HISTORY.md#fighter-work-slots-and-the-weather-seal--2026-12-18); [skills](SEMANTIC_HISTORY.md#skill-levels-and-skill-card-levels--2026-12-18) | `Character` is the one declaration of the fighter (the RTTI name); the per-file views still overlay it. The work slots are per-action scratch kept as scalars. |
| Character objects | [CharacterObject.hpp](../src/characters/CharacterObject.hpp), [RosterObjectPools.hpp](../src/characters/RosterObjectPools.hpp) | [Object links](SEMANTIC_HISTORY.md#character-object-links--2026-12-18); [work slots and grazing](SEMANTIC_HISTORY.md#character-object-work-slots-and-grazing--2026-12-18) | `CObjectBase` sits at +0x330 behind the polymorphic `AttackObject`. |
| Effect objects | [EffectObjectHierarchy.hpp](../src/battle/effects/EffectObjectHierarchy.hpp) | [Effect object state](SEMANTIC_HISTORY.md#effect-object-state--2026-12-18) | Effects derive from `AnimationObject` only; their `CObjectBase` sits at +0x158. |
| Weather | [BattleSetupStateStorage.cpp](../src/battle/BattleSetupStateStorage.cpp), [PairEmbeddedMode.cpp](../src/battle/PairEmbeddedMode.cpp), [BattleManagerEventTimer.cpp](../src/battle/BattleManagerEventTimer.cpp), [FighterSharedUpdate.cpp](../src/battle/fighter/FighterSharedUpdate.cpp) | [Weather state](SEMANTIC_HISTORY.md#weather-state--2026-12-18); [weather seal](SEMANTIC_HISTORY.md#fighter-work-slots-and-the-weather-seal--2026-12-18) | 16 means no weather; 14 is resolved to a random weather. The weather ids are not named yet. |
| Battle setup | [GameMode.hpp](../src/battle/GameMode.hpp), [GameConfig.hpp](../src/config/GameConfig.hpp) | [Battle difficulty and stage](SEMANTIC_HISTORY.md#battle-difficulty-and-stage--2026-12-17) | Difficulty comes from the configuration; the stage byte from `publish_stage`. |

## Open structure

- About 500 `*View` overlays and 1,560 link bindings remain. Most views are
  per-file partial layouts of the fighter or of a character object. Since
  `Fighter` merged into `Character`, a view method bound to a `Character`
  method can call it on `Character` directly; the per-character views can
  become methods of the roster classes in `RosterFighters.hpp`.
- Generic member stems (`color`, `cursor`, `config`, ...) keep offset
  suffixes where a base class or local makes the plain name unsafe.

- File layout. The Rich header lists 42 objects compiled as C++ with LTCG
  (prodid 0x72, VC8 build 50727); the other C/C++ records (0x6D, 0x6E) are
  the static CRT and STL. The game was about 42 translation units; `src` has
  935 `.cpp` files with a median of 48 lines, as the per-function exact work
  left them. The sources are grouped by subsystem (`characters/<fighter>`,
  `battle/{animation,background,collision,effects,fighter,info,input,
  scenario,spell}`, `ui/{connect,design,menu,profile,replay,scene,select}`,
  `network/{transport,packets}`), which changes no code. Of the 107 sources
  only exact units compile, 24 are included by game sources and 17 hold the
  only implementation of a function the game takes from elsewhere
  (`TH105_*_ELSEWHERE`), so they stay beside their subsystem. About 20
  `.cpp` files are compiled by nothing; most still hold the only source of
  some function. Merging files towards class-sized translation units waits
  for the view folding: per-file views would clash, and the exact units
  compile one file without LTCG, where a merge can change inlining.

## Lookup

    rg -n "0x00702A1C|g_main_window" src config docs

The address disambiguates names; `config/functions.csv` keeps every function
address after a rename.
