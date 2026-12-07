#include "network/NetworkReceiveAddress.hpp"
#include "network/NetworkReceiveLock.hpp"
#include "network/NetworkUdpPacketPool.hpp"
#include "network/NetworkWinsockPeerRemoval.hpp"
#include "network/NetworkWinsockReceiveView.hpp"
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
extern "C" unsigned long __stdcall htonl(unsigned long address);
extern "C" unsigned int __stdcall socket(int family, int type, int protocol);
extern "C" int __stdcall bind(unsigned int socket, const void *address, int size);
extern "C" int __stdcall closesocket(unsigned int socket);
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle, unsigned long milliseconds);

#pragma pack(push, 1)
struct NetworkReceiveForwardReply17 {
    unsigned char opcode_00;
    NetworkReceiveAddress16 sender_01;
};
struct NetworkReceiveProbe4 { unsigned int reported_value_00; };
struct NetworkReceiveReject4 { unsigned int code_00; };
struct NetworkReceiveRoute24 {
    NetworkReceiveAddress16 first_00;
    NetworkReceiveAddress16 second_10;
    unsigned int port_20;
};
struct NetworkReceiveEndpointList44 {
    int count_00;
    NetworkReceiveAddress16 endpoints_04[4];
};
struct NetworkReceiveRequest18 {
    unsigned char key_00[16];
    unsigned int unreviewed_10;
    unsigned short size_14;
    unsigned char unreviewed_16[2];
};
struct NetworkReceiveAccept0C {
    unsigned char unreviewed_00[8];
    unsigned short size_08;
    unsigned char unreviewed_0a[2];
};
#pragma pack(pop)

#pragma pack(push, 1)
struct NetworkConnectionProbe25 {
    unsigned char opcode_00;
    NetworkReceiveAddress16 first_01;
    NetworkReceiveAddress16 second_11;
    unsigned short port_21;
    unsigned char unreviewed_23[2];
};
struct NetworkConnectionRequestHeader19 {
    unsigned char opcode_00;
    unsigned char key_01[16];
    unsigned short word_11;
    unsigned char peer_limit_13;
    unsigned char unreviewed_14;
    unsigned short size_15;
    unsigned char unreviewed_17[2];
};
#pragma pack(pop)

