#include "NetworkOwners.hpp"

namespace th105 {

CNetworkServer::~CNetworkServer()
{
    transport.set_event_listener(0);
}

CNetworkClient::~CNetworkClient()
{
    transport.set_event_listener(this);
}

} // namespace th105
