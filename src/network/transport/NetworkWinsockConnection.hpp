#pragma once

#include "NetworkWinsockOwner.hpp"

namespace th105 {

// The worker copies the arguments before the starter leaves the stack frame.
struct NetworkConnectionHandoff10 {
    CNetworkUDP *owner;
    unsigned short size;
    const void *data;
    int copied;
};

typedef char NetworkConnectionHandoffLayout[
    sizeof(NetworkConnectionHandoff10) == 16 &&
    offsetof(NetworkConnectionHandoff10, size) == 4 &&
    offsetof(NetworkConnectionHandoff10, data) == 8 &&
    offsetof(NetworkConnectionHandoff10, copied) == 12 ? 1 : -1];

extern "C" unsigned long __stdcall network_winsock_connection_thread(void *parameter);

} // namespace th105
