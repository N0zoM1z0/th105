#include "CharacterObject.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"

#include <new>


CharacterObject::CharacterObject()
{
    spawn_params = 0;
    field_338 = 0;
    field_344 = 0;
    field_346 = 0;
    attack_state.health = 0;
    attack_state.max_health = 0;
}

CharacterObject::~CharacterObject()
{
    if (spawn_params != 0) {
        delete[] spawn_params;
        spawn_params = 0;
    }
    if (field_338 != 0) {
        delete reinterpret_cast<th105::SecondaryAnimationRenderRuntimeView *>(field_338);
        field_338 = 0;
    }
}

// The CharacterObjectEx tables share the RET at 0x0041F890 here.
void CharacterObject::on_manager_callback()
{
}
