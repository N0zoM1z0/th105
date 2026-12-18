#include "NetworkWinsockTrees.hpp"
#include <deque>

// Keep the real token deque cleanup in COFF and the tree cleanups in their
// own CIL input. These are also reached from the constructor's unwind map.
extern template std::deque<unsigned int>::~deque();
extern template void th105::NetworkPeerIndex0C::_Mybase::_Tidy();
extern template void th105::NetworkPendingTree0C::_Mybase::_Tidy();

#include "NetworkWinsockConstructorRuntime.cpp"
