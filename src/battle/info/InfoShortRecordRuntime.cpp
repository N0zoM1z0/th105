#include "InfoComboRuntime.hpp"
#include "battle/collision/Collision.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

float __cdecl lookup_orientation_cosine(int angle);

void ComboCounter::render()
{
    if (visible_frames == 0)
        return;

    float render_x = fighter->player_index == 0
        ? 0.0f - slide_x
        : slide_x + 520.0f;
    y = 0.0f;

    unsigned char alpha = 0xff;
    if (visible_frames < 30)
        alpha = static_cast<unsigned char>(visible_frames * 255 / 30);

    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    display->design.set_color(
        (static_cast<unsigned>(alpha) << 24) | 0x00ffffff);
    display->render_combo(render_x, y, fighter, &labels);
}

void ComboCounter::update()
{
    int current = fighter->combo_hits;
    if (current != shown_hits) {
        shown_hits = current;
        if (current >= 2)
            visible_frames = 180;

        if (fighter->combo_modifiers > reported_modifier_mask) {
            for (int i = 0; i < ComboModifierSlotCount; ++i) {
                if (((fighter->combo_modifiers - reported_modifier_mask) & (1 << i)) != 0) {
                    ComboLabel entry;
                    entry.offset_x = 0.0f;
                    entry.slide_timer = 10;
                    entry.modifier_slot = static_cast<unsigned char>(i);
                    labels.push_back(entry);
                }
            }
            reported_modifier_mask = fighter->combo_modifiers;
        }
    }

    if (visible_frames == 0)
        return;

    --visible_frames;
    if (slide_in != 0) {
        slide_x =
            (1.0f - lookup_orientation_cosine(slide_in * 9)) * 300.0f;
        --slide_in;
    } else {
        slide_x = 0.0f;
    }

    for (std::deque<ComboLabel>::iterator it = labels.begin();
         it != labels.end(); ++it) {
        if (it->slide_timer != 0) {
            --it->slide_timer;
            if (fighter->player_index == 0) {
                it->offset_x =
                    (1.0f - lookup_orientation_cosine(it->slide_timer * 9)) *
                    -300.0f;
            } else {
                it->offset_x =
                    (1.0f - lookup_orientation_cosine(it->slide_timer * 9)) *
                    300.0f;
            }
        }
    }
}

} // namespace th105
