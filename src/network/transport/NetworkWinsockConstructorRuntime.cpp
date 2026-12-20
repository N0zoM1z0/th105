#include "NetworkWinsockOwner.hpp"

#include <new>
#include <stddef.h>
#include <stdlib.h>

namespace th105 {

CNetworkWinsock::~CNetworkWinsock()
{
}

CNetworkUDP::CNetworkUDP()
{
    callback = 0;
    request_data = 0;
    request_size = 0;
}

CNetworkUDP::~CNetworkUDP()
{
    if (request_data != 0) {
        delete[] request_data;
        request_data = 0;
    }
}

typedef char CNetworkWinsockSize[
    sizeof(CNetworkWinsock) == 0x5c ? 1 : -1];
typedef char NetworkPeerIndex0C_size[
    sizeof(NetworkPeerIndex0C) == 0x0c ? 1 : -1];
typedef char NetworkPendingTreeSize[sizeof(NetworkPendingTree0C)==0x0c?1:-1];
typedef char CNetworkUDP_size[
    sizeof(CNetworkUDP) == 0x200 ? 1 : -1];
typedef char CNetworkUDP_heap_offset[
    offsetof(CNetworkUDP, request_data) == 0x78 ? 1 : -1];
typedef char CNetworkUDP_records_offset[
    offsetof(CNetworkUDP, records) == 0x108 ? 1 : -1];
typedef char CNetworkUDP_endpoint_offset[
    offsetof(CNetworkUDP, endpoints_14c) == 0x14c ? 1 : -1];
typedef char CNetworkUDP_pending_tokens_offset[
    offsetof(CNetworkUDP, pending_tokens) == 0x168 ? 1 : -1];
typedef char CNetworkUDP_event_offset[
    offsetof(CNetworkUDP, send_ready_event) == 0x1e0 ? 1 : -1];
typedef char CNetworkUDP_final_critical_offset[
    offsetof(CNetworkUDP, send_queue_lock) == 0x1e4 ? 1 : -1];

} // namespace th105

// Real member definitions share this owner CIL context.
#include "NetworkUdpPacketPool.cpp"
