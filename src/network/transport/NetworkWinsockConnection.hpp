#pragma once

#include "NetworkWinsockOwner.hpp"

namespace th105 {

// The worker copies the arguments before the starter leaves the stack frame.
struct NetworkConnectionHandoff {
    CNetworkUDP *owner;
    unsigned short size;
    const void *data;
    int copied;
};

typedef char NetworkConnectionHandoffLayout[
    sizeof(NetworkConnectionHandoff) == 16 &&
    offsetof(NetworkConnectionHandoff, size) == 4 &&
    offsetof(NetworkConnectionHandoff, data) == 8 &&
    offsetof(NetworkConnectionHandoff, copied) == 12 ? 1 : -1];

extern "C" unsigned long __stdcall network_winsock_connection_thread(void *parameter);

} // namespace th105
