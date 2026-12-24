#include "ui/scene/SceneTransitionState.hpp"
#include "engine/SceneIds.hpp"
#include "LoadingScene.hpp"
#include "SceneTransitionState.hpp"
#include "Title.hpp"
#include "engine/CRenderer.hpp"
#include "engine/AngleLookup.hpp"

using namespace th105;

CLoading::CLoading()
{
    texture.value = g_title_resource_manager.load_texture("data/scene/logo/0002.bmp", 0, 0);
    sprite.set_texture(texture, 0, 0, 128, 32);
    start_async_engine_scene_load(SceneLoadMatch);
}

CLoading::~CLoading()
{
    g_title_resource_manager.release_title_resource_handle(texture.value);
}

int CLoading::update()
{
    ++frame;
    // SceneLoading while the load runs, SceneBattle once it is done.
    return (get_async_scene_load_request() != 0) + SceneBattle;
}

bool CLoading::render()
{
    if (g_renderer.begin_frame()) {
        g_renderer.prepare_frame();
        g_renderer.draw_rect(0.0f, 0.0f, 640.0f, 480.0f, 0xff000000u, true);

        sprite.set_color(((static_cast<signed char>(
                               lookup_orientation_cosine_quantized_abs(frame * 5.0f) * 127.0) +
                           127)
                          << 24) |
                         0x00ffffffu);
        sprite.render(512.0f, 448.0f);

        g_renderer.finish_frame();
        return true;
    }
    return false;
}
