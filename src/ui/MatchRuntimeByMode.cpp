#include "PlayerSlotDeckView.hpp"
#include "battle/GameMode.hpp"

#include <deque>

namespace th105 {

struct MatchPlayerSlotView {
    unsigned char reserved_000[0x138];
    unsigned char selected_deck_state_138[0x204];

    int load_character_deck(
        std::deque<unsigned short> *output, int character);
    void select_deck(signed char source);
};

typedef char MatchPlayerSlotView_size_must_be_0x33c[
    sizeof(MatchPlayerSlotView) == 0x33c ? 1 : -1];

struct MatchNetworkDeckView {
    unsigned char reserved_000[0x1f0];
    unsigned char deck_1f0[8];
    unsigned char deck_1f8[8];
    int *selected_source_200;
    unsigned char reserved_204[4];
    int selected_value_208;
};

union MatchSelectedInputSourcesView {
    unsigned short word;
    struct {
        signed char first;
        signed char second;
    } bytes;
};

extern MatchPlayerSlotView g_player_slot_records[2];
extern MatchSelectedInputSourcesView g_selected_input_sources_view;
extern MatchNetworkDeckView *g_network_session;

unsigned __cdecl mt19937_next_u32();

unsigned __cdecl prepare_match_runtime_by_mode(int)
{
    const GameMode mode = g_game_mode;
    const unsigned char one = 1;

    g_match_setup.sides_08[0].fighter_option_04 = 0;
    g_match_setup.sides_08[1].fighter_option_04 = one;
    g_match_setup.sides_08[0].fighter_category_06 = one;
    g_match_setup.sides_08[1].fighter_category_06 =
        mode == GAME_MODE_PRACTICE ? 3 : 1;

    const int deck_index = g_match_setup.sides_08[0].character_key_00;
    if (deck_index == g_match_setup.sides_08[1].character_key_00 &&
        g_match_setup.sides_08[0].fighter_option_05 == g_match_setup.sides_08[1].fighter_option_05) {
        g_match_setup.sides_08[1].fighter_option_05 =
            static_cast<unsigned char>(
                one - g_match_setup.sides_08[0].fighter_option_05);
    }

    switch (mode) {
    case GAME_MODE_VS_PLAYER:
    case GAME_MODE_PRACTICE:
        reinterpret_cast<PlayerSlotDeckView *>(&g_player_slot_records[0])->copy_deck(
            &g_match_setup.sides_08[0].deck_08, deck_index);
        g_player_slot_records[1].load_character_deck(
            &g_match_setup.sides_08[1].deck_08,
            g_match_setup.sides_08[1].character_key_00);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources_view.bytes.first);
        g_match_setup.sides_08[0].transition_link_1c =
            &g_player_slot_records[0].selected_deck_state_138;
        g_match_setup.sides_08[1].transition_link_1c = 0;
        break;

    case GAME_MODE_VS_COM:
        reinterpret_cast<PlayerSlotDeckView *>(&g_player_slot_records[0])->copy_deck(
            &g_match_setup.sides_08[0].deck_08, deck_index);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources_view.bytes.first);
        g_match_setup.sides_08[0].transition_link_1c =
            &g_player_slot_records[0].selected_deck_state_138;
        g_match_setup.sides_08[1].transition_link_1c = 0;
        break;

    case GAME_MODE_NETWORK_CLIENT:
        reinterpret_cast<PlayerSlotDeckView *>(&g_player_slot_records[0])->copy_deck(
            &g_match_setup.sides_08[0].deck_08, deck_index);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources_view.bytes.first);
        g_network_session->selected_value_208 =
            *g_network_session->selected_source_200;
        g_match_setup.sides_08[0].transition_link_1c =
            g_network_session->deck_1f0;
        g_match_setup.sides_08[1].transition_link_1c =
            g_network_session->deck_1f8;
        break;

    case GAME_MODE_NETWORK_WATCH:
        g_player_slot_records[0].select_deck(
            g_selected_input_sources_view.bytes.first);
        g_network_session->selected_value_208 =
            *g_network_session->selected_source_200;
        g_match_setup.sides_08[0].transition_link_1c =
            g_network_session->deck_1f0;
        g_match_setup.sides_08[1].transition_link_1c =
            g_network_session->deck_1f8;
        break;

    case GAME_MODE_NETWORK_SERVER:
        reinterpret_cast<PlayerSlotDeckView *>(&g_player_slot_records[0])->copy_deck(
            &g_match_setup.sides_08[0].deck_08, deck_index);
        reinterpret_cast<PlayerSlotDeckView *>(&g_player_slot_records[1])->copy_deck(
            &g_match_setup.sides_08[1].deck_08,
            g_match_setup.sides_08[1].character_key_00);
        g_player_slot_records[0].select_deck(
            g_selected_input_sources_view.bytes.first);
        g_match_setup.sides_08[0].transition_link_1c =
            &g_player_slot_records[0].selected_deck_state_138;
        if ((unsigned char)g_selected_input_sources_view.word == 0xff &&
            (unsigned char)(g_selected_input_sources_view.word >> 8) == 0xfe) {
            g_player_slot_records[1].select_deck(-1);
        } else {
            g_player_slot_records[1].select_deck(
                static_cast<signed char>(
                    g_selected_input_sources_view.word >> 8));
        }
        g_match_setup.sides_08[1].transition_link_1c =
            &g_player_slot_records[1].selected_deck_state_138;
        break;

    default:
        break;
    }

    g_match_setup.seed_48 = mt19937_next_u32();
    g_match_setup.match_identifier_00 = g_match_identifier_source;
    return g_match_setup.seed_48;
}

} // namespace th105
