#include "network/transport/NetworkWinsockPeerRemoval.hpp"

// Compiler-library context, excluded from authored progress. The peer lookup
// calls the multimap iterator increment out of line with a private receiver.
template __declspec(noinline) void th105::NetworkPeerMap::_Mybase::const_iterator::_Inc();
