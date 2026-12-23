#include "engine/CRenderer.hpp"
#include "engine/D3DBackendReset.hpp"
#include <windows.h>
namespace th105 {

bool reset_application_d3d_device()
{
    if (!g_d3d_backend.direct3d || !g_d3d_backend.device ||
        g_d3d_backend.cooperative_result == D3DDeviceLost)
        return false;
    g_d3d_backend.presentation.back_buffer_format = g_d3d_backend.presentation.windowed
                                                        ? g_d3d_backend.adapter_display_mode.format
                                                        : D3DFormatX8R8G8B8;
    EnterCriticalSection(&g_d3d_backend.native.native);
    for (std::list<IRestore *>::iterator it = g_d3d_backend.reset_listeners.begin();
         it != g_d3d_backend.reset_listeners.end(); ++it)
        (*it)->on_device_lost();
    if (g_d3d_backend.swap_chain) {
        g_d3d_backend.swap_chain->Release();
        g_d3d_backend.swap_chain = 0;
    }
    if (g_d3d_backend.device->Reset(&g_d3d_backend.presentation) < 0) {
        LeaveCriticalSection(&g_d3d_backend.native.native);
        return false;
    }
    g_d3d_backend.device->GetSwapChain(0, &g_d3d_backend.swap_chain);
    for (std::list<IRestore *>::iterator it = g_d3d_backend.reset_listeners.begin();
         it != g_d3d_backend.reset_listeners.end(); ++it)
        (*it)->on_device_reset();
    LeaveCriticalSection(&g_d3d_backend.native.native);
    return true;
}

void toggle_application_window_mode()
{
    g_d3d_backend.presentation.windowed = !g_d3d_backend.presentation.windowed;
    if (!reset_application_d3d_device()) {
        g_d3d_backend.presentation.windowed = !g_d3d_backend.presentation.windowed;
        return;
    }
    if (g_d3d_backend.presentation.windowed) {
        int width = g_d3d_backend.presentation.back_buffer_width + GetSystemMetrics(SM_CXBORDER) +
                    GetSystemMetrics(SM_CXDLGFRAME) + GetSystemMetrics(SM_CXEDGE);
        int height = g_d3d_backend.presentation.back_buffer_height +
                     GetSystemMetrics(SM_CYCAPTION) + GetSystemMetrics(SM_CYBORDER) +
                     GetSystemMetrics(SM_CYDLGFRAME) + GetSystemMetrics(SM_CYEDGE);
        int x = (GetSystemMetrics(SM_CXSCREEN) - width) / 2;
        int y = (GetSystemMetrics(SM_CYSCREEN) - height) / 2;
        SetWindowPos(g_d3d_backend.presentation.device_window, HWND_NOTOPMOST, x, y, width, height,
                     SWP_FRAMECHANGED);
    } else {
        // Fullscreen makes these seven calls and ignores their results.
        GetSystemMetrics(SM_CXEDGE);
        GetSystemMetrics(SM_CXDLGFRAME);
        GetSystemMetrics(SM_CXBORDER);
        GetSystemMetrics(SM_CYEDGE);
        GetSystemMetrics(SM_CYDLGFRAME);
        GetSystemMetrics(SM_CYBORDER);
        GetSystemMetrics(SM_CYCAPTION);
        int x = -(GetSystemMetrics(SM_CXBORDER) + GetSystemMetrics(SM_CXDLGFRAME) +
                  GetSystemMetrics(SM_CXEDGE)) /
                2;
        int y = -(GetSystemMetrics(SM_CYBORDER) + GetSystemMetrics(SM_CYDLGFRAME) +
                  GetSystemMetrics(SM_CYEDGE)) /
                    2 -
                GetSystemMetrics(SM_CYCAPTION);
        SetWindowPos(g_d3d_backend.presentation.device_window, 0, x, y, 0, 0,
                     SWP_NOSIZE | SWP_FRAMECHANGED);
    }
}
}
