#include "library/NetworkReceivePeerTreeInsert.hpp"
#include "library/NetworkReceiveEndpointGrowth.hpp"

// Keep acceptance and its receive-loop caller in the same VC8 CIL object.
#include "NetworkWinsockReceiveThread.cpp"
#include "NetworkWinsockAccept.cpp"

// All three receive cases call the checked SDK accessor in the native image.
template __declspec(noinline) th105::NetworkReceivePeerMap::iterator::pointer
    th105::NetworkReceivePeerMap::iterator::operator->() const;

// The endpoint-list handler calls the checked range erase after validating the
// iterators, and push_back out of line.
typedef std::vector<th105::NetworkReceiveAddress16> ReceiveEndpointVector;
template __declspec(noinline) ReceiveEndpointVector::iterator
    ReceiveEndpointVector::erase(ReceiveEndpointVector::iterator, ReceiveEndpointVector::iterator);
template __declspec(noinline) void ReceiveEndpointVector::push_back(const th105::NetworkReceiveAddress16 &);
template __forceinline th105::NetworkReceiveAddress16 *stdext::unchecked_copy(
    th105::NetworkReceiveAddress16 *, th105::NetworkReceiveAddress16 *, th105::NetworkReceiveAddress16 *);
