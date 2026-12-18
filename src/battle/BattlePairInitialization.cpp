#include "BattleController.hpp"
#include "battle/collision/Collision.hpp"
#include "GlobalBattlePairState.hpp"
#include "PairEmbeddedMode.hpp"
#include "battle/effects/EventEffectStateData.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "SharedBattleRuntime.hpp"

#include <cstring>

extern float stage_surface_heights[0x500];

namespace th105 {

typedef void (__thiscall *FighterVslot44)(Character *fighter);

struct PairRendererView;
typedef void (__thiscall *PairRendererCallback)(PairRendererView *renderer);

struct PairRendererView {
    PairRendererCallback *vtable;
};

extern EventEffectStateData *g_event_effect_state;
extern int g_pair_state;
extern short g_weather_timer;

void BattleController::initialize_battle_fighter_pair_46a490()
{
    int zero = 0;

    fighter_0c = reinterpret_cast<Character *>(g_fighter_phase_context->get_slot_character(zero));
    fighter_10 = reinterpret_cast<Character *>(g_fighter_phase_context->get_slot_character(1));

    fighter_0c->reset_for_roster(fighter_10);
    fighter_10->reset_for_roster(fighter_0c);

    reinterpret_cast<FighterVslot44>(
        (*reinterpret_cast<void ***>(fighter_0c))[17])(fighter_0c);
    reinterpret_cast<FighterVslot44>(
        (*reinterpret_cast<void ***>(fighter_10))[17])(fighter_10);

    g_fighter_phase_context->finish_fighter_slot_setup(zero);
    g_fighter_phase_context->finish_fighter_slot_setup(1);

    g_global_battle_setup_state.initialize_pair_metadata(
        &fighter_0c->position_x,
        &fighter_0c->position_y,
        &fighter_10->position_x,
        &fighter_10->position_y);

    g_effect_sink->unknown_10();
    reinterpret_cast<CollisionContext *>(this)->reset_collision_extents();

    result_84 = zero;
    g_pair_state = zero;
    frame_counter = zero;
    *reinterpret_cast<int *>(unknown_08) = zero;
    std::memset(
        stage_surface_heights,
        zero,
        sizeof(stage_surface_heights));

    PairRendererView *renderer = reinterpret_cast<PairRendererView *>(g_info_manager);
    renderer->vtable[3](renderer);

    g_event_effect_state->reset_runtime_state_469f40();

    g_weather_timer = static_cast<short>(zero);
    reinterpret_cast<PairEmbeddedModeView *>(&frame_counter)
        ->set_weather(16, 1);

    g_pair_input_state->reset();

    result_84 = zero;
    dispatch_round_phase_34(zero);
}

} // namespace th105
