#pragma once

#include "engine/CriticalSectionWrapper.hpp"
#include "network/transport/NetworkReceiveAddress.hpp"
#include "network/transport/NetworkUdpEvent.hpp"
#include <map>
#include <vector>

namespace th105 {

extern "C" __declspec(dllimport) int __stdcall GetExitCodeThread(
    void *thread, unsigned long *exit_code);

struct NetworkReceiveWorker8 {
    bool is_running()
    {
        if (handle_00 != 0) {
            unsigned long exit_code;
            GetExitCodeThread(handle_00, &exit_code);
            return exit_code == 259;
        }
        return false;
    }
    void *handle_00;
    unsigned long thread_id;
};

struct NetworkReceivePeer20 {
    NetworkReceiveAddress16 endpoint_00;
    int slot_10;
    unsigned int probe_count;
    unsigned int response_code_18;
    unsigned int reported_value;
};
typedef std::multimap<unsigned int, NetworkReceivePeer20 *> NetworkReceivePeerMap;

class NetworkWinsockReceiveView {
public:
    void receive_loop();
    char start_connection(const char *endpoint, unsigned short port,
                          const void *packet, unsigned short size);

    unsigned char unreviewed_000[4];
    unsigned char key_004[16];
    unsigned char key_014[16];
    unsigned short word_024;
    unsigned char unreviewed_026[2];
    unsigned int socket_028;
    unsigned char unreviewed_02c[0x10];
    NetworkReceiveAddress16 published_endpoint;
    NetworkReceiveAddress16 previous_endpoint;
    unsigned char unreviewed_05c[0x18];
    unsigned char running_074;
    unsigned char unreviewed_075[3];
    unsigned char *request_data;
    unsigned short request_size;
    unsigned char unreviewed_07e[2];
    INetworkUDPEventProc *callback_080;
    CriticalSectionWrapper callback_lock;
    NetworkReceiveAddress16 connection_endpoint;
    unsigned char unreviewed_0b0[0x10];
    NetworkReceiveAddress16 primary_endpoint;
    unsigned char unreviewed_0d0[4];
    unsigned int probe_count;
    unsigned char unreviewed_0d8[4];
    unsigned int reported_value;
    CriticalSectionWrapper endpoint_lock;
    NetworkReceivePeerMap peers_0fc;
    std::vector<NetworkReceivePeer20> peer_records;
    unsigned int active_count;
    unsigned int peer_limit;
    CriticalSectionWrapper peer_lock;
    NetworkReceiveWorker8 connection_worker;
    unsigned int state_144;
    unsigned int marker;
    std::vector<NetworkReceiveAddress16> endpoints_14c;
};

struct NetworkConnectionHandoff10 {
    NetworkWinsockReceiveView *owner_00;
    unsigned short size_04;
    const void *data_08;
    int copied;
};
extern "C" unsigned long __stdcall network_winsock_connection_thread(void *parameter);

} // namespace th105
