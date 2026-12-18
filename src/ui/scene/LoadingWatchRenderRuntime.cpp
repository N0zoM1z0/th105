#include "LoadingWatch.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/design/UiPrimitives.hpp"

namespace th105 {

extern float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

bool CLoadingWatch::render()
{
    if (g_render_mode_manager.begin_frame()) {
        g_render_mode_manager.prepare_frame();
        g_render_mode_manager.draw_rect(
            0.0f,
            0.0f,
            640.0f,
            480.0f,
            0xff000000u,
            1);

        unsigned short phase = timer_9c;
        UiSprite94 &sprite = reinterpret_cast<UiSprite94 &>(sprite_08);
        const unsigned int *methods = sprite.vtable;
        float phase_angle = static_cast<float>(phase) * 5.0;
        int alpha = static_cast<int>(
            lookup_orientation_cosine_quantized_abs(phase_angle) * 127.0);
        reinterpret_cast<UiSprite94::SetColor>(methods[1])(
            &sprite,
            (static_cast<unsigned>(static_cast<signed char>(alpha) + 127) << 24)
                | 0x00ffffffu);
        sprite.render(512.0f, 448.0f);

        g_render_mode_manager.finish_frame();
        return true;
    }
    return false;
}


} // namespace th105
