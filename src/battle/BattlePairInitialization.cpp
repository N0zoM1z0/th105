#include "BattleController.hpp"
#include "Collision.hpp"
#include "GlobalBattlePairState.hpp"
#include "PairEmbeddedMode.hpp"
#include "EventEffectStateData.hpp"
#include "FighterPhaseContext.hpp"
#include "SharedBattleRuntime.hpp"

#include <cstring>

extern float stage_surface_heights[0x500];

namespace th105 {

typedef void (__thiscall *FighterVslot44)(Fighter *fighter);

struct PairRendererView;
typedef void (__thiscall *PairRendererCallback)(PairRendererView *renderer);

struct PairRendererView {
    PairRendererCallback *vtable_00;
};

extern EventEffectStateData *g_event_effect_state;
extern int g_pair_state;
extern short g_info_mode_value_6fa88c;

void BattleController::initialize_battle_fighter_pair_46a490()
{
    int zero = 0;

    fighter_0c = reinterpret_cast<Fighter *>(g_fighter_phase_context->get_slot_character(zero));
    fighter_10 = reinterpret_cast<Fighter *>(g_fighter_phase_context->get_slot_character(1));

    fighter_0c->reset_for_roster_45e040(fighter_10);
    fighter_10->reset_for_roster_45e040(fighter_0c);

    reinterpret_cast<FighterVslot44>(
        (*reinterpret_cast<void ***>(fighter_0c))[17])(fighter_0c);
    reinterpret_cast<FighterVslot44>(
        (*reinterpret_cast<void ***>(fighter_10))[17])(fighter_10);

    g_fighter_phase_context->finish_fighter_slot_setup(zero);
    g_fighter_phase_context->finish_fighter_slot_setup(1);

    g_global_battle_setup_state.initialize_pair_metadata(
        &fighter_0c->x_ec,
        &fighter_0c->y_f0,
        &fighter_10->x_ec,
        &fighter_10->y_f0);

    g_effect_sink->unknown_10();
    reinterpret_cast<CollisionContext *>(this)->reset_collision_extents();

    result_84 = zero;
    g_pair_state = zero;
    frame_counter_04 = zero;
    *reinterpret_cast<int *>(unknown_08) = zero;
    std::memset(
        stage_surface_heights,
        zero,
        sizeof(stage_surface_heights));

    PairRendererView *renderer = reinterpret_cast<PairRendererView *>(g_info_manager);
    renderer->vtable_00[3](renderer);

    g_event_effect_state->reset_runtime_state_469f40();

    g_info_mode_value_6fa88c = static_cast<short>(zero);
    reinterpret_cast<PairEmbeddedModeView *>(&frame_counter_04)
        ->select_pair_mode_434780(16, 1);

    g_pair_input_state->reset();

    result_84 = zero;
    dispatch_round_phase_34(zero);
}

} // namespace th105
