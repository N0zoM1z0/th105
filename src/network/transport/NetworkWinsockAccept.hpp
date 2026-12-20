#pragma once

#include "NetworkReceiveAddress.hpp"
#include <stddef.h>

namespace th105 {

class CNetworkUDP;

#pragma pack(push, 1)
struct NetworkAcceptPacketHeader0C {
    unsigned int unreviewed_00;
    unsigned int code;
    unsigned short payload_size;
    unsigned short unreviewed_0a;
};
#pragma pack(pop)

typedef char NetworkAcceptPacketLayout[
    sizeof(NetworkAcceptPacketHeader0C) == 12 &&
    offsetof(NetworkAcceptPacketHeader0C, code) == 4 &&
    offsetof(NetworkAcceptPacketHeader0C, payload_size) == 8 ? 1 : -1];

void __stdcall network_udp_accept(CNetworkUDP *owner,
    const NetworkReceiveAddress16 *sender, const NetworkAcceptPacketHeader0C *packet);

} // namespace th105
