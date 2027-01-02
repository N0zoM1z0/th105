// th123-practice.exe: player one's health is full again in every frame.
#include "battle/GameMode.hpp"
#include "characters/CharacterEx.hpp"

using namespace th105;

void __fastcall original_update_shared_state(CharacterEx *self);

// build-th123.py writes 1 here for th123-practice.exe.
extern volatile int g_practice;
volatile int g_practice = -1;

void __fastcall hook_update_shared_state(CharacterEx *self)
{
    // Both sides of a network game must see the same damage.
    bool const network = g_game_mode >= GAME_MODE_NETWORK_SERVER && g_game_mode <= GAME_MODE_NETWORK_WATCH;
    if (g_practice > 0 && self->player_index == 0 && !network)
        self->restore_health_to_max();
    original_update_shared_state(self);
}
