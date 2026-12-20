#pragma once

#include "NetworkReceiveAddress.hpp"

#include <map>
#include <stddef.h>

namespace th105 {

struct NetworkPeerRecord20 {
    NetworkReceiveAddress16 endpoint_00;
    int slot_10; // -1 means the entry is unused.
    unsigned int missed_probes;
    unsigned int admission_code;
    unsigned int reported_capacity;
};

typedef char NetworkPeerRecordLayout[
    sizeof(NetworkPeerRecord20) == 0x20 &&
    offsetof(NetworkPeerRecord20, slot_10) == 0x10 &&
    offsetof(NetworkPeerRecord20, missed_probes) == 0x14 &&
    offsetof(NetworkPeerRecord20, admission_code) == 0x18 &&
    offsetof(NetworkPeerRecord20, reported_capacity) == 0x1c ? 1 : -1];

// The address-keyed tree points into the peer vector.
typedef std::multimap<unsigned int, NetworkPeerRecord20 *> NetworkPeerIndex0C;

// Lifetime-only two-trivial-word tree view at +15C.
typedef std::map<unsigned int, unsigned int> NetworkPendingTree0C;

} // namespace th105
