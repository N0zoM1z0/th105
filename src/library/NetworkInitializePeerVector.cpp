#include "network/transport/NetworkWinsockTrees.hpp"
#include <vector>

typedef std::vector<th105::NetworkPeerRecord> InitializePeerVector;
// Instantiations used by the UDP initializer.
template InitializePeerVector::iterator
    std::vector<th105::NetworkPeerRecord>::erase(InitializePeerVector::iterator,
                                                 InitializePeerVector::iterator);
template void std::vector<th105::NetworkPeerRecord>::_Insert_n(InitializePeerVector::iterator,
                                                               InitializePeerVector::size_type,
                                                               const th105::NetworkPeerRecord &);
