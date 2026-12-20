#include "NetworkWinsockOwner.hpp"
#include "assets/ResourceHandleManager.hpp"
#include <string.h>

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
    NetworkUdpPacketBuffer41C *packet = send_pool.acquire(
        *reinterpret_cast<ResourceHandleToken *>(&token));
    packet->payload_1c[0] = 0x0e;
    packet->timeout_ms_14 = timeout_ms;
    packet->timestamp = timeGetTime();
    EnterCriticalSection(&endpoint_lock.critical_section_04);
    memcpy(packet->endpoint_00, &primary_endpoint, sizeof(primary_endpoint));
    LeaveCriticalSection(&endpoint_lock.critical_section_04);
    memcpy(packet->payload_1c + 1, payload, size);
    packet->size_18 = size + 1;
    EnterCriticalSection(&send_queue_lock.critical_section_04);
    if (result != 0) {
        for (std::deque<unsigned int>::iterator it = pending_tokens.begin();
             it != pending_tokens.end(); ++it) {
            if (*it == *result) {
                send_pool.release(*it);
                pending_tokens.erase(it);
                break;
            }
            if (!running_074)
                break;
        }
        *result = token;
    }
    pending_tokens.push_back(token);
    LeaveCriticalSection(&send_queue_lock.critical_section_04);
    return SetEvent(send_ready_event);
}

void CNetworkUDP::send_server(
    unsigned int slot, const void *payload, unsigned int size,
    unsigned int timeout_ms, unsigned int *result)
{
    if (records[slot].slot_10 == -1)
        return;
    unsigned int token = 0;
    NetworkUdpPacketBuffer41C *packet = send_pool.acquire(
        *reinterpret_cast<ResourceHandleToken *>(&token));
    packet->payload_1c[0] = 0x0d;
    packet->timeout_ms_14 = timeout_ms;
    packet->timestamp = timeGetTime();
    EnterCriticalSection(&peer_lock.critical_section_04);
    memcpy(packet->endpoint_00, &records[slot].endpoint_00, sizeof(packet->endpoint_00));
    LeaveCriticalSection(&peer_lock.critical_section_04);
    memcpy(packet->payload_1c + 1, payload, size);
    packet->size_18 = size + 1;
    EnterCriticalSection(&send_queue_lock.critical_section_04);
    if (result != 0) {
        for (std::deque<unsigned int>::iterator it = pending_tokens.begin();
             it != pending_tokens.end(); ++it) {
            if (*it == *result) {
                send_pool.release(*it);
                pending_tokens.erase(it);
                break;
            }
            if (!running_074)
                break;
        }
        *result = token;
    }
    pending_tokens.push_back(token);
    LeaveCriticalSection(&send_queue_lock.critical_section_04);
    SetEvent(send_ready_event);
}

void CNetworkUDP::send_loop()
{
    send_ready_event = CreateEventA(0, 0, 0, 0);
    while (running_074) {
        WaitForSingleObject(send_ready_event, 0xffffffffUL);
        while (running_074) {
            unsigned int token;
            EnterCriticalSection(&send_queue_lock.critical_section_04);
            if (!pending_tokens.empty()) {
                token = pending_tokens.front();
                pending_tokens.pop_front();
            } else {
                token = 0;
            }
            LeaveCriticalSection(&send_queue_lock.critical_section_04);
            if (token == 0)
                break;
            NetworkUdpPacketHandleManager64 *pool = &send_pool;
            NetworkUdpPacketBuffer41C *packet = pool->lookup(token);
            if (packet != 0) {
                if (packet->timeout_ms_14 != 0) {
                    if (timeGetTime() - packet->timestamp < packet->timeout_ms_14)
                        sendto(socket, reinterpret_cast<const char *>(packet->payload_1c),
                            packet->size_18, 0, packet->endpoint_00, 16);
                } else {
                    sendto(socket, reinterpret_cast<const char *>(packet->payload_1c),
                        packet->size_18, 0, packet->endpoint_00, 16);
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
void NetworkUdpPacketHandleManager64::release(unsigned int packed_token)
{
    const ResourceHandleToken &token =
        *reinterpret_cast<const ResourceHandleToken *>(&packed_token);
    EnterCriticalSection(&critical.critical_section_04);
    if (generations[token.slot_00] == token.generation_02) {
        generations[token.slot_00] = 0;
        free_slots.push_back(token.slot_00);
    }
    LeaveCriticalSection(&critical.critical_section_04);
}
} // namespace th105

namespace th105 {
class NetworkUdpPacketPoolLock {
public:
    explicit NetworkUdpPacketPoolLock(NetworkUdpPacketCriticalSectionView *lock)
        : lock_(lock) { EnterCriticalSection(&lock_->critical_section_04); }
    ~NetworkUdpPacketPoolLock() { LeaveCriticalSection(&lock_->critical_section_04); }
private:
    NetworkUdpPacketCriticalSectionView *lock_;
};

NetworkUdpPacketBuffer41C *NetworkUdpPacketHandleManager64::acquire(ResourceHandleToken &token)
{
    NetworkUdpPacketPoolLock scope(&critical);
    unsigned int slot;
    if (free_slots.empty()) {
        slot = packets.size();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        packets.push_back(NetworkUdpPacketBuffer41C());
        slots.push_back(&packets.back());
        generations.push_back(token.generation_02);
    } else {
        // Reuse preserves packet contents; only its token generation changes.
        slot = free_slots.back();
        if (++generation_44 > 0xffff)
            generation_44 = 1;
        token.slot_00 = static_cast<unsigned short>(slot);
        token.generation_02 = static_cast<unsigned short>(generation_44);
        free_slots.pop_back();
        const unsigned generation = token.generation_02;
        generations[slot] = generation;
    }
    return slots.at(slot);
}

// The generation-checked lookup body is shared across payload specializations.
NetworkUdpPacketBuffer41C *NetworkUdpPacketHandleManager64::lookup(unsigned int packed_token)
{
    NetworkUdpPacketPoolLock scope(&critical);
    const ResourceHandleToken &token =
        *reinterpret_cast<const ResourceHandleToken *>(&packed_token);
    if (generations.size() <= token.slot_00
        || generations[token.slot_00] != token.generation_02)
        return 0;
    return slots.at(token.slot_00);
}
} // namespace th105

// The free-slot pop calls the shared list<unsigned> erase out of line.
template __declspec(noinline) std::list<unsigned int>::iterator
    std::list<unsigned int>::erase(std::list<unsigned int>::iterator);
