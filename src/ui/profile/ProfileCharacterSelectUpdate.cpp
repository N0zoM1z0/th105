#include "input/InputButtonIndex.hpp"
#include "ProfileSubmenus.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ProfileDeckEdit.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "input/InputManager.hpp"

#include <stddef.h>
#include "input/DirectInputScanCodes.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

struct PlayerSlotRecord;

void __cdecl install_menu_object(void *object);

bool CProfileCharacterSelect::update()
{
    guide.update();

    CInputManager *input = g_active_menu_input;
    if (input->hold.buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        if (roster_cursors[ROW_CURSOR].selection < back_row) {
            CProfileDeckEdit *menu = new CProfileDeckEdit(
                edited_profile, character_id, &character_stand);
            install_menu_object(menu);
            return true;
        }
        return false;
    } else if (
        input->hold.buttons[InputButtonB] == 1 ||
        is_menu_initial_press(ScanEscape, false, false, false)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }

    MenuCursorState *cursor = roster_cursors;
    unsigned char changed = static_cast<unsigned char>(2 * cursor[ROW_CURSOR].update());
    changed = static_cast<unsigned char>(changed | cursor[COLUMN_CURSOR].update());
    if (changed != 0) {
        dispatch_indexed_event(SystemSoundCursor);
        int const last_row = back_row;
        int const row = roster_cursors[ROW_CURSOR].selection;
        if (row >= last_row - 1)
            roster_cursors[COLUMN_CURSOR].selection = 0;
        character_id = roster_cursors[COLUMN_CURSOR].selection + 2 * row;
        if (row == last_row)
            character_id = NO_CHARACTER;
        refresh_character_preview();
    }

    return true;
}

} // namespace th105
