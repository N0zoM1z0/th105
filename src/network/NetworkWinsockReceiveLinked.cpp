// Keep acceptance and its receive-loop caller in the same VC8 CIL object.
#include "NetworkWinsockReceiveThread.cpp"
#include "NetworkWinsockAccept.cpp"

// All three receive cases call the checked SDK accessor in the native image.
template __declspec(noinline) th105::NetworkReceivePeerMap::iterator::pointer
    th105::NetworkReceivePeerMap::iterator::operator->() const;
