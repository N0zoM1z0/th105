#include "battle/collision/Collision.hpp"
#include "SharedBattlePhase.hpp"
#include "BattleManagerBase.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "SharedBattleRuntime.hpp"

namespace th105 {

struct InfoManagerPhaseView;
typedef void (__thiscall *InfoManagerPhaseCallback)(
    InfoManagerPhaseView *manager);

struct InfoManagerPhaseView {
    InfoManagerPhaseCallback *vtable;
};

void Character::emit_fighter_effect_433cc0(
    short effect_code,
    float x,
    float y,
    unsigned char direction,
    int trailing_value)
{
    g_effect_sink->emit_effect(
        effect_code, x, y, direction, trailing_value, this);
}

void SharedBattlePhaseController::run_shared_battle_phase_sequence()
{
    g_battle_object_manager->render_back_layer();
    g_render_mode_manager.set_blend_mode(1);
    g_render_mode_manager.set_mode(2);
    g_fighter_phase_context->phase_463970();
    g_render_mode_manager.set_mode(1);
    g_battle_object_manager->render_middle_layer();
    g_fighter_phase_context->phase_463a00(-2);
    g_fighter_phase_context->phase_463ab0();
    g_fighter_phase_context->phase_463a60();
    g_battle_effect_pool->render_effects_for_layer(-1);
    g_fighter_phase_context->phase_463a00(-1);
    g_fighter_phase_context->phase_463820();
    g_fighter_phase_context->phase_463a00(1);
    g_fighter_phase_context->phase_463a00(2);
    g_battle_effect_pool->render_effects_for_layer(1);
    g_battle_object_manager->render_front_layer();
}

void CBattleManagerBase::render_battle()
{
    g_render_mode_manager.prepare_frame();
    reinterpret_cast<SharedBattlePhaseController *>(this)->run_shared_battle_phase_sequence();

    InfoManagerPhaseView *manager =
        reinterpret_cast<InfoManagerPhaseView *>(g_info_manager);
    manager->vtable[5](manager);
}

} // namespace th105
