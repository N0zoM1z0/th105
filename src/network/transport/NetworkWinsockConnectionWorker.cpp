#include "network/NetworkProtocol.hpp"
#include "network/transport/NetworkUdpPacketPool.hpp"
#include "network/transport/NetworkWinsockConnection.hpp"
#include <string.h>
#include "platform/Win32Constants.hpp"
#include "network/transport/NetworkWinsockConnectionWorker.hpp"

namespace th105 {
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
struct NetworkConnectionProbe {
    unsigned char opcode;
    NetworkSocketAddress claimed_endpoint;
    NetworkSocketAddress second;
    unsigned short port;
    unsigned char unused_tail[2];
};
struct NetworkConnectionRequestHeader {
    unsigned char opcode;
    unsigned char key[16];
    unsigned short local_port;
    unsigned char peer_limit;
    unsigned char unused_byte;
    unsigned short payload_size;
    unsigned char unused_tail_word[2];
};
#pragma pack(pop)

extern "C" unsigned long __stdcall network_winsock_connection_thread(void *parameter)
{
    NetworkConnectionHandoff *handoff =
        static_cast<NetworkConnectionHandoff *>(parameter);
    CNetworkUDP *owner = handoff->owner;
    void *pacing_handle = owner->connection_worker.native_handle();
    // Keep the packet owners separate; the linked starter provides stack alignment.
    NET_PACKET_UDP_BUFFER probe_storage;
    NetworkConnectionProbe &probe =
        *reinterpret_cast<NetworkConnectionProbe *>(probe_storage.payload);
    probe.opcode = TransportRouteProbe;
    NET_PACKET_UDP_BUFFER request_storage;
    unsigned char *const request_bytes = request_storage.payload;
    NetworkConnectionRequestHeader &request =
        *reinterpret_cast<NetworkConnectionRequestHeader *>(request_bytes);
    request.opcode = TransportJoinRequest;
    memcpy(request.key, &owner->outbound_protocol, 16);
    request.local_port = owner->local_port;
    request.peer_limit = owner->peer_limit;
    const unsigned short &supplied_size = handoff->size;
    request.payload_size = supplied_size;
    unsigned short payload_size = request.payload_size;
    if (supplied_size) {
        memcpy(request_bytes + sizeof(request), handoff->data, payload_size);
        payload_size = request.payload_size;
    }
    unsigned int request_size = payload_size + 25;
    int probe_count = 0;
    handoff->copied = 1;
    int request_count = 0;

    NetworkSocketAddress local = {};
    local.family = 2;
    local.address = htonl(0);
    local.port = htons(static_cast<unsigned short>(timeGetTime()) % 1000 + 11000);
    bool auxiliary_bound = false;
    unsigned int auxiliary = socket(WinsockInternetFamily, WinsockDatagramSocket, 0);
    if (auxiliary != 0xffffffffU) {
        if (bind(auxiliary, &local, sizeof(NetworkSocketAddress)) >= 0)
            auxiliary_bound = true;
        else
            closesocket(auxiliary);
    }

    owner->endpoint_index = 0;
    bool running = true;
    if (owner->endpoints.size() != 0) {
        const NetworkSocketAddress &first = owner->endpoints[0];
        NetworkSocketAddress &published = owner->published_endpoint;
        published = first;
        do {
            EnterCriticalSection(&owner->endpoint_lock.native);
            if (owner->connection_state == TransportContacting) {
                probe.second = published;
                probe.claimed_endpoint = published;
                probe.port = 0;
                sendto(owner->socket, reinterpret_cast<const char *>(&probe),
                    sizeof(NetworkConnectionProbe), 0, &published, sizeof(NetworkSocketAddress));
                if (auxiliary_bound)
                    sendto(auxiliary, reinterpret_cast<const char *>(&probe),
                        sizeof(NetworkConnectionProbe), 0, &published, sizeof(NetworkSocketAddress));
                probe.claimed_endpoint = owner->previous_endpoint;
                probe.port = probe_count;
                sendto(owner->socket, reinterpret_cast<const char *>(&probe),
                    sizeof(NetworkConnectionProbe), 0, &owner->previous_endpoint, sizeof(NetworkSocketAddress));
                probe.port = owner->local_port + probe_count;
                sendto(owner->socket, reinterpret_cast<const char *>(&probe),
                    sizeof(NetworkConnectionProbe), 0, &owner->previous_endpoint, sizeof(NetworkSocketAddress));
                if (auxiliary_bound) {
                    probe.port = ntohs(local.port) + probe_count;
                    sendto(owner->socket, reinterpret_cast<const char *>(&probe),
                        sizeof(NetworkConnectionProbe), 0, &owner->previous_endpoint, sizeof(NetworkSocketAddress));
                }
                if (probe_count++ > 32) {
                    ++owner->endpoint_index;
                    if (owner->endpoint_index >= owner->endpoints.size())
                        owner->connection_state = TransportFailed;
                    else {
                        const NetworkSocketAddress &next = owner->endpoints[owner->endpoint_index];
                        probe_count = 0;
                        published = next;
                    }
                }
                request_count = 0;
            } else if (owner->connection_state == TransportJoinPending) {
                sendto(owner->socket, reinterpret_cast<const char *>(request_bytes),
                    request_size, 0, &published, sizeof(NetworkSocketAddress));
                if (request_count++ > 100)
                    owner->connection_state = TransportFailed;
                probe_count = 0;
            } else {
                running = false;
            }
            if (!owner->running)
                owner->connection_state = TransportFailed;
            LeaveCriticalSection(&owner->endpoint_lock.native);
            WaitForSingleObject(pacing_handle, 128);
        } while (running);
    }
    if (auxiliary_bound)
        closesocket(auxiliary);
    return 0;
}

typedef char ConnectionProbeSize[sizeof(NetworkConnectionProbe) == 37 ? 1 : -1];
typedef char ConnectionRequestHeaderSize[sizeof(NetworkConnectionRequestHeader) == 25 ? 1 : -1];

} // namespace th105
