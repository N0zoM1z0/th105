#include "Logo.hpp"
#include "SceneTransitionState.hpp"
#include "Title.hpp"
#include "engine/CRenderer.hpp"
#include "input/MenuInputRuntime.hpp"

using th105::g_renderer;
using th105::g_title_resource_manager;
using th105::get_combined_menu_hold_counters;

CLogo::CLogo()
{
    typedef char SpriteOffset[offsetof(CLogo, sprite) == 0x08 ? 1 : -1];
    typedef char TileOffset[offsetof(CLogo, tile) == 0xf0 ? 1 : -1];
    typedef char StateOffset[offsetof(CLogo, frame) == 0x194 ? 1 : -1];

    texture.value = g_title_resource_manager.load_texture("data/scene/logo/0000.bmp", 0, 0);
    sprite.set_texture_options(texture.value, 0, 0, 640, 480, 0, 0);
    frame = 0;
}

CLogo::~CLogo()
{
    g_title_resource_manager.release_title_resource_handle(texture.value);
}

int CLogo::update()
{
    ++frame;
    if (th105::get_async_scene_load_request())
        return 0;
    get_combined_menu_hold_counters();
    return frame >= 180;
}

bool CLogo::render()
{
    if (g_renderer.begin_frame()) {
        g_renderer.prepare_frame();
        sprite.reset_transform();
        sprite.finalize_render();
        g_renderer.finish_frame();
        return true;
    }
    return false;
}
