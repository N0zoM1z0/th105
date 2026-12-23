#include "NetworkOwners.hpp"
#include "network/NetworkDerivedConstructor.hpp"

namespace th105 {

CNetworkServer::CNetworkServer()
{
    transport.publish_callback(this);
}

CNetworkClient::CNetworkClient()
{
    transport.publish_callback(this);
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
