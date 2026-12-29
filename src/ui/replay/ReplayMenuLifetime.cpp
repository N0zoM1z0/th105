#include "battle/GameMode.hpp"
#include "engine/SceneIds.hpp"
#include "ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"

#include "input/InputManager.hpp"
#include <stddef.h>
#include "input/MenuInput.hpp"
#include "ui/menu/MenuSceneData.hpp"

extern "C" const char menu_replay_design_path[] = "data/menu/replay/replay.dat";

namespace th105 {

static inline void bind_replay_vertical_cursor(MenuCursorState *cursor, CInputManager *input,
                                               int count, int page)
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
    typedef char ReplayMenuLayout[offsetof(CMenuReplay, view) == 0x04 &&
                                          offsetof(CMenuReplay, delete_phase) == 0x05 &&
                                          offsetof(CMenuReplay, action_rows) == 0xF0 &&
                                          offsetof(CMenuReplay, action_cursor) == 0xFC &&
                                          offsetof(CMenuReplay, file_cursor) == 0x110 &&
                                          offsetof(CMenuReplay, guides) == 0x124 &&
                                          offsetof(CMenuReplay, parent_row_indices) == 0x274
                                      ? 1
                                      : -1];

    g_scene_mode = SceneNoRequest;
    g_next_scene_mode = GAME_MODE_VS_PLAYER;
    design.load(menu_replay_design_path);

    int index = 0;
    do {
        design.bind_object_alt(&action_rows[index], index + 100);
        action_rows[index]->enabled = true;
        ++index;
    } while (index < ACTION_COUNT);

    bind_replay_vertical_cursor(&action_cursor, g_active_menu_input, ACTION_COUNT, 0);
    file_cursor.selection = 0;
    refresh_file_list();

    view = CHOOSE_ACTION;
    guides[ACTION_GUIDE].load(5);
    guides[BROWSE_GUIDE].load(11);
}

CMenuReplay::~CMenuReplay()
{
    replay_list.shutdown();
    design.virtual_cleanup();
}

void CMenuReplay::on_resume()
{
    g_scene_mode = SceneNoRequest;
}

} // namespace th105
