#include "NetworkWinsockTrees.hpp"
#include <vector>

// The growth and erase members stay out of line in _Assign_n.
typedef std::vector<th105::NetworkPeerRecord> InitializePeerVector;
extern template InitializePeerVector::iterator
    std::vector<th105::NetworkPeerRecord>::erase(InitializePeerVector::iterator,
                                                 InitializePeerVector::iterator);
extern template void
std::vector<th105::NetworkPeerRecord>::_Insert_n(InitializePeerVector::iterator,
                                                 InitializePeerVector::size_type,
                                                 const th105::NetworkPeerRecord &);

#include "NetworkWinsock.cpp"
