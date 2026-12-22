#include "input/InputButtonIndex.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "battle/GameMode.hpp"
#include "engine/SceneIds.hpp"
#include "MenuConnectStateRuntime.hpp"
#include "input/DirectInputScanCodes.hpp"

namespace th105 {

bool CMenuConnect::update_host()
{
    switch (substate) {
    case HostEditPort:
        guides[2].visible = true;
        switch (edit_port()) {
        case MenuEditConfirmed:
            substate = HostAskWatchers;
            config->server_port = port;
            show_profile_message(connect_enable_prompt, true);
            break;
        case MenuEditCancelled:
            state = ConnectMain;
            break;
        default:
            break;
        }
        break;

    case HostAskWatchers:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
            begin_port_edit();
            substate = HostEditPort;
            break;
        case MESSAGE_FIRST_CHOICE:
            allow_watchers = 1;
            substate = HostWaiting;
            show_profile_result(connect_waiting_message);
            start_hosting();
            break;
        case MESSAGE_SECOND_CHOICE:
            allow_watchers = 0;
            substate = HostWaiting;
            show_profile_result(connect_waiting_message);
            start_hosting();
            break;
        default:
            break;
        }
        break;

    case HostWaiting:
        guides[4].visible = true;
        if (network->peer_joined != 0) {
            dispatch_indexed_event(SystemSoundPeerJoined);
            g_scene_mode = SceneSelectSV;
            g_next_scene_mode = GAME_MODE_NETWORK_SERVER;
            substate = HostDone;
            return true;
        }
        if (g_active_menu_input->hold.buttons[InputButtonB] == 1 ||
            is_menu_initial_press(ScanEscape, 0, 0, 0)) {
            dispatch_indexed_event(SystemSoundCancel);
            hide_profile_message();
            clear_network_session();
            network = 0;
            substate = HostEditPort;
            begin_port_edit();
        }
        break;

    default:
        break;
    }
    return true;
}

} // namespace th105
