#include "CharacterObject.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"

#include <new>


CharacterObject::CharacterObject()
{
    spawn_params = 0;
    secondary_renderer = 0;
    ignores_time_stop = 0;
    unused_constructor_word = 0;
    attack_state.health = 0;
    attack_state.max_health = 0;
}

CharacterObject::~CharacterObject()
{
    if (spawn_params != 0) {
        delete[] spawn_params;
        spawn_params = 0;
    }
    if (secondary_renderer != 0) {
        delete secondary_renderer;
        secondary_renderer = 0;
    }
}

// The CharacterObjectEx tables share the RET at 0x0041F890 here.
void CharacterObject::on_manager_callback()
{
}
