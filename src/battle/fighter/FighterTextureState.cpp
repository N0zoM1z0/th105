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
    texture_index = index;

    if (attack_state.opponent->texture_state_duration != 0 ||
        texture_state_duration != 0) {
        const unsigned handle = textures_68c[index];
        g_battle_object_manager->overlay_texture_handles[player_index] = handle;
        texture_state_duration = duration;
        return;
    }

    g_battle_object_manager->overlay_texture_handles[0] = textures_68c[index];
    g_battle_object_manager->overlay_texture_handles[1] = textures_68c[texture_index];
    texture_state_duration = duration;
}

} // namespace th105
