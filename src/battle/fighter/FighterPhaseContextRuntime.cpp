#include "FighterPhaseContext.hpp"
#include "FighterPhaseRenderState.hpp"
#include "characters/Character.hpp"
#include "characters/CharacterObjectManager.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

extern signed char g_fighter_phase_order_flag;

void FighterPhaseContext::phase_463820()
{
    if (fighters[1]->current_action >= 300) {
        if (fighters[0]->current_action < 300)
            g_fighter_phase_order_flag = 1;
    } else {
        if (fighters[0]->current_action >= 300)
            g_fighter_phase_order_flag = 0;
    }

    g_render_mode_manager.set_depth_state(1, 1);
    g_render_mode_manager.set_depth_compare(D3DCompareAlways);

    fighters[1 - g_fighter_phase_order_flag]->render_main();
    fighters[g_fighter_phase_order_flag]->render_main();

    g_render_mode_manager.set_depth_state(0, 0);
    for (unsigned i = 2; i < fighters.size(); ++i)
        fighters[i]->render_main();
}

void FighterPhaseContext::phase_463970()
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->object_manager->invoke_slot_30_each();
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->render_to_battle_scene();
}

void FighterPhaseContext::phase_463a00(int value)
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->object_manager->render_group_each(value);
}

void FighterPhaseContext::phase_463a60()
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->phase_674.render_45aa00();
}

void FighterPhaseContext::phase_463ab0()
{
    for (unsigned i = 0; i < fighters.size(); ++i)
        fighters[i]->cut_in.render();
}

} // namespace th105
