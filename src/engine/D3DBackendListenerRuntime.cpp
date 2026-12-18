#include "D3DBackendListenerRuntime.hpp"
#include <algorithm>
namespace th105 {
void D3DBackendListenerRuntimeView::register_reset_listener(DeviceResetListener *listener)
{
    critical_section_000.enter();
    std::list<DeviceResetListener *>::iterator found =
        std::find(reset_listeners.begin(), reset_listeners.end(), listener);
    if (found == reset_listeners.end())
        reset_listeners.push_back(listener);
    critical_section_000.leave();
}
}
