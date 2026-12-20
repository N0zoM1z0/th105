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

namespace th105 {
extern "C" int __stdcall recvfrom(unsigned int socket, char *buffer, int size,
    int flags, void *sender, int *sender_size);
extern "C" int __stdcall sendto(unsigned int socket, const char *buffer, int size,
    int flags, const void *destination, int destination_size);
extern "C" unsigned short __stdcall ntohs(unsigned short port);
extern "C" unsigned short __stdcall htons(unsigned short port);

#pragma pack(push, 1)
struct NetworkReceiveForwardReply17 {
    unsigned char opcode_00;
    NetworkReceiveAddress16 sender_01;
};
struct NetworkReceiveProbe4 { unsigned int reported_value; };
struct NetworkReceiveReject4 { unsigned int code; };
struct NetworkReceiveRoute24 {
    NetworkReceiveAddress16 first_00;
    NetworkReceiveAddress16 second;
    unsigned int port_20;
};
struct NetworkReceiveEndpointList44 {
    int count_00;
    NetworkReceiveAddress16 endpoints[4];
};
struct NetworkReceiveRequest18 {
    unsigned char key_00[16];
    unsigned int unreviewed_10;
    unsigned short size_14;
    unsigned char unreviewed_16[2];
};
#pragma pack(pop)

static NetworkPeerIndex0C::iterator __stdcall find_receive_peer(
    CNetworkUDP *owner, const NetworkReceiveAddress16 &sender)
{
    std::pair<NetworkPeerIndex0C::iterator, NetworkPeerIndex0C::iterator> range =
        owner->peer_index.equal_range(sender.address_04);
    for (NetworkPeerIndex0C::iterator it = range.first; it != range.second; ++it)
        if ((*it).second->endpoint_00.port_02 == sender.port_02)
            return it;
    return owner->peer_index.end();
}

static NetworkPeerRecord20 &__stdcall request_peer(
    std::vector<NetworkPeerRecord20> &peers, unsigned int slot)
{
    return peers[slot];
}

} // namespace th105

// Leave the checked insertion's iterator/bool return inside the SDK entry.
typedef th105::NetworkPeerIndex0C::_Mybase ReceivePeerTree;
template __declspec(noinline) std::pair<ReceivePeerTree::iterator, bool>
    ReceivePeerTree::insert(const ReceivePeerTree::value_type &);

// The request scans expand checked vector subscripting at the read sites.
template __forceinline th105::NetworkPeerRecord20 &
    std::vector<th105::NetworkPeerRecord20>::operator[](size_t);

