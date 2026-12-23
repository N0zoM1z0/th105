#include "battle/background/BackgroundBase.hpp"
#include "battle/animation/AnimationRenderVirtuals.hpp"
#include "battle/BattleCamera.hpp"
#include "engine/CRenderer.hpp"
#include "engine/D3DRenderStates.hpp"
namespace th105 {
void BackgroundBase::render_base_sprites()
{
    g_renderer.set_blend_mode(RenderBlendAlpha);
    g_renderer.set_sampler_filter(D3DFilterPoint);
    g_renderer.set_sampler_state(0, D3DSamplerAddressU, D3DAddressClamp);
    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressClamp);
    int i = 0;
    do {
        if (tile_texture_handles[i] != 0) {
            CSpriteEx &sprite = tile_sprites[i];
            sprite.reset_transform();
            sprite.translate(draw_offset_x, draw_offset_y, 0.0f);
            g_battle_camera.place_background_sprite(&sprite, 1.0f, 1.0f);
            if (sprite.working_quad[3].x < 0.0f) {
            } else if (sprite.working_quad[0].x > 640.0f) {
            } else if (sprite.working_quad[3].y < 0.0f) {
            } else if (sprite.working_quad[0].y > 480.0) {
            } else {
                sprite.render_rgb(rgb_adjust_red, rgb_adjust_green, rgb_adjust_blue);
            }
        }
        ++i;
    } while (i < 30);
    g_renderer.set_sampler_state(0, D3DSamplerAddressU, D3DAddressWrap);
    g_renderer.set_sampler_state(0, D3DSamplerAddressV, D3DAddressWrap);
}
}
