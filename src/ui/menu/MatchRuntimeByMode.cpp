#include "ui/profile/PlayerSlotRecord.hpp"
#include "input/MenuInputRuntime.hpp"
#include "battle/GameMode.hpp"
#include "config/GameConfig.hpp"

#include <deque>

namespace th105 {

// The network session's input links (+0x1F0): one per side, then the
// local player's link and the managers copied from it.
struct MatchNetworkDeckView {
    unsigned char reserved_000[0x1f0];
    PlayerInputLink side_links[2];
    PlayerInputLink *local_link;
    CInputManager *input_204;
    CInputManager *local_input;
};

struct CNetworkBase;
extern CNetworkBase *g_network_session;

static __forceinline MatchNetworkDeckView *match_network_decks()
{
    return reinterpret_cast<MatchNetworkDeckView *>(g_network_session);
}

unsigned __cdecl mt19937_next_u32();

unsigned __cdecl prepare_match_runtime_by_mode(int)
{
    const GameMode mode = g_game_mode;
    const unsigned char one = 1;

    g_match_setup.sides[0].fighter_option_04 = 0;
    g_match_setup.sides[1].fighter_option_04 = one;
    g_match_setup.sides[0].fighter_category_06 = one;
    g_match_setup.sides[1].fighter_category_06 =
        mode == GAME_MODE_PRACTICE ? 3 : 1;

    const int deck_index = g_match_setup.sides[0].character_key_00;
    if (deck_index == g_match_setup.sides[1].character_key_00 &&
        g_match_setup.sides[0].fighter_option_05 == g_match_setup.sides[1].fighter_option_05) {
        g_match_setup.sides[1].fighter_option_05 =
            static_cast<unsigned char>(
                one - g_match_setup.sides[0].fighter_option_05);
    }

    switch (mode) {
    case GAME_MODE_VS_PLAYER:
    case GAME_MODE_PRACTICE:
        g_player_slot_records[0].copy_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[1].load_default_deck(
            &g_match_setup.sides[1].deck,
            g_match_setup.sides[1].character_key_00);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources[0]);
        g_match_setup.sides[0].transition_link =
            &g_player_slot_records[0].input_link;
        g_match_setup.sides[1].transition_link = 0;
        break;

    case GAME_MODE_VS_COM:
        g_player_slot_records[0].copy_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources[0]);
        g_match_setup.sides[0].transition_link =
            &g_player_slot_records[0].input_link;
        g_match_setup.sides[1].transition_link = 0;
        break;

    case GAME_MODE_NETWORK_CLIENT:
        g_player_slot_records[0].copy_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources[0]);
        match_network_decks()->local_input =
            match_network_decks()->local_link->manager;
        g_match_setup.sides[0].transition_link =
            &match_network_decks()->side_links[0];
        g_match_setup.sides[1].transition_link =
            &match_network_decks()->side_links[1];
        break;

    case GAME_MODE_NETWORK_WATCH:
        g_player_slot_records[0].select_deck(
            g_selected_input_sources[0]);
        match_network_decks()->local_input =
            match_network_decks()->local_link->manager;
        g_match_setup.sides[0].transition_link =
            &match_network_decks()->side_links[0];
        g_match_setup.sides[1].transition_link =
            &match_network_decks()->side_links[1];
        break;

    case GAME_MODE_NETWORK_SERVER:
        g_player_slot_records[0].copy_deck(
            &g_match_setup.sides[0].deck, deck_index);
        g_player_slot_records[1].copy_deck(
            &g_match_setup.sides[1].deck,
            g_match_setup.sides[1].character_key_00);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources[0]);
        g_match_setup.sides[0].transition_link =
            &g_player_slot_records[0].input_link;
        if ((unsigned char)*reinterpret_cast<const unsigned short *>(g_selected_input_sources) == 0xff &&
            (unsigned char)(*reinterpret_cast<const unsigned short *>(g_selected_input_sources) >> 8) == 0xfe) {
            g_player_slot_records[1].select_deck(-1);
        } else {
            g_player_slot_records[1].select_deck(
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
