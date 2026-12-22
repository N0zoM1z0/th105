#include "network/transport/NetworkWinsockProcess.cpp"

#include <new>
#include "network/transport/NetworkWinsockOwner.hpp"
#include <vector>
#include <deque>
#include <stdlib.h>
#include <stddef.h>
#include "platform/Win32Constants.hpp"

namespace th105 {
// Focused linked units bind these literals to the canonical PE addresses.
#ifdef TH105_LINK_NATIVE_GAME
extern "C" const char network_udp_socket_error[] =
    "\x83\x5c\x83\x50\x83\x62\x83\x67\x82\xcc\x8f\x89\x8a\xfa\x89\xbb\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
extern "C" const char network_udp_bind_error[] =
    "bind\x82\xc9\x8e\xb8\x94\x73\x82\xb5\x82\xdc\x82\xb5\x82\xbd";
#else
extern "C" const char network_udp_socket_error[];
extern "C" const char network_udp_bind_error[];
#endif
extern "C" unsigned long __stdcall network_winsock_send_thread(void *owner);
extern "C" unsigned long __stdcall network_winsock_receive_thread(void *owner);
extern "C" unsigned long __stdcall network_udp_service_thread(void *owner);

static bool __stdcall bind_udp_socket(CNetworkUDP *owner, int port);

bool CNetworkUDP::initialize(const NetworkProtocolKey *key, int port)
{
    connection_state = TransportIdle;
    peer_limit = 16;
    NetworkPeerRecord peer;
    peer.slot = -1;
    records.assign(16, peer);
    active_count = 0;
    outbound_protocol = *key;
    alternate_protocol = *key;
    if (!network_winsock_acquire())
        return false;
    socket = ::socket(AF_INET, SOCK_DGRAM, 0);
    if (socket == INVALID_SOCKET) {
        show_winsock_error(network_udp_socket_error);
        network_winsock_release();
        return false;
    }
    if (!bind_udp_socket(this, port)) {
        network_winsock_release();
        return false;
    }
    if (request_data != 0) {
        delete[] request_data;
        request_data = 0;
    }
    running = 1;
    pending_tokens.clear();
    send_worker.start(network_winsock_send_thread, this);
    SetThreadPriority(send_worker.native_handle(), Win32ThreadPriorityTimeCritical);
    receive_worker.start(network_winsock_receive_thread, this);
    SetThreadPriority(receive_worker.native_handle(), Win32ThreadPriorityTimeCritical);
    probe_worker.start(network_udp_service_thread, this);
    return true;
}

static bool __stdcall bind_udp_socket(CNetworkUDP *owner, int port)
{
    owner->local_endpoint.family = AF_INET;
    owner->local_endpoint.port = htons(static_cast<unsigned short>(port));
    owner->local_endpoint.address = INADDR_ANY;
    if (bind(owner->socket, reinterpret_cast<const sockaddr *>(&owner->local_endpoint),
             sizeof(owner->local_endpoint)) == SOCKET_ERROR) {
        show_winsock_error(network_udp_bind_error);
        return false;
    }
    return true;
}

} // namespace th105