namespace th105 {

#pragma pack(push, 1)
struct NetworkRequestAcceptHeader0D {
    unsigned char opcode_00;
    unsigned char slot_01;
    unsigned char unreviewed_02;
    unsigned short word_03;
    unsigned int code;
    unsigned short size_09;
    unsigned char unreviewed_0b[2];
};
struct NetworkRequestRedirect45 {
    unsigned char opcode_00;
    unsigned int count_01;
    NetworkReceiveAddress16 endpoints[4];
};
struct NetworkRequestReject05 {
    unsigned char opcode_00;
    unsigned int code;
};
// Both canonical secondary route implementations return 0x44 bytes on
// success. These views describe the written fields in the packet payload.
union NetworkRequestReply51 {
    struct {
        NetworkRequestAcceptHeader0D header_00;
        unsigned char payload_0d[0x44];
    } accepted;
    NetworkRequestRedirect45 redirect;
    NetworkRequestReject05 rejected;
};
#pragma pack(pop)

// The SDK defines equivalent IsEqualGUID source. Ownership of4152A0
// remains in review despite its canonical byte equality; no authored credit.
static int __stdcall request_key_matches(const void *expected, const void *incoming)
{
    return memcmp(expected, incoming, 16) == 0;
}

typedef std::vector<NetworkPeerRecord20> RequestPeerVector;

#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
struct RequestPeerVectorAccess : RequestPeerVector {
    static __forceinline NetworkPeerRecord20 *first(const RequestPeerVector &peers)
    {
        typedef char Layout[sizeof(RequestPeerVector) == 0x10 &&
            offsetof(RequestPeerVectorAccess, _Myfirst) == 4 ? 1 : -1];
        NetworkPeerRecord20 *RequestPeerVector::*const member = &RequestPeerVectorAccess::_Myfirst;
        return peers.*member;
    }
};
#endif

static __forceinline bool request_slot_is_occupied(const RequestPeerVector &peers, unsigned index)
{
#if _SECURE_SCL && !_HAS_ITERATOR_DEBUGGING
    // The admission loop checks the index before loading the backing pointer.
    _SCL_SECURE_VALIDATE_RANGE(index < peers.size());
    NetworkPeerRecord20 *const first = RequestPeerVectorAccess::first(peers);
    return first[index].slot_10 != -1;
#else
    return peers[index].slot_10 != -1;
#endif
}

static __forceinline const NetworkReceiveAddress16 &request_redirect_endpoint(
    std::vector<NetworkPeerRecord20> &peers, unsigned index)
{
    // The redirect copy checks the index before the checked subscript.
    _SCL_SECURE_VALIDATE_RANGE(index < peers.size());
    return peers[index].endpoint_00;
}

typedef NetworkPeerIndex0C::value_type ReceiveAdmissionValue;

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
    const NetworkReceiveAddress16 *sender, const NetworkReceiveRequest18 *packet)
{
    CNetworkUDP &state = *owner;
    if (!state.running_074 || state.peer_limit == 0)
        return;
    if (!request_key_matches(&state.outbound_protocol, packet->key_00)
        && !request_key_matches(&state.alternate_protocol, packet->key_00))
        return;

    void *reply_data = 0;
    unsigned short reply_size = 0;
    NetworkReceiveLock peer_lock(&state.peer_lock);
    NetworkPeerIndex0C::iterator it = find_receive_peer(owner, *sender);
    NetworkPeerRecord20 *peer = 0;
    ReceiveAdmissionStorage admission;
    NetworkUdpPacketBuffer41C outgoing;
    NetworkRequestReply51 &reply =
        *reinterpret_cast<NetworkRequestReply51 *>(outgoing.payload_1c);
    if (it == state.peer_index.end()) {
        if (state.active_count >= state.peer_limit) {
            unsigned int best = 0xffffffffU;
            unsigned int selected;
            for (unsigned int index = 0; index < state.records.size(); ++index) {
                if (state.records[index].slot_10 != -1
                    && state.records[index].reported_capacity < best
                    && request_peer(state.records, index).reported_capacity > 0) {
                    best = request_peer(state.records, index).reported_capacity;
                    selected = index;
                }
            }
            if (best == 0xffffffffU)
                return;
            reply.redirect.opcode_00 = 8;
            unsigned int count = 0;
            unsigned int offset = 0;
            NetworkReceiveAddress16 *next = reply.redirect.endpoints;
            for (; offset < state.records.size() && offset < 4; ++offset) {
                unsigned int index = (selected + offset) % state.records.size();
                if (state.records[index].slot_10 != -1
                    && state.records[index].reported_capacity > 0) {
                    const NetworkReceiveAddress16 &address =
                        request_redirect_endpoint(state.records, index);
                    ++count;
                    *next++ = address;
                }
            }
            reply.redirect.count_01 = count;
            sendto(state.socket, reinterpret_cast<const char *>(&reply), 69, 0, sender, 16);
            return;
        }
        for (unsigned int slot = 0; slot < state.records.size(); ++slot) {
            if (request_slot_is_occupied(state.records, slot))
                continue;
            NetworkReceiveLock callback_lock(&state.callback_lock);
            if (state.callback) {
                int response_code;
                const int payload_size = packet->size_14;
                int result = state.callback->route_payload(slot, &response_code,
                    reinterpret_cast<const unsigned char *>(packet + 1), payload_size,
                    &reply_data, &reply_size);
                if (result == 0) {
                    request_peer(state.records, slot).endpoint_00 = *sender;
                    request_peer(state.records, slot).slot_10 = slot;
                    request_peer(state.records, slot).missed_probes = 0;
                    request_peer(state.records, slot).admission_code = response_code;
                    // The target consumes .first from the native tree
                    // insertion result (iterator plus success byte).
                    ReceiveAdmissionValue *const value = new (admission.value_words)
                        ReceiveAdmissionValue(sender->address_04, &request_peer(state.records, slot));
                    it = state.peer_index.insert(*value);
                    value->~ReceiveAdmissionValue();
                    peer = &request_peer(state.records, slot);
                    ++state.active_count;
                    break;
                }
                if (result == 9) {
                    reply.rejected.opcode_00 = 7;
                    reply.rejected.code = response_code;
                    sendto(state.socket, reinterpret_cast<const char *>(&reply), 5, 0, sender, 16);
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
    reply.accepted.header_00.opcode_00 = 6;
    admission.packet_size = reply_size + sizeof(NetworkRequestAcceptHeader0D);
    reply.accepted.header_00.slot_01 = static_cast<unsigned char>((*it).second->slot_10);
    reply.accepted.header_00.word_03 = state.word_024;
    reply.accepted.header_00.code = (*it).second->admission_code;
    reply.accepted.header_00.size_09 = reply_size;
    if (reply_data != 0)
        memcpy(reply.accepted.payload_0d, reply_data, reply_size);
    sendto(state.socket, reinterpret_cast<const char *>(&reply),
           admission.packet_size, 0, &peer->endpoint_00, 16);
}

typedef char RequestHeaderSize[sizeof(NetworkReceiveRequest18) == 24 ? 1 : -1];
typedef char RequestAcceptSize[sizeof(NetworkRequestAcceptHeader0D) == 13 ? 1 : -1];
typedef char RequestRedirectSize[sizeof(NetworkRequestRedirect45) == 69 ? 1 : -1];
typedef char RequestReplySize[sizeof(NetworkRequestReply51) == 81 ? 1 : -1];

void __stdcall receive_rejection(CNetworkUDP *owner,
                                 const NetworkReceiveReject4 *packet)
{
    NetworkReceiveLock lock(&owner->callback_lock);
    if (owner->callback)
        owner->callback->on_rejected(packet->code);
    owner->connection_state = 9;
}

// LTCG keeps the owner in EDI and pushes the packet, which the callee loads
// into EBX at entry because it is an ordinary pointer parameter.
void __stdcall receive_endpoint_list(CNetworkUDP *owner,
    const NetworkReceiveEndpointList44 *packet)
{
    NetworkReceiveLock lock(&owner->endpoint_lock);
    int count = packet->count_00 > 4 ? 4 : packet->count_00;
    for (int index = 0; index < count; ++index) {
        if (owner->published_endpoint.address_04 == packet->endpoints[index].address_04
            && owner->published_endpoint.port_02 == packet->endpoints[index].port_02)
            return;
    }
    owner->previous_endpoint = owner->published_endpoint;
    owner->published_endpoint = packet->endpoints[0];
    owner->endpoint_index = 0xffffffffU;
    // Native 415D06 uses the iterator-range erase, including iterator checks.
    owner->endpoints_14c.erase(owner->endpoints_14c.begin(), owner->endpoints_14c.end());
    for (int index = 0; index < count; ++index)
        owner->endpoints_14c.push_back(packet->endpoints[index]);
    owner->connection_state = 2;
}

void CNetworkUDP::receive_loop()
{
    NetworkUdpPacketBuffer41C incoming;
    unsigned char (&packet)[1024] = incoming.payload_1c;
    memset(packet, 0, sizeof(packet));
    NetworkReceiveAddress16 sender;
    int sender_size = 16;
    NetworkUdpPacketBuffer41C outgoing;
    unsigned char (&reply)[1024] = outgoing.payload_1c;
    while (running_074) {
        int received = recvfrom(socket, reinterpret_cast<char *>(packet),
                                sizeof(packet), 0, &sender, &sender_size);
        if (static_cast<unsigned int>(received) > 1023)
            continue;
        const unsigned int opcode = packet[0];
        const int size = received - 1;
        const unsigned char *payload = packet + 1;
        switch (opcode) {
        case 4:
            if (size == 4) {
                const NetworkReceiveProbe4 *probe = reinterpret_cast<const NetworkReceiveProbe4 *>(payload);
                EnterCriticalSection(&peer_lock.critical_section_04);
                NetworkPeerIndex0C::iterator it = find_receive_peer(this, sender);
                if (it != peer_index.end()) {
                    it->second->reported_capacity = probe->reported_value;
                    it->second->missed_probes = 0;
                    LeaveCriticalSection(&peer_lock.critical_section_04);
                } else {
                    LeaveCriticalSection(&peer_lock.critical_section_04);
                    NetworkReceiveLock endpoint_scope(endpoint_lock);
                    if (primary_endpoint.address_04 == sender.address_04
                        && primary_endpoint.port_02 == sender.port_02) {
                        primary_reported_capacity = probe->reported_value;
                        primary_missed_probes = 0;
                    }
                }
            }
            break;
        case 1:
            if (size == 36) {
                const NetworkReceiveRoute24 *route =
                    reinterpret_cast<const NetworkReceiveRoute24 *>(payload);
                if (route->second.address_04 == route->first_00.address_04
                    && route->second.port_02 == route->first_00.port_02) {
                    reply[0] = 3;
                    sendto(socket, reinterpret_cast<const char *>(reply), 1, 0, &sender, 16);
                } else {
                    NetworkReceiveForwardReply17 &forward =
                        *reinterpret_cast<NetworkReceiveForwardReply17 *>(reply);
                    forward.opcode_00 = 2;
                    forward.sender_01 = sender;
                    const unsigned port = route->port_20;
                    if (static_cast<unsigned short>(port) < 1024) {
                        forward.sender_01.port_02 = htons(static_cast<unsigned short>(
                            ntohs(sender.port_02) + route->port_20));
                    } else {
                        forward.sender_01.port_02 = htons(static_cast<unsigned short>(port));
                    }
                    sendto(socket, reinterpret_cast<const char *>(reply), 21, 0,
                           &route->second, 16);
                }
            }
            break;
        case 2:
            if (size == 20) {
                reply[0] = 3;
                sendto(socket, reinterpret_cast<const char *>(reply), 1, 0, payload, 16);
            }
            break;
        case 3:
            EnterCriticalSection(&endpoint_lock.critical_section_04);
            published_endpoint = sender;
            if (connection_state == 2)
                connection_state = 3;
            LeaveCriticalSection(&endpoint_lock.critical_section_04);
            break;
        case 5: {
            const NetworkReceiveRequest18 *request = reinterpret_cast<const NetworkReceiveRequest18 *>(payload);
            if (size == request->size_14 + 24)
                network_udp_receive_request(this, &sender, request);
            break;
        }
        case 6: {
            const NetworkAcceptPacketHeader0C *accepted =
                reinterpret_cast<const NetworkAcceptPacketHeader0C *>(payload);
            if (size == accepted->payload_size + 12)
                network_udp_accept(this, &sender, accepted);
            break;
        }
        case 7:
            if (size == 4 && connection_state == 3)
                receive_rejection(this, reinterpret_cast<const NetworkReceiveReject4 *>(payload));
            break;
        case 8:
            if (size == 68) {
                receive_endpoint_list(this, reinterpret_cast<const NetworkReceiveEndpointList44 *>(payload));
            }
            break;
        case 11: {
            {
                NetworkReceiveLock peer_scope(&peer_lock);
                NetworkPeerIndex0C::iterator it = find_receive_peer(this, sender);
                if (it != peer_index.end()) {
                    remove_peer(it->second->slot_10);
                    break;
                }
            }
            NetworkReceiveLock endpoint_scope(&endpoint_lock);
            if (primary_endpoint.address_04 == sender.address_04
                && primary_endpoint.port_02 == sender.port_02)
                start_connection(0, 0, 0, 0xffff);
            break;
        }
        case 13:
            EnterCriticalSection(&endpoint_lock.critical_section_04);
            if (primary_endpoint.address_04 != sender.address_04
                || primary_endpoint.port_02 != sender.port_02) {
                LeaveCriticalSection(&endpoint_lock.critical_section_04);
                break;
            }
            primary_missed_probes = 0;
            LeaveCriticalSection(&endpoint_lock.critical_section_04);
            {
                NetworkReceiveLock callback_scope(&callback_lock);
                if (callback)
                    callback->on_primary_data(payload,
                        static_cast<int>((packet + received) - payload));
            }
            break;
        case 14: {
            EnterCriticalSection(&peer_lock.critical_section_04);
            NetworkPeerIndex0C::iterator it = find_receive_peer(this, sender);
            if (it == peer_index.end()) {
                LeaveCriticalSection(&peer_lock.critical_section_04);
                break;
            }
            it->second->missed_probes = 0;
            unsigned int slot = it->second->slot_10;
            LeaveCriticalSection(&peer_lock.critical_section_04);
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

typedef char ReceiveForwardReplySize[sizeof(NetworkReceiveForwardReply17) == 17 ? 1 : -1];
typedef char ReceiveForwardReplySenderOffset[offsetof(NetworkReceiveForwardReply17, sender_01) == 1 ? 1 : -1];
typedef char ReceivePeerSize[sizeof(NetworkPeerRecord20) == 32 ? 1 : -1];
typedef char ReceiveRouteSize[sizeof(NetworkReceiveRoute24) == 36 ? 1 : -1];
typedef char ReceiveListSize[sizeof(NetworkReceiveEndpointList44) == 68 ? 1 : -1];
typedef char ReceiveMapSize[sizeof(NetworkPeerIndex0C) == 12 ? 1 : -1];
} // namespace th105
