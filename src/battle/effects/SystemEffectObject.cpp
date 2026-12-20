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
    switch (mode_13c) {
    case 0:
        timer_140 = 0;
        alpha_byte() = 0;
        break;
    case 1:
        timer_140 = 0;
        alpha_byte() = 0;
        break;
    case 2:
        timer_140 = 0;
        alpha_byte() = 0;
        break;
    }
}

void SystemEffectObject::update_state()
{
    unsigned char &alpha = alpha_byte();
    switch (mode_13c) {
    case 2:
        if (timer_140 == 0) {
            if (alpha <= 0xfc) {
                alpha = static_cast<unsigned char>(alpha + 3);
                return;
            }
            alpha = 0xff;
            timer_140 = 1;
            return;
        }
        ++timer_140;
        if (timer_140 < 180)
            return;
        if (alpha >= 3) {
            alpha = static_cast<unsigned char>(alpha - 3);
            return;
        }
        --active;
        return;

    case 1:
        position_x += 0.2f;
        if (timer_140 == 0) {
            if (alpha <= 0xf5) {
                alpha = static_cast<unsigned char>(alpha + 10);
                return;
            }
            alpha = 0xff;
            timer_140 = 1;
            return;
        }
        ++timer_140;
        if (timer_140 < 120)
            return;
        if (alpha >= 5) {
            alpha = static_cast<unsigned char>(alpha - 5);
            return;
        }
        --active;
        return;

    case 0:
        if (timer_140 == 0) {
            if (alpha <= 0xfc) {
                alpha = static_cast<unsigned char>(alpha + 3);
                return;
            }
            alpha = 0xff;
            timer_140 = 1;
            return;
        }
        ++timer_140;
        if (timer_140 < 120)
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
