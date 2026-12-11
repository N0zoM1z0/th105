#include "NetworkInitializePeer.hpp"
#include <vector>

// The growth and erase members are out of line in the native _Assign_n.
typedef std::vector<th105::NetworkInitializePeer20> InitializePeerVector;
extern template InitializePeerVector::iterator
    std::vector<th105::NetworkInitializePeer20>::erase(
        InitializePeerVector::iterator, InitializePeerVector::iterator);
extern template void std::vector<th105::NetworkInitializePeer20>::_Insert_n(
    InitializePeerVector::iterator, InitializePeerVector::size_type,
    const th105::NetworkInitializePeer20 &);

#include "NetworkWinsockRuntime.cpp"
