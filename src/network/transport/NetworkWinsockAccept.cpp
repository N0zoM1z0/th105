#include "network/transport/NetworkWinsockAccept.hpp"
#include "network/transport/NetworkWinsockOwner.hpp"
#include "engine/ScopedCriticalSection.hpp"

namespace th105 {

// The receive caller passes the owner and sender in registers.
void __stdcall network_udp_accept(CNetworkUDP *owner, const NetworkSocketAddress *sender,
                                  const NetworkAcceptPacketHeader *packet)
{
    if (owner->connection_state == TransportJoinPending) {
        ScopedCriticalSection endpoint_lock(&owner->endpoint_lock);
        owner->primary_endpoint = *sender;
        owner->primary_missed_probes = 0;
        ScopedCriticalSection callback_lock(&owner->callback_lock);
        if (owner->callback)
            owner->callback->on_accepted(packet->code, packet + 1, packet->payload_size);
        owner->connection_state = TransportConnected;
    }
}

} // namespace th105
