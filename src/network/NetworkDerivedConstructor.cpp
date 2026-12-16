#include "NetworkOwners.hpp"

namespace th105 {

CNetworkServer::CNetworkServer()
{
    socket_3b4.publish_callback(static_cast<INetworkUDPEventProc *>(this));
}

CNetworkClient::CNetworkClient()
{
    socket_3b4.publish_callback(static_cast<INetworkUDPEventProc *>(this));
}

CNetworkBase *__cdecl create_connect_session_43ce00()
{
    CNetworkServer *session = new CNetworkServer;
    g_network_session = session;
    return session;
}

CNetworkBase *__cdecl create_connect_client_43ce80()
{
    CNetworkClient *session = new CNetworkClient;
    g_network_session = session;
    return session;
}

} // namespace th105
