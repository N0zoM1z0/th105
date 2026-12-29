#include "network/transport/NetworkWinsockOwner.hpp"

// The lookup calls the iterator increment out of line.
extern template void th105::NetworkPeerIndex::_Mybase::const_iterator::_Inc();

#include "NetworkWinsockPeerRemoval.cpp"
