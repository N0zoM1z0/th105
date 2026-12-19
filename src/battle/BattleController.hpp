#pragma once
#include "input/MenuInputRuntime.hpp"
#include "audio/IndexedSoundEvents.hpp"

#include "ui/select/UiSelectionState.hpp"

#include "engine/CriticalSectionWrapper.hpp"
#include "battle/spell/SpellData.hpp"
#include "battle/effects/BattleEnvironment.hpp"

namespace th105 {

class Character;
struct CInfoManagerStory;
struct MatchSetup;
struct CBattleManagerBase;
struct ReplayStorage;

unsigned __cdecl get_session_setup_option();
ReplayStorage *__cdecl get_player2_input();
void __cdecl install_menu_object(void *object);




} // namespace th105
