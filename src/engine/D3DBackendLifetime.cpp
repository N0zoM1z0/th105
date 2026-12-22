#include "D3DBackend.hpp"

namespace th105 {

D3DBackend::D3DBackend()
{
    direct3d = 0;
    device = 0;
    swap_chain = 0;
    unused_before_listeners = 0;
}

D3DBackend::~D3DBackend()
{
    shutdown_d3d_backend();
}

D3DBackend g_d3d_backend;

typedef char D3DBackendLifetimeSize[sizeof(D3DBackend) == 0x1b8 ? 1 : -1];

} // namespace th105
