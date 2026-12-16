#include "NetworkSendState.hpp"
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
    std::deque<short> controls_03c;
};

void NetworkReplayBufferView::reset_428b70()
{
    controls_03c.clear();
}

} // namespace th105
