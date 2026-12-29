#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>
#include "engine/Mt19937.hpp"
#include "input/MenuInput.hpp"
#include "ui/menu/ScenarioMatchPreparation.hpp"
#include "battle/StageIds.hpp"

namespace th105 {

void __cdecl prepare_scenario_match(int player)
{
    (void)player;
    g_match_setup.sides[1].player_index = 1;
    g_match_setup.sides[0].fighter_category = FighterCategoryStandard;

    g_match_setup.sides[0].player_index = 0;
    g_match_setup.sides[1].fighter_category = FighterCategoryStoryOpponent;
    g_match_setup.sides[0].palette = 0;
    g_match_setup.sides[1].palette = 0;
    g_player_slot_records[0].saved_deck(&g_match_setup.sides[0].deck,
                                        g_match_setup.sides[0].character_key);

    g_player_slot_records[0].select_input_source(g_selected_input_sources[0]);
    g_match_setup.sides[0].transition_link = &g_player_slot_records[0].input_link;
    g_match_setup.sides[1].transition_link = 0;
    g_match_setup.seed = mt19937_next_u32();
    g_match_setup.stage = StageCollapsedShrine;
    g_match_setup.bgm_id = BgmCollapsedShrine;
}

} // namespace th105
