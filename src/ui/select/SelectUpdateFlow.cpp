#include "engine/SceneIds.hpp"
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
    if (selection_page == SELECT_CHARACTERS) {
        guides[0].visible = true;
        guides[1].visible = false;
        if (stage_panel_alpha != 0)
            stage_panel_alpha -= 15;
    } else {
        guides[0].visible = false;
        guides[1].visible = true;
        if (stage_panel_alpha < 255)
            stage_panel_alpha += 15;
    }
    if (stage_scroll_ticks) {
        --stage_scroll_ticks;
        stage_row_offset = static_cast<float>(
            (1.0 - lookup_orientation_cosine(stage_scroll_ticks * 18)) *
            0.5 * stage_scroll_start_offset);
    }
    backdrop_scroll_phase = (backdrop_scroll_phase + 1) % 1024;
    back_images[0].set_uv_size(0.0f, static_cast<float>(backdrop_scroll_phase * 0.5));
    back_images[1].set_uv_size(0.0f, static_cast<float>(-static_cast<float>(backdrop_scroll_phase) * 0.5));
    switch (selection_page) {
    case SELECT_CHARACTERS: return update_characters();
    case SELECT_STAGE: return update_stage();
    default: return SceneSelect;
    }
}
} // namespace th105