extern "C" unsigned long __stdcall network_winsock_connection_thread(void *parameter)
{
    struct ConnectionAttempt {
        int request_count;
        NetworkReceiveAddress16 local;
    } attempt;
    NetworkConnectionHandoff10 *handoff =
        static_cast<NetworkConnectionHandoff10 *>(parameter);
    NetworkWinsockReceiveView *owner = handoff->owner_00;
    void *pacing_handle = owner->connection_worker_13c.handle_00;
    NetworkUdpPacketBuffer41C probe_storage;
    NetworkConnectionProbe25 &probe =
        *reinterpret_cast<NetworkConnectionProbe25 *>(probe_storage.payload_1c);
    probe.opcode_00 = 1;
    NetworkUdpPacketBuffer41C request_storage;
    NetworkConnectionRequestHeader19 &request =
        *reinterpret_cast<NetworkConnectionRequestHeader19 *>(request_storage.payload_1c);
    request.opcode_00 = 5;
    memcpy(request.key_01, owner->key_004, 16);
    request.word_11 = owner->word_024;
    request.peer_limit_13 = static_cast<unsigned char>(owner->peer_limit_11c);
    unsigned short payload_size = handoff->size_04;
    request.size_15 = payload_size;
    if (payload_size) {
        memcpy(request_storage.payload_1c + sizeof(request), handoff->data_08, payload_size);
        payload_size = request.size_15;
    }
    unsigned int request_size = payload_size + 25;
    int probe_count = 0;
    handoff->copied_0c = 1;
    attempt.request_count = 0;

    attempt.local = NetworkReceiveAddress16();
    attempt.local.family_00 = 2;
    attempt.local.address_04 = htonl(0);
    attempt.local.port_02 = htons(static_cast<unsigned short>(timeGetTime()) % 1000 + 11000);
    unsigned int auxiliary = socket(2, 2, 0);
    bool auxiliary_bound = false;
    if (auxiliary != 0xffffffffU) {
        if (bind(auxiliary, &attempt.local, 16) >= 0)
            auxiliary_bound = true;
        else
            closesocket(auxiliary);
    }

    owner->marker_148 = 0;
    NetworkReceiveAddress16 &published = owner->published_endpoint_03c;
    bool running = true;
    if (owner->endpoints_14c.size() != 0) {
        published = owner->endpoints_14c[0];
        do {
            EnterCriticalSection(&owner->endpoint_lock_0e0.critical_section_04);
            if (owner->state_144 == 2) {
                probe.second_11 = published;
                probe.first_01 = published;
                probe.port_21 = 0;
                sendto(owner->socket_028, reinterpret_cast<const char *>(&probe),
                    37, 0, &published, 16);
                if (auxiliary_bound)
                    sendto(auxiliary, reinterpret_cast<const char *>(&probe),
                        37, 0, &published, 16);
                probe.first_01 = owner->previous_endpoint_04c;
                probe.port_21 = static_cast<unsigned short>(probe_count);
                sendto(owner->socket_028, reinterpret_cast<const char *>(&probe),
                    37, 0, &owner->previous_endpoint_04c, 16);
                probe.port_21 = owner->word_024 + probe_count;
                sendto(owner->socket_028, reinterpret_cast<const char *>(&probe),
                    37, 0, &owner->previous_endpoint_04c, 16);
                if (auxiliary_bound) {
                    probe.port_21 = ntohs(attempt.local.port_02) + probe_count;
                    sendto(owner->socket_028, reinterpret_cast<const char *>(&probe),
                        37, 0, &owner->previous_endpoint_04c, 16);
                }
                if (probe_count++ > 32) {
                    ++owner->marker_148;
                    if (owner->marker_148 >= owner->endpoints_14c.size())
                        owner->state_144 = 6;
                    else {
                        const NetworkReceiveAddress16 &next = owner->endpoints_14c[owner->marker_148];
                        probe_count = 0;
                        published = next;
                    }
                }
                attempt.request_count = 0;
            } else if (owner->state_144 == 3) {
                sendto(owner->socket_028, reinterpret_cast<const char *>(request_storage.payload_1c),
                    request_size, 0, &published, 16);
                if (attempt.request_count++ > 100)
                    owner->state_144 = 6;
                probe_count = 0;
            } else {
                running = false;
            }
            if (!owner->running_074)
                owner->state_144 = 6;
            LeaveCriticalSection(&owner->endpoint_lock_0e0.critical_section_04);
            WaitForSingleObject(pacing_handle, 128);
        } while (running);
    }
    if (auxiliary_bound)
        closesocket(auxiliary);
    return 0;
}

typedef char ReceiveWorkerSize[sizeof(NetworkReceiveWorker8) == 8 ? 1 : -1];
typedef char ConnectionHandoffSize[sizeof(NetworkConnectionHandoff10) == 16 ? 1 : -1];
typedef char ConnectionProbeSize[sizeof(NetworkConnectionProbe25) == 37 ? 1 : -1];
typedef char ConnectionRequestHeaderSize[sizeof(NetworkConnectionRequestHeader19) == 25 ? 1 : -1];
typedef char ReceiveOwnerSize[sizeof(NetworkWinsockReceiveView) == 0x15c ? 1 : -1];
typedef char ReceiveRequestOffset[offsetof(NetworkWinsockReceiveView, request_data_078) == 0x78 ? 1 : -1];
typedef char ReceiveConnectionOffset[offsetof(NetworkWinsockReceiveView, connection_endpoint_0a0) == 0xa0 ? 1 : -1];
typedef char ReceiveWorkerOffset[offsetof(NetworkWinsockReceiveView, connection_worker_13c) == 0x13c ? 1 : -1];

struct NetworkAcceptAddress16;
struct NetworkUdpAcceptView;
struct NetworkAcceptPacketHeader0C;
void __stdcall network_udp_accept(NetworkUdpAcceptView *owner,
    const NetworkAcceptAddress16 *sender, const NetworkAcceptPacketHeader0C *packet);
// The complete target preserves all other incoming registers and pops only
// its owner pointer: ECX sender, EDX request payload, stack owner.
void __fastcall network_udp_receive_request(const NetworkReceiveAddress16 *sender,
    const NetworkReceiveRequest18 *packet, NetworkWinsockReceiveView *owner);

