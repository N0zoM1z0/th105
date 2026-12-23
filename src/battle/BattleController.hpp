#pragma once
#include "input/MenuInputRuntime.hpp"
#include "audio/IndexedSoundEvents.hpp"

#include "ui/select/UiMenuStackControl.hpp"

#include "engine/CCriticalSection.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/GameMode.hpp"
#include "input/Input.hpp"
#include "ui/scene/UiSceneStateFacades.hpp"

namespace th105 {

class Character;
struct CInfoManagerStory;
struct MatchSetup;
struct CBattleManagerBase;
struct ReplayStorage;

} // namespace th105
