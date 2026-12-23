#include "NetworkWinsockTrees.hpp"
#include <deque>

// The deque and tree cleanups are also reached from the unwind map.
extern template std::deque<unsigned int>::~deque();
extern template void th105::NetworkPeerIndex::_Mybase::_Tidy();
extern template void th105::NetworkPendingTree::_Mybase::_Tidy();

// The transport locks.
#include "engine/CCriticalSection.cpp"
#include "NetworkWinsockConstructor.cpp"
