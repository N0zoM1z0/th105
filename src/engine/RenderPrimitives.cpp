#include "RenderModeManager.hpp"

#include "ui/scene/Title.hpp"
#include "FramePresent.cpp"

namespace th105 {

D3DHResult RenderModeManager::submit_primitive(
    unsigned primitive_type,
    unsigned primitive_count,
    const void *vertices,
    unsigned stride,
    unsigned fvf)
{
    device->SetFVF(fvf);
    return device->DrawPrimitiveUP(
        primitive_type, primitive_count, vertices, stride);
}

D3DHResult RenderModeManager::submit_textured_primitive(
    DesignTextureHandle texture_handle,
    unsigned primitive_type,
    unsigned primitive_count,
    const void *vertices,
    unsigned stride,
    unsigned fvf)
{
    g_title_resource_manager.bind_texture(texture_handle, 0);
    device->SetFVF(fvf);
    return device->DrawPrimitiveUP(
        primitive_type, primitive_count, vertices, stride);
}

int RenderModeManager::draw_rect_int(
    const int *rect,
    unsigned color,
    unsigned char filled)
{
    return draw_rect(
        static_cast<float>(rect[0]),
        static_cast<float>(rect[1]),
        static_cast<float>(rect[2]),
        static_cast<float>(rect[3]),
        color,
        filled);
}

D3DHResult RenderModeManager::set_sampler_state(
    unsigned sampler, unsigned state, unsigned value)
{
    return device->SetSamplerState(sampler, state, value);
}

void RenderModeManager::set_mode(int mode)
{
    if (render_state.sampler_mode == mode)
        return;

    switch (mode) {
    case 1:
        device->SetSamplerState(0, 5, 1);
        device->SetSamplerState(0, 6, 1);
        device->SetSamplerState(0, 7, 1);
        break;
    case 2:
        device->SetSamplerState(0, 5, 2);
        device->SetSamplerState(0, 6, 2);
        device->SetSamplerState(0, 7, 2);
        break;
    }

    render_state.sampler_mode = mode;
}

} // namespace th105
