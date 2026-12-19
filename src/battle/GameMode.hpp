#pragma once

#include <deque>
#include <stddef.h>

namespace th105 {

struct PlayerInputLink;

enum GameMode {
    GAME_MODE_VS_COM = 1,
    GAME_MODE_VS_PLAYER = 2,
    GAME_MODE_NETWORK_SERVER = 3,
    GAME_MODE_NETWORK_CLIENT = 4,
    GAME_MODE_NETWORK_WATCH = 5,
    GAME_MODE_PRACTICE = 8,
};

// Live session setup shared by Select and the battle loader. The native CRT
// builds two Side records at g_match_setup + 8 before WinMain.
struct MatchSetup {
    struct Side {
        int character_key_00;
        unsigned char fighter_option_04;
        unsigned char fighter_option_05;
        unsigned char fighter_category_06;
        unsigned char unknown_07;
        std::deque<unsigned short> deck;
        th105::PlayerInputLink *transition_link;
    };

    int difficulty;
    signed char stage;
    signed char bgm_id;
    unsigned char unknown_06[2];
    Side sides[2];
    unsigned seed_48;
    unsigned char random[3];
};

typedef char MatchSetupSide_size_must_be_0x20[
    sizeof(MatchSetup::Side) == 0x20 ? 1 : -1];
typedef char MatchSetup_deck_starts_at_0x08[
    offsetof(MatchSetup::Side, deck) == 0x08 ? 1 : -1];
typedef char MatchSetup_random_starts_at_0x4c[
    offsetof(MatchSetup, random) == 0x4c ? 1 : -1];
typedef char MatchSetup_size_must_be_0x50[
    sizeof(MatchSetup) == 0x50 ? 1 : -1];

extern GameMode g_game_mode;
extern MatchSetup g_match_setup;

GameMode get_game_mode();
MatchSetup *get_match_setup();
unsigned __cdecl prepare_match_runtime_by_mode(int unused);

} // namespace th105
