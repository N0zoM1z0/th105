#include "FighterRoster.hpp"
#include "AfterimageTrail.hpp"
#include "characters/Character.hpp"
#include "characters/CharacterObjectManager.hpp"
#include "engine/CRenderer.hpp"
#include "battle/BattleState.hpp"

namespace th105 {

void FighterRoster::render_fighters_with_priority()
{
    if (active_fighters[1]->current_action >= FighterHitCancelOnlyFirst) {
        if (active_fighters[0]->current_action < FighterHitCancelOnlyFirst)
            g_foreground_fighter_slot = 1;
    } else {
        if (active_fighters[0]->current_action >= FighterHitCancelOnlyFirst)
            g_foreground_fighter_slot = 0;
    }

    g_renderer.set_depth_state(true, true);
    g_renderer.set_depth_compare(D3DCompareAlways);

    active_fighters[1 - g_foreground_fighter_slot]->render_main();
    active_fighters[g_foreground_fighter_slot]->render_main();

    g_renderer.set_depth_state(false, false);
    for (unsigned i = 2; i < active_fighters.size(); ++i)
        active_fighters[i]->render_main();
}

void FighterRoster::render_stage_projections()
{
    for (unsigned i = 0; i < active_fighters.size(); ++i)
        active_fighters[i]->object_manager->render_stage_projections_each();
    for (unsigned i = 0; i < active_fighters.size(); ++i)
        active_fighters[i]->render_stage_projection();
}

void FighterRoster::render_objects_for_layer(int layer)
{
    for (unsigned i = 0; i < active_fighters.size(); ++i)
        active_fighters[i]->object_manager->render_group_each(layer);
}

void FighterRoster::render_fighter_afterimages()
{
    for (unsigned i = 0; i < active_fighters.size(); ++i)
        active_fighters[i]->render_history.render_afterimages();
}

void FighterRoster::render_spell_cut_ins()
{
    for (unsigned i = 0; i < active_fighters.size(); ++i)
        active_fighters[i]->cut_in.render();
}

} // namespace th105
