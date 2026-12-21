#include "battle/BattleManagerStory.hpp"
#include "battle/GameMode.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "MenuContinueEnd.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "config/GameConfig.hpp"
#include "input/InputSelection.hpp"

#include <new>

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char continue_save_prompt[];
extern "C" const char continue_save_success[];
extern "C" const char continue_count_prompt_format[];

namespace th105 {

void refresh_continue_network_state();
void __cdecl install_menu_object(void *object);

bool CMenuContinue::update()
{
    CBattleManagerStory *owner = static_cast<CBattleManagerStory *>(owner_3c);

    switch (static_cast<signed char>(state_04)) {
    case 0:
        show_profile_message(continue_save_prompt, true);
        state_04 = 1;
        break;
    case 1:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            state_04 = 10;
            break;
        case MESSAGE_FIRST_CHOICE:
            show_profile_result(continue_save_success);
            refresh_continue_network_state();
            state_04 = 2;
            break;
        }
        break;
    case 2:
        switch (update_profile_confirmation()) {
        case MESSAGE_ACKNOWLEDGED:
        case MESSAGE_CANCELLED:
            state_04 = 10;
            break;
        }
        break;
    case 10: {
        char message[1024];
        wsprintfA(
            message,
            continue_count_prompt_format,
            owner->remaining_continues);
        show_profile_message(message, true);
        state_04 = 11;
        break;
    }
    case 11:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            set_session_setup_option(SESSION_REPLAY_NONE);
            install_menu_object(new CMenuEnd(owner));
            break;
        case MESSAGE_FIRST_CHOICE:
            --owner->remaining_continues;
            owner->continued = 1;
            state_04 = 12;
            break;
        }
        break;
    case 12:
        start_scene_fade_in(0xFF000000u, 60);
        state_04 = 13;
        break;
    case 13:
        if (static_cast<unsigned char>(is_scene_fade_in_progress()))
            break;
        owner->continue_battle();
        start_scene_fade_out(0xFF000000u, 60);
        return false;
    }
    return true;
}

void CMenuContinue::render()
{
    design.render();
    render_profile_menu_footer();
}

bool CMenuEnd::update()
{
    CBattleManagerStory *owner = static_cast<CBattleManagerStory *>(owner_3c);
    if (owner != 0 && owner->scene_result != 0)
        return true;

    switch (static_cast<signed char>(state_04)) {
    case 0:
        if (get_combined_menu_hold_counters()->buttons[0] != 1 &&
            get_combined_menu_hold_counters()->buttons[1] != 1 &&
            !is_menu_initial_press(1, 0, 0, 0))
            return true;
        dispatch_indexed_event(0x28);
        if (get_session_setup_option() != SESSION_REPLAY_RECORD)
            goto complete;
        if (get_game_config()->auto_save_replay != 0) {
            refresh_continue_network_state();
            goto complete;
        }
        state_04 = 1;
        return true;
    case 1:
        show_profile_message(continue_save_prompt, false);
        state_04 = 2;
        return true;
    case 2:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            goto complete;
        case MESSAGE_FIRST_CHOICE:
            show_profile_result(continue_save_success);
            refresh_continue_network_state();
            state_04 = 3;
            return true;
        default:
            return true;
        }
    case 3:
        switch (update_profile_confirmation()) {
        case MESSAGE_ACKNOWLEDGED:
        case MESSAGE_CANCELLED:
            goto complete;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return true;

complete:
    if (owner != 0)
        owner->scene_result = 1;
    else
        g_scene_mode = 2;
    return true;
}

void CMenuEnd::render()
{
    design.render();
    render_profile_tiles();
    render_profile_menu_footer();
}

} // namespace th105
