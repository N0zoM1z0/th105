#include "engine/SceneIds.hpp"
#include "MenuSelect.hpp"
#include "ui/design/DesignObjects.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/profile/ProfileSubmenus.hpp"

#include "battle/GameMode.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"

extern "C" th105::CInputManager *g_active_menu_input;

namespace th105 {
void __cdecl install_menu_object(void *object);

bool CMenuSelect::update_primary_selection()
{
    guides[0].visible = true;
    HoldCounters *input = &g_active_menu_input->hold;

    if (cursor.update())
        dispatch_indexed_event(0x27);

    ::CDesignObjectBase **item = items;
    int count = 8;
    do {
        (*item)->set_color(0xFFFFFFFF);
        ++item;
        --count;
    } while (count != 0);

    if (input->buttons[0] == 1) {
        dispatch_indexed_event(0x28);
        unread_selection_flag = 0;

        switch (cursor.selection) {
        case 0:
            step = 1;
            active_player = 0;
            break;
        case 1:
            step = 1;
            active_player = 1;
            break;
        case 2:
        {
            Menu *menu =
                new CProfileCharacterSelect(get_player_slot_record(0));
            install_menu_object(menu);
            active_player = 0;
            break;
        }
        case 3:
        {
            Menu *menu =
                new CProfileCharacterSelect(get_player_slot_record(1));
            install_menu_object(menu);
            active_player = 1;
            break;
        }
        case 4:
        {
            Menu *menu =
                new CProfileKeyConfig(get_player_slot_record(0), 0);
            install_menu_object(menu);
            break;
        }
        case 5:
        {
            Menu *menu;
            if (get_game_mode() == GAME_MODE_VS_PLAYER)
                menu = new CProfileKeyConfig(get_player_slot_record(1), 1);
            else
                menu = new CProfileKeyConfig(get_player_slot_record(1), -1);
            install_menu_object(menu);
            break;
        }
        case 6:
            g_scene_mode = SceneTitle;
            break;
        case 7:
            return false;
        }
    } else if (input->buttons[1] == 1 ||
               is_menu_initial_press(1, 0, 0, 0)) {
        dispatch_indexed_event(0x29);
        return false;
    }
    return true;
}

} // namespace th105
