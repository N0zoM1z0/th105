#include "NetworkOwners.hpp"

namespace th105 {

CNetworkServer::~CNetworkServer()
{
    transport.publish_callback(0);
}

CNetworkClient::~CNetworkClient()
{
    transport.publish_callback(this);
}

} // namespace th105
