#include "input/InputButtonIndex.hpp"
#include "ProfileSubmenus.hpp"
#include "audio/SystemSounds.hpp"
#include "input/MenuInput.hpp"
#include "ProfileDeckEdit.hpp"
#include "ui/design/GuideOverlay.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/scene/Title.hpp"
#include "input/InputManager.hpp"

#include <stddef.h>
#include "input/DirectInputScanCodes.hpp"
#include "ui/scene/SceneMenus.hpp"

namespace th105 {

struct PlayerSlotRecord;

bool CProfileCharacterSelect::update()
{
    guide.update();

    if (g_active_menu_input->hold.buttons[InputButtonA] == 1) {
        play_system_sound(SystemSoundConfirm);
        if (roster_cursors[ROW_CURSOR].selection < back_row) {
            CProfileDeckEdit *menu =
                new CProfileDeckEdit(edited_profile, character_id, &character_stand);
            install_menu_object(menu);
            return true;
        }
        return false;
    } else if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, false, false, false)) {
        play_system_sound(SystemSoundCancel);
        return false;
    }

    MenuCursorState *cursor = roster_cursors;
    unsigned char changed = 2 * cursor[ROW_CURSOR].update();
    changed |= cursor[COLUMN_CURSOR].update();
    if (changed != 0) {
        play_system_sound(SystemSoundCursor);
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
