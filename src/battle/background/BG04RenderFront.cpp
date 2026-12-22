#include "battle/background/BackgroundDerived.hpp"
#include "battle/BattleCamera.hpp"
#include "battle/animation/AnimationRenderVirtuals.hpp"
#include "engine/CRenderer.hpp"
#include "engine/D3DRenderStates.hpp"

namespace th105 {

void BG04::render_front()
{
    g_renderer.set_blend_mode(RenderBlendAlpha);
    g_renderer.set_sampler_filter(D3DFilterLinear);
    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressClamp);
    detail_sprites[0].reset_transform();

    detail_sprites[0].set_uv_size(
        static_cast<float>(
            static_cast<double>(animation_tick) * 0.25 -
            static_cast<double>(g_battle_camera.offset_x) / 2.5),
        0.0f);

    {
        CSpriteEx &sprite = detail_sprites[0];
        sprite.scale_x(2.5f);
        sprite.scale_y(2.5f);
        sprite.scale_z(1.0f);
    }

    detail_sprites[0].translate(draw_offset_x - g_battle_camera.offset_x, draw_offset_y, 0.0f);
    g_battle_camera.place_background_sprite(&detail_sprites[0], 1.0f, 1.0f);
    detail_sprites[0].render_rgb(rgb_adjust_red, rgb_adjust_green, rgb_adjust_blue);

    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressWrap);
    g_renderer.set_sampler_filter(D3DFilterPoint);
}

} // namespace th105
