#include "BattleController.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/SharedBattle.hpp"
#include "BattleManagerStory.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/collision/Collision.hpp"
#include "BattleCamera.hpp"
#include "battle/effects/BattleEnvironment.hpp"
#include "battle/effects/EventEffectStateData.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "SharedBattle.hpp"

#include <cstring>
#include "battle/BattleState.hpp"
#include "battle/StageGeometry.hpp"

namespace th105 {

void CBattleManagerBase::initialize_fighter_pair()
{
    fighters[0] = g_fighter_phase_context->get_slot_character(0);
    fighters[1] = g_fighter_phase_context->get_slot_character(1);

    fighters[0]->set_opponent(fighters[1]);
    fighters[1]->set_opponent(fighters[0]);

    fighters[0]->initialize_battle_state();
    fighters[1]->initialize_battle_state();

    g_fighter_phase_context->finish_fighter_slot_setup(0);
    g_fighter_phase_context->finish_fighter_slot_setup(1);

    g_battle_camera.reset_tracking(&fighters[0]->position_x, &fighters[0]->position_y,
                                   &fighters[1]->position_x, &fighters[1]->position_y);

    g_battle_effect_pool->release_all_effects();
    reset_collision_extents();

    scene_result = 0;
    g_pair_state = 0;
    frame_counter = 0;
    round_start_request = 0;
    std::memset(stage_surface_heights, 0, sizeof(stage_surface_heights));

    g_info_manager->bind_fighters();

    g_event_effect_state->reset_runtime_state();

    g_weather_timer = 0;
    set_weather(WEATHER_NONE, 1);

    g_practice_settings->reset();

    scene_result = 0;
    enter_battle_phase(0);
}

} // namespace th105
