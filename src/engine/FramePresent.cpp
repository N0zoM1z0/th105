#include "CRenderer.hpp"
#include "engine/FramePresent.hpp"

namespace th105 {

bool present_d3d_frame()
{
    if (!g_renderer.frame_pending_present)
        return false;

    if (TryEnterCriticalSection(
            &g_d3d_backend.native.native) <= 0)
        return false;

    if (g_d3d_backend.swap_chain->Present(0, 0, 0, 0, D3DPresentDoNotWait) != 0) {
        LeaveCriticalSection(
            &g_d3d_backend.native.native);
        return false;
    }

    g_renderer.frame_pending_present = 0;
    LeaveCriticalSection(
        &g_d3d_backend.native.native);
    return true;
}

} // namespace th105
