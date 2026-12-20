#include "battle/collision/Collision.hpp"
#include "battle/SharedBattleRuntime.hpp"
#include "battle/info/InfoManager.hpp"
#include "SharedBattlePhase.hpp"
#include "BattleManagerBase.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "SharedBattleRuntime.hpp"

namespace th105 {



void SharedBattlePhaseController::run_shared_battle_phase_sequence()
{
    g_battle_object_manager->render_back_layer();
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    g_fighter_phase_context->phase_463970();
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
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

    g_info_manager->render_info();
}

} // namespace th105

void AnimationObject::emit_effect(
    short effect_code,
    float x,
    float y,
    unsigned char direction,
    int trailing_value)
{
    th105::g_battle_effect_pool->spawn_effect(
        effect_code, x, y, direction, trailing_value, reinterpret_cast<int>(this));
}
