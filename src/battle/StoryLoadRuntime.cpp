#include "BattleController.hpp"
#include "BattlePhaseBlock.hpp"
#include "BattleManagerStory.hpp"
#include "BattleObjectManagerRuntime.hpp"
#include "FighterPhaseContext.hpp"
#include "InfoManager.hpp"

namespace th105 {

void __cdecl apply_story_match_setup(MatchSetup *setup)
{
    g_scene_renderer->prepare_battle_setup_472110(setup);
}

void __cdecl initialize_story_slot_two()
{
    MatchSetup::Side *side = &get_match_setup()->sides_08[1];
    if (g_battle_phase_block != 0)
        g_battle_phase_block->parse_scenario_event_row_4591d0(side);
    g_fighter_phase_context->initialize_slot(2, side, false);
}

void __cdecl reset_story_loading_runtime()
{
    g_battle_object_manager->reset_render_state();
    g_fighter_phase_context->release_slots_and_signal_464f90();
    g_scene_renderer->slot_08();
}

void __cdecl initialize_story_managers()
{
    g_scene_renderer = new CBattleManagerStory;
    g_info_manager = reinterpret_cast<InfoManager *>(new CInfoManagerStory);
}

} // namespace th105
