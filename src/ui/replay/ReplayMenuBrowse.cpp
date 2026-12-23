// 0x00446860: browsing the replay list.
#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ui/replay/ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/ReplayStorage.hpp"
#include "input/Input.hpp"
#include "input/InputManager.hpp"
#include "input/MenuInput.hpp"
#include <windows.h>
namespace th105 {
bool CMenuReplay::update_browse_state()
{
    HoldCounters *input = &g_active_menu_input->hold;
    if (input->horizontal == 1) {
        dispatch_indexed_event(SystemSoundCursor);
        file_cursor.move_page_forward();
    } else if (input->horizontal == -1) {
        dispatch_indexed_event(SystemSoundCursor);
        file_cursor.move_page_backward();
    } else if (file_cursor.update())
        dispatch_indexed_event(SystemSoundCursor);
    if (input->buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        if (replay_list.row_is_directory(file_cursor.selection)) {
            parent_row_indices.push_back(file_cursor.selection);
            replay_list.enter_directory(file_cursor.selection);
            refresh_file_list();
        } else if (replay_list.row_at(file_cursor.selection)) {
            const char *name = replay_list.row_at(file_cursor.selection)->c_str();
            const char *directory = replay_list.current_directory()->c_str();
            char path[260];
            wsprintfA(path, "%s/%s", directory, name);
            if (get_replay_storage()->load(path))
                g_scene_mode = SceneLoading;
        }
        return 1;
    } else if (input->buttons[InputButtonB] == 1) {
        dispatch_indexed_event(SystemSoundCancel);
        if (replay_list.go_parent_directory()) {
            view = CHOOSE_ACTION;
            action_rows[REMOVE_REPLAY]->set_color(0xffffffffu);
            action_rows[LEAVE_MENU]->set_color(0xffffffffu);
        } else {
            file_cursor.selection = parent_row_indices.back();
            parent_row_indices.pop_back();
            refresh_file_list();
        }
    }
    return 1;
}
}
