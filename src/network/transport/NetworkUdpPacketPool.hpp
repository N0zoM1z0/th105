#pragma once

#include "engine/CCriticalSection.hpp"

#include <deque>
#include <list>
#include <vector>

namespace th105 {

struct ResourceHandleToken;

// One queued datagram. The payload starts with the transport opcode.
struct NET_PACKET_UDP_BUFFER {
    unsigned char endpoint[16];
    unsigned int timestamp;
    unsigned int timeout_ms; // Zero disables expiry; otherwise compare unsigned packet age.
    unsigned int size;
    unsigned char payload[1024];
};

// UDP code keeps its stack packets on eight-byte boundaries; the handshake
// worker spaces its two packets 0x420 apart.
struct __declspec(align(8)) NetworkUdpPacketStorage {
    NET_PACKET_UDP_BUFFER packet;
};

// The CHandleManager<NET_PACKET_UDP_BUFFER> of the UDP send queue.
class NetworkUdpPacketHandleManager {
public:
    NetworkUdpPacketHandleManager();
    virtual ~NetworkUdpPacketHandleManager();
    NET_PACKET_UDP_BUFFER *acquire(ResourceHandleToken &token);
    NET_PACKET_UDP_BUFFER *lookup(unsigned int packed_token);
    void release(unsigned int packed_token);

    std::deque<NET_PACKET_UDP_BUFFER> packets;
    std::vector<NET_PACKET_UDP_BUFFER *> slots;
    std::vector<unsigned int> generations;
    std::list<unsigned int> free_slots;
    unsigned int last_generation;
    CCriticalSection critical;
};

typedef char NetworkUdpPacketSize[sizeof(NET_PACKET_UDP_BUFFER) == 0x41c ? 1 : -1];
typedef char
    NetworkUdpPacketPayloadOffset[offsetof(NET_PACKET_UDP_BUFFER, payload) == 0x1c ? 1 : -1];
typedef char NetworkUdpPacketPoolSize[sizeof(NetworkUdpPacketHandleManager) == 0x64 ? 1 : -1];
typedef char NetworkUdpPacketPoolSlotsOffset[offsetof(NetworkUdpPacketHandleManager, slots) == 0x18
                                                 ? 1
                                                 : -1];
typedef char NetworkUdpPacketPoolGenerationOffset
    [offsetof(NetworkUdpPacketHandleManager, generations) == 0x28 ? 1 : -1];
typedef char NetworkUdpPacketPoolFreeSlotsOffset
    [offsetof(NetworkUdpPacketHandleManager, free_slots) == 0x38 ? 1 : -1];
typedef char
    NetworkUdpPacketPoolLockOffset[offsetof(NetworkUdpPacketHandleManager, critical) == 0x48 ? 1
                                                                                             : -1];

} // namespace th105
