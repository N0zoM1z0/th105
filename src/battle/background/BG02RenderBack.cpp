#include "battle/animation/AnimationRenderVirtuals.hpp"
#include "battle/background/BackgroundDerived.hpp"
#include "battle/BattleCamera.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

void BG02::render_back()
{
    render_base_sprites();

    const int base = 3 * (animation_tick / 6 % 16);
    g_render_mode_manager.set_blend_mode(RenderBlendAdditive);
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);

    detail_sprites[base].reset_transform();
    {
        CSpriteEx &sprite = detail_sprites[base];
        sprite.scale_x(2.0f);
        sprite.scale_y(2.0f);
        sprite.scale_z(1.0f);
    }
    detail_sprites[base].translate(-332.0f, -472.0f, 0.0f);
    detail_sprites[base].translate(draw_offset_x, draw_offset_y, 0.0f);
    g_battle_camera.place_background_sprite(
        &detail_sprites[base], 1.0f, 1.0f);
    detail_sprites[base].render_rgb(rgb_adjust_red, rgb_adjust_green, rgb_adjust_blue);

    detail_sprites[base + 1].reset_transform();
    {
        CSpriteEx &sprite = detail_sprites[base + 1];
        sprite.scale_x(2.0f);
        sprite.scale_y(2.0f);
        sprite.scale_z(1.0f);
    }
    detail_sprites[base + 1].translate(54.0f, -472.0f, 0.0f);
    g_battle_camera.place_background_sprite(
        &detail_sprites[base + 1], 1.0f, 1.0f);
    detail_sprites[base + 1].render_rgb(rgb_adjust_red, rgb_adjust_green, rgb_adjust_blue);

    detail_sprites[base + 2].reset_transform();
    {
        CSpriteEx &sprite = detail_sprites[base + 2];
        sprite.scale_x(2.0f);
        sprite.scale_y(2.0f);
        sprite.scale_z(1.0f);
    }
    detail_sprites[base + 2].translate(312.0f, -472.0f, 0.0f);
    detail_sprites[base + 2].translate(draw_offset_x, draw_offset_y, 0.0f);
    g_battle_camera.place_background_sprite(
        &detail_sprites[base + 2], 1.0f, 1.0f);
    detail_sprites[base + 2].render_rgb(rgb_adjust_red, rgb_adjust_green, rgb_adjust_blue);

    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
}

} // namespace th105
