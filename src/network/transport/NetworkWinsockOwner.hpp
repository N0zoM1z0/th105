#pragma once

#include "NetworkReceiveAddress.hpp"
#include "NetworkUdpEvent.hpp"
#include "NetworkUdpPacketPool.hpp"
#include "NetworkWinsockTrees.hpp"
#include "platform/BattleThreadHandle.hpp"

#include <deque>
#include <vector>

namespace th105 {

// CNetworkUDP::status().
enum TransportState {
    TransportConnected = 0,
    TransportIdle = 1,
    TransportContacting = 2,
    TransportJoinPending = 3,
    TransportFailed = 6,
    TransportRejected = 9,
};

// The code a rejecting host sends with TransportRejected.
enum HostRejectCode {
    HostRefusesWatching = 0,
    HostAllowsWatching = 1,
};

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
    unsigned short local_port;
    unsigned int socket;
    NetworkSocketAddress local_endpoint;
    NetworkSocketAddress published_endpoint;
    NetworkSocketAddress previous_endpoint;
};

class CNetworkUDP : public CNetworkWinsock {
public:
    CNetworkUDP();
    virtual ~CNetworkUDP();
    void set_event_listener(INetworkUDPEventProc *callback);
    bool peer_disconnected(int slot);
    void remove_peer(unsigned int slot);
    void shutdown();
    int send_client(const void *payload, unsigned int size, unsigned int timeout_ms,
                    unsigned int *result);
    void send_server(unsigned int slot, const void *payload, unsigned int size,
                     unsigned int timeout_ms, unsigned int *result);
    void send_loop();
    void receive_loop();
    // 0x00412E10: open the socket on the port and start the workers.
    bool initialize(const NetworkProtocolKey *key, int port);
    // 0x00415340: send the join request to a host.
    bool start_connection(const char *host, unsigned short port, const void *payload,
                          unsigned short size);
    // 0x00415D50: the connection state (0 joined, 6 and 9 failures).
    int status();

private:
    NetworkPeerIndex::iterator find_peer(const NetworkSocketAddress &address);

public:
    BattleThreadHandle send_worker;
    BattleThreadHandle receive_worker;
    BattleThreadHandle probe_worker;
    unsigned char running;
    unsigned char *request_data;
    unsigned short request_size;
    INetworkUDPEventProc *callback;
    CCriticalSection callback_lock;
    NetworkSocketAddress connection_endpoint;
    unsigned char unused_endpoint_storage[0x10];
    NetworkSocketAddress primary_endpoint;
    unsigned char unused_after_primary_endpoint[4];
    unsigned int primary_missed_probes;
    unsigned char unused_after_missed_probes[4];
    unsigned int primary_reported_capacity;
    CCriticalSection endpoint_lock;
    NetworkPeerIndex peer_index;
    std::vector<NetworkPeerRecord> records;
    unsigned int active_count;
    // A watcher relays to at most this many peers.
    unsigned int peer_limit;
    CCriticalSection peer_lock;
    BattleThreadHandle connection_worker;
    int connection_state;
    unsigned int endpoint_index;
    std::vector<NetworkSocketAddress> endpoints;
    NetworkPendingTree pending;
    std::deque<unsigned int> pending_tokens;
    NetworkUdpPacketHandleManager send_pool;
    void *send_ready_event;
    CCriticalSection send_queue_lock;
};

typedef char
    NetworkUdpTransportLayout[offsetof(CNetworkWinsock, outbound_protocol) == 0x004 &&
                                      offsetof(CNetworkWinsock, alternate_protocol) == 0x014 &&
                                      offsetof(CNetworkWinsock, local_port) == 0x024 &&
                                      offsetof(CNetworkWinsock, socket) == 0x028 &&
                                      offsetof(CNetworkWinsock, local_endpoint) == 0x02c &&
                                      offsetof(CNetworkWinsock, published_endpoint) == 0x03c &&
                                      offsetof(CNetworkWinsock, previous_endpoint) == 0x04c &&
                                      offsetof(CNetworkUDP, send_worker) == 0x05c &&
                                      offsetof(CNetworkUDP, receive_worker) == 0x064 &&
                                      offsetof(CNetworkUDP, probe_worker) == 0x06c &&
                                      offsetof(CNetworkUDP, running) == 0x074 &&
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
                                      offsetof(CNetworkUDP, endpoints) == 0x14c &&
                                      offsetof(CNetworkUDP, pending_tokens) == 0x168 &&
                                      offsetof(CNetworkUDP, send_pool) == 0x17c &&
                                      offsetof(CNetworkUDP, send_ready_event) == 0x1e0 &&
                                      offsetof(CNetworkUDP, send_queue_lock) == 0x1e4
                                  ? 1
                                  : -1];

} // namespace th105
