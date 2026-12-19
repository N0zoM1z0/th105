#include "ui/menu/MenuConfig.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ui/scene/Title.hpp"
#include "ui/design/UiPrimitives.hpp"
#include "ui/select/UiSelectionState.hpp"
#include "config/GameConfig.hpp"
#include "engine/MinMax.hpp"

#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/design/DesignObjectLookup.cpp"
#endif

#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif

namespace th105 {

CMenuConfig::CMenuConfig() : texture(0)
{
    config = get_game_config();
    design.load("data/menu/config/config.dat");
    primary_264.bind_vertical(g_active_menu_input, 6, 0);
    for(int i=0;i<6;++i) {
        design.bind_object_alt(&items[i],i+100);
        items[i]->enabled=true;
    }
    for(int i=0;i<4;++i) {
        design.bind_object_alt(&option_objects[i],i+200);
        option_objects[i]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design.bind_object_alt(&window_objects[i+2],i+500);
        window_objects[i+2]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design.bind_object_alt(&option_toggle_objects[i],i+600);
        option_toggle_objects[i]->enabled=true;
    }
    design.find_object(&window_objects[0],300);
    window_objects[0]->enabled=true;
    design.find_object(&window_objects[1],400);
    window_objects[1]->enabled=true;
    texture=g_title_resource_manager.load_texture(
        "data/menu/config/mater.bmp",&grid_width,&grid_height).value;
    sprites[0].set_texture(texture,0,0,
        grid_width*config->volume_bgm/100,grid_height);
    sprites[1].set_texture(texture,0,0,
        grid_width*config->volume_se/100,grid_height);
    guide.load(20);
    guide.visible=true;
    option=false;
    secondary.bind_horizontal(g_active_menu_input,4,0);
    secondary.selection=TH105_CLAMP(config->difficulty,0,3);
}
}
