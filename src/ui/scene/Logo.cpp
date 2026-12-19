#include "Logo.hpp"
#include "SceneTransitionState.hpp"
#include "Title.hpp"
#include "engine/RenderModeManager.hpp"
#include "input/MenuInputRuntime.hpp"

using th105::g_render_mode_manager;
using th105::g_title_resource_manager;
using th105::get_combined_menu_input_counters;

CLogo::CLogo()
{
    typedef char SpriteOffset[offsetof(CLogo, sprite_08) == 0x08 ? 1 : -1];
    typedef char TileOffset[offsetof(CLogo, tile) == 0xf0 ? 1 : -1];
    typedef char StateOffset[offsetof(CLogo, state_194) == 0x194 ? 1 : -1];

    unsigned loaded;
    texture.value = *g_title_resource_manager.load_texture(
        &loaded, "data/scene/logo/0000.bmp", 0, 0);
    sprite_08.set_texture_options(texture.value, 0, 0, 640, 480, 0, 0);
    state_194 = 0;
}

CLogo::~CLogo()
{
    g_title_resource_manager.release_title_resource_handle(texture.value);
}

int CLogo::update()
{
    ++state_194;
    if (th105::get_async_scene_load_request())
        return 0;
    get_combined_menu_input_counters();
    return state_194 >= 180;
}

bool CLogo::render()
{
    if (g_render_mode_manager.begin_frame()) {
        g_render_mode_manager.prepare_frame();
        sprite_08.reset_transform();
        sprite_08.finalize_render();
        g_render_mode_manager.finish_frame();
        return true;
    }
    return false;
}
