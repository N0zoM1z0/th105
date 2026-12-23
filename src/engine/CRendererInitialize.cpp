#include "engine/CRenderer.hpp"
#include "engine/D3DBackendListenerRuntime.cpp"
#include "engine/CCriticalSection.cpp"
#include "battle/CBaseEffectInitialize.cpp"
#include "engine/CRendererInitialize.hpp"
namespace th105 {
bool initialize_renderer()
{
    g_renderer.device = g_d3d_backend.device;
    g_d3d_backend.register_reset_listener(&g_renderer);
    g_renderer.clear_color = 0;
    g_renderer.frame_pending_present = 0;
    g_renderer.unused_present_state = 0;
    g_d3d_backend.device->Clear(0, 0, D3DClearTarget | D3DClearDepth, 0, 1.0f, 0);
    g_renderer.device->SetRenderState(D3DStateStencilMask, 255);
    g_renderer.device->Clear(0, 0, D3DClearStencil, 0, 1.0f, 0);
    return true;
}
}
