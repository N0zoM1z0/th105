#include "engine/CriticalSectionWrapper.hpp"
#include "network/NetworkUdpPacketPool.hpp"
#include "network/NetworkWinsockPeerRemoval.hpp"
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

struct NetworkProbePeer20 {
    unsigned char endpoint_00[16];
    int slot_10;
    unsigned int probe_count;
    unsigned int unreviewed_18;
    unsigned int reported_value;
};

#pragma pack(push, 1)
struct NetworkProbeReport5 {
    unsigned char opcode_00;
    unsigned int capacity;
};
#pragma pack(pop)

struct NetworkUdpProbeWorkerView {
    unsigned char unreviewed_000[0x28];
    unsigned int socket_028;
    unsigned char unreviewed_02c[0x48];
    unsigned char running_074;
    unsigned char unreviewed_075[0x4b];
    unsigned char endpoint_0c0[16];
    unsigned char unreviewed_0d0[4];
    unsigned int probe_count;
    unsigned char unreviewed_0d8[8];
    CriticalSectionWrapper endpoint_lock_0e0;
    unsigned char unreviewed_0fc[0x0c];
    std::vector<NetworkProbePeer20> peers;
    unsigned int active_count;
    unsigned int limit;
    CriticalSectionWrapper peer_lock_120;
    unsigned char unreviewed_13c[8];
    unsigned int state_144;
};

static __forceinline void probe_peer(NetworkUdpProbeWorkerView &state, unsigned int slot,
    const NetworkProbeReport5 &report, void *timer_event, unsigned long wait_ms)
{
    NetworkUdpProbeWorkerView *const owner = &state;
    EnterCriticalSection(&owner->peer_lock_120.critical_section_04);
    if (owner->peers[slot].slot_10 != -1) {
        sendto(owner->socket_028, reinterpret_cast<const char *>(&report), 5, 0,
               owner->peers[slot].endpoint_00, 16);
        if (owner->peers[slot].probe_count++ >= 10)
            reinterpret_cast<NetworkWinsockPeerRemovalView *>(owner)->remove_peer(slot);
        LeaveCriticalSection(&owner->peer_lock_120.critical_section_04);
        WaitForSingleObject(timer_event, wait_ms);
    } else {
        LeaveCriticalSection(&owner->peer_lock_120.critical_section_04);
    }
}

extern "C" unsigned long __stdcall network_udp_service_thread_416f40(void *parameter)
{
    NetworkUdpProbeWorkerView *owner = static_cast<NetworkUdpProbeWorkerView *>(parameter);
    unsigned int slot;
    void *timer_event = CreateEventA(0, 0, 0, 0);
    NetworkUdpPacketStorage storage;
    NetworkProbeReport5 &report =
        *reinterpret_cast<NetworkProbeReport5 *>(storage.packet.payload_1c);
    report.opcode_00 = 4;
    while (owner->running_074) {
        const unsigned int active = owner->active_count;
        const unsigned long wait_ms = 500 / (active + 1) + 1;
        if (owner->limit < active)
            report.capacity = 0;
        else
            report.capacity = owner->limit - active;
        EnterCriticalSection(&owner->peer_lock_120.critical_section_04);
        for (slot = 0; slot < owner->peers.size(); ++slot) {
            if (owner->peers[slot].slot_10 != -1)
                report.capacity += owner->peers[slot].reported_value;
        }
        LeaveCriticalSection(&owner->peer_lock_120.critical_section_04);
        for (slot = 0; slot < owner->peers.size(); ++slot) {
            probe_peer(*owner, slot, report, timer_event, wait_ms);
        }
        EnterCriticalSection(&owner->endpoint_lock_0e0.critical_section_04);
        if (owner->state_144 == 0) {
            sendto(owner->socket_028, reinterpret_cast<const char *>(&report), 5, 0,
                   owner->endpoint_0c0, 16);
            if (owner->probe_count++ >= 10)
                owner->state_144 = 6;
        }
        LeaveCriticalSection(&owner->endpoint_lock_0e0.critical_section_04);
        WaitForSingleObject(timer_event, wait_ms);
    }
    CloseHandle(timer_event);
    return 0;
}

typedef char ProbePeerSize[sizeof(NetworkProbePeer20) == 0x20 ? 1 : -1];
typedef char ProbeSocketOffset[offsetof(NetworkUdpProbeWorkerView, socket_028) == 0x28 ? 1 : -1];
typedef char ProbeRunningOffset[offsetof(NetworkUdpProbeWorkerView, running_074) == 0x74 ? 1 : -1];
typedef char ProbeEndpointOffset[offsetof(NetworkUdpProbeWorkerView, endpoint_0c0) == 0xc0 ? 1 : -1];
typedef char ProbeCounterOffset[offsetof(NetworkUdpProbeWorkerView, probe_count) == 0xd4 ? 1 : -1];
typedef char ProbeEndpointLockOffset[offsetof(NetworkUdpProbeWorkerView, endpoint_lock_0e0) == 0xe0 ? 1 : -1];
typedef char ProbePeersOffset[offsetof(NetworkUdpProbeWorkerView, peers) == 0x108 ? 1 : -1];
typedef char ProbeCountOffset[offsetof(NetworkUdpProbeWorkerView, active_count) == 0x118 ? 1 : -1];
typedef char ProbeLimitOffset[offsetof(NetworkUdpProbeWorkerView, limit) == 0x11c ? 1 : -1];
typedef char ProbePeerLockOffset[offsetof(NetworkUdpProbeWorkerView, peer_lock_120) == 0x120 ? 1 : -1];
typedef char ProbeStateOffset[offsetof(NetworkUdpProbeWorkerView, state_144) == 0x144 ? 1 : -1];
} // namespace th105
