#include "D3DBackendListenerRuntime.hpp"
#include <algorithm>
namespace th105 {
void D3DBackend::register_reset_listener(IRestore *listener)
{
    native.enter();
    std::list<IRestore *>::iterator found =
        std::find(reset_listeners.begin(), reset_listeners.end(), listener);
    if (found == reset_listeners.end())
        reset_listeners.push_back(listener);
    native.leave();
}
}
