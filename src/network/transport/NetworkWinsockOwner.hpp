#pragma once

#include "NetworkReceiveAddress.hpp"
#include "NetworkUdpEvent.hpp"
#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockTrees.hpp"
#include "platform/BattleThreadHandle.hpp"

#include <deque>
#include <vector>

namespace th105 {

// The 16-byte protocol identifier both peers must present.
struct NetworkProtocolKey {
    int words[4];
};

class CNetworkWinsock {
public:
    __forceinline CNetworkWinsock() {}
    virtual ~CNetworkWinsock();

    NetworkProtocolKey outbound_protocol;
    NetworkProtocolKey alternate_protocol;
    unsigned short word_024;
    unsigned char reserved_026[2];
    unsigned int socket;
    NetworkReceiveAddress16 local_endpoint;
    NetworkReceiveAddress16 published_endpoint;
    NetworkReceiveAddress16 previous_endpoint;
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
    void receive_loop();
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
    BattleThreadHandle send_worker;
    BattleThreadHandle receive_worker;
    BattleThreadHandle probe_worker;
    unsigned char running_074;
    unsigned char reserved_075[3];
    unsigned char *request_data;
    unsigned short request_size;
    unsigned char reserved_07e[2];
    INetworkUDPEventProc *callback;
    CriticalSectionWrapper callback_lock;
    NetworkReceiveAddress16 connection_endpoint;
    unsigned char reserved_0b0[0x10];
    NetworkReceiveAddress16 primary_endpoint;
    unsigned char reserved_0d0[4];
    unsigned int primary_missed_probes;
    unsigned char reserved_0d8[4];
    unsigned int primary_reported_capacity;
    CriticalSectionWrapper endpoint_lock;
    NetworkPeerIndex0C peer_index;
    std::vector<NetworkPeerRecord20> records;
    unsigned int active_count;
    // A watcher relays to at most this many peers.
    unsigned int peer_limit;
    CriticalSectionWrapper peer_lock;
    BattleThreadHandle connection_worker;
    int connection_state;
    unsigned int endpoint_index;
    std::vector<NetworkReceiveAddress16> endpoints_14c;
    NetworkPendingTree0C pending;
    std::deque<unsigned int> pending_tokens;
    NetworkUdpPacketHandleManager64 send_pool;
    void *send_ready_event;
    CriticalSectionWrapper send_queue_lock;
};

typedef char NetworkUdpTransportLayout[
    offsetof(CNetworkWinsock, outbound_protocol) == 0x004 &&
    offsetof(CNetworkWinsock, alternate_protocol) == 0x014 &&
    offsetof(CNetworkWinsock, word_024) == 0x024 &&
    offsetof(CNetworkWinsock, socket) == 0x028 &&
    offsetof(CNetworkWinsock, local_endpoint) == 0x02c &&
    offsetof(CNetworkWinsock, published_endpoint) == 0x03c &&
    offsetof(CNetworkWinsock, previous_endpoint) == 0x04c &&
    offsetof(CNetworkUDP, send_worker) == 0x05c &&
    offsetof(CNetworkUDP, receive_worker) == 0x064 &&
    offsetof(CNetworkUDP, probe_worker) == 0x06c &&
    offsetof(CNetworkUDP, running_074) == 0x074 &&
    offsetof(CNetworkUDP, request_data) == 0x078 &&
    offsetof(CNetworkUDP, request_size) == 0x07c &&
    offsetof(CNetworkUDP, callback) == 0x080 &&
    offsetof(CNetworkUDP, callback_lock) == 0x084 &&
    offsetof(CNetworkUDP, connection_endpoint) == 0x0a0 &&
    offsetof(CNetworkUDP, primary_endpoint) == 0x0c0 &&
    offsetof(CNetworkUDP, primary_missed_probes) == 0x0d4 &&
    offsetof(CNetworkUDP, primary_reported_capacity) == 0x0dc &&
    offsetof(CNetworkUDP, endpoint_lock) == 0x0e0 &&
    offsetof(CNetworkUDP, peer_index) == 0x0fc &&
    offsetof(CNetworkUDP, records) == 0x108 &&
    offsetof(CNetworkUDP, active_count) == 0x118 &&
    offsetof(CNetworkUDP, peer_limit) == 0x11c &&
    offsetof(CNetworkUDP, peer_lock) == 0x120 &&
    offsetof(CNetworkUDP, connection_worker) == 0x13c &&
    offsetof(CNetworkUDP, connection_state) == 0x144 &&
    offsetof(CNetworkUDP, endpoint_index) == 0x148 &&
    offsetof(CNetworkUDP, endpoints_14c) == 0x14c &&
    offsetof(CNetworkUDP, pending_tokens) == 0x168 &&
    offsetof(CNetworkUDP, send_pool) == 0x17c &&
    offsetof(CNetworkUDP, send_ready_event) == 0x1e0 &&
    offsetof(CNetworkUDP, send_queue_lock) == 0x1e4 ? 1 : -1];

} // namespace th105
