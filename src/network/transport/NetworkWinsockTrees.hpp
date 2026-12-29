#pragma once

#include "NetworkReceiveAddress.hpp"

#include <map>
#include <stddef.h>

namespace th105 {

struct NetworkPeerRecord {
    NetworkSocketAddress endpoint;
    int slot; // -1 means the entry is unused.
    unsigned int missed_probes;
    unsigned int admission_code;
    unsigned int reported_capacity;
};

typedef char NetworkPeerRecordLayout[sizeof(NetworkPeerRecord) == 0x20 &&
                                             offsetof(NetworkPeerRecord, slot) == 0x10 &&
                                             offsetof(NetworkPeerRecord, missed_probes) == 0x14 &&
                                             offsetof(NetworkPeerRecord, admission_code) == 0x18 &&
                                             offsetof(NetworkPeerRecord, reported_capacity) == 0x1c
                                         ? 1
                                         : -1];

// The address-keyed tree points into the peer vector.
typedef std::multimap<unsigned int, NetworkPeerRecord *> NetworkPeerIndex;

// Lifetime-only two-trivial-word tree view at +15C.
typedef std::map<unsigned int, unsigned int> NetworkPendingTree;

} // namespace th105