static NetworkReceivePeerMap::iterator __stdcall find_receive_peer(
    NetworkWinsockReceiveView *owner, const NetworkReceiveAddress16 &sender)
{
    std::pair<NetworkReceivePeerMap::iterator, NetworkReceivePeerMap::iterator> range =
        owner->peers_0fc.equal_range(sender.address_04);
    for (NetworkReceivePeerMap::iterator it = range.first; it != range.second; ++it)
        if ((*it).second->endpoint_00.port_02 == sender.port_02)
            return it;
    return owner->peers_0fc.end();
}

static NetworkReceivePeer20 &__stdcall request_peer(
    std::vector<NetworkReceivePeer20> &peers, unsigned int slot)
{
    return peers[slot];
}

} // namespace th105

typedef th105::NetworkReceivePeerMap::_Mybase ReceivePeerTree;
template __forceinline std::pair<ReceivePeerTree::iterator, bool>
    ReceivePeerTree::insert(const ReceivePeerTree::value_type &);

// The request scans expand checked vector subscripting at the read sites.
template __forceinline th105::NetworkReceivePeer20 &
    std::vector<th105::NetworkReceivePeer20>::operator[](size_t);

namespace th105 {

#pragma pack(push, 1)
struct NetworkRequestAcceptHeader0D {
    unsigned char opcode_00;
    unsigned char slot_01;
    unsigned char unreviewed_02;
    unsigned short word_03;
    unsigned int code_05;
    unsigned short size_09;
    unsigned char unreviewed_0b[2];
};
struct NetworkRequestRedirect45 {
    unsigned char opcode_00;
    unsigned int count_01;
    NetworkReceiveAddress16 endpoints_05[4];
};
struct NetworkRequestReject05 {
    unsigned char opcode_00;
    unsigned int code_01;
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

typedef std::pair<NetworkReceivePeerMap::iterator, bool> ReceivePeerInsertResult;

struct ReceivePeerInsertBinding {
    const NetworkReceivePeerMap::value_type *entry;
};

static __declspec(noinline) ReceivePeerInsertResult __stdcall request_insert_peer(
    NetworkReceivePeerMap::_Mybase &tree, ReceivePeerInsertBinding binding)
{
    return tree.insert(*binding.entry);
}

static __forceinline const NetworkReceiveAddress16 &request_redirect_endpoint(
    std::vector<NetworkReceivePeer20> &peers, unsigned index)
{
    // The redirect copy checks the index before the checked subscript.
    _SCL_SECURE_VALIDATE_RANGE(index < peers.size());
    return peers[index].endpoint_00;
}

void __fastcall network_udp_receive_request(const NetworkReceiveAddress16 *sender,
    const NetworkReceiveRequest18 *packet, NetworkWinsockReceiveView *owner)
{
    if (!owner->running_074 || owner->peer_limit_11c == 0)
        return;
    if (!request_key_matches(owner->key_004, packet->key_00)
        && !request_key_matches(owner->key_014, packet->key_00))
        return;

    void *reply_data = 0;
    unsigned short reply_size = 0;
    int response_code;
    NetworkReceiveLock peer_lock(&owner->peer_lock_120);
    NetworkReceivePeerMap::iterator it = find_receive_peer(owner, *sender);
    NetworkReceivePeer20 *peer = 0;
    NetworkUdpPacketBuffer41C outgoing;
    NetworkRequestReply51 &reply =
        *reinterpret_cast<NetworkRequestReply51 *>(outgoing.payload_1c);
    if (it == owner->peers_0fc.end()) {
        if (owner->active_count_118 >= owner->peer_limit_11c) {
            unsigned int best = 0xffffffffU;
            unsigned int selected;
            for (unsigned int index = 0; index < owner->peer_records_108.size(); ++index) {
                if (owner->peer_records_108[index].slot_10 != -1
                    && owner->peer_records_108[index].reported_value_1c < best
                    && request_peer(owner->peer_records_108, index).reported_value_1c > 0) {
                    best = request_peer(owner->peer_records_108, index).reported_value_1c;
                    selected = index;
                }
            }
            if (best == 0xffffffffU)
                return;
            reply.redirect.opcode_00 = 8;
            unsigned int count = 0;
            NetworkReceiveAddress16 *next = reply.redirect.endpoints_05;
            for (unsigned int offset = 0;
                 offset < owner->peer_records_108.size() && offset < 4; ++offset) {
                unsigned int index = (selected + offset) % owner->peer_records_108.size();
                if (owner->peer_records_108[index].slot_10 != -1
                    && owner->peer_records_108[index].reported_value_1c > 0) {
                    const NetworkReceiveAddress16 &address =
                        request_redirect_endpoint(owner->peer_records_108, index);
                    ++count;
                    *next++ = address;
                }
            }
            reply.redirect.count_01 = count;
            sendto(owner->socket_028, reinterpret_cast<const char *>(&reply), 69, 0, sender, 16);
            return;
        }
        for (unsigned int slot = 0; slot < owner->peer_records_108.size(); ++slot) {
            if (owner->peer_records_108[slot].slot_10 != -1)
                continue;
            NetworkReceiveLock callback_lock(&owner->callback_lock_084);
            if (owner->callback_080) {
                int result = owner->callback_080->route_payload(slot, &response_code,
                    reinterpret_cast<const unsigned char *>(packet + 1), packet->size_14,
                    &reply_data, &reply_size);
                if (result == 0) {
                    request_peer(owner->peer_records_108, slot).endpoint_00 = *sender;
                    request_peer(owner->peer_records_108, slot).slot_10 = slot;
                    request_peer(owner->peer_records_108, slot).probe_count_14 = 0;
                    request_peer(owner->peer_records_108, slot).response_code_18 = response_code;
                    // The target consumes .first from the native tree
                    // insertion result (iterator plus success byte).
                    NetworkReceivePeerMap::value_type value(sender->address_04,
                        &request_peer(owner->peer_records_108, slot));
                    const ReceivePeerInsertBinding binding = {&value};
                    it = request_insert_peer(
                        static_cast<NetworkReceivePeerMap::_Mybase &>(owner->peers_0fc), binding).first;
                    peer = &request_peer(owner->peer_records_108, slot);
                    ++owner->active_count_118;
                    break;
                }
                if (result == 9) {
                    reply.rejected.opcode_00 = 7;
                    reply.rejected.code_01 = response_code;
                    sendto(owner->socket_028, reinterpret_cast<const char *>(&reply), 5, 0, sender, 16);
                    return;
                }
            }
        }
    } else {
        peer = it->second;
    }
    if (peer == 0)
        return;
    reply.accepted.header_00.opcode_00 = 6;
    reply.accepted.header_00.slot_01 = static_cast<unsigned char>(it->second->slot_10);
    reply.accepted.header_00.word_03 = owner->word_024;
    reply.accepted.header_00.code_05 = it->second->response_code_18;
    reply.accepted.header_00.size_09 = reply_size;
    if (reply_data != 0)
        memcpy(reply.accepted.payload_0d, reply_data, reply_size);
    sendto(owner->socket_028, reinterpret_cast<const char *>(&reply),
           reply_size + 13, 0, peer, 16);
}

typedef char RequestHeaderSize[sizeof(NetworkReceiveRequest18) == 24 ? 1 : -1];
typedef char RequestAcceptSize[sizeof(NetworkRequestAcceptHeader0D) == 13 ? 1 : -1];
typedef char RequestRedirectSize[sizeof(NetworkRequestRedirect45) == 69 ? 1 : -1];
typedef char RequestReplySize[sizeof(NetworkRequestReply51) == 81 ? 1 : -1];

void __stdcall receive_rejection(NetworkWinsockReceiveView *owner,
                                 const NetworkReceiveReject4 *packet)
{
    NetworkReceiveLock lock(&owner->callback_lock_084);
    if (owner->callback_080)
        owner->callback_080->on_rejected(packet->code_00);
    owner->state_144 = 9;
}

struct ReceiveEndpointListView {
    const NetworkReceiveEndpointList44 *packet;
};

static void __stdcall receive_endpoint_list(NetworkWinsockReceiveView *owner, ReceiveEndpointListView view)
{
    const NetworkReceiveEndpointList44 *const packet = view.packet;
    NetworkReceiveLock lock(&owner->endpoint_lock_0e0);
    int count = packet->count_00;
    if (count > 4)
        count = 4;
    for (int index = 0; index < count; ++index) {
        if (owner->published_endpoint_03c.address_04 == packet->endpoints_04[index].address_04
            && owner->published_endpoint_03c.port_02 == packet->endpoints_04[index].port_02)
            return;
    }
    owner->previous_endpoint_04c = owner->published_endpoint_03c;
    owner->published_endpoint_03c = packet->endpoints_04[0];
    owner->marker_148 = 0xffffffffU;
    // Native 415D06 uses the iterator-range erase, including iterator checks.
    owner->endpoints_14c.erase(owner->endpoints_14c.begin(), owner->endpoints_14c.end());
    for (int index = 0; index < count; ++index)
        owner->endpoints_14c.push_back(packet->endpoints_04[index]);
    owner->state_144 = 2;
}

void NetworkWinsockReceiveView::receive_loop()
{
    NetworkUdpPacketBuffer41C incoming;
    unsigned char (&packet)[1024] = incoming.payload_1c;
    memset(packet, 0, sizeof(packet));
    NetworkReceiveAddress16 sender;
    int sender_size = 16;
    NetworkUdpPacketBuffer41C outgoing;
    unsigned char (&reply)[1024] = outgoing.payload_1c;
    while (running_074) {
        int received = recvfrom(socket_028, reinterpret_cast<char *>(packet),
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
                EnterCriticalSection(&peer_lock_120.critical_section_04);
                NetworkReceivePeerMap::iterator it = find_receive_peer(this, sender);
                if (it != peers_0fc.end()) {
                    it->second->reported_value_1c = probe->reported_value_00;
                    it->second->probe_count_14 = 0;
                    LeaveCriticalSection(&peer_lock_120.critical_section_04);
                } else {
                    LeaveCriticalSection(&peer_lock_120.critical_section_04);
                    NetworkReceiveLock endpoint_lock(endpoint_lock_0e0);
                    if (primary_endpoint_0c0.address_04 == sender.address_04
                        && primary_endpoint_0c0.port_02 == sender.port_02) {
                        reported_value_0dc = probe->reported_value_00;
                        probe_count_0d4 = 0;
                    }
                }
            }
            break;
        case 1:
            if (size == 36) {
                const NetworkReceiveRoute24 *route =
                    reinterpret_cast<const NetworkReceiveRoute24 *>(payload);
                if (route->second_10.address_04 == route->first_00.address_04
                    && route->second_10.port_02 == route->first_00.port_02) {
                    reply[0] = 3;
                    sendto(socket_028, reinterpret_cast<const char *>(reply), 1, 0, &sender, 16);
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
                    sendto(socket_028, reinterpret_cast<const char *>(reply), 21, 0,
                           &route->second_10, 16);
                }
            }
            break;
        case 2:
            if (size == 20) {
                reply[0] = 3;
                sendto(socket_028, reinterpret_cast<const char *>(reply), 1, 0, payload, 16);
            }
            break;
        case 3:
            EnterCriticalSection(&endpoint_lock_0e0.critical_section_04);
            published_endpoint_03c = sender;
            if (state_144 == 2)
                state_144 = 3;
            LeaveCriticalSection(&endpoint_lock_0e0.critical_section_04);
            break;
        case 5: {
            const NetworkReceiveRequest18 *request = reinterpret_cast<const NetworkReceiveRequest18 *>(payload);
            if (size == request->size_14 + 24)
                network_udp_receive_request(&sender, request, this);
            break;
        }
        case 6: {
            const NetworkReceiveAccept0C *accepted = reinterpret_cast<const NetworkReceiveAccept0C *>(payload);
            if (size == accepted->size_08 + 12)
                network_udp_accept(reinterpret_cast<NetworkUdpAcceptView *>(this),
                    reinterpret_cast<const NetworkAcceptAddress16 *>(&sender),
                    reinterpret_cast<const NetworkAcceptPacketHeader0C *>(payload));
            break;
        }
        case 7:
            if (size == 4 && state_144 == 3)
                receive_rejection(this, reinterpret_cast<const NetworkReceiveReject4 *>(payload));
            break;
        case 8:
            if (size == 68) {
                const ReceiveEndpointListView view = {reinterpret_cast<const NetworkReceiveEndpointList44 *>(payload)};
                receive_endpoint_list(this, view);
            }
            break;
        case 11: {
            {
                NetworkReceiveLock peer_lock(&peer_lock_120);
                NetworkReceivePeerMap::iterator it = find_receive_peer(this, sender);
                if (it != peers_0fc.end()) {
                    reinterpret_cast<NetworkWinsockPeerRemovalView *>(this)
                        ->remove_peer(it->second->slot_10);
                    break;
                }
            }
            NetworkReceiveLock endpoint_lock(&endpoint_lock_0e0);
            if (primary_endpoint_0c0.address_04 == sender.address_04
                && primary_endpoint_0c0.port_02 == sender.port_02)
                start_connection(0, 0, 0, 0xffff);
            break;
        }
        case 13:
            EnterCriticalSection(&endpoint_lock_0e0.critical_section_04);
            if (primary_endpoint_0c0.address_04 != sender.address_04
                || primary_endpoint_0c0.port_02 != sender.port_02) {
                LeaveCriticalSection(&endpoint_lock_0e0.critical_section_04);
                break;
            }
            probe_count_0d4 = 0;
            LeaveCriticalSection(&endpoint_lock_0e0.critical_section_04);
            {
                NetworkReceiveLock callback_lock(&callback_lock_084);
                if (callback_080)
                    callback_080->on_primary_data(payload,
                        static_cast<int>((packet + received) - payload));
            }
            break;
        case 14: {
            EnterCriticalSection(&peer_lock_120.critical_section_04);
            NetworkReceivePeerMap::iterator it = find_receive_peer(this, sender);
            if (it == peers_0fc.end()) {
                LeaveCriticalSection(&peer_lock_120.critical_section_04);
                break;
            }
            it->second->probe_count_14 = 0;
            unsigned int slot = it->second->slot_10;
            LeaveCriticalSection(&peer_lock_120.critical_section_04);
            NetworkReceiveLock callback_lock(&callback_lock_084);
            if (callback_080)
                callback_080->on_peer_data(slot, payload,
                    static_cast<int>((packet + received) - payload));
            break;
        }
        }
    }
}

extern "C" unsigned long __stdcall network_winsock_receive_thread(void *owner)
{
    static_cast<NetworkWinsockReceiveView *>(owner)->receive_loop();
    return 0;
}

typedef char ReceiveForwardReplySize[sizeof(NetworkReceiveForwardReply17) == 17 ? 1 : -1];
typedef char ReceiveForwardReplySenderOffset[offsetof(NetworkReceiveForwardReply17, sender_01) == 1 ? 1 : -1];
typedef char ReceivePeerSize[sizeof(NetworkReceivePeer20) == 32 ? 1 : -1];
typedef char ReceiveRouteSize[sizeof(NetworkReceiveRoute24) == 36 ? 1 : -1];
typedef char ReceiveListSize[sizeof(NetworkReceiveEndpointList44) == 68 ? 1 : -1];
typedef char ReceiveMapSize[sizeof(NetworkReceivePeerMap) == 12 ? 1 : -1];
typedef char ReceiveSocketOffset[offsetof(NetworkWinsockReceiveView, socket_028) == 0x28 ? 1 : -1];
typedef char ReceivePublishedOffset[offsetof(NetworkWinsockReceiveView, published_endpoint_03c) == 0x3c ? 1 : -1];
typedef char ReceiveRunningOffset[offsetof(NetworkWinsockReceiveView, running_074) == 0x74 ? 1 : -1];
typedef char ReceiveCallbackOffset[offsetof(NetworkWinsockReceiveView, callback_080) == 0x80 ? 1 : -1];
typedef char ReceiveEndpointOffset[offsetof(NetworkWinsockReceiveView, primary_endpoint_0c0) == 0xc0 ? 1 : -1];
typedef char ReceiveMapOffset[offsetof(NetworkWinsockReceiveView, peers_0fc) == 0xfc ? 1 : -1];
typedef char ReceiveVectorOffset[offsetof(NetworkWinsockReceiveView, peer_records_108) == 0x108 ? 1 : -1];
typedef char ReceivePeerLockOffset[offsetof(NetworkWinsockReceiveView, peer_lock_120) == 0x120 ? 1 : -1];
typedef char ReceiveStateOffset[offsetof(NetworkWinsockReceiveView, state_144) == 0x144 ? 1 : -1];
typedef char ReceiveListOffset[offsetof(NetworkWinsockReceiveView, endpoints_14c) == 0x14c ? 1 : -1];
} // namespace th105
