#include "engine/CRenderer.hpp"
#include "platform/Win32Constants.hpp"
#include "engine/D3DBackendReset.hpp"
namespace th105 {
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics(int index);
extern "C" __declspec(dllimport) int __stdcall SetWindowPos(void *,void *,int,int,int,int,unsigned);

bool reset_application_d3d_device()
{
    if (!g_d3d_backend.direct3d || !g_d3d_backend.device
        || g_d3d_backend.cooperative_result == D3DDeviceLost)
        return false;
    g_d3d_backend.presentation.back_buffer_format =
        g_d3d_backend.presentation.windowed ? g_d3d_backend.adapter_display_mode.format : D3DFormatX8R8G8B8;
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
        int width = g_d3d_backend.presentation.back_buffer_width
            + GetSystemMetrics(Win32BorderWidth) + GetSystemMetrics(Win32DialogFrameWidth) + GetSystemMetrics(Win32EdgeWidth);
        int height = g_d3d_backend.presentation.back_buffer_height
            + GetSystemMetrics(Win32CaptionHeight) + GetSystemMetrics(Win32BorderHeight) + GetSystemMetrics(Win32DialogFrameHeight) + GetSystemMetrics(Win32EdgeHeight);
        int x = (GetSystemMetrics(Win32ScreenWidth) - width) / 2;
        int y = (GetSystemMetrics(Win32ScreenHeight) - height) / 2;
        SetWindowPos(g_d3d_backend.presentation.device_window,
            reinterpret_cast<void *>(Win32InsertNotTopmost),
            x,y,width,height,Win32SetPosFrameChanged);
    } else {
        // The native fullscreen branch performs these seven API calls before
        // recomputing its offsets; their return values are discarded.
        GetSystemMetrics(Win32EdgeWidth); GetSystemMetrics(Win32DialogFrameWidth); GetSystemMetrics(Win32BorderWidth);
        GetSystemMetrics(Win32EdgeHeight); GetSystemMetrics(Win32DialogFrameHeight); GetSystemMetrics(Win32BorderHeight); GetSystemMetrics(Win32CaptionHeight);
        int x = -(GetSystemMetrics(Win32BorderWidth) + GetSystemMetrics(Win32DialogFrameWidth) + GetSystemMetrics(Win32EdgeWidth)) / 2;
        int y = -(GetSystemMetrics(Win32BorderHeight) + GetSystemMetrics(Win32DialogFrameHeight) + GetSystemMetrics(Win32EdgeHeight)) / 2 - GetSystemMetrics(Win32CaptionHeight);
        SetWindowPos(g_d3d_backend.presentation.device_window,0,x,y,0,0,
            Win32SetPosNoSize | Win32SetPosFrameChanged);
    }
}
}
