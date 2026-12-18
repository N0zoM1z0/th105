#include "network/transport/NetworkWinsockPeerRemoval.hpp"

// LTCG entry for the peer-removal TU: the lookup calls the out-of-line
// iterator increment, as the whole-program target does.
extern template void th105::NetworkPeerMap::_Mybase::const_iterator::_Inc();

#include "NetworkWinsockPeerRemoval.cpp"
