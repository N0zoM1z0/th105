#include "D3DBackendListenerRuntime.hpp"
#include <algorithm>

namespace th105 {
// Both native shutdown paths call this shared stack-argument entry.
extern "C" __declspec(noinline) void __stdcall remove_reset_listener(DeviceResetListener *listener)
{
    D3DBackendListenerRuntimeView *backend = d3d_backend_listener_runtime();
    backend->critical_section_000.enter();
    std::list<DeviceResetListener *>::iterator found =
        std::find(backend->reset_listeners_1ac.begin(), backend->reset_listeners_1ac.end(), listener);
    if (found != backend->reset_listeners_1ac.end())
        backend->reset_listeners_1ac.erase(found);
    backend->critical_section_000.leave();
}
}
