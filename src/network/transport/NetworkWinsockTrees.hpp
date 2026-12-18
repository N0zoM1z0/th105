#pragma once

#include <map>

namespace th105 {

// Peer lookup and removal establish the IP-key tree at owner+FC.
struct NetworkPeerRecord20;
typedef std::multimap<unsigned int, NetworkPeerRecord20 *> NetworkPeerIndex0C;

// Lifetime-only two-trivial-word tree view at +15C.
typedef std::map<unsigned int, unsigned int> NetworkPendingTree0C;

} // namespace th105
