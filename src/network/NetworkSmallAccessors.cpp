#include "network/transport/NetworkSendState.hpp"
#include "input/ReplayStorage.hpp"

template __declspec(noinline) void std::deque<unsigned short>::_Tidy();

namespace th105 {

int NetworkSendStateView::status()
{
    return status_144;
}

void ReplayStorageSlot::clear_controls()
{
    controls.clear();
}

} // namespace th105
