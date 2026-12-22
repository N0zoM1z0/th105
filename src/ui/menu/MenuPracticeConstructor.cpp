// JP1.06a practice menu construction; ordinary ownership and temporary result.
#include "engine/SceneIds.hpp"
#include "ui/menu/MenuPractice.hpp"
#include "ui/design/DesignObjects.hpp"
#include "input/InputManager.hpp"
#ifndef TH105_MENU_CURSOR_BINDINGS_ELSEWHERE
#include "ui/menu/MenuCursorBindings.cpp"
#endif
#ifndef TH105_DESIGN_LOOKUP_ELSEWHERE
#include "ui/design/DesignObjectLookup.cpp"
#endif
namespace th105 {
extern "C" CInputManager *g_active_menu_input;
CMenuPractice::CMenuPractice(CBattleManagerBase *owner) : texture(0)
{
    battle = owner;
    settings = g_practice_settings;
    cursors[RowCursor].bind_vertical(g_active_menu_input, RowCount, 0);
    design.load("data/menu/practice/practice.dat");
    int option_counts[RowCount] = {0, 1, 6, 4, 4, 5, 2, 4, 0, 0};
    for (int row = 0; row < RowCount; ++row) {
        design.bind_object_alt(&row_items[row], row * 100 + 1000);
        row_items[row]->enabled = true;
        for (int i = 0; i < option_counts[row]; ++i) {
            ::CDesignObjectBase *object;
            design.find_object(&object, i + row * 100);
            option_items[row].push_back(object);
            option_items[row][i]->enabled = true;
        }
    }
    unsigned width, height;
    texture = g_title_resource_manager.load_texture(
        "data/menu/practice/Weather_list.bmp", &width, &height).value;
    weather_tile.set_texture(texture, 0, 0, width, 24);
    guide.load(7);
    guide.visible = true;
    unread_constructor_flag = 0;
    configure_subcursor(ResumeRow);
    g_scene_mode = SceneNoRequest;
}
}
