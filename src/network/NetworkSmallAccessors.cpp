#include "network/transport/NetworkWinsockOwner.hpp"
#include "input/ReplayStorage.hpp"

template __declspec(noinline) void std::deque<unsigned short>::_Tidy();

namespace th105 {

int CNetworkUDP::status()
{
    return connection_state;
}

void ReplayStorageSlot::clear_controls()
{
    controls.clear();
}

} // namespace th105
