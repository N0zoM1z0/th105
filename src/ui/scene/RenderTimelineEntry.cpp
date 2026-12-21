#include "RenderTimeline.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {

void RenderTimelineEntry::render()
{
    if (alpha == 0)
        return;

    CSpriteEx &sprite = sprites[frame_number % sprites.size()];
    sprite.reset_transform();
    unsigned color = static_cast<unsigned>(blue)
        | (static_cast<unsigned>(green) << 8)
        | (static_cast<unsigned>(red) << 16)
        | (static_cast<unsigned>(alpha) << 24);
    sprite.set_color(color);
    sprite.set_uv_size(uv_width, uv_height);
    float y_scale = scale_y;
    sprite.scale_x(scale_x);
    sprite.scale_y(y_scale);
    sprite.scale_z(1.0f);
    sprite.rotate_xyz(0.0f, 0.0f, rotation_z, 0.0f, 0.0f, 0.0f);
    sprite.translate(translate_x, translate_y, 0.0f);
    g_render_mode_manager.set_blend_mode(blend_mode);
    g_render_mode_manager.set_sampler_state(0, D3DSamplerAddressU, address_u);
    g_render_mode_manager.set_sampler_state(0, D3DSamplerAddressV, address_v);
    sprite.finalize_render();
}

} // namespace th105
