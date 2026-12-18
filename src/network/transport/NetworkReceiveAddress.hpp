#pragma once

namespace th105 {

struct NetworkReceiveAddress16 {
    unsigned short family_00;
    unsigned short port_02;
    unsigned int address_04;
    unsigned char unreviewed_08[8];
};

typedef char NetworkReceiveAddressSize[sizeof(NetworkReceiveAddress16) == 16 ? 1 : -1];

} // namespace th105
