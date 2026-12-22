#include "battle/GameMode.hpp"
#include "engine/SceneIds.hpp"
#include "MenuConnectStateRuntime.hpp"

namespace th105 {

bool CMenuConnect::update_host()
{
    switch (substate) {
    case 0:
        guides[2].visible = true;
        switch (edit_port()) {
        case 1:
            substate = 1;
            config->server_port = port;
            show_profile_message(connect_enable_prompt, true);
            break;
        case 2:
            state = 0;
            break;
        default:
            break;
        }
        break;

    case 1:
        guides[3].visible = true;
        switch (update_profile_message()) {
        case MESSAGE_CANCELLED:
            begin_port_edit();
            substate = 0;
            break;
        case MESSAGE_FIRST_CHOICE:
            allow_watchers = 1;
            substate = 2;
            show_profile_result(connect_waiting_message);
            start_hosting();
            break;
        case MESSAGE_SECOND_CHOICE:
            allow_watchers = 0;
            substate = 2;
            show_profile_result(connect_waiting_message);
            start_hosting();
            break;
        default:
            break;
        }
        break;

    case 2:
        guides[4].visible = true;
        if (network->peer_joined != 0) {
            dispatch_indexed_event(0x39);
            g_scene_mode = SceneSelectSV;
            g_next_scene_mode = GAME_MODE_NETWORK_SERVER;
            substate = -1;
            return true;
        }
        if (g_active_menu_input->hold.buttons[1] == 1 ||
            is_menu_initial_press(1, 0, 0, 0)) {
            dispatch_indexed_event(0x29);
            hide_profile_message();
            clear_network_session();
            network = 0;
            substate = 0;
            begin_port_edit();
        }
        break;

    default:
        break;
    }
    return true;
}

} // namespace th105
