#pragma once

#include <stddef.h>

namespace th105 {

// The initializer sets slot_10 before the SDK copies this peer record.
struct NetworkInitializePeer20 {
    unsigned char endpoint_00[16];
    int slot_10;
    unsigned char unreviewed_14[12];
};

typedef char InitializePeerLayout[
    sizeof(NetworkInitializePeer20) == 0x20 &&
    offsetof(NetworkInitializePeer20, slot_10) == 0x10 ? 1 : -1];

} // namespace th105
