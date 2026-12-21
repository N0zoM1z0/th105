#include "RenderModeManager.hpp"

#include "ui/scene/Title.hpp"

#include <string.h>

namespace th105 {

RenderModeManager::RenderModeManager() : render_state()
{
    render_state.depth_compare = D3DCompareLessEqual;
}

RenderModeManager g_render_mode_manager;

bool RenderModeManager::begin_frame()
{
    if (TryEnterCriticalSection(
            &g_d3d_backend.critical_section_000.critical_section_04) > 0) {
        if (g_d3d_backend.device_020->BeginScene() == 0)
            return true;
        LeaveCriticalSection(
            &g_d3d_backend.critical_section_000.critical_section_04);
    }
    return false;
}

void RenderModeManager::finish_frame()
{
    device->EndScene();
    LeaveCriticalSection(
        &g_d3d_backend.critical_section_000.critical_section_04);
}

void RenderModeManager::prepare_frame()
{
    g_d3d_backend.device_020->Clear(
        0, 0, D3DClearTarget | D3DClearDepth, clear_color, 1.0f, 0);
}

void RenderModeManager::set_cull_mode(int mode)
{
    if (render_state.cull_mode == mode)
        return;
    switch (mode) {
    case D3DCullNone:
        g_d3d_backend.device_020->SetRenderState(D3DStateCullMode, D3DCullNone);
        break;
    case D3DCullClockwise:
        g_d3d_backend.device_020->SetRenderState(D3DStateCullMode, D3DCullClockwise);
        break;
    case D3DCullCounterclockwise:
        g_d3d_backend.device_020->SetRenderState(D3DStateCullMode, D3DCullCounterclockwise);
        break;
    }
    render_state.cull_mode = mode;
}

int RenderModeManager::apply_stencil_pass(int pass, unsigned char argument)
{
    int result = pass - 1;
    switch (pass) {
    case StencilClear:
        result = g_d3d_backend.device_020->Clear(
            0, 0, D3DClearStencil, 0, 1.0f, argument);
        break;

    case StencilToggle:
        if (argument) {
            g_d3d_backend.device_020->SetRenderState(D3DStateStencilEnable, 1);
            g_d3d_backend.device_020->SetRenderState(D3DStateDepthEnable, 1);
            g_d3d_backend.device_020->SetRenderState(D3DStateDepthWriteEnable, 0);
            result = g_d3d_backend.device_020->SetRenderState(D3DStateDepthCompare, D3DCompareNever);
        } else {
            if (!render_state.depth_test)
                g_d3d_backend.device_020->SetRenderState(D3DStateDepthEnable, 0);
            if (render_state.depth_write)
                g_d3d_backend.device_020->SetRenderState(D3DStateDepthWriteEnable, 1);
            g_d3d_backend.device_020->SetRenderState(
                D3DStateDepthCompare, render_state.depth_compare);
            result = g_d3d_backend.device_020->SetRenderState(D3DStateStencilEnable, 0);
        }
        break;

    case StencilWriteReference:
        g_d3d_backend.device_020->SetRenderState(D3DStateStencilCompare, D3DCompareAlways);
        g_d3d_backend.device_020->SetRenderState(D3DStateStencilReference, argument);
        result = g_d3d_backend.device_020->SetRenderState(D3DStateStencilDepthFail, D3DStencilReplace);
        break;

    case StencilTestReference:
        if (!render_state.depth_test)
            g_d3d_backend.device_020->SetRenderState(D3DStateDepthEnable, 0);
        if (render_state.depth_write)
            g_d3d_backend.device_020->SetRenderState(D3DStateDepthWriteEnable, 1);
        g_d3d_backend.device_020->SetRenderState(
            D3DStateDepthCompare, render_state.depth_compare);
        g_d3d_backend.device_020->SetRenderState(D3DStateStencilCompare, D3DCompareGreater);
        result = g_d3d_backend.device_020->SetRenderState(D3DStateStencilReference, argument);
        break;

    default:
        break;
    }

    render_state.stencil_pass = pass;
    render_state.stencil_argument = argument;
    return result;
}

void RenderModeManager::on_device_reset()
{
    for (int i = 0; i < 8; ++i) {
        g_d3d_backend.device_020->SetTexture(i, 0);
        g_title_resource_manager.cached_handles[i] = 0;
    }

    RenderStateCache saved = render_state;
    memset(&render_state, 0, sizeof(render_state));
    frame_pending_present = 0;

    set_alpha_state(saved.alpha_blend, saved.alpha_test);
    device->SetRenderState(D3DStateDepthEnable, saved.depth_test);
    device->SetRenderState(D3DStateDepthWriteEnable, saved.depth_write);
    render_state.depth_test = saved.depth_test;
    render_state.depth_write = saved.depth_write;
    device->SetRenderState(D3DStateDepthCompare, saved.depth_compare);
    render_state.depth_compare = saved.depth_compare;

    set_sampler_filter(saved.sampler_filter);
    set_blend_mode(saved.blend_mode);

    if (render_state.cull_mode != saved.cull_mode) {
        switch (saved.cull_mode) {
        case D3DCullNone:
            g_d3d_backend.device_020->SetRenderState(D3DStateCullMode, D3DCullNone);
            break;
        case D3DCullClockwise:
            g_d3d_backend.device_020->SetRenderState(D3DStateCullMode, D3DCullClockwise);
            break;
        case D3DCullCounterclockwise:
            g_d3d_backend.device_020->SetRenderState(D3DStateCullMode, D3DCullCounterclockwise);
            break;
        }
        render_state.cull_mode = saved.cull_mode;
    }

    device->SetRenderState(D3DStateStencilMask, 255);
    device->Clear(0, 0, D3DClearStencil, 0, 1.0f, 0);
}

} // namespace th105
