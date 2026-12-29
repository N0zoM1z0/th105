#pragma once

#include "NetworkReceiveAddress.hpp"
#include <stddef.h>

namespace th105 {

class CNetworkUDP;

#pragma pack(push, 1)
struct NetworkAcceptPacketHeader {
    unsigned int slot_and_port;
    unsigned int code;
    unsigned short payload_size;
    unsigned short unused_tail;
};
#pragma pack(pop)

typedef char
    NetworkAcceptPacketLayout[sizeof(NetworkAcceptPacketHeader) == 12 &&
                                      offsetof(NetworkAcceptPacketHeader, code) == 4 &&
                                      offsetof(NetworkAcceptPacketHeader, payload_size) == 8
                                  ? 1
                                  : -1];

class CNetworkUDP;
struct NetworkSocketAddress;

void __stdcall network_udp_accept(CNetworkUDP *owner, const NetworkSocketAddress *sender,
                                  const NetworkAcceptPacketHeader *packet);
} // namespace th105
