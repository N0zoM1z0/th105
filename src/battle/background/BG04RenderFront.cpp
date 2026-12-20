#include "battle/background/BackgroundDerived.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/animation/AnimationRenderVirtuals.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

void BG04::render_front()
{
    g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    g_render_mode_manager.set_sampler_state(0, 2, 3);
    sprites_b[0].reset_transform();

    sprites_b[0].set_uv_size(
        static_cast<float>(
            static_cast<double>(state_64) * 0.25 -
            static_cast<double>(g_battle_camera.offset_x) / 2.5),
        0.0f);

    {
        CSpriteEx &sprite = sprites_b[0];
        sprite.scale_x(2.5f);
        sprite.scale_y(2.5f);
        sprite.scale_z(1.0f);
    }

    sprites_b[0].translate(value_44 - g_battle_camera.offset_x, value_48, 0.0f);
    g_battle_camera.place_background_sprite(&sprites_b[0], 1.0f, 1.0f);
    sprites_b[0].render_rgb(value_50, value_54, value_58);

    g_render_mode_manager.set_sampler_state(0, 2, 1);
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
}

} // namespace th105
