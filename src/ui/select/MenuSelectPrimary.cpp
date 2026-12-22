#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "MenuSelect.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/profile/ProfileSubmenus.hpp"

#include "battle/GameMode.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"
#include "input/DirectInputScanCodes.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {

// Rows of the menu opened from character select.
enum CharacterSelectMenuItem {
    SelectMenuInputPlayer1,
    SelectMenuInputPlayer2,
    SelectMenuDeckPlayer1,
    SelectMenuDeckPlayer2,
    SelectMenuKeysPlayer1,
    SelectMenuKeysPlayer2,
    SelectMenuTitle,
    SelectMenuClose,
};
void __cdecl install_menu_object(void *object);

bool CMenuSelect::update_primary_selection()
{
    guides[0].visible = true;
    HoldCounters *input = &g_active_menu_input->hold;

    if (cursor.update())
        dispatch_indexed_event(SystemSoundCursor);

    ::CDesignObjectBase **item = items;
    int count = 8;
    do {
        (*item)->set_color(0xFFFFFFFF);
        ++item;
        --count;
    } while (count != 0);

    if (input->buttons[InputButtonA] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        unread_selection_flag = 0;

        switch (cursor.selection) {
        case SelectMenuInputPlayer1:
            step = 1;
            active_player = 0;
            break;
        case SelectMenuInputPlayer2:
            step = 1;
            active_player = 1;
            break;
        case SelectMenuDeckPlayer1:
        {
            Menu *menu =
                new CProfileCharacterSelect(get_player_slot_record(0));
            install_menu_object(menu);
            active_player = 0;
            break;
        }
        case SelectMenuDeckPlayer2:
        {
            Menu *menu =
                new CProfileCharacterSelect(get_player_slot_record(1));
            install_menu_object(menu);
            active_player = 1;
            break;
        }
        case SelectMenuKeysPlayer1:
        {
            Menu *menu =
                new CProfileKeyConfig(get_player_slot_record(0), 0);
            install_menu_object(menu);
            break;
        }
        case SelectMenuKeysPlayer2:
        {
            Menu *menu;
            if (get_game_mode() == GAME_MODE_VS_PLAYER)
                menu = new CProfileKeyConfig(get_player_slot_record(1), 1);
            else
                menu = new CProfileKeyConfig(get_player_slot_record(1), -1);
            install_menu_object(menu);
            break;
        }
        case SelectMenuTitle:
            g_scene_mode = SceneTitle;
            break;
        case SelectMenuClose:
            return false;
        }
    } else if (input->buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }
    return true;
}

} // namespace th105
