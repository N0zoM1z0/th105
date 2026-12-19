#include "ui/select/SelectConstructor.hpp"
#include "battle/animation/EffectSprite.hpp"
#include <stddef.h>
namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);

int CSelect::update_selection()
{
    guides[0].update();
    guides[1].update();
    if (selected_effects[0])
        selected_effects[0]->update_effects();
    if (selected_effects[0] != selected_effects[1] && selected_effects[1])
        selected_effects[1]->update_effects();
    if (state_008 == 0) {
        guides[0].visible = true;
        guides[1].visible = false;
        if (guide_mix != 0)
            guide_mix -= 15;
    } else {
        guides[0].visible = false;
        guides[1].visible = true;
        if (guide_mix < 255)
            guide_mix += 15;
    }
    if (field_2d7c) {
        --field_2d7c;
        field_2d80 = static_cast<float>(
            (1.0 - lookup_orientation_cosine(field_2d7c * 18)) *
            0.5 * field_2d84);
    }
    field_7f4 = (field_7f4 + 1) % 1024;
    back_images[0].set_uv_size(0.0f, static_cast<float>(field_7f4 * 0.5));
    back_images[1].set_uv_size(0.0f, static_cast<float>(-static_cast<float>(field_7f4) * 0.5));
    switch (state_008) {
    case 0: return update_characters();
    case 1: return update_stage();
    default: return 3;
    }
}
} // namespace th105
