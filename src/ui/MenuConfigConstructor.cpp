#include "ui/MenuConfig.hpp"
#include "ui/Title.hpp"
#include "ui/UiPrimitives.hpp"
#include "ui/UiSelectionState.hpp"
#include "config/GameConfig.hpp"
#include "engine/MinMax.hpp"

#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/DesignObjectLookup.cpp"
#endif

#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/MenuCursorBindings.cpp"
#endif

namespace th105 {

CMenuConfig::CMenuConfig() : texture_b4(0)
{
    config_004 = get_game_config();
    design_1e8.load("data/menu/config/config.dat");
    primary_264.bind_vertical(g_active_menu_input, 6, 0);
    for(int i=0;i<6;++i) {
        design_1e8.bind_object_alt(&items_224[i],i+100);
        items_224[i]->enabled=true;
    }
    for(int i=0;i<4;++i) {
        design_1e8.bind_object_alt(&option_objects_23c[i],i+200);
        option_objects_23c[i]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design_1e8.bind_object_alt(&window_objects_24c[i+2],i+500);
        window_objects_24c[i+2]->enabled=true;
    }
    for(int i=0;i<2;++i) {
        design_1e8.bind_object_alt(&option_toggle_objects_25c[i],i+600);
        option_toggle_objects_25c[i]->enabled=true;
    }
    design_1e8.find_object(&window_objects_24c[0],300);
    window_objects_24c[0]->enabled=true;
    design_1e8.find_object(&window_objects_24c[1],400);
    window_objects_24c[1]->enabled=true;
    texture_b4=g_title_resource_manager.load_texture(
        "data/menu/config/mater.bmp",&grid_width_1e0,&grid_height_1e4).value;
    sprites_b8[0].set_texture(texture_b4,0,0,
        grid_width_1e0*config_004->volume_bgm_68/100,grid_height_1e4);
    sprites_b8[1].set_texture(texture_b4,0,0,
        grid_width_1e0*config_004->volume_se_6c/100,grid_height_1e4);
    guide_008.load(20);
    guide_008.visible=true;
    option_b0=false;
    secondary_278.bind_horizontal(g_active_menu_input,4,0);
    secondary_278.selection=TH105_CLAMP(config_004->default_game_type_64,0,3);
}
}
