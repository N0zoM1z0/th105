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
        --active;
        return;

    case 1:
        sprite_state.position_x += 0.2f;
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
    th105::g_render_mode_manager.set_mode(2);
    sprite_state.sprite.reset_transform();
    sprite_state.sprite.scale_x(sprite_state.scale_x, sprite_state.center_x);
    sprite_state.sprite.scale_y(sprite_state.scale_y, sprite_state.center_y);
    sprite_state.sprite.rotate_xyz(
        sprite_state.rotation_x,
        sprite_state.rotation_y,
        sprite_state.rotation_z,
        sprite_state.center_x,
        sprite_state.center_y,
        0.0f);
    sprite_state.sprite.translate(
        sprite_state.position_x, sprite_state.position_y, 0.0f);
    IColor *color = &sprite_state.sprite;
    color->set_color(sprite_state.color);
    sprite_state.sprite.finalize_render();
    th105::g_render_mode_manager.set_mode(1);
}
