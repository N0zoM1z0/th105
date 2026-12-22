#include "network/NetworkProtocol.hpp"
#include "NetworkWinsockOwner.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <string.h>
#include "platform/Win32Constants.hpp"

extern template void std::deque<unsigned int>::push_back(const unsigned int &);

namespace th105 {
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *event);
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *attributes, int manual_reset, int initial_state, const char *name);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" int __stdcall sendto(unsigned int socket, const char *buffer,
    int size, int flags, const void *endpoint, int endpoint_size);


int CNetworkUDP::send_client(
    const void *payload, unsigned int size,
    unsigned int timeout_ms, unsigned int *result)
{
    unsigned int token = 0;
    NET_PACKET_UDP_BUFFER *packet = send_pool.acquire(
        *reinterpret_cast<ResourceHandleToken *>(&token));
    packet->payload[0] = TransportPeerData;
    packet->timeout_ms = timeout_ms;
    packet->timestamp = timeGetTime();
    EnterCriticalSection(&endpoint_lock.native);
    memcpy(packet->endpoint, &primary_endpoint, sizeof(primary_endpoint));
    LeaveCriticalSection(&endpoint_lock.native);
    memcpy(packet->payload + 1, payload, size);
    packet->size = size + 1;
    EnterCriticalSection(&send_queue_lock.native);
    if (result != 0) {
        for (std::deque<unsigned int>::iterator it = pending_tokens.begin();
             it != pending_tokens.end(); ++it) {
            if (*it == *result) {
                send_pool.release(*it);
                pending_tokens.erase(it);
                break;
            }
            if (!running)
                break;
        }
        *result = token;
    }
    pending_tokens.push_back(token);
    LeaveCriticalSection(&send_queue_lock.native);
    return SetEvent(send_ready_event);
}

void CNetworkUDP::send_server(
    unsigned int slot, const void *payload, unsigned int size,
    unsigned int timeout_ms, unsigned int *result)
{
    if (records[slot].slot == -1)
        return;
    unsigned int token = 0;
    NET_PACKET_UDP_BUFFER *packet = send_pool.acquire(
        *reinterpret_cast<ResourceHandleToken *>(&token));
    packet->payload[0] = TransportHostData;
    packet->timeout_ms = timeout_ms;
    packet->timestamp = timeGetTime();
    EnterCriticalSection(&peer_lock.native);
    memcpy(packet->endpoint, &records[slot].endpoint, sizeof(packet->endpoint));
    LeaveCriticalSection(&peer_lock.native);
    memcpy(packet->payload + 1, payload, size);
    packet->size = size + 1;
    EnterCriticalSection(&send_queue_lock.native);
    if (result != 0) {
        for (std::deque<unsigned int>::iterator it = pending_tokens.begin();
             it != pending_tokens.end(); ++it) {
            if (*it == *result) {
                send_pool.release(*it);
                pending_tokens.erase(it);
                break;
            }
            if (!running)
                break;
        }
        *result = token;
    }
    pending_tokens.push_back(token);
    LeaveCriticalSection(&send_queue_lock.native);
    SetEvent(send_ready_event);
}

void CNetworkUDP::send_loop()
{
    send_ready_event = CreateEventA(0, 0, 0, 0);
    while (running) {
        WaitForSingleObject(send_ready_event, Win32Infinite);
        while (running) {
            unsigned int token;
            EnterCriticalSection(&send_queue_lock.native);
            if (!pending_tokens.empty()) {
                token = pending_tokens.front();
                pending_tokens.pop_front();
            } else {
                token = 0;
            }
            LeaveCriticalSection(&send_queue_lock.native);
            if (token == 0)
                break;
            NetworkUdpPacketHandleManager *pool = &send_pool;
            NET_PACKET_UDP_BUFFER *packet = pool->lookup(token);
            if (packet != 0) {
                if (packet->timeout_ms != 0) {
                    if (timeGetTime() - packet->timestamp < packet->timeout_ms)
                        sendto(socket, reinterpret_cast<const char *>(packet->payload),
                            packet->size, 0, packet->endpoint, sizeof(NetworkSocketAddress));
                } else {
                    sendto(socket, reinterpret_cast<const char *>(packet->payload),
                        packet->size, 0, packet->endpoint, sizeof(NetworkSocketAddress));
                }
                pool->release(token);
            }
        }
    }
    CloseHandle(send_ready_event);
    send_ready_event = 0;
}

extern "C" unsigned long __stdcall network_winsock_send_thread(void *parameter)
{
    static_cast<CNetworkUDP *>(parameter)->send_loop();
    return 0;
}

// Token recycling is shared by the manager's payload specializations.
void NetworkUdpPacketHandleManager::release(unsigned int packed_token)
{
    const ResourceHandleToken &token =
        *reinterpret_cast<const ResourceHandleToken *>(&packed_token);
    EnterCriticalSection(&critical.native);
    if (generations[token.slot] == token.generation) {
        generations[token.slot] = 0;
        free_slots.push_back(token.slot);
    }
    LeaveCriticalSection(&critical.native);
}
} // namespace th105

namespace th105 {
class NetworkUdpPacketPoolLock {
public:
    explicit NetworkUdpPacketPoolLock(CCriticalSection *lock)
        : lock_(lock) { EnterCriticalSection(&lock_->native); }
    ~NetworkUdpPacketPoolLock() { LeaveCriticalSection(&lock_->native); }
private:
    CCriticalSection *lock_;
};

NET_PACKET_UDP_BUFFER *NetworkUdpPacketHandleManager::acquire(ResourceHandleToken &token)
{
    NetworkUdpPacketPoolLock scope(&critical);
    unsigned int slot;
    if (free_slots.empty()) {
        slot = packets.size();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        packets.push_back(NET_PACKET_UDP_BUFFER());
        slots.push_back(&packets.back());
        generations.push_back(token.generation);
    } else {
        // Reuse preserves packet contents; only its token generation changes.
        slot = free_slots.back();
        if (++last_generation > 0xffff)
            last_generation = 1;
        token.slot = static_cast<unsigned short>(slot);
        token.generation = static_cast<unsigned short>(last_generation);
        free_slots.pop_back();
        const unsigned generation = token.generation;
        generations[slot] = generation;
    }
    return slots.at(slot);
}

// The generation-checked lookup body is shared across payload specializations.
NET_PACKET_UDP_BUFFER *NetworkUdpPacketHandleManager::lookup(unsigned int packed_token)
{
    NetworkUdpPacketPoolLock scope(&critical);
    const ResourceHandleToken &token =
        *reinterpret_cast<const ResourceHandleToken *>(&packed_token);
    if (generations.size() <= token.slot
        || generations[token.slot] != token.generation)
        return 0;
    return slots.at(token.slot);
}
} // namespace th105

// The free-slot pop calls the shared list<unsigned> erase out of line.
template __declspec(noinline) std::list<unsigned int>::iterator
    std::list<unsigned int>::erase(std::list<unsigned int>::iterator);
