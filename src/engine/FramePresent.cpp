#include "RenderModeManager.hpp"

namespace th105 {

bool present_d3d_frame()
{
    if (!g_render_mode_manager.frame_pending_present)
        return false;

    if (TryEnterCriticalSection(
            &g_d3d_backend.critical_section_000.critical_section_04) <= 0)
        return false;

    if (g_d3d_backend.swap_chain->Present(0, 0, 0, 0, D3DPresentDoNotWait) != 0) {
        LeaveCriticalSection(
            &g_d3d_backend.critical_section_000.critical_section_04);
        return false;
    }

    g_render_mode_manager.frame_pending_present = 0;
    LeaveCriticalSection(
        &g_d3d_backend.critical_section_000.critical_section_04);
    return true;
}

} // namespace th105
