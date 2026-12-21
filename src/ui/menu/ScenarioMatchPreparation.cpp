#include "ui/profile/PlayerSlotRecord.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>

namespace th105 {

extern signed char g_selected_input_sources[];
unsigned __cdecl mt19937_next_u32();

void __cdecl prepare_scenario_match(int player)
{
    (void)player;
    unsigned char one = 1;
    g_match_setup.sides[1].player_index = one;
    g_match_setup.sides[0].fighter_category = FighterCategoryStandard;

    int zero = 0;
    PlayerSlotRecord *record = g_player_slot_records;
    g_match_setup.sides[0].player_index = static_cast<unsigned char>(zero);
    g_match_setup.sides[1].fighter_category = FighterCategoryStoryOpponent;
    g_match_setup.sides[0].palette = static_cast<unsigned char>(zero);
    g_match_setup.sides[1].palette = static_cast<unsigned char>(zero);
    record->saved_deck(
        &g_match_setup.sides[0].deck,
        g_match_setup.sides[0].character_key_00);

    record->select_input_source(
        static_cast<unsigned char>(g_selected_input_sources[0]));
    g_match_setup.sides[0].transition_link = &record->input_link;
    g_match_setup.sides[1].transition_link = 0;
    g_match_setup.seed_48 = mt19937_next_u32();
    g_match_setup.stage = static_cast<unsigned char>(zero);
    g_match_setup.bgm_id = static_cast<unsigned char>(zero);
}

} // namespace th105
