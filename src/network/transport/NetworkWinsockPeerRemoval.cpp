#include "network/NetworkProtocol.hpp"
#include "network/transport/NetworkWinsockOwner.hpp"
#include "network/transport/NetworkUdpPacketPool.hpp"
#include "engine/ScopedCriticalSection.hpp"
#include <windows.h>
#include <winsock2.h>

namespace th105 {

NetworkPeerIndex::iterator CNetworkUDP::find_peer(const NetworkSocketAddress &address)
{
    std::pair<NetworkPeerIndex::iterator, NetworkPeerIndex::iterator> range =
        peer_index.equal_range(address.address);
    for (NetworkPeerIndex::iterator it = range.first; it != range.second; ++it) {
        if (it->second->endpoint.port == address.port)
            return it;
    }
    return peer_index.end();
}

void CNetworkUDP::remove_peer(unsigned int slot)
{
    ScopedCriticalSection peers_scope(&peer_lock);
    if (records[slot].slot != -1) {
        NetworkUdpPacketStorage storage;
        storage.packet.payload[0] = TransportDisconnect;
        sendto(socket, reinterpret_cast<const char *>(storage.packet.payload), 1, 0,
               reinterpret_cast<const sockaddr *>(&records[slot].endpoint),
               sizeof(NetworkSocketAddress));
        peer_index.erase(find_peer(records[slot].endpoint));
        records[slot].missed_probes = 10;
        records[slot].slot = -1;

        ScopedCriticalSection callback_scope(&callback_lock);
        if (callback)
            callback->on_peer_removed(slot);
        --active_count;
    }
}

typedef char NetworkPeerVectorSize[sizeof(std::vector<NetworkPeerRecord>) == 16 ? 1 : -1];

} // namespace th105
