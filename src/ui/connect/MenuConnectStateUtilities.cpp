#include "MenuConnectStateRuntime.hpp"
#include "input/Input.hpp"
#include "input/InputCluster.hpp"

namespace th105 {

unsigned int CMenuConnect::begin_port_edit()
{
    show_profile_result(connect_address_result);
    CInputManagerCluster *input = get_combined_menu_input();

    MenuCursorState &column = editor_cursors[0];
    if (input != 0)
        column.input_counter = &input->hold.horizontal;
    else
        column.input_counter = 0;
    column.selection = 0;
    column.window_start = 0;
    column.item_count = 5;
    column.page_size = 0;

    MenuCursorState &digit = editor_cursors[1];
    if (input != 0)
        digit.input_counter = &input->hold.vertical;
    else
        digit.input_counter = 0;
    digit.selection = 0;
    digit.window_start = 0;
    digit.page_size = 0;
    digit.item_count = 10;
    digit.selection = 9 - port / 10000u % 10u;
    return static_cast<unsigned int>(digit.selection);
}

bool CMenuConnect::start_hosting()
{
    clear_network_session();
    network = create_connect_session();

    network->apply_profile(
        get_player_slot_record(0)->string_0b4.c_str(), allow_watchers);

    NetworkProtocolKey key = get_connect_key();
    bool result = network->socket_3b4.initialize(
        &key, static_cast<unsigned short>(port));
    network->socket_3b4.peer_limit = 1;
    return result;
}

} // namespace th105
