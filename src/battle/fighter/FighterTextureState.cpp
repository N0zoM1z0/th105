#include "battle/BattleObjectManagerRuntime.hpp"
#include "characters/Character.hpp"
#include <deque>
#include <stddef.h>

// The checked index operator is outlined at 0x0042D1B0.
template __declspec(noinline) unsigned &std::deque<unsigned>::operator[](unsigned);

namespace th105 {

void Character::publish_texture_state(
    signed char index,
    short duration)
{
    spell_background_index = index;

    if (attack_state.opponent->spell_overlay_ticks != 0 ||
        spell_overlay_ticks != 0) {
        const unsigned handle = spell_background_handles[index];
        g_battle_object_manager->overlay_texture_handles[player_index] = handle;
        spell_overlay_ticks = duration;
        return;
    }

    g_battle_object_manager->overlay_texture_handles[0] = spell_background_handles[index];
    g_battle_object_manager->overlay_texture_handles[1] = spell_background_handles[spell_background_index];
    spell_overlay_ticks = duration;
}

} // namespace th105
