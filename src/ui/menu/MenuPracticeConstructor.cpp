// JP1.06a practice menu construction; ordinary ownership and temporary result.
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
extern PracticeBattleSettingsView *g_practice_settings;
CMenuPractice::CMenuPractice(PracticeOwnerView *owner) : texture(0)
{
    owner_284 = owner;
    settings = g_practice_settings;
    cursors[0].bind_vertical(g_active_menu_input, 10, 0);
    design.load("data/menu/practice/practice.dat");
    int counts[10] = {0, 1, 6, 4, 4, 5, 2, 4, 0, 0};
    for (int category = 0; category < 10; ++category) {
        design.bind_object_alt(&category_items[category], category * 100 + 1000);
        category_items[category]->enabled = true;
        for (int i = 0; i < counts[category]; ++i) {
            ::CDesignObjectBase *object;
            design.find_object(&object, i + category * 100);
            groups[category].push_back(object);
            groups[category][i]->enabled = true;
        }
    }
    unsigned width, height;
    texture = g_title_resource_manager.load_texture(
        "data/menu/practice/Weather_list.bmp", &width, &height).value;
    weather_tile.set_texture(texture, 0, 0, width, 24);
    guide.load(7);
    guide.visible = true;
    field_0b0 = 0;
    configure_subcursor(0);
    g_scene_mode = 22;
}
}
