#include "SystemEffectObject.hpp"
#include "engine/RenderModeManager.hpp"

#include "ui/Title.hpp"

SystemEffectObjectBase::~SystemEffectObjectBase()
{
    th105::g_title_resource_manager.release_title_resource_handle(
        resource_handle_138);
    resource_handle_138 = 0;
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
        --state_000;
        return;

    case 1:
        effect_000.position_x += 0.2f;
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
        --state_000;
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
        --state_000;
        return;
    }
}

void SystemEffectObjectBase::render_effect()
{
    th105::g_render_mode_manager.set_mode(2);
    effect_000.sprite.reset_transform();
    effect_000.sprite.scale_x(effect_000.scale_x, effect_000.center_x);
    effect_000.sprite.scale_y(effect_000.scale_y, effect_000.center_y);
    effect_000.sprite.rotate_xyz(
        effect_000.rotation_x,
        effect_000.rotation_y,
        effect_000.rotation_z,
        effect_000.center_x,
        effect_000.center_y,
        0.0f);
    effect_000.sprite.translate(
        effect_000.position_x, effect_000.position_y, 0.0f);
    IColor *color = &effect_000.sprite;
    color->set_color(effect_000.color);
    effect_000.sprite.finalize_render();
    th105::g_render_mode_manager.set_mode(1);
}
