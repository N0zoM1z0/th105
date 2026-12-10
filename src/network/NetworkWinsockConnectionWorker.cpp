#include "network/NetworkUdpPacketPool.hpp"
#include "network/NetworkWinsockReceiveView.hpp"
#include <string.h>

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
    NetworkConnectionHandoff10 *handoff =
        static_cast<NetworkConnectionHandoff10 *>(parameter);
    NetworkWinsockReceiveView *owner = handoff->owner_00;
    void *pacing_handle = owner->connection_worker_13c.handle_00;
    // Keep the packet owners separate; the linked starter provides stack alignment.
    NetworkUdpPacketBuffer41C probe_storage;
    NetworkConnectionProbe25 &probe =
        *reinterpret_cast<NetworkConnectionProbe25 *>(probe_storage.payload_1c);
    probe.opcode_00 = 1;
    NetworkUdpPacketBuffer41C request_storage;
    unsigned char *const request_bytes = request_storage.payload_1c;
    NetworkConnectionRequestHeader19 &request =
        *reinterpret_cast<NetworkConnectionRequestHeader19 *>(request_bytes);
    request.opcode_00 = 5;
    memcpy(request.key_01, owner->key_004, 16);
    request.word_11 = owner->word_024;
    request.peer_limit_13 = static_cast<unsigned char>(owner->peer_limit_11c);
    const unsigned short &supplied_size = handoff->size_04;
    request.size_15 = supplied_size;
    unsigned short payload_size = request.size_15;
    if (supplied_size) {
        memcpy(request_bytes + sizeof(request), handoff->data_08, payload_size);
        payload_size = request.size_15;
    }
    unsigned int request_size = payload_size + 25;
    int probe_count = 0;
    handoff->copied_0c = 1;
    int request_count = 0;

    NetworkReceiveAddress16 local = {};
    local.family_00 = 2;
    local.address_04 = htonl(0);
    local.port_02 = htons(static_cast<unsigned short>(timeGetTime()) % 1000 + 11000);
    bool auxiliary_bound = false;
    unsigned int auxiliary = socket(2, 2, 0);
    if (auxiliary != 0xffffffffU) {
        if (bind(auxiliary, &local, 16) >= 0)
            auxiliary_bound = true;
        else
            closesocket(auxiliary);
    }

    owner->marker_148 = 0;
    bool running = true;
    if (owner->endpoints_14c.size() != 0) {
        const NetworkReceiveAddress16 &first = owner->endpoints_14c[0];
        NetworkReceiveAddress16 &published = owner->published_endpoint_03c;
        published = first;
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
                    probe.port_21 = ntohs(local.port_02) + probe_count;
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
                request_count = 0;
            } else if (owner->state_144 == 3) {
                sendto(owner->socket_028, reinterpret_cast<const char *>(request_bytes),
                    request_size, 0, &published, 16);
                if (request_count++ > 100)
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

} // namespace th105
