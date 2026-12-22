#include "input/InputButtonIndex.hpp"
#include "engine/SceneIds.hpp"
#include "ResultMenu.hpp"
#include "battle/GameMode.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "ui/profile/ProfileMenu.hpp"

#include <deque>
#include <vector>

#include "input/InputManager.hpp"
#include "input/DirectInputScanCodes.hpp"

extern "C" th105::CInputManager *g_active_menu_input;
extern "C" int g_next_scene_mode;

namespace th105 {
void __cdecl prepare_scenario_match(int player);
void __cdecl prepare_title_match_mode(int mode, int option);

void __cdecl install_menu_object(void *object);

extern MatchSetup *get_match_setup();


bool CMenuResult::update_active()
{
    guide.update();
    HoldCounters *input = &g_active_menu_input->hold;

    if (character_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
        selected_character =
            reinterpret_cast<std::vector<int> &>(available_characters)[
                character_cursor.selection];
        refresh_selected_character();
    } else if (result_cursor.update()) {
        dispatch_indexed_event(SystemSoundCursor);
    }

    if (input->buttons[InputButtonA] == 1) {
        short *card_id = &results[selected_character].practice_card_ids[
            result_cursor.selection];
        if (*card_id >= 0) {
            dispatch_indexed_event(SystemSoundConfirm);
            prepare_title_match_mode(GAME_MODE_SPELL_PRACTICE, SESSION_REPLAY_NONE);
            get_match_setup()->sides[0].character_key = selected_character;
            get_match_setup()->difficulty =
                results[selected_character].practice_difficulties[result_cursor.selection];
            get_match_setup()->sides[1].character_key =
                results[selected_character].opponent_characters[result_cursor.selection];

            // The opponent's deck is the one spell card to face.
            get_match_setup()->sides[1].deck.clear();
            card_id = &results[selected_character].practice_card_ids[
                result_cursor.selection];
            get_match_setup()->sides[1].deck.push_back(*card_id);
            prepare_scenario_match(0);
            g_scene_mode = SceneLoading;
            g_next_scene_mode = GAME_MODE_SPELL_PRACTICE;
        }
    } else if (input->buttons[InputButtonC] == 1) {
        dispatch_indexed_event(SystemSoundConfirm);
        CProfileMenu *menu;
        menu = new CProfileMenu;
        install_menu_object(menu);
    } else if (input->buttons[InputButtonB] == 1 ||
               is_menu_initial_press(ScanEscape, 0, 0, 0)) {
        dispatch_indexed_event(SystemSoundCancel);
        return false;
    }
    return true;
}

} // namespace th105
