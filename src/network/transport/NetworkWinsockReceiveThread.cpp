#include "network/NetworkProtocol.hpp"
#include "network/transport/NetworkReceiveAddress.hpp"
#include "network/transport/NetworkReceiveLock.hpp"
#include "network/transport/NetworkUdpPacketPool.hpp"
#include "network/transport/NetworkWinsockAccept.hpp"
#include "network/transport/NetworkWinsockOwner.hpp"
#include <map>
#include <vector>
#include <string.h>
#include <new>
#include <stdlib.h>
#include <stddef.h>
#include "platform/Win32Constants.hpp"

namespace th105 {
extern "C" int __stdcall recvfrom(unsigned int socket, char *buffer, int size,
    int flags, void *sender, int *sender_size);
extern "C" int __stdcall sendto(unsigned int socket, const char *buffer, int size,
    int flags, const void *destination, int destination_size);
extern "C" unsigned short __stdcall ntohs(unsigned short port);
extern "C" unsigned short __stdcall htons(unsigned short port);

#pragma pack(push, 1)
struct NetworkReceiveForwardReply {
    unsigned char opcode;
    NetworkSocketAddress sender;
};
struct NetworkReceiveProbe { unsigned int reported_value; };
struct NetworkReceiveReject { unsigned int code; };
struct NetworkReceiveRoute {
    NetworkSocketAddress claimed_endpoint;
    NetworkSocketAddress second;
    unsigned int port;
};
// Opcode, the sender address and four unwritten bytes.
enum { RouteForwardPacketSize = 21 };
struct NetworkReceiveEndpointList {
    int count;
    NetworkSocketAddress endpoints[4];
};
struct NetworkReceiveRequest {
    unsigned char key[16];
    unsigned int port_and_limit;
    unsigned short payload_size;
    unsigned char unused_tail[2];
};
#pragma pack(pop)

static NetworkPeerIndex::iterator __stdcall find_receive_peer(
    CNetworkUDP *owner, const NetworkSocketAddress &sender)
{
    std::pair<NetworkPeerIndex::iterator, NetworkPeerIndex::iterator> range =
        owner->peer_index.equal_range(sender.address);
    for (NetworkPeerIndex::iterator it = range.first; it != range.second; ++it)
        if ((*it).second->endpoint.port == sender.port)
            return it;
    return owner->peer_index.end();
}

static NetworkPeerRecord &__stdcall request_peer(
    std::vector<NetworkPeerRecord> &peers, unsigned int slot)
{
    return peers[slot];
}

} // namespace th105

// Leave the checked insertion's iterator/bool return inside the SDK entry.
typedef th105::NetworkPeerIndex::_Mybase ReceivePeerTree;
template __declspec(noinline) std::pair<ReceivePeerTree::iterator, bool>
    ReceivePeerTree::insert(const ReceivePeerTree::value_type &);

// The request scans expand checked vector subscripting at the read sites.
template __forceinline th105::NetworkPeerRecord &
    std::vector<th105::NetworkPeerRecord>::operator[](size_t);

