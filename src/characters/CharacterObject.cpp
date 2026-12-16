#include "CharacterObject.hpp"
#include "battle/SecondaryAnimationRender.hpp"

#include <new>


CharacterObject::CharacterObject()
{
    copied_words_340 = 0;
    field_338 = 0;
    field_344 = 0;
    field_346 = 0;
    state_158.value_01c = 0;
    state_158.maximum_01e = 0;
}

CharacterObject::~CharacterObject()
{
    if (copied_words_340 != 0) {
        delete[] copied_words_340;
        copied_words_340 = 0;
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
