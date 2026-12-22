#include "input/InputButtonIndex.hpp"
#include "ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/InputManager.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

bool CMenuReplay::update_mode_state()
{
    HoldCounters *input = &g_active_menu_input->hold;
    if (action_cursor.update())
        dispatch_indexed_event(SystemSoundCursor);

    if (input->buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        switch (action_cursor.selection) {
        case PLAY_REPLAY:
            if (replay_list.item_count()) {
                view = BROWSE_REPLAYS;
                action_rows[REMOVE_REPLAY]->set_color(0xff808080u);
                action_rows[LEAVE_MENU]->set_color(0xff808080u);
            }
            break;
        case REMOVE_REPLAY:
            if (replay_list.item_count()) {
                view = DELETE_REPLAYS;
                delete_phase = SELECT_FILE_TO_DELETE;
                action_rows[PLAY_REPLAY]->set_color(0xff808080u);
                action_rows[LEAVE_MENU]->set_color(0xff808080u);
            }
            break;
        case LEAVE_MENU:
            return 0;
        }
    } else if (input->buttons[InputButtonB] == 1) {
        dispatch_indexed_event(SystemSoundCancel);
        return 0;
    }
    return 1;
}

} // namespace th105
