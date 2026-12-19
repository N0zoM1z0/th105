#include "ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"

#include "input/InputManager.hpp"

extern "C" th105::CInputManager *g_active_menu_input;
extern "C" int g_next_scene_mode;
extern "C" const char menu_replay_design_path[] = "data/menu/replay/replay.dat";

namespace th105 {

static inline void bind_replay_vertical_cursor(
    MenuCursorState *cursor, CInputManager *input, int count, int page)
{
    if (input)
        cursor->input_counter = &input->hold.vertical;
    else
        cursor->input_counter = 0;
    cursor->selection = 0;
    cursor->window_start = 0;
    cursor->item_count = count;
    cursor->page_size = page;
}

CMenuReplay::CMenuReplay()
{
    g_scene_mode = 22;
    g_next_scene_mode = 3;
    design.load(menu_replay_design_path);

    int index = 0;
    do {
        design.bind_object_alt(&items[index], index + 100);
        items[index]->enabled = true;
        ++index;
    } while (index < 3);

    bind_replay_vertical_cursor(&mode_cursor, g_active_menu_input, 3, 0);
    file_cursor.selection = 0;
    refresh_file_list();

    state_04 = 0;
    guides[0].load(5);
    guides[1].load(11);
}

CMenuReplay::~CMenuReplay()
{
    replay_list.shutdown();
    design.virtual_cleanup();
}

void CMenuReplay::unknown_menu_method()
{
    g_scene_mode = 22;
}

} // namespace th105
