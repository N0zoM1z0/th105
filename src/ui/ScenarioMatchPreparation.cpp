#include "PlayerSlotDeckView.hpp"
#include "battle/GameMode.hpp"
#include <stddef.h>

namespace th105 {

struct PlayerSlotRecordScenarioView {
    void select_deck(unsigned char source);
};

extern unsigned char g_scenario_deck_storage;
extern unsigned char g_player_slot_records[];
extern signed char g_selected_input_sources[];
unsigned __cdecl mt19937_next_u32();

void __cdecl prepare_scenario_match(int player)
{
    (void)player;
    unsigned char one = 1;
    g_match_setup.sides_08[1].fighter_option_04 = one;
    g_match_setup.sides_08[0].fighter_category_06 = one;

    int zero = 0;
    PlayerSlotRecordScenarioView *record =
        reinterpret_cast<PlayerSlotRecordScenarioView *>(g_player_slot_records);
    g_match_setup.sides_08[0].fighter_option_04 = static_cast<unsigned char>(zero);
    g_match_setup.sides_08[1].fighter_category_06 = 2;
    g_match_setup.sides_08[0].fighter_option_05 = static_cast<unsigned char>(zero);
    g_match_setup.sides_08[1].fighter_option_05 = static_cast<unsigned char>(zero);
    reinterpret_cast<PlayerSlotDeckView *>(g_player_slot_records)->copy_deck(
        &g_match_setup.sides_08[0].deck_08,
        g_match_setup.sides_08[0].character_key_00);

    record->select_deck(
        static_cast<unsigned char>(g_selected_input_sources[0]));
    g_match_setup.sides_08[0].transition_link_1c = &g_scenario_deck_storage;
    g_match_setup.sides_08[1].transition_link_1c = 0;
    g_match_setup.seed_48 = mt19937_next_u32();
    g_match_setup.stage_04 = static_cast<unsigned char>(zero);
    g_match_setup.bgm_id_05 = static_cast<unsigned char>(zero);
}

} // namespace th105
