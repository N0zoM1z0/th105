#include "input/InputButtonIndex.hpp"
#include "ui/menu/BattleMenu.hpp"
#include "ContinueReplaySave.hpp"
#include "battle/BattleManagerBase.hpp"
#include "battle/GameMode.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/menu/MenuCursor.hpp"
#include "ui/profile/ProfileSubmenus.hpp"
#include "input/InputManager.hpp"
#include "input/InputSelection.hpp"
#include "config/GameConfig.hpp"
#include <vector>
#include "input/DirectInputScanCodes.hpp"

extern "C" th105::CInputManager *g_active_menu_input;
extern "C" const char battle_save_select_prompt[], battle_save_title_prompt[], battle_save_success[];

namespace th105 {

void __cdecl install_menu_object(void *);

typedef char PauseMenuSceneResultOffset[
    offsetof(CBattleManagerBase, scene_result) == 0x84 ? 1 : -1];

bool CMenuBattle::update()
{
    if (battle->scene_result)
        return true;

    HoldCounters *input = &g_active_menu_input->hold;
    switch (pause_state) {
    case SELECT_ENTRY:
        if (entry_cursor.update())
            dispatch_indexed_event(SystemSoundCursor);
        if (input->buttons[InputButtonA] == 1) {
            dispatch_indexed_event(SystemSoundConfirm);
            switch (menu_entries[entry_cursor.selection]) {
            case RESUME_BATTLE:
                return false;
            case PLAYER_ONE_KEYS:
                install_menu_object(new CProfileKeyConfig(get_player_slot_record(0), 0));
                return true;
            case PLAYER_TWO_KEYS:
                install_menu_object(new CProfileKeyConfig(get_player_slot_record(1), 1));
                return true;
            case EXIT_TO_SELECT:
            case EXIT_TO_TITLE:
                if (get_session_setup_option() == SESSION_REPLAY_RECORD) {
                    if (get_game_config()->auto_save_replay) {
                        save_recorded_replay();
                        if (menu_entries[entry_cursor.selection] == EXIT_TO_SELECT)
                            battle->scene_result = BattleFrameLeave;
                        else
                            battle->scene_result = BattleFrameQuit;
                        return true;
                    } else {
                        pause_state = static_cast<signed char>(menu_entries[entry_cursor.selection]) *
                            SAVE_PROMPT_STRIDE;
                        if (menu_entries[entry_cursor.selection] == EXIT_TO_SELECT)
                            show_profile_message(battle_save_select_prompt, false);
                        else
                            show_profile_message(battle_save_title_prompt, false);
                        return true;
                    }
                }
                if (menu_entries[entry_cursor.selection] == EXIT_TO_SELECT)
                    battle->scene_result = BattleFrameLeave;
                else
                    battle->scene_result = BattleFrameQuit;
                return true;
            }
        } else if (input->buttons[InputButtonB] == 1 || is_menu_initial_press(ScanEscape, false, false, false)) {
            dispatch_indexed_event(SystemSoundCancel);
            return false;
        }
        break;
    case ASK_SAVE_BEFORE_SELECT:
    case ASK_SAVE_BEFORE_TITLE:
        switch (update_profile_message()) {
        case MESSAGE_FIRST_CHOICE:
            ++pause_state;
            save_recorded_replay();
            show_profile_result(battle_save_success);
            return true;
        case MESSAGE_SECOND_CHOICE:
            if (pause_state == ASK_SAVE_BEFORE_SELECT)
                battle->scene_result = BattleFrameLeave;
            else
                battle->scene_result = BattleFrameQuit;
            // Declining requests the transition, then clears the prompt state.
        case MESSAGE_CANCELLED:
            pause_state = SELECT_ENTRY;
            return true;
        }
        break;
    case SAVED_BEFORE_SELECT:
    case SAVED_BEFORE_TITLE:
        if (update_profile_confirmation()) {
            if (pause_state == SAVED_BEFORE_SELECT)
                battle->scene_result = BattleFrameLeave;
            else
                battle->scene_result = BattleFrameQuit;
            return true;
        }
        break;
    }
    return true;
}

} // namespace th105
