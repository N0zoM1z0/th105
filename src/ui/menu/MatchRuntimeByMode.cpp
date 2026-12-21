#include "ui/profile/PlayerSlotRecord.hpp"
#include "network/NetworkOwners.hpp"
#include "input/MenuInputRuntime.hpp"
#include "battle/GameMode.hpp"
#include "config/GameConfig.hpp"

#include <deque>

namespace th105 {

unsigned __cdecl mt19937_next_u32();

unsigned __cdecl prepare_match_runtime_by_mode(int)
{
    const GameMode mode = g_game_mode;
    const unsigned char one = 1;

    g_match_setup.sides[0].player_index = 0;
    g_match_setup.sides[1].player_index = one;
    g_match_setup.sides[0].fighter_category = FighterCategoryStandard;
    g_match_setup.sides[1].fighter_category = mode == GAME_MODE_PRACTICE
        ? FighterCategoryPracticeDummy : FighterCategoryStandard;

    const int deck_index = g_match_setup.sides[0].character_key_00;
    if (deck_index == g_match_setup.sides[1].character_key_00 &&
        g_match_setup.sides[0].palette == g_match_setup.sides[1].palette) {
        g_match_setup.sides[1].palette =
            static_cast<unsigned char>(
                one - g_match_setup.sides[0].palette);
    }

    switch (mode) {
    case GAME_MODE_VS_COM:
    case GAME_MODE_PRACTICE:
        g_player_slot_records[0].saved_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[1].load_default_deck(
            &g_match_setup.sides[1].deck,
            g_match_setup.sides[1].character_key_00);
        g_player_slot_records[0].select_input_source(
            g_selected_input_sources[0]);
        g_match_setup.sides[0].transition_link =
            &g_player_slot_records[0].input_link;
        g_match_setup.sides[1].transition_link = 0;
        break;

    case GAME_MODE_ARCADE:
        g_player_slot_records[0].saved_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[0].select_input_source(
            g_selected_input_sources[0]);
        g_match_setup.sides[0].transition_link =
            &g_player_slot_records[0].input_link;
        g_match_setup.sides[1].transition_link = 0;
        break;

    case GAME_MODE_NETWORK_SERVER:
        g_player_slot_records[0].saved_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[0].select_input_source(
            g_selected_input_sources[0]);
        g_network_session->input = g_network_session->local_link->manager;
        g_match_setup.sides[0].transition_link =
            &g_network_session->links[0];
        g_match_setup.sides[1].transition_link =
            &g_network_session->links[1];
        break;

    case GAME_MODE_NETWORK_CLIENT:
        g_player_slot_records[0].select_input_source(
            g_selected_input_sources[0]);
        g_network_session->input = g_network_session->local_link->manager;
        g_match_setup.sides[0].transition_link =
            &g_network_session->links[0];
        g_match_setup.sides[1].transition_link =
            &g_network_session->links[1];
        break;

    case GAME_MODE_VS_PLAYER:
        g_player_slot_records[0].saved_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[1].saved_deck(
            &g_match_setup.sides[1].deck,
            g_match_setup.sides[1].character_key_00);
        g_player_slot_records[0].select_input_source(
            g_selected_input_sources[0]);
        g_match_setup.sides[0].transition_link =
            &g_player_slot_records[0].input_link;
        if ((unsigned char)*reinterpret_cast<const unsigned short *>(g_selected_input_sources) == 0xff &&
            (unsigned char)(*reinterpret_cast<const unsigned short *>(g_selected_input_sources) >> 8) == 0xfe) {
            g_player_slot_records[1].select_input_source(InputSourceKeyboard);
        } else {
            g_player_slot_records[1].select_input_source(
                static_cast<signed char>(*reinterpret_cast<const unsigned short *>(g_selected_input_sources) >> 8));
        }
        g_match_setup.sides[1].transition_link =
            &g_player_slot_records[1].input_link;
        break;

    default:
        break;
    }

    g_match_setup.seed_48 = mt19937_next_u32();
    // The configured difficulty (GameConfig +0x64, 0x006FC5FC) selects the
    // match difficulty.
    g_match_setup.difficulty = g_game_config.difficulty;
    return g_match_setup.seed_48;
}

} // namespace th105
