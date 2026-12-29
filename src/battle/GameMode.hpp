#pragma once

#include <deque>
#include <stddef.h>
#include "ui/menu/MatchPreparation.hpp"

namespace th105 {

struct PlayerInputLink;

enum GameMode {
    GAME_MODE_STORY = 0,
    GAME_MODE_ARCADE = 1,
    GAME_MODE_VS_COM = 2,
    GAME_MODE_VS_PLAYER = 3,
    GAME_MODE_NETWORK_SERVER = 4,
    GAME_MODE_NETWORK_CLIENT = 5,
    GAME_MODE_NETWORK_WATCH = 6,
    GAME_MODE_SPELL_PRACTICE = 7,
    GAME_MODE_PRACTICE = 8,
};

// Independent of GameMode: match setup and input use these replay paths.
// Spectating uses playback too, but its control words arrive over the network.
enum SessionReplayOption {
    SESSION_REPLAY_NONE = 0,
    SESSION_REPLAY_RECORD = 1,
    SESSION_REPLAY_PLAYBACK = 2,
};

// Match setup stores a category to use without an input link. Character
// selects the linked category instead when the side supplies a link.
enum FighterCategory {
    FighterCategoryLinked = 0,
    FighterCategoryStandard = 1,
    FighterCategoryStoryOpponent = 2,
    FighterCategoryPracticeDummy = 3,
};

// Live session setup shared by Select and the battle loader. The CRT builds
// the two Side records at g_match_setup + 8 before WinMain.
struct MatchSetup {
    struct Side {
        int character_key;
        unsigned char player_index;
        unsigned char palette;
        unsigned char fighter_category;
        std::deque<short> deck;
        th105::PlayerInputLink *transition_link;
    };

    int difficulty;
    signed char stage;
    signed char bgm_id;
    Side sides[2];
    unsigned seed;
    // Restore the Random menu choices after the resolved IDs have been used.
    unsigned char character_was_random[2];
    unsigned char stage_was_random;
};

typedef char MatchSetupSide_size_must_be_0x20[sizeof(MatchSetup::Side) == 0x20 ? 1 : -1];
typedef char
    MatchSetupSide_category_offset[offsetof(MatchSetup::Side, fighter_category) == 0x06 ? 1 : -1];
typedef char MatchSetup_deck_starts_at_0x08[offsetof(MatchSetup::Side, deck) == 0x08 ? 1 : -1];
typedef char MatchSetup_random_choice_offsets[offsetof(MatchSetup, character_was_random) == 0x4c &&
                                                      offsetof(MatchSetup, stage_was_random) == 0x4e
                                                  ? 1
                                                  : -1];
typedef char MatchSetup_size_must_be_0x50[sizeof(MatchSetup) == 0x50 ? 1 : -1];

extern GameMode g_game_mode;
extern MatchSetup g_match_setup;

struct CNetworkBase;

extern unsigned g_session_replay_option;
GameMode get_game_mode();
MatchSetup *get_match_setup();
CNetworkBase *get_network_session();
unsigned __cdecl get_session_replay_option();
void set_session_replay_option(unsigned value);
} // namespace th105
