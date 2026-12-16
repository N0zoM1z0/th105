#include "LoadingScene.hpp"
#include "SceneTransitionState.hpp"
#include "Title.hpp"
#include "engine/RenderModeManager.hpp"

namespace th105 {
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
}

using namespace th105;

CLoading::CLoading()
{
    unsigned loaded;
    texture_04.value = *g_title_resource_manager.load_texture(
        &loaded, "data/scene/logo/0002.bmp", 0, 0);
    sprite_08.set_texture(texture_04, 0, 0, 128, 32);
    start_async_engine_scene_load(3);
}

CLoading::~CLoading()
{
    g_title_resource_manager.release_title_resource_handle(texture_04.value);
}

int CLoading::update()
{
    ++timer_b8;
    return (get_async_scene_load_request() != 0) + 5;
}

bool CLoading::render()
{
    if (g_render_mode_manager.begin_frame()) {
        g_render_mode_manager.prepare_frame();
        g_render_mode_manager.draw_rect(0.0f, 0.0f, 640.0f, 480.0f,
            0xff000000u, 1);

        unsigned short phase = timer_b8;
        // Native render retains the sprite's color table across the cosine call.
        typedef void (__thiscall *ColorSlot)(CSprite *, unsigned int);
        const ColorSlot *methods = *reinterpret_cast<const ColorSlot *const *>(&sprite_08);
        float phase_angle = static_cast<float>(phase) * 5.0;
        int alpha = static_cast<int>(lookup_orientation_cosine_quantized_abs(phase_angle) * 127.0);
        methods[1](&sprite_08,
            (static_cast<unsigned>(static_cast<signed char>(alpha) + 127) << 24) | 0x00ffffffu);
        sprite_08.render(512.0f, 448.0f);

        g_render_mode_manager.finish_frame();
        return true;
    }
    return false;
}
