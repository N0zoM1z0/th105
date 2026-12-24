// The middle states of the connect menu.
#include "input/InputButtonIndex.hpp"
#include "audio/SystemSounds.hpp"
#include "battle/GameMode.hpp"
#include "engine/SceneIds.hpp"
#include "ui/connect/MenuConnectState.hpp"
#include "input/DirectInputScanCodes.hpp"
#include "ui/connect/MenuConnectText.hpp"
namespace th105 {
bool CMenuConnect::update_join()
{
    switch (substate) {
    case JoinChooseEndpoint:
        switch (state) {
        case ConnectJoinByAddress:
            update_join_address();
            break;
        case ConnectJoinFromList:
        case ConnectJoinFromHistory:
            update_join_list();
            break;
        case ConnectJoinFromClipboard:
            update_join_clipboard();
            break;
        default:
            break;
        }
        break;
    case JoinPromptRole:
        show_profile_message(connect_play_prompt, true);
        substate = JoinAwaitRole;
        break;
    case JoinAwaitRole:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
            state = ConnectMain;
            break;
        case MESSAGE_FIRST_CHOICE:
            substate = JoinAsPlayer;
            join_as_player = 1;
            show_profile_result(connect_connecting_message);
            start_joining();
            break;
        case MESSAGE_SECOND_CHOICE:
            substate = JoinAsWatcher;
            join_as_player = 0;
            show_profile_result(connect_connecting_message);
            start_joining();
            break;
        default:
            break;
        }
        break;
    case JoinAsPlayer: {
        guides[4].visible = true;
        CNetworkUDP &transport = network->transport;
        const int status = transport.status();
        switch (status) {
        case TransportRejected:
            switch (network->join_reply_code) {
            case HostRefusesWatching:
                substate = JoinFailed;
                show_profile_result(connect_match_in_progress_message);
                break;
            case HostAllowsWatching:
                substate = JoinOfferWatch;
                show_profile_message(connect_watch_instead_prompt, true);
                break;
            default:
                substate = JoinFailed;
                show_profile_result(connect_failed_message);
                break;
            }
            break;
        case TransportFailed:
            substate = JoinFailed;
            show_profile_result(connect_failed_message);
            break;
        case TransportConnected:
            play_system_sound(SystemSoundConfirm);
            g_scene_mode = SceneSelectCL;
            g_next_scene_mode = GAME_MODE_NETWORK_CLIENT;
            remember_endpoint();
            substate = JoinDone;
            return true;
        default:
            break;
        }
        if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
            is_menu_initial_press(ScanEscape, false, false, false)) {
            play_system_sound(SystemSoundCancel);
            state = ConnectMain;
            hide_profile_message();
            clear_network_session();
            network = 0;
        }
        break;
    }
    case JoinOfferWatch:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
        case MESSAGE_SECOND_CHOICE:
            state = ConnectMain;
            clear_network_session();
            network = 0;
            break;
        case MESSAGE_FIRST_CHOICE:
            substate = JoinAsWatcher;
            join_as_player = 0;
            show_profile_result(connect_connecting_message);
            start_joining();
            break;
        default:
            break;
        }
        break;
    case JoinAsWatcher: {
        guides[4].visible = true;
        CNetworkUDP &transport = network->transport;
        const int status = transport.status();
        switch (status) {
        case TransportRejected:
            switch (network->join_reply_code) {
            default:
                show_profile_result(connect_failed_message);
                substate = JoinFailed;
                break;
            case HostAllowsWatching:
                show_profile_result(connect_no_match_message);
                substate = JoinFailed;
                break;
            case HostRefusesWatching:
                show_profile_result(connect_watching_refused_message);
                substate = JoinFailed;
                break;
            }
            break;
        case TransportFailed:
            substate = JoinFailed;
            show_profile_result(connect_failed_message);
            break;
        case TransportConnected:
            play_system_sound(SystemSoundConfirm);
            g_scene_mode = SceneLoadingWatch;
            g_next_scene_mode = GAME_MODE_NETWORK_WATCH;
            remember_endpoint();
            substate = JoinDone;
            return true;
        default:
            break;
        }
        if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
            is_menu_initial_press(ScanEscape, false, false, false)) {
            play_system_sound(SystemSoundCancel);
            state = ConnectMain;
            hide_profile_message();
            clear_network_session();
            network = 0;
        }
        break;
    }
    case JoinFailed:
        guides[7].visible = true;
        if (update_profile_confirmation()) {
            state = ConnectMain;
            clear_network_session();
            network = 0;
        }
        break;
    default:
        break;
    }
    return true;
}
}