namespace th105 {

#pragma pack(push, 1)
struct NetworkRequestAcceptHeader {
    unsigned char opcode;
    unsigned char slot;
    unsigned char unused_byte;
    unsigned short local_port;
    unsigned int code;
    unsigned short payload_size;
    unsigned char unused_tail[2];
};
struct NetworkRequestRedirect {
    unsigned char opcode;
    unsigned int count;
    NetworkSocketAddress endpoints[4];
};
struct NetworkRequestReject {
    unsigned char opcode;
    unsigned int code;
};
// Both canonical secondary route implementations return 0x44 bytes on
// success. These views describe the written fields in the packet payload.
union NetworkRequestReply {
    struct {
        NetworkRequestAcceptHeader header;
        unsigned char payload[0x44];
    } accepted;
    NetworkRequestRedirect redirect;
    NetworkRequestReject rejected;
};
#pragma pack(pop)

// The SDK defines equivalent IsEqualGUID source. Ownership of4152A0
// remains in review despite its canonical byte equality; no authored credit.
static int __stdcall request_key_matches(const void *expected, const void *incoming)
{
    return memcmp(expected, incoming, 16) == 0;
}

typedef std::vector<NetworkPeerRecord> RequestPeerVector;

#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
struct RequestPeerVectorAccess : RequestPeerVector {
    static __forceinline NetworkPeerRecord *first(const RequestPeerVector &peers)
    {
        typedef char Layout[sizeof(RequestPeerVector) == 0x10 &&
            offsetof(RequestPeerVectorAccess, _Myfirst) == 4 ? 1 : -1];
        NetworkPeerRecord *RequestPeerVector::*const member = &RequestPeerVectorAccess::_Myfirst;
        return peers.*member;
    }
};
#endif

static __forceinline bool request_slot_is_occupied(const RequestPeerVector &peers, unsigned index)
{
#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
    // The admission loop checks the index before loading the backing pointer.
    _SCL_SECURE_VALIDATE_RANGE(index < peers.size());
    NetworkPeerRecord *const first = RequestPeerVectorAccess::first(peers);
    return first[index].slot != -1;
#else
    return peers[index].slot != -1;
#endif
}

static __forceinline const NetworkSocketAddress &request_redirect_endpoint(
    std::vector<NetworkPeerRecord> &peers, unsigned index)
{
    // The redirect copy checks the index before the checked subscript.
    _SCL_SECURE_VALIDATE_RANGE(index < peers.size());
    return peers[index].endpoint;
}

typedef NetworkPeerIndex::value_type ReceiveAdmissionValue;

// The insertion value is no longer live when the reply length is computed.
union ReceiveAdmissionStorage {
    unsigned int value_words[sizeof(ReceiveAdmissionValue) / sizeof(unsigned int)];
    int packet_size;
};

typedef char ReceiveAdmissionValueSize[sizeof(ReceiveAdmissionValue) == 8 ? 1 : -1];

// The private LTCG entry passes sender in ECX and packet in EDX, and
// pops the owner argument. The owner-first declaration keeps the native GS
// parameter-copy order without prescribing the private register convention.
void __stdcall network_udp_receive_request(CNetworkUDP *owner,
    const NetworkSocketAddress *sender, const NetworkReceiveRequest *packet)
{
    CNetworkUDP &state = *owner;
    if (!state.running || state.peer_limit == 0)
        return;
    if (!request_key_matches(&state.outbound_protocol, packet->key)
        && !request_key_matches(&state.alternate_protocol, packet->key))
        return;

    void *reply_data = 0;
    unsigned short reply_size = 0;
    NetworkReceiveLock peer_lock(&state.peer_lock);
    NetworkPeerIndex::iterator it = find_receive_peer(owner, *sender);
    NetworkPeerRecord *peer = 0;
    ReceiveAdmissionStorage admission;
    NET_PACKET_UDP_BUFFER outgoing;
    NetworkRequestReply &reply =
        *reinterpret_cast<NetworkRequestReply *>(outgoing.payload);
    if (it == state.peer_index.end()) {
        if (state.active_count >= state.peer_limit) {
            unsigned int best = 0xffffffffU;
            unsigned int selected;
            for (unsigned int index = 0; index < state.records.size(); ++index) {
                if (state.records[index].slot != -1
                    && state.records[index].reported_capacity < best
                    && request_peer(state.records, index).reported_capacity > 0) {
                    best = request_peer(state.records, index).reported_capacity;
                    selected = index;
                }
            }
            if (best == 0xffffffffU)
                return;
            reply.redirect.opcode = TransportJoinRedirect;
            unsigned int count = 0;
            unsigned int offset = 0;
            NetworkSocketAddress *next = reply.redirect.endpoints;
            for (; offset < state.records.size() && offset < 4; ++offset) {
                unsigned int index = (selected + offset) % state.records.size();
                if (state.records[index].slot != -1
                    && state.records[index].reported_capacity > 0) {
                    const NetworkSocketAddress &address =
                        request_redirect_endpoint(state.records, index);
                    ++count;
                    *next++ = address;
                }
            }
            reply.redirect.count = count;
            sendto(state.socket, reinterpret_cast<const char *>(&reply), sizeof(NetworkRequestRedirect), 0, sender, sizeof(NetworkSocketAddress));
            return;
        }
        for (unsigned int slot = 0; slot < state.records.size(); ++slot) {
            if (request_slot_is_occupied(state.records, slot))
                continue;
            NetworkReceiveLock callback_lock(&state.callback_lock);
            if (state.callback) {
                int response_code;
                const int payload_size = packet->payload_size;
                int result = state.callback->route_payload(slot, &response_code,
                    reinterpret_cast<const unsigned char *>(packet + 1), payload_size,
                    &reply_data, &reply_size);
                if (result == RoutePayloadAccepted) {
                    request_peer(state.records, slot).endpoint = *sender;
                    request_peer(state.records, slot).slot = slot;
                    request_peer(state.records, slot).missed_probes = 0;
                    request_peer(state.records, slot).admission_code = response_code;
                    // The target consumes .first from the native tree
                    // insertion result (iterator plus success byte).
                    ReceiveAdmissionValue *const value = new (admission.value_words)
                        ReceiveAdmissionValue(sender->address, &request_peer(state.records, slot));
                    it = state.peer_index.insert(*value);
                    value->~ReceiveAdmissionValue();
                    peer = &request_peer(state.records, slot);
                    ++state.active_count;
                    break;
                }
                if (result == RoutePayloadRejected) {
                    reply.rejected.opcode = TransportJoinReject;
                    reply.rejected.code = response_code;
                    sendto(state.socket, reinterpret_cast<const char *>(&reply), sizeof(NetworkRequestReject), 0, sender, sizeof(NetworkSocketAddress));
                    return;
                }
            }
        }
    } else {
        // The request inlines the checked iterator dereference; the receive
        // loop's operator-> calls stay out of line.
        peer = (*it).second;
    }
    if (peer == 0)
        return;
    reply.accepted.header.opcode = TransportJoinAccept;
    admission.packet_size = reply_size + sizeof(NetworkRequestAcceptHeader);
    reply.accepted.header.slot = static_cast<unsigned char>((*it).second->slot);
    reply.accepted.header.local_port = state.local_port;
    reply.accepted.header.code = (*it).second->admission_code;
    reply.accepted.header.payload_size = reply_size;
    if (reply_data != 0)
        memcpy(reply.accepted.payload, reply_data, reply_size);
    sendto(state.socket, reinterpret_cast<const char *>(&reply),
           admission.packet_size, 0, &peer->endpoint, sizeof(NetworkSocketAddress));
}

typedef char RequestHeaderSize[sizeof(NetworkReceiveRequest) == 24 ? 1 : -1];
typedef char RequestAcceptSize[sizeof(NetworkRequestAcceptHeader) == 13 ? 1 : -1];
typedef char RequestRedirectSize[sizeof(NetworkRequestRedirect) == 69 ? 1 : -1];
typedef char RequestReplySize[sizeof(NetworkRequestReply) == 81 ? 1 : -1];

void __stdcall receive_rejection(CNetworkUDP *owner,
                                 const NetworkReceiveReject *packet)
{
    NetworkReceiveLock lock(&owner->callback_lock);
    if (owner->callback)
        owner->callback->on_rejected(packet->code);
    owner->connection_state = TransportRejected;
}

// LTCG keeps the owner in EDI and pushes the packet, which the callee loads
// into EBX at entry because it is an ordinary pointer parameter.
void __stdcall receive_endpoint_list(CNetworkUDP *owner,
    const NetworkReceiveEndpointList *packet)
{
    NetworkReceiveLock lock(&owner->endpoint_lock);
    int count = packet->count > 4 ? 4 : packet->count;
    for (int index = 0; index < count; ++index) {
        if (owner->published_endpoint.address == packet->endpoints[index].address
            && owner->published_endpoint.port == packet->endpoints[index].port)
            return;
    }
    owner->previous_endpoint = owner->published_endpoint;
    owner->published_endpoint = packet->endpoints[0];
    owner->endpoint_index = 0xffffffffU;
    // Native 415D06 uses the iterator-range erase, including iterator checks.
    owner->endpoints.erase(owner->endpoints.begin(), owner->endpoints.end());
    for (int index = 0; index < count; ++index)
        owner->endpoints.push_back(packet->endpoints[index]);
    owner->connection_state = TransportContacting;
}

void CNetworkUDP::receive_loop()
{
    NET_PACKET_UDP_BUFFER incoming;
    unsigned char (&packet)[1024] = incoming.payload;
    memset(packet, 0, sizeof(packet));
    NetworkSocketAddress sender;
    int sender_size = 16;
    NET_PACKET_UDP_BUFFER outgoing;
    unsigned char (&reply)[1024] = outgoing.payload;
    while (running) {
        int received = recvfrom(socket, reinterpret_cast<char *>(packet),
                                sizeof(packet), 0, &sender, &sender_size);
        if (static_cast<unsigned int>(received) > 1023)
            continue;
        const unsigned int opcode = packet[0];
        const int size = received - 1;
        const unsigned char *payload = packet + 1;
        switch (opcode) {
        case TransportCapacityReport:
            if (size == 4) {
                const NetworkReceiveProbe *probe = reinterpret_cast<const NetworkReceiveProbe *>(payload);
                EnterCriticalSection(&peer_lock.native);
                NetworkPeerIndex::iterator it = find_receive_peer(this, sender);
                if (it != peer_index.end()) {
                    it->second->reported_capacity = probe->reported_value;
                    it->second->missed_probes = 0;
                    LeaveCriticalSection(&peer_lock.native);
                } else {
                    LeaveCriticalSection(&peer_lock.native);
                    NetworkReceiveLock endpoint_scope(endpoint_lock);
                    if (primary_endpoint.address == sender.address
                        && primary_endpoint.port == sender.port) {
                        primary_reported_capacity = probe->reported_value;
                        primary_missed_probes = 0;
                    }
                }
            }
            break;
        case TransportRouteProbe:
            if (size == sizeof(NetworkReceiveRoute)) {
                const NetworkReceiveRoute *route =
                    reinterpret_cast<const NetworkReceiveRoute *>(payload);
                if (route->second.address == route->claimed_endpoint.address
                    && route->second.port == route->claimed_endpoint.port) {
                    reply[0] = TransportRouteReply;
                    sendto(socket, reinterpret_cast<const char *>(reply), sizeof(reply[0]), 0, &sender, sizeof(NetworkSocketAddress));
                } else {
                    NetworkReceiveForwardReply &forward =
                        *reinterpret_cast<NetworkReceiveForwardReply *>(reply);
                    forward.opcode = TransportRouteForward;
                    forward.sender = sender;
                    const unsigned port = route->port;
                    if (static_cast<unsigned short>(port) < 1024) {
                        forward.sender.port = htons(static_cast<unsigned short>(
                            ntohs(sender.port) + route->port));
                    } else {
                        forward.sender.port = htons(static_cast<unsigned short>(port));
                    }
                    sendto(socket, reinterpret_cast<const char *>(reply), RouteForwardPacketSize, 0,
                           &route->second, sizeof(NetworkSocketAddress));
                }
            }
            break;
        case TransportRouteForward:
            if (size == RouteForwardPacketSize - 1) {
                reply[0] = TransportRouteReply;
                sendto(socket, reinterpret_cast<const char *>(reply), sizeof(reply[0]), 0, payload, sizeof(NetworkSocketAddress));
            }
            break;
        case TransportRouteReply:
            EnterCriticalSection(&endpoint_lock.native);
            published_endpoint = sender;
            if (connection_state == TransportContacting)
                connection_state = TransportJoinPending;
            LeaveCriticalSection(&endpoint_lock.native);
            break;
        case TransportJoinRequest: {
            const NetworkReceiveRequest *request = reinterpret_cast<const NetworkReceiveRequest *>(payload);
            if (size == request->payload_size + 24)
                network_udp_receive_request(this, &sender, request);
            break;
        }
        case TransportJoinAccept: {
            const NetworkAcceptPacketHeader *accepted =
                reinterpret_cast<const NetworkAcceptPacketHeader *>(payload);
            if (size == accepted->payload_size + 12)
                network_udp_accept(this, &sender, accepted);
            break;
        }
        case TransportJoinReject:
            if (size == 4 && connection_state == TransportJoinPending)
                receive_rejection(this, reinterpret_cast<const NetworkReceiveReject *>(payload));
            break;
        case TransportJoinRedirect:
            if (size == 68) {
                receive_endpoint_list(this, reinterpret_cast<const NetworkReceiveEndpointList *>(payload));
            }
            break;
        case TransportDisconnect: {
            {
                NetworkReceiveLock peer_scope(&peer_lock);
                NetworkPeerIndex::iterator it = find_receive_peer(this, sender);
                if (it != peer_index.end()) {
                    remove_peer(it->second->slot);
                    break;
                }
            }
            NetworkReceiveLock endpoint_scope(&endpoint_lock);
            if (primary_endpoint.address == sender.address
                && primary_endpoint.port == sender.port)
                start_connection(0, 0, 0, 0xffff);
            break;
        }
        case TransportHostData:
            EnterCriticalSection(&endpoint_lock.native);
            if (primary_endpoint.address != sender.address
                || primary_endpoint.port != sender.port) {
                LeaveCriticalSection(&endpoint_lock.native);
                break;
            }
            primary_missed_probes = 0;
            LeaveCriticalSection(&endpoint_lock.native);
            {
                NetworkReceiveLock callback_scope(&callback_lock);
                if (callback)
                    callback->on_primary_data(payload,
                        static_cast<int>((packet + received) - payload));
            }
            break;
        case TransportPeerData: {
            EnterCriticalSection(&peer_lock.native);
            NetworkPeerIndex::iterator it = find_receive_peer(this, sender);
            if (it == peer_index.end()) {
                LeaveCriticalSection(&peer_lock.native);
                break;
            }
            it->second->missed_probes = 0;
            unsigned int slot = it->second->slot;
            LeaveCriticalSection(&peer_lock.native);
            NetworkReceiveLock callback_scope(&callback_lock);
            if (callback)
                callback->on_peer_data(slot, payload,
                    static_cast<int>((packet + received) - payload));
            break;
        }
        }
    }
}

extern "C" unsigned long __stdcall network_winsock_receive_thread(void *owner)
{
    static_cast<CNetworkUDP *>(owner)->receive_loop();
    return 0;
}

typedef char ReceiveForwardReplySize[sizeof(NetworkReceiveForwardReply) == 17 ? 1 : -1];
typedef char ReceiveForwardReplySenderOffset[offsetof(NetworkReceiveForwardReply, sender) == 1 ? 1 : -1];
typedef char ReceivePeerSize[sizeof(NetworkPeerRecord) == 32 ? 1 : -1];
typedef char ReceiveRouteSize[sizeof(NetworkReceiveRoute) == 36 ? 1 : -1];
typedef char ReceiveListSize[sizeof(NetworkReceiveEndpointList) == 68 ? 1 : -1];
typedef char ReceiveMapSize[sizeof(NetworkPeerIndex) == 12 ? 1 : -1];
} // namespace th105
