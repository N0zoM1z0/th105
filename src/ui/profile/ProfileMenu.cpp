#include "ProfileMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "ProfileUiFont.hpp"

#include "input/InputManager.hpp"

extern "C" const char profile_menu_design_path[] = "data/profile/profile.dat";

extern "C" th105::CInputManager *g_active_menu_input;
extern "C" void __stdcall render_menu_list(bool alternate);

namespace th105 {
void __cdecl initialize_default_player_profiles();

CProfileMenu::CProfileMenu()
{
    typedef char EditorProfileOffset[offsetof(CProfileMenu, profile_to_edit) == 0x04 ? 1 : -1];
    editor.initialize(&g_profile_ui_font, 24);
    design.load(profile_menu_design_path);

    if (g_active_menu_input != 0)
        cursor.input_counter = &g_active_menu_input->hold.vertical;
    else
        cursor.input_counter = 0;
    cursor.selection = 0;
    cursor.window_start = 0;
    cursor.item_count = 7;
    cursor.page_size = 0;

    design.bind_object_alt(&label, 20);
    int index = 0;
    do {
        design.bind_object_alt(&items[index], index + 100);
        items[index]->enabled = true;
        ++index;
    } while (index < 7);

    initialize_profile_menu();
    guides[GUIDE_ACTION_LIST].load(8);
    guides[GUIDE_EDIT_NAME].load(9);
    guides[GUIDE_RESULT].load(10);
    guides[GUIDE_CONFIRM].load(2);
    guides[GUIDE_PROFILE_LIST].load(11);
    operation = OP_ACTION_LIST;
}

CProfileMenu::~CProfileMenu()
{
    design.virtual_cleanup();
    editor.shutdown();
    profile_to_edit.release_name_texture();
    initialize_default_player_profiles();
}

void CProfileMenu::render()
{
    if (operation == OP_ACTION_LIST || operation == OP_CREATE) {
        render_menu_list(false);
        ::CDesignObjectBase *item = items[cursor.selection];
        render_cursor(item->position_x, item->position_y + 4.0f, 256.0f);
    } else {
        render_menu_list(true);
    }

    design.render();
    editor.render(label->position_x + 116.0f, label->position_y + 25.0f);

    GuideOverlay *guide = guides;
    int count = 5;
    do {
        guide->render();
        ++guide;
        --count;
    } while (count != 0);

    render_profile_menu_footer();
}

} // namespace th105
