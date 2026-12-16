#pragma once

#include "NetworkUdpEvent.hpp"
#include "../engine/CriticalSectionWrapper.hpp"
#include "platform/BattleThreadHandle.hpp"

#include <map>
#include <vector>

namespace th105 {

struct NetworkPeerAddress16 {
    unsigned short family_00;
    unsigned short port_02;
    unsigned int address_04;
    unsigned char reserved_08[8];
};

struct NetworkPeerRecord20 {
    NetworkPeerAddress16 endpoint_00;
    int slot_10;
    unsigned int counter_14;
    unsigned int unknown_18;
    unsigned int unknown_1c;
};

typedef std::multimap<unsigned int, NetworkPeerRecord20 *> NetworkPeerMap;


// Socket prefix shared by endpoint lookup, peer removal and shutdown.
struct NetworkWinsockPeerRemovalView {
    NetworkPeerMap::iterator find_peer(const NetworkPeerAddress16 &address);
    void remove_peer(unsigned int slot);
    void shutdown_412fd0();

    unsigned char unreviewed_000[0x28];
    unsigned int socket_028;
    unsigned char unreviewed_02c[0x30];
    BattleThreadHandle worker_05c;
    BattleThreadHandle worker_064;
    BattleThreadHandle worker_06c;
    unsigned char running_074;
    unsigned char reserved_075[3];
    unsigned char *heap_buffer_078;
    unsigned char reserved_07c[4];
    INetworkUDPEventProc *callback_080;
    CriticalSectionWrapper callback_lock_084;
    unsigned char unreviewed_0a0[0x20];
    NetworkPeerAddress16 endpoint_0c0;
    unsigned char unreviewed_0d0[0x10];
    CriticalSectionWrapper endpoint_lock_0e0;
    NetworkPeerMap peers_0fc;
    std::vector<NetworkPeerRecord20> records_108;
    unsigned int active_count_118;
    unsigned char unreviewed_11c[4];
    CriticalSectionWrapper peer_lock_120;
    BattleThreadHandle worker_13c;
    unsigned int state_144;
    unsigned char reserved_148[0x98];
    void *event_1e0;
};

typedef char NetworkShutdownOffsets[
    offsetof(NetworkWinsockPeerRemovalView, socket_028) == 0x28 &&
    offsetof(NetworkWinsockPeerRemovalView, running_074) == 0x74 &&
    offsetof(NetworkWinsockPeerRemovalView, endpoint_0c0) == 0xc0 &&
    offsetof(NetworkWinsockPeerRemovalView, endpoint_lock_0e0) == 0xe0 &&
    offsetof(NetworkWinsockPeerRemovalView, worker_13c) == 0x13c &&
    offsetof(NetworkWinsockPeerRemovalView, state_144) == 0x144 &&
    offsetof(NetworkWinsockPeerRemovalView, event_1e0) == 0x1e0 ? 1 : -1];

} // namespace th105
