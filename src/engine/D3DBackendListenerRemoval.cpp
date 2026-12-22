#include "D3DBackendListenerRuntime.hpp"
#include <algorithm>

namespace th105 {
// Both native shutdown paths call this shared stack-argument entry.
extern "C" __declspec(noinline) void __stdcall remove_reset_listener(IRestore *listener)
{
    D3DBackend *backend = &g_d3d_backend;
    backend->native.enter();
    std::list<IRestore *>::iterator found =
        std::find(backend->reset_listeners.begin(), backend->reset_listeners.end(), listener);
    if (found != backend->reset_listeners.end())
        backend->reset_listeners.erase(found);
    backend->native.leave();
}
}
