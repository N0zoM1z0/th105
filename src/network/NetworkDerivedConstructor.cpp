#include "NetworkOwners.hpp"

namespace th105 {

CNetworkServer::CNetworkServer()
{
    transport.publish_callback(static_cast<INetworkUDPEventProc *>(this));
}

CNetworkClient::CNetworkClient()
{
    transport.publish_callback(static_cast<INetworkUDPEventProc *>(this));
}

CNetworkBase *__cdecl create_connect_session()
{
    CNetworkServer *session = new CNetworkServer;
    g_network_session = session;
    return session;
}

CNetworkBase *__cdecl create_connect_client()
{
    CNetworkClient *session = new CNetworkClient;
    g_network_session = session;
    return session;
}

} // namespace th105
