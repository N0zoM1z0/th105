#include "ReplayMenu.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/InputManager.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

bool CMenuReplay::update_mode_state()
{
    int *axis = &g_active_menu_input->hold.horizontal;
    if (mode_cursor.update())
        dispatch_indexed_event(0x27);

    if (axis[2] == 1) {
        dispatch_indexed_event(0x28);
        switch (mode_cursor.selection) {
        case 0:
            if (replay_list.item_count()) {
                state_04 = 1;
                items[1]->set_color(0xff808080u);
                items[2]->set_color(0xff808080u);
            }
            break;
        case 1:
            if (replay_list.item_count()) {
                state_04 = 2;
                state_05 = 0;
                items[0]->set_color(0xff808080u);
                items[2]->set_color(0xff808080u);
            }
            break;
        case 2:
            return 0;
        }
    } else if (axis[3] == 1) {
        dispatch_indexed_event(0x29);
        return 0;
    }
    return 1;
}

} // namespace th105
