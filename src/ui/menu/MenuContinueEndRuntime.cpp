#include "input/InputButtonIndex.hpp"
#include "battle/BattleManagerBase.hpp"
#include "engine/SceneIds.hpp"
#include "battle/BattleManagerStory.hpp"
#include "battle/GameMode.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "input/MenuInputRuntime.hpp"
#include "MenuContinueEnd.hpp"
#include "ContinueReplaySave.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "config/GameConfig.hpp"
#include "input/InputSelection.hpp"

#include <new>
#include "input/DirectInputScanCodes.hpp"

extern "C" __declspec(dllimport) int __cdecl wsprintfA(
    char *buffer, const char *format, ...);
extern "C" const char continue_save_prompt[];
extern "C" const char continue_save_success[];
extern "C" const char continue_count_prompt_format[];

namespace th105 {

void __cdecl install_menu_object(void *object);

bool CMenuContinue::update()
{
    CBattleManagerStory *owner = story_owner;

    switch (static_cast<signed char>(state)) {
    case SHOW_REPLAY_PROMPT:
        show_profile_message(continue_save_prompt, true);
        state = WAIT_REPLAY_CHOICE;
        break;
    case WAIT_REPLAY_CHOICE:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            state = SHOW_CONTINUE_PROMPT;
            break;
        case MESSAGE_FIRST_CHOICE:
            show_profile_result(continue_save_success);
            save_recorded_replay();
            state = WAIT_REPLAY_NOTICE;
            break;
        }
        break;
    case WAIT_REPLAY_NOTICE:
        switch (update_profile_confirmation()) {
        case MESSAGE_ACKNOWLEDGED:
        case MESSAGE_CANCELLED:
            state = SHOW_CONTINUE_PROMPT;
            break;
        }
        break;
    case SHOW_CONTINUE_PROMPT: {
        char message[1024];
        wsprintfA(
            message,
            continue_count_prompt_format,
            owner->remaining_continues);
        show_profile_message(message, true);
        state = WAIT_CONTINUE_CHOICE;
        break;
    }
    case WAIT_CONTINUE_CHOICE:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            set_session_setup_option(SESSION_REPLAY_NONE);
            install_menu_object(new CMenuEnd(owner));
            break;
        case MESSAGE_FIRST_CHOICE:
            --owner->remaining_continues;
            owner->continued = 1;
            state = START_CONTINUE_FADE;
            break;
        }
        break;
    case START_CONTINUE_FADE:
        start_scene_fade_in(0xFF000000u, 60);
        state = WAIT_CONTINUE_FADE;
        break;
    case WAIT_CONTINUE_FADE:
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
    CBattleManagerBase *owner = battle_owner;
    if (owner != 0 && owner->scene_result != 0)
        return true;

    switch (static_cast<signed char>(state)) {
    case WAIT_DISMISSAL:
        if (get_combined_menu_hold_counters()->buttons[InputButtonA] != 1 &&
            get_combined_menu_hold_counters()->buttons[InputButtonB] != 1 &&
            !is_menu_initial_press(ScanEscape, 0, 0, 0))
            return true;
        dispatch_indexed_event(SystemSoundConfirm);
        if (get_session_setup_option() != SESSION_REPLAY_RECORD)
            goto complete;
        if (get_game_config()->auto_save_replay != 0) {
            save_recorded_replay();
            goto complete;
        }
        state = SHOW_REPLAY_PROMPT;
        return true;
    case SHOW_REPLAY_PROMPT:
        show_profile_message(continue_save_prompt, false);
        state = WAIT_REPLAY_CHOICE;
        return true;
    case WAIT_REPLAY_CHOICE:
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            goto complete;
        case MESSAGE_FIRST_CHOICE:
            show_profile_result(continue_save_success);
            save_recorded_replay();
            state = WAIT_REPLAY_NOTICE;
            return true;
        default:
            return true;
        }
    case WAIT_REPLAY_NOTICE:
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
        owner->scene_result = BattleFrameLeave;
    else
        g_scene_mode = SceneTitle;
    return true;
}

void CMenuEnd::render()
{
    design.render();
    render_profile_tiles();
    render_profile_menu_footer();
}

} // namespace th105
