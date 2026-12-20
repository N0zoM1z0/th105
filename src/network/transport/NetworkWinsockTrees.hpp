#pragma once

#include <map>
#include <stddef.h>

namespace th105 {

struct NetworkPeerAddress16 {
    unsigned short family_00;
    unsigned short port_02;
    unsigned int address_04;
    unsigned char reserved_08[8];
};

struct NetworkPeerRecord20 {
    NetworkPeerAddress16 endpoint_00;
    int slot_10; // -1 means the entry is unused.
    unsigned int missed_probes;
    unsigned int unknown_18;
    unsigned int unknown_1c;
};

typedef char NetworkPeerRecordLayout[
    sizeof(NetworkPeerRecord20) == 0x20 &&
    offsetof(NetworkPeerRecord20, slot_10) == 0x10 &&
    offsetof(NetworkPeerRecord20, missed_probes) == 0x14 ? 1 : -1];

// The address-keyed tree points into the peer vector.
typedef std::multimap<unsigned int, NetworkPeerRecord20 *> NetworkPeerIndex0C;

// Lifetime-only two-trivial-word tree view at +15C.
typedef std::map<unsigned int, unsigned int> NetworkPendingTree0C;

} // namespace th105
