#include "NetworkOwners.hpp"

namespace th105 {

CNetworkServer::~CNetworkServer()
{
    socket_3b4.publish_callback(0);
}

CNetworkClient::~CNetworkClient()
{
    socket_3b4.publish_callback(static_cast<INetworkUDPEventProc *>(this));
}

} // namespace th105
