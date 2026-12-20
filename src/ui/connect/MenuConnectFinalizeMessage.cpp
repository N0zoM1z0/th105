#include "MenuConnectStateRuntime.hpp"

#include <cstring>

namespace th105 {

char CMenuConnect::start_joining()
{
    clear_network_session();
    network = create_connect_client();

    unsigned int local_port = 0;
    if (g_configex_ini.has_file(connect_config_file))
        local_port = static_cast<unsigned short>(
            g_configex_ini.read_uint(
                connect_config_section, connect_config_key_port));

    NetworkProtocolKey key = get_connect_key();
    network->socket_3b4.initialize(&key, local_port);
    network->socket_3b4.peer_limit = 1;

    ConnectJoinRequest request;
    if (join_as_player) {
        request.as_player = 1;
        strcpy_s(request.name, 0x20,
            get_player_slot_record(0)->string_0b4.c_str());
        request.name_length =
            static_cast<unsigned char>(strlen(request.name));
    } else {
        request.as_player = 0;
        request.name_length = 0;
    }

    return network->socket_3b4.start_connection(
        host.c_str(),
        static_cast<unsigned short>(port),
        &request,
        sizeof(request));
}

} // namespace th105
