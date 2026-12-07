#pragma once

#include "engine/CriticalSectionWrapper.hpp"
#include "network/NetworkReceiveAddress.hpp"
#include "network/NetworkUdpEvent.hpp"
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
    unsigned long thread_id_04;
};

struct NetworkReceivePeer20 {
    NetworkReceiveAddress16 endpoint_00;
    int slot_10;
    unsigned int probe_count_14;
    unsigned int response_code_18;
    unsigned int reported_value_1c;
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
    NetworkReceiveAddress16 published_endpoint_03c;
    NetworkReceiveAddress16 previous_endpoint_04c;
    unsigned char unreviewed_05c[0x18];
    unsigned char running_074;
    unsigned char unreviewed_075[3];
    unsigned char *request_data_078;
    unsigned short request_size_07c;
    unsigned char unreviewed_07e[2];
    INetworkUDPEventProc *callback_080;
    CriticalSectionWrapper callback_lock_084;
    NetworkReceiveAddress16 connection_endpoint_0a0;
    unsigned char unreviewed_0b0[0x10];
    NetworkReceiveAddress16 primary_endpoint_0c0;
    unsigned char unreviewed_0d0[4];
    unsigned int probe_count_0d4;
    unsigned char unreviewed_0d8[4];
    unsigned int reported_value_0dc;
    CriticalSectionWrapper endpoint_lock_0e0;
    NetworkReceivePeerMap peers_0fc;
    std::vector<NetworkReceivePeer20> peer_records_108;
    unsigned int active_count_118;
    unsigned int peer_limit_11c;
    CriticalSectionWrapper peer_lock_120;
    NetworkReceiveWorker8 connection_worker_13c;
    unsigned int state_144;
    unsigned int marker_148;
    std::vector<NetworkReceiveAddress16> endpoints_14c;
};

struct NetworkConnectionHandoff10 {
    NetworkWinsockReceiveView *owner_00;
    unsigned short size_04;
    const void *data_08;
    int copied_0c;
};
extern "C" unsigned long __stdcall network_winsock_connection_thread(void *parameter);

} // namespace th105
