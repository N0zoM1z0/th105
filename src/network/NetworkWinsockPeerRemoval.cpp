#include "network/NetworkWinsockPeerRemoval.hpp"
#include "network/NetworkUdpPacketPool.hpp"
#include "network/NetworkReceiveLock.hpp"

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall sendto(
    unsigned int socket,
    const char *buffer,
    int size,
    int flags,
    const NetworkPeerAddress16 *destination,
    int destination_size);

NetworkPeerMap::iterator NetworkWinsockPeerRemovalView::find_peer(
    const NetworkPeerAddress16 &address)
{
    std::pair<NetworkPeerMap::iterator, NetworkPeerMap::iterator> range =
        peers_0fc.equal_range(address.address_04);
    for (NetworkPeerMap::iterator it = range.first; it != range.second; ++it) {
        if (it->second->endpoint_00.port_02 == address.port_02)
            return it;
    }
    return peers_0fc.end();
}

void NetworkWinsockPeerRemovalView::remove_peer(unsigned int slot)
{
    NetworkReceiveLock peer_lock(&peer_lock_120);
    if (records_108[slot].slot_10 != -1) {
        NetworkUdpPacketStorage storage;
        storage.packet.payload_1c[0] = 11;
        sendto(socket_028, reinterpret_cast<const char *>(storage.packet.payload_1c), 1, 0,
               &records_108[slot].endpoint_00, sizeof(NetworkPeerAddress16));
        peers_0fc.erase(find_peer(records_108[slot].endpoint_00));
        records_108[slot].counter_14 = 10;
        records_108[slot].slot_10 = -1;

        NetworkReceiveLock callback_lock(&callback_lock_084);
        if (callback_080)
            callback_080->on_peer_removed(slot);
        --active_count_118;
    }
}

typedef char NetworkPeerAddressSize[sizeof(NetworkPeerAddress16) == 16 ? 1 : -1];
typedef char NetworkPeerRecordSize[sizeof(NetworkPeerRecord20) == 32 ? 1 : -1];
typedef char NetworkPeerMapSize[sizeof(NetworkPeerMap) == 12 ? 1 : -1];
typedef char NetworkPeerVectorSize[
    sizeof(std::vector<NetworkPeerRecord20>) == 16 ? 1 : -1];
typedef char NetworkPeerMapOffset[
    offsetof(NetworkWinsockPeerRemovalView, peers_0fc) == 0xfc ? 1 : -1];
typedef char NetworkPeerRecordsOffset[
    offsetof(NetworkWinsockPeerRemovalView, records_108) == 0x108 ? 1 : -1];
typedef char NetworkPeerCountOffset[
    offsetof(NetworkWinsockPeerRemovalView, active_count_118) == 0x118 ? 1 : -1];
typedef char NetworkPeerLockOffset[
    offsetof(NetworkWinsockPeerRemovalView, peer_lock_120) == 0x120 ? 1 : -1];

} // namespace th105
