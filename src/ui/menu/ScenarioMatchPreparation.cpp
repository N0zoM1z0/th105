#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>
#include "engine/Mt19937.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/menu/ScenarioMatchPreparation.hpp"

namespace th105 {

void __cdecl prepare_scenario_match(int player)
{
    (void)player;
    unsigned char one = 1;
    g_match_setup.sides[1].player_index = one;
    g_match_setup.sides[0].fighter_category = FighterCategoryStandard;

    int zero = 0;
    PlayerSlotRecord *record = g_player_slot_records;
    g_match_setup.sides[0].player_index = zero;
    g_match_setup.sides[1].fighter_category = FighterCategoryStoryOpponent;
    g_match_setup.sides[0].palette = zero;
    g_match_setup.sides[1].palette = zero;
    record->saved_deck(
        &g_match_setup.sides[0].deck,
        g_match_setup.sides[0].character_key);

    record->select_input_source(
        g_selected_input_sources[0]);
    g_match_setup.sides[0].transition_link = &record->input_link;
    g_match_setup.sides[1].transition_link = 0;
    g_match_setup.seed = mt19937_next_u32();
    g_match_setup.stage = zero;
    g_match_setup.bgm_id = zero;
}

} // namespace th105
