#include "BattleController.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "BattleManagerStory.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/collision/Collision.hpp"
#include "BattleCamera.hpp"
#include "PairEmbeddedMode.hpp"
#include "battle/effects/EventEffectStateData.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "SharedBattleRuntime.hpp"

#include <cstring>

extern float stage_surface_heights[0x500];

namespace th105 {



extern EventEffectStateData *g_event_effect_state;
extern int g_pair_state;
extern short g_weather_timer;

void CBattleManagerBase::initialize_fighter_pair()
{
    int zero = 0;

    fighters[0] = reinterpret_cast<Character *>(g_fighter_phase_context->get_slot_character(zero));
    fighters[1] = reinterpret_cast<Character *>(g_fighter_phase_context->get_slot_character(1));

    fighters[0]->reset_for_roster(fighters[1]);
    fighters[1]->reset_for_roster(fighters[0]);

    fighters[0]->initialize_battle_state();
    fighters[1]->initialize_battle_state();

    g_fighter_phase_context->finish_fighter_slot_setup(zero);
    g_fighter_phase_context->finish_fighter_slot_setup(1);

    g_battle_camera.reset_tracking(
        &fighters[0]->position_x,
        &fighters[0]->position_y,
        &fighters[1]->position_x,
        &fighters[1]->position_y);

    g_battle_effect_pool->release_all_effects();
    reset_collision_extents();

    scene_result = zero;
    g_pair_state = zero;
    frame_counter = zero;
    pending = zero;
    std::memset(
        stage_surface_heights,
        zero,
        sizeof(stage_surface_heights));

    g_info_manager->bind_fighters();

    g_event_effect_state->reset_runtime_state_469f40();

    g_weather_timer = static_cast<short>(zero);
    set_weather(WEATHER_NONE, 1);

    g_practice_settings->reset();

    scene_result = zero;
    enter_battle_phase(zero);
}

} // namespace th105
