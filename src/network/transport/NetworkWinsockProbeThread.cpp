#include "engine/CriticalSectionWrapper.hpp"
#include "network/transport/NetworkUdpPacketPool.hpp"
#include "network/transport/NetworkWinsockOwner.hpp"
#include <vector>
#include <string.h>

namespace th105 {
extern "C" __declspec(dllimport) void *__stdcall CreateEventA(
    void *attributes, int manual_reset, int initial_state, const char *name);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(
    void *handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void *handle);
extern "C" int __stdcall sendto(unsigned int socket, const char *buffer,
    int size, int flags, const void *endpoint, int endpoint_size);

#pragma pack(push, 1)
struct NetworkProbeReport5 {
    unsigned char opcode_00;
    unsigned int capacity;
};
#pragma pack(pop)

static __forceinline void probe_peer(CNetworkUDP &state, unsigned int slot,
    const NetworkProbeReport5 &report, void *timer_event, unsigned long wait_ms)
{
    CNetworkUDP *const owner = &state;
    EnterCriticalSection(&owner->peer_lock.critical_section_04);
    if (owner->records[slot].slot_10 != -1) {
        sendto(owner->socket, reinterpret_cast<const char *>(&report), 5, 0,
               &owner->records[slot].endpoint_00, 16);
        if (owner->records[slot].missed_probes++ >= 10)
            owner->remove_peer(slot);
        LeaveCriticalSection(&owner->peer_lock.critical_section_04);
        WaitForSingleObject(timer_event, wait_ms);
    } else {
        LeaveCriticalSection(&owner->peer_lock.critical_section_04);
    }
}

extern "C" unsigned long __stdcall network_udp_service_thread(void *parameter)
{
    CNetworkUDP *owner = static_cast<CNetworkUDP *>(parameter);
    unsigned int slot;
    void *timer_event = CreateEventA(0, 0, 0, 0);
    NetworkUdpPacketStorage storage;
    NetworkProbeReport5 &report =
        *reinterpret_cast<NetworkProbeReport5 *>(storage.packet.payload_1c);
    report.opcode_00 = 4;
    while (owner->running_074) {
        const unsigned int active = owner->active_count;
        const unsigned long wait_ms = 500 / (active + 1) + 1;
        if (owner->peer_limit < active)
            report.capacity = 0;
        else
            report.capacity = owner->peer_limit - active;
        EnterCriticalSection(&owner->peer_lock.critical_section_04);
        for (slot = 0; slot < owner->records.size(); ++slot) {
            if (owner->records[slot].slot_10 != -1)
                report.capacity += owner->records[slot].reported_capacity;
        }
        LeaveCriticalSection(&owner->peer_lock.critical_section_04);
        for (slot = 0; slot < owner->records.size(); ++slot) {
            probe_peer(*owner, slot, report, timer_event, wait_ms);
        }
        EnterCriticalSection(&owner->endpoint_lock.critical_section_04);
        if (owner->connection_state == 0) {
            sendto(owner->socket, reinterpret_cast<const char *>(&report), 5, 0,
                   &owner->primary_endpoint, 16);
            if (owner->primary_missed_probes++ >= 10)
                owner->connection_state = 6;
        }
        LeaveCriticalSection(&owner->endpoint_lock.critical_section_04);
        WaitForSingleObject(timer_event, wait_ms);
    }
    CloseHandle(timer_event);
    return 0;
}

} // namespace th105
