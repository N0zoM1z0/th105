#include "battle/BattleController.hpp"
#include "battle/StoryScenario.hpp"
#include "battle/BattleManagerStory.hpp"
#include "battle/BattleObjectManager.hpp"
#include "battle/fighter/FighterRoster.hpp"
#include "battle/info/InfoManager.hpp"
#include "battle/scenario/StoryLoad.hpp"

namespace th105 {

void __cdecl apply_story_match_setup(MatchSetup *setup)
{
    g_scene_renderer->prepare_battle_setup(setup);
}

void __cdecl load_next_story_opponent()
{
    MatchSetup::Side *side = &get_match_setup()->sides[1];
    if (g_story_scenario != 0)
        g_story_scenario->read_opponent_row(side);
    g_fighter_roster->initialize_slot(2, side, false);
}

void __cdecl reset_story_loading_runtime()
{
    g_battle_object_manager->reset_render_state();
    g_fighter_roster->release_slots_and_signal();
    g_scene_renderer->on_runtime_reset();
}

void __cdecl initialize_story_managers()
{
    g_scene_renderer = new CBattleManagerStory;
    g_info_manager = new CInfoManagerStory;
}

} // namespace th105
