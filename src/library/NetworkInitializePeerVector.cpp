#include "network/transport/NetworkWinsockTrees.hpp"
#include <vector>

typedef std::vector<th105::NetworkPeerRecord20> InitializePeerVector;
// The linked UDP initializer uses these separate CIL instantiations.
template InitializePeerVector::iterator
    std::vector<th105::NetworkPeerRecord20>::erase(
        InitializePeerVector::iterator, InitializePeerVector::iterator);
template void std::vector<th105::NetworkPeerRecord20>::_Insert_n(
    InitializePeerVector::iterator, InitializePeerVector::size_type,
    const th105::NetworkPeerRecord20 &);
