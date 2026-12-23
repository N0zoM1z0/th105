#include "input/InputButtonIndex.hpp"
#include "ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/InputManager.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/replay/ReplayMenuDelete.hpp"

extern "C" __declspec(dllimport) int __stdcall DeleteFileA(const char *path);
extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char replay_delete_prompt[] = "\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb7\x82\xa9\x81\x48";
extern "C" const char profile_delete_success_text[] =
    "\x8d\xed\x8f\x9c\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern "C" const char profile_delete_failure_text[] =
    "\x8d\xed\x8f\x9c\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd";

namespace th105 {

bool CMenuReplay::update_delete_state()
{
    HoldCounters *input = &g_active_menu_input->hold;
    switch (delete_phase) {
    case SELECT_FILE_TO_DELETE:
        if (input->horizontal == 1) {
            dispatch_indexed_event(SystemSoundCursor);
            file_cursor.move_page_forward();
        } else if (input->horizontal == -1) {
            dispatch_indexed_event(SystemSoundCursor);
            file_cursor.move_page_backward();
        }
        if (file_cursor.update())
            dispatch_indexed_event(SystemSoundCursor);
        if (input->buttons[InputButtonA] == 1) {
            dispatch_indexed_event(SystemSoundConfirm);
            if (replay_list.row_is_directory(file_cursor.selection)) {
                parent_row_indices.push_back(file_cursor.selection);
                replay_list.enter_directory(file_cursor.selection);
            } else {
                if (replay_list.row_at(file_cursor.selection)) {
                    show_profile_message(replay_delete_prompt, 0);
                    delete_phase = CONFIRM_DELETE;
                }
                return 1;
            }
        } else if (input->buttons[InputButtonB] == 1) {
            dispatch_indexed_event(SystemSoundCancel);
            if (replay_list.go_parent_directory()) {
                view = CHOOSE_ACTION;
                action_rows[PLAY_REPLAY]->set_color(0xffffffffu);
                action_rows[LEAVE_MENU]->set_color(0xffffffffu);
                return 1;
            }
            file_cursor.selection = parent_row_indices.back();
            parent_row_indices.pop_back();
        } else {
            return 1;
        }
        refresh_file_list();
        return 1;
    case CONFIRM_DELETE:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            delete_phase = SELECT_FILE_TO_DELETE;
            return 1;
        case MESSAGE_FIRST_CHOICE: {
            std::string *row = replay_list.row_at(file_cursor.selection);
            const char *name = row->c_str();
            const char *directory = replay_list.current_directory()->c_str();
            char path[260];
            wsprintfA(path, "%s/%s", directory, name);
            if (DeleteFileA(path)) {
                show_profile_result(profile_delete_success_text);
                refresh_file_list();
            } else {
                show_profile_result(profile_delete_failure_text);
            }
            delete_phase = SHOW_DELETE_RESULT;
            return 1;
        }
        default:
            return 1;
        }
    case SHOW_DELETE_RESULT:
        if (update_profile_confirmation())
            delete_phase = SELECT_FILE_TO_DELETE;
        return 1;
    default:
        return 1;
    }
}

} // namespace th105
