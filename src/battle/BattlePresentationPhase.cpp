#include "battle/collision/Collision.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>

namespace th105 {
extern int g_pair_state;

void CBattleManagerBase::update_presentation()
{
    if (fighters[0]->texture_state_duration != 0 ||
        fighters[1]->texture_state_duration != 0)
        g_battle_object_manager->overlay_transparency_delta = -10;
    if (get_game_mode() != GAME_MODE_NETWORK_SERVER &&
        get_game_mode() != GAME_MODE_NETWORK_CLIENT)
        g_practice_settings->apply_to_fighters();
    g_battle_effect_pool->update_effects();
    g_battle_object_manager->update_background_runtime();
    ++g_pair_state;
}
}
