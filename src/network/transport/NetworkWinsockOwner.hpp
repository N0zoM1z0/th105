#pragma once

#include "NetworkReceiveAddress.hpp"
#include "NetworkUdpEvent.hpp"
#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockTrees.hpp"

#include <deque>
#include <vector>

namespace th105 {

class CNetworkWinsock {
public:
    __forceinline CNetworkWinsock() {}
    virtual ~CNetworkWinsock();

    unsigned char reserved_004[0x58];
};

struct NetworkThreadHandleCtorView {
    NetworkThreadHandleCtorView() : handle_00(0) {}
    ~NetworkThreadHandleCtorView();

    void wait_for_exit();

    void *handle_00;
    unsigned long thread_id;
};

typedef NetworkUdpPacketCriticalSectionView NetworkCriticalSectionCtorView;

// The 16-byte protocol identifier both peers must present.
struct NetworkProtocolKey {
    int words[4];
};

class CNetworkUDP : public CNetworkWinsock {
public:
    CNetworkUDP();
    virtual ~CNetworkUDP();
    void publish_callback(INetworkUDPEventProc *callback);
    bool peer_disconnected(int slot);
    void shutdown_412fd0();
    // 0x00412E10: open the socket on the port and start the workers.
    bool initialize(const NetworkProtocolKey *key, int port);
    // 0x00415340: send the join request to a host.
    char start_connection(const char *host, unsigned short port,
        const void *payload, unsigned short size);
    // 0x00415D50: the connection state (0 joined, 6 and 9 failures).
    int status();

public:
    NetworkThreadHandleCtorView worker_05c;
    NetworkThreadHandleCtorView worker_064;
    NetworkThreadHandleCtorView worker_06c;
    unsigned char running_074;
    unsigned char reserved_075[3];
    unsigned char *heap_buffer;
    unsigned short port;
    unsigned char reserved_07e[2];
    INetworkUDPEventProc *callback;
    NetworkCriticalSectionCtorView callback_lock;
    unsigned char reserved_0a0[0x40];
    NetworkCriticalSectionCtorView critical_0e0;
    NetworkPeerIndex0C peer_index;
    std::vector<NetworkPeerRecord20> records;
    unsigned int active_count;
    // A watcher relays to at most this many peers.
    int peer_limit;
    NetworkCriticalSectionCtorView peer_lock;
    NetworkThreadHandleCtorView worker_13c;
    int connection_state;
    unsigned char reserved_148[4];
    std::vector<NetworkReceiveAddress16> endpoints_14c;
    NetworkPendingTree0C pending;
    std::deque<unsigned int> pending_tokens;
    NetworkUdpPacketHandleManager64 send_pool;
    void *event_1e0;
    NetworkCriticalSectionCtorView critical_1e4;
};

typedef char NetworkUdpQueryLayout[
    offsetof(CNetworkUDP, callback) == 0x080 &&
    offsetof(CNetworkUDP, callback_lock) == 0x084 &&
    offsetof(CNetworkUDP, records) == 0x108 &&
    offsetof(CNetworkUDP, peer_lock) == 0x120 &&
    offsetof(CNetworkUDP, connection_state) == 0x144 ? 1 : -1];

} // namespace th105
