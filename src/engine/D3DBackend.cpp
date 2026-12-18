#include "D3DBackend.hpp"

namespace th105 {

void shutdown_d3d_backend()
{
    if (g_d3d_backend.swap_chain != 0) {
        g_d3d_backend.swap_chain->Release();
        g_d3d_backend.swap_chain = 0;
    }
    if (g_d3d_backend.device_020 != 0) {
        g_d3d_backend.device_020->Release();
        g_d3d_backend.device_020 = 0;
    }
    if (g_d3d_backend.direct3d != 0) {
        g_d3d_backend.direct3d->Release();
        g_d3d_backend.direct3d = 0;
    }
}

} // namespace th105
