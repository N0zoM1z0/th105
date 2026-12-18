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
    g_match_setup.sides[1].fighter_option_04 = one;
    g_match_setup.sides[0].fighter_category_06 = one;

    int zero = 0;
    PlayerSlotRecord *record = g_player_slot_records;
    g_match_setup.sides[0].fighter_option_04 = static_cast<unsigned char>(zero);
    g_match_setup.sides[1].fighter_category_06 = 2;
    g_match_setup.sides[0].fighter_option_05 = static_cast<unsigned char>(zero);
    g_match_setup.sides[1].fighter_option_05 = static_cast<unsigned char>(zero);
    record->copy_deck(
        &g_match_setup.sides[0].deck,
        g_match_setup.sides[0].character_key_00);

    record->select_deck(
        static_cast<unsigned char>(g_selected_input_sources[0]));
    g_match_setup.sides[0].transition_link = &record->input_owner;
    g_match_setup.sides[1].transition_link = 0;
    g_match_setup.seed_48 = mt19937_next_u32();
    g_match_setup.stage = static_cast<unsigned char>(zero);
    g_match_setup.bgm_id = static_cast<unsigned char>(zero);
}

} // namespace th105
