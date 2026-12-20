#include "network/transport/NetworkWinsockOwner.hpp"
#include "network/transport/NetworkUdpPacketPool.hpp"
#include "network/transport/NetworkReceiveLock.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall sendto(
    unsigned int socket,
    const char *buffer,
    int size,
    int flags,
    const NetworkPeerAddress16 *destination,
    int destination_size);

NetworkPeerIndex0C::iterator CNetworkUDP::find_peer(
    const NetworkPeerAddress16 &address)
{
    std::pair<NetworkPeerIndex0C::iterator, NetworkPeerIndex0C::iterator> range =
        peer_index.equal_range(address.address_04);
    for (NetworkPeerIndex0C::iterator it = range.first; it != range.second; ++it) {
        if (it->second->endpoint_00.port_02 == address.port_02)
            return it;
    }
    return peer_index.end();
}

void CNetworkUDP::remove_peer(unsigned int slot)
{
    NetworkReceiveLock peers_scope(&peer_lock);
    if (records[slot].slot_10 != -1) {
        NetworkUdpPacketStorage storage;
        storage.packet.payload_1c[0] = 11;
        sendto(socket, reinterpret_cast<const char *>(storage.packet.payload_1c), 1, 0,
               &records[slot].endpoint_00, sizeof(NetworkPeerAddress16));
        peer_index.erase(find_peer(records[slot].endpoint_00));
        records[slot].missed_probes = 10;
        records[slot].slot_10 = -1;

        NetworkReceiveLock callback_scope(&callback_lock);
        if (callback)
            callback->on_peer_removed(slot);
        --active_count;
    }
}

typedef char NetworkPeerAddressSize[sizeof(NetworkPeerAddress16) == 16 ? 1 : -1];
typedef char NetworkPeerVectorSize[
    sizeof(std::vector<NetworkPeerRecord20>) == 16 ? 1 : -1];

} // namespace th105
