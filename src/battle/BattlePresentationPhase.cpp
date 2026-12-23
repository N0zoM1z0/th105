#include "battle/collision/Collision.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"

namespace th105 {

void CBattleManagerBase::update_presentation()
{
    if (fighters[0]->spell_overlay_ticks != 0 ||
        fighters[1]->spell_overlay_ticks != 0)
        g_battle_object_manager->overlay_transparency_delta = -10;
    if (get_game_mode() != GAME_MODE_NETWORK_SERVER &&
        get_game_mode() != GAME_MODE_NETWORK_CLIENT)
        g_practice_settings->apply_to_fighters();
    g_battle_effect_pool->update_effects();
    g_battle_object_manager->update_background_runtime();
    ++g_pair_state;
}
}
