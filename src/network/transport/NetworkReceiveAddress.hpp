#pragma once

namespace th105 {

struct NetworkSocketAddress {
    unsigned short family;
    unsigned short port;
    unsigned int address;
    unsigned char zero[8];
};

typedef char NetworkReceiveAddressSize[sizeof(NetworkSocketAddress) == 16 ? 1 : -1];

} // namespace th105
