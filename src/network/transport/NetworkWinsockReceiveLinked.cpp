#include "library/NetworkReceivePeerTreeInsert.hpp"
#include "library/NetworkReceiveEndpointGrowth.hpp"

// Keep acceptance and its receive-loop caller in the same VC8 CIL object.
#include "NetworkWinsockReceiveThread.cpp"
#include "NetworkWinsockAccept.cpp"

// All three receive cases call the checked SDK accessor in the native image.
template __declspec(noinline) th105::NetworkPeerIndex::iterator::pointer
    th105::NetworkPeerIndex::iterator::operator->() const;

// The endpoint-list handler calls the checked range erase after validating the
// iterators, and push_back out of line.
typedef std::vector<th105::NetworkSocketAddress> ReceiveEndpointVector;
template __declspec(noinline) ReceiveEndpointVector::iterator
    ReceiveEndpointVector::erase(ReceiveEndpointVector::iterator, ReceiveEndpointVector::iterator);
template __declspec(noinline) void ReceiveEndpointVector::push_back(const th105::NetworkSocketAddress &);
template __forceinline th105::NetworkSocketAddress *stdext::unchecked_copy(
    th105::NetworkSocketAddress *, th105::NetworkSocketAddress *, th105::NetworkSocketAddress *);
