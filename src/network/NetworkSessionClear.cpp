#include "NetworkSessionShutdown.hpp"
#include "ui/scene/Title.hpp"
#include "network/NetworkSessionClear.hpp"

namespace th105 {

extern "C" void __cdecl clear_network_session()
{
    if (g_network_session == 0)
        return;

    CNetworkUDP *shutdown_state = &g_network_session->transport;
    CNetworkBase *session = g_network_session;
    shutdown_state->shutdown();
    g_title_resource_manager.release_title_resource_handle(
        session->texture);
    delete g_network_session;
    g_network_session = 0;
}

} // namespace th105
