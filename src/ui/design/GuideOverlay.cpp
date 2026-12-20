#include "ui/select/SelectScenario.hpp"
#include "engine/RenderModeManager.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char guide_texture_path_format[];

namespace th105 {

GuideOverlay::GuideOverlay()
{
    texture = 0;
    visible = false;
}

GuideOverlay::~GuideOverlay()
{
    if (texture != 0)
        g_title_resource_manager.release_title_resource_handle(texture);
}

void GuideOverlay::load(int guide_id)
{
    char path[260];
    wsprintfA(path, guide_texture_path_format, guide_id);

    unsigned int width;
    unsigned int height;
    unsigned int loaded = g_title_resource_manager.load_texture(path, &width, &height);
    sprite_08.set_texture(texture = loaded, 0, 0, width, height);
    wrap_width = static_cast<float>(width);
    scroll = 0.0f;
    alpha = 0;
    visible = false;
}

void GuideOverlay::render()
{
    if (alpha == 0)
        return;

    g_render_mode_manager.set_sampler_filter(D3DFilterLinear);
    sprite_08.render(-scroll, 456.0f);
    sprite_08.render(wrap_width - scroll, 456.0f);
    g_render_mode_manager.set_sampler_filter(D3DFilterPoint);
}

} // namespace th105
