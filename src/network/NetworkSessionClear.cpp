#include "NetworkSessionShutdown.hpp"
#include "ui/scene/Title.hpp"

namespace th105 {

extern "C" void __cdecl clear_network_session()
{
    if (g_network_session == 0)
        return;

    NetworkWinsockState314CtorView *shutdown_state = &g_network_session->socket_3b4;
    CNetworkBase *session = g_network_session;
    shutdown_state->shutdown_412fd0();
    g_title_resource_manager.release_title_resource_handle(
        session->texture);
    delete g_network_session;
    g_network_session = 0;
}

} // namespace th105
