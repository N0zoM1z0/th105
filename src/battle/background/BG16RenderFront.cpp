#include "battle/background/BackgroundDerived.hpp"
#include "battle/BattleCamera.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {
extern float __cdecl lookup_orientation_sine(int angle);

void BG16::render_front()
{
    g_render_mode_manager.set_depth_state(1, 0);
    g_render_mode_manager.set_depth_compare(D3DCompareGreater);
    g_render_mode_manager.set_sampler_state(0, 1, 3);
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    g_render_mode_manager.set_blend_mode(RenderBlendAdditive);

    float vertical_scale = static_cast<float>(
        (static_cast<double>(lookup_orientation_sine(2 * animation_tick)) + 6.0) *
        static_cast<double>(0.1f));

    detail_sprites[2].reset_transform();
    {
        CSpriteEx &sprite = detail_sprites[2];
        sprite.scale_x(2.0f);
        sprite.scale_y(vertical_scale);
        sprite.scale_z(1.0f);
    }
    detail_sprites[2].translate(draw_offset_x, draw_offset_y, 0.1f);
    g_battle_camera.place_background_sprite(&detail_sprites[2], 1.0f, 1.0f);
    detail_sprites[2].finalize_render();

    detail_sprites[2].reset_transform();
    {
        CSpriteEx &sprite = detail_sprites[2];
        sprite.scale_x(-2.0f);
        sprite.scale_y(vertical_scale);
        sprite.scale_z(1.0f);
    }
    detail_sprites[2].translate(draw_offset_x, draw_offset_y, 0.1f);
    g_battle_camera.place_background_sprite(&detail_sprites[2], 1.0f, 1.0f);
    detail_sprites[2].finalize_render();

    g_render_mode_manager.set_sampler_state(0, 1, 1);
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    g_render_mode_manager.set_depth_compare(D3DCompareAlways);
    g_render_mode_manager.set_depth_state(0, 0);
}
}
