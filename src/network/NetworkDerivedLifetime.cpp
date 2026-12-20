#include "NetworkOwners.hpp"

namespace th105 {

CNetworkServer::~CNetworkServer()
{
    transport.publish_callback(0);
}

CNetworkClient::~CNetworkClient()
{
    transport.publish_callback(static_cast<INetworkUDPEventProc *>(this));
}

} // namespace th105
