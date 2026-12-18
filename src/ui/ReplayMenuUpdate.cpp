#include "ReplayMenu.hpp"

namespace th105 {

extern "C" bool __cdecl is_menu_initial_press(int, int, int, int);

bool CMenuReplay::update()
{
    guides[0].update();
    guides[1].update();
    if (!state_04) {
        guides[0].visible = true;
        guides[1].visible = false;
    } else {
        guides[0].visible = false;
        guides[1].visible = true;
    }

    if (is_menu_initial_press(1, 0, 0, 0))
        return false;

    switch (state_04) {
    case 0:
        return update_mode_state();
    case 1:
        return update_browse_state();
    case 2:
        return update_delete_state();
    default:
        return true;
    }
}

} // namespace th105
