#include "BattleController.hpp"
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

typedef void (__thiscall *FighterVslot44)(Character *fighter);


extern EventEffectStateData *g_event_effect_state;
extern int g_pair_state;
extern short g_weather_timer;

void BattleController::initialize_battle_fighter_pair_46a490()
{
    int zero = 0;

    fighters[0] = reinterpret_cast<Character *>(g_fighter_phase_context->get_slot_character(zero));
    fighters[1] = reinterpret_cast<Character *>(g_fighter_phase_context->get_slot_character(1));

    fighters[0]->reset_for_roster(fighters[1]);
    fighters[1]->reset_for_roster(fighters[0]);

    reinterpret_cast<FighterVslot44>(
        (*reinterpret_cast<void ***>(fighters[0]))[17])(fighters[0]);
    reinterpret_cast<FighterVslot44>(
        (*reinterpret_cast<void ***>(fighters[1]))[17])(fighters[1]);

    g_fighter_phase_context->finish_fighter_slot_setup(zero);
    g_fighter_phase_context->finish_fighter_slot_setup(1);

    g_battle_camera.reset_tracking(
        &fighters[0]->position_x,
        &fighters[0]->position_y,
        &fighters[1]->position_x,
        &fighters[1]->position_y);

    g_effect_sink->unknown_10();
    reinterpret_cast<CollisionContext *>(this)->reset_collision_extents();

    scene_result = zero;
    g_pair_state = zero;
    frame_counter = zero;
    *reinterpret_cast<int *>(unknown_08) = zero;
    std::memset(
        stage_surface_heights,
        zero,
        sizeof(stage_surface_heights));

    g_info_manager->bind_fighters();

    g_event_effect_state->reset_runtime_state_469f40();

    g_weather_timer = static_cast<short>(zero);
    reinterpret_cast<Environment *>(&frame_counter)
        ->set_weather(16, 1);

    g_pair_input_state->reset();

    scene_result = zero;
    dispatch_round_phase_34(zero);
}

} // namespace th105
