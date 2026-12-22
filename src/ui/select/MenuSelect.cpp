#include "engine/SceneIds.hpp"
#include "MenuSelect.hpp"
#include "ui/design/DesignObjects.hpp"

extern "C" void __stdcall render_menu_list(bool alternate);
extern "C" const char menu_select_design_path[];
extern "C" unsigned char *g_active_menu_input;

namespace th105 {

CMenuSelect::CMenuSelect()
{
    g_scene_mode = SceneSelect;
    design.load(menu_select_design_path);

    if (g_active_menu_input != 0)
        cursor.input_counter =
            reinterpret_cast<int *>(g_active_menu_input + 0x3C);
    else
        cursor.input_counter = 0;
    cursor.selection = 0;
    cursor.window_start = 0;
    cursor.page_size = 0;
    cursor.item_count = 8;

    int object_id = 100;
    ::CDesignObjectBase **item = items;
    do {
        design.bind_object_alt(item, object_id);
        (*item)->enabled = true;
        object_id += 10;
        ++item;
    } while (object_id < 180);

    initialize_profile_menu();
    step = 0;
    guides[0].load(5);
    guides[1].load(11);
    g_scene_mode = SceneNoRequest;
}

CMenuSelect::~CMenuSelect()
{
    design.virtual_cleanup();
}

bool CMenuSelect::update()
{
    GuideOverlay *guide = guides;
    int count = 2;
    do {
        guide->update();
        guide->visible = false;
        ++guide;
        --count;
    } while (count != 0);

    switch (step) {
    case 0:
        return update_primary_selection();
    case 1:
        return update_player_assignment();
    default:
        return true;
    }
}

void CMenuSelect::render()
{
    if (step == 1) {
        render_menu_list(true);
    } else {
        render_menu_list(false);
        ::CDesignObjectBase *item = items[cursor.selection];
        render_cursor(item->position_x, item->position_y + 8.0f, 256.0f);
    }

    design.render();
    guides[0].render();
    guides[1].render();
}

} // namespace th105
