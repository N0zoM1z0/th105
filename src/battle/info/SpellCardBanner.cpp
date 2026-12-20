#include "SpellCardBanner.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

void SpellCardBanner::update()
{
    if (!active) {
        if (alpha_primary > 0) {
            x -= 10.0;
            alpha_primary -= 5;
            if (alpha_secondary > 0)
                alpha_secondary -= 5;
        }
        return;
    }

    int timer = elapsed;
    if (timer < 80) {
        if (velocity_y > 0.0f && timer >= 40) {
            y -= velocity_y;
            velocity_y -= 0.75;
        }
        if (alpha_primary < 0xff)
            alpha_primary += 12;
        if (alpha_secondary < 0xff)
            alpha_secondary += 25;
        if (velocity_x > 0.0f && timer >= 30)
            velocity_x -= 1.200000047683716f;
        if (name_scale > 1.0f) {
            name_scale -= 0.20000000298023224f;
            if (name_scale < 1.0f)
                name_scale = 1.0f;
        }
    }

    int next = timer + 1;
    int lifetime = duration;
    elapsed = next;
    if (lifetime > 0 && next > lifetime + 80)
        active = 0;
}

void SpellCardBanner::render()
{
    if (!active && alpha_primary == 0)
        return;

    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    CSprite *primary = &frame_sprite;
    primary->set_color(
        (static_cast<unsigned>(alpha_primary) << 24) | 0x00ffffff);
    CSprite *secondary = &name_sprite;
    secondary->set_color(
        (static_cast<unsigned>(alpha_secondary) << 24) | 0x00ffffff);

    float scale = name_scale;
    secondary->scale_x = scale;
    secondary->scale_y = scale;

    if (!mirrored) {
        primary->render(x, y);
        secondary->render(
            static_cast<float>(x + 20.0),
            static_cast<float>(y + 20.0));
    } else {
        primary->render(
            static_cast<float>(440.0 - x), y);
        secondary->render(
            static_cast<float>(620.0 - x),
            static_cast<float>(y + 20.0));
    }
}

} // namespace th105
