#include "SystemEffectObject.hpp"
#include "engine/RenderModeManager.hpp"

#include "ui/scene/Title.hpp"

SystemEffectObjectBase::~SystemEffectObjectBase()
{
    th105::g_title_resource_manager.release_title_resource_handle(
        resource_handle);
    resource_handle = 0;
}

void SystemEffectObject::reset_state()
{
    // Separate arms keep the target's VC8 reset dispatch.
    switch (display_profile) {
    case DISPLAY_STILL:
        post_fade_in_tick = 0;
        color_alpha = 0;
        break;
    case DISPLAY_DRIFT_RIGHT:
        post_fade_in_tick = 0;
        color_alpha = 0;
        break;
    case DISPLAY_STILL_EXTENDED:
        post_fade_in_tick = 0;
        color_alpha = 0;
        break;
    }
}

void SystemEffectObject::update_state()
{
    unsigned char &alpha = color_alpha;
    switch (display_profile) {
    case DISPLAY_STILL_EXTENDED:
        if (post_fade_in_tick == 0) {
            if (alpha <= 0xfc) {
                alpha = static_cast<unsigned char>(alpha + 3);
                return;
            }
            alpha = 0xff;
            post_fade_in_tick = 1;
            return;
        }
        ++post_fade_in_tick;
        if (post_fade_in_tick < 180)
            return;
        if (alpha >= 3) {
            alpha = static_cast<unsigned char>(alpha - 3);
            return;
        }
        --active;
        return;

    case DISPLAY_DRIFT_RIGHT:
        position_x += 0.2f;
        if (post_fade_in_tick == 0) {
            if (alpha <= 0xf5) {
                alpha = static_cast<unsigned char>(alpha + 10);
                return;
            }
            alpha = 0xff;
            post_fade_in_tick = 1;
            return;
        }
        ++post_fade_in_tick;
        if (post_fade_in_tick < 120)
            return;
        if (alpha >= 5) {
            alpha = static_cast<unsigned char>(alpha - 5);
            return;
        }
        --active;
        return;

    case DISPLAY_STILL:
        if (post_fade_in_tick == 0) {
            if (alpha <= 0xfc) {
                alpha = static_cast<unsigned char>(alpha + 3);
                return;
            }
            alpha = 0xff;
            post_fade_in_tick = 1;
            return;
        }
        ++post_fade_in_tick;
        if (post_fade_in_tick < 120)
            return;
        if (alpha >= 3) {
            alpha = static_cast<unsigned char>(alpha - 3);
            return;
        }
        --active;
        return;
    }
}

void SystemEffectObjectBase::render_effect()
{
    th105::g_render_mode_manager.set_sampler_filter(th105::D3DFilterLinear);
    sprite.reset_transform();
    sprite.scale_x(scale_x, center_x);
    sprite.scale_y(scale_y, center_y);
    sprite.rotate_xyz(
        rotation_x,
        rotation_y,
        rotation_z,
        center_x,
        center_y,
        0.0f);
    sprite.translate(
        position_x, position_y, 0.0f);
    IColor *color_target = &sprite;
    color_target->set_color(color);
    sprite.finalize_render();
    th105::g_render_mode_manager.set_sampler_filter(th105::D3DFilterPoint);
}
