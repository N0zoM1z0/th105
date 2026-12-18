#include "network/transport/NetworkSendState.hpp"
#include <deque>

template __declspec(noinline) void std::deque<short>::_Tidy();

namespace th105 {

int NetworkSendStateView::status()
{
    return status_144;
}

class NetworkReplayBufferView {
public:
    void reset_428b70();

private:
    unsigned char reserved_000[0x3c];
    std::deque<short> controls;
};

void NetworkReplayBufferView::reset_428b70()
{
    controls.clear();
}

} // namespace th105
