#pragma once

#include "NetworkReceiveAddress.hpp"
#include "NetworkUdpEvent.hpp"
#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockTrees.hpp"
#include "platform/BattleThreadHandle.hpp"

#include <deque>
#include <vector>

namespace th105 {

class CNetworkWinsock {
public:
    __forceinline CNetworkWinsock() {}
    virtual ~CNetworkWinsock();

    unsigned char reserved_004[0x24];
    unsigned int socket;
    unsigned char reserved_02c[0x30];
};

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
    void remove_peer(unsigned int slot);
    void shutdown();
    int send_client(const void *payload, unsigned int size,
        unsigned int timeout_ms, unsigned int *result);
    void send_server(unsigned int slot, const void *payload, unsigned int size,
        unsigned int timeout_ms, unsigned int *result);
    void send_loop();
    // 0x00412E10: open the socket on the port and start the workers.
    bool initialize(const NetworkProtocolKey *key, int port);
    // 0x00415340: send the join request to a host.
    char start_connection(const char *host, unsigned short port,
        const void *payload, unsigned short size);
    // 0x00415D50: the connection state (0 joined, 6 and 9 failures).
    int status();

private:
    NetworkPeerIndex0C::iterator find_peer(const NetworkReceiveAddress16 &address);

public:
    BattleThreadHandle worker_05c;
    BattleThreadHandle worker_064;
    BattleThreadHandle worker_06c;
    unsigned char running_074;
    unsigned char reserved_075[3];
    unsigned char *heap_buffer;
    unsigned short port;
    unsigned char reserved_07e[2];
    INetworkUDPEventProc *callback;
    CriticalSectionWrapper callback_lock;
    unsigned char reserved_0a0[0x20];
    NetworkReceiveAddress16 primary_endpoint;
    unsigned char reserved_0d0[4];
    unsigned int primary_missed_probes;
    unsigned char reserved_0d8[8];
    CriticalSectionWrapper endpoint_lock;
    NetworkPeerIndex0C peer_index;
    std::vector<NetworkPeerRecord20> records;
    unsigned int active_count;
    // A watcher relays to at most this many peers.
    unsigned int peer_limit;
    CriticalSectionWrapper peer_lock;
    BattleThreadHandle worker_13c;
    int connection_state;
    unsigned char reserved_148[4];
    std::vector<NetworkReceiveAddress16> endpoints_14c;
    NetworkPendingTree0C pending;
    std::deque<unsigned int> pending_tokens;
    NetworkUdpPacketHandleManager64 send_pool;
    void *send_ready_event;
    CriticalSectionWrapper send_queue_lock;
};

typedef char NetworkUdpTransportLayout[
    offsetof(CNetworkWinsock, socket) == 0x028 &&
    offsetof(CNetworkUDP, worker_05c) == 0x05c &&
    offsetof(CNetworkUDP, worker_064) == 0x064 &&
    offsetof(CNetworkUDP, worker_06c) == 0x06c &&
    offsetof(CNetworkUDP, running_074) == 0x074 &&
    offsetof(CNetworkUDP, callback) == 0x080 &&
    offsetof(CNetworkUDP, callback_lock) == 0x084 &&
    offsetof(CNetworkUDP, primary_endpoint) == 0x0c0 &&
    offsetof(CNetworkUDP, primary_missed_probes) == 0x0d4 &&
    offsetof(CNetworkUDP, endpoint_lock) == 0x0e0 &&
    offsetof(CNetworkUDP, peer_index) == 0x0fc &&
    offsetof(CNetworkUDP, records) == 0x108 &&
    offsetof(CNetworkUDP, active_count) == 0x118 &&
    offsetof(CNetworkUDP, peer_limit) == 0x11c &&
    offsetof(CNetworkUDP, peer_lock) == 0x120 &&
    offsetof(CNetworkUDP, worker_13c) == 0x13c &&
    offsetof(CNetworkUDP, connection_state) == 0x144 &&
    offsetof(CNetworkUDP, pending_tokens) == 0x168 &&
    offsetof(CNetworkUDP, send_pool) == 0x17c &&
    offsetof(CNetworkUDP, send_ready_event) == 0x1e0 &&
    offsetof(CNetworkUDP, send_queue_lock) == 0x1e4 ? 1 : -1];

} // namespace th105
