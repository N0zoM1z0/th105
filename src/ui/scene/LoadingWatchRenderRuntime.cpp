#include "LoadingWatch.hpp"
#include "engine/CRenderer.hpp"

namespace th105 {

extern float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

bool CLoadingWatch::render()
{
    if (g_renderer.begin_frame()) {
        g_renderer.prepare_frame();
        g_renderer.draw_rect(
            0.0f,
            0.0f,
            640.0f,
            480.0f,
            0xff000000u,
            1);

        sprite.set_color((static_cast<unsigned>(static_cast<signed char>(
            lookup_orientation_cosine_quantized_abs(frame * 5.0f) * 127.0) + 127) << 24) | 0x00ffffffu);
        sprite.render(512.0f, 448.0f);

        g_renderer.finish_frame();
        return true;
    }
    return false;
}


} // namespace th105
