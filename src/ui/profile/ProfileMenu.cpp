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
    editor.initialize(&profile_editor_records, 0x18);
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
    guides[0].load(8);
    guides[1].load(9);
    guides[2].load(10);
    guides[3].load(2);
    guides[4].load(11);
    state_340 = 0;
}

CProfileMenu::~CProfileMenu()
{
    design.virtual_cleanup();
    editor.shutdown();
    base_data.cleanup();
    initialize_default_player_profiles();
}

void CProfileMenu::render()
{
    if (state_340 == 0 || state_340 == 1) {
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
