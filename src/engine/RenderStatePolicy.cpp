#include "RenderModeManager.hpp"

namespace th105 {

void RenderModeManager::set_blend_mode(int mode)
{
    int old_mode = render_state.blend_mode;
    if (old_mode == mode)
        return;

    const int transition_stride = 8;
    switch (mode + transition_stride * old_mode - 1) {
    case RenderBlendAlpha + transition_stride * RenderBlendUncached - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        // fall through
    case RenderBlendAlpha + transition_stride * RenderBlendMultiply - 1:
        device->SetRenderState(D3DStateSourceBlend, D3DBlendSourceAlpha);
        // fall through
    case RenderBlendAlpha + transition_stride * RenderBlendAdditive - 1:
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendInverseSourceAlpha);
        break;

    case RenderBlendAlpha + transition_stride * RenderBlendReverseSubtract - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendInverseSourceAlpha);
        break;

    case RenderBlendAdditive + transition_stride * RenderBlendUncached - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        // fall through
    case RenderBlendAdditive + transition_stride * RenderBlendMultiply - 1:
        device->SetRenderState(D3DStateSourceBlend, D3DBlendSourceAlpha);
        // fall through
    case RenderBlendAdditive + transition_stride * RenderBlendAlpha - 1:
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendOne);
        break;

    case RenderBlendAdditive + transition_stride * RenderBlendReverseSubtract - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        break;

    case RenderBlendReverseSubtract + transition_stride * RenderBlendUncached - 1:
    case RenderBlendReverseSubtract + transition_stride * RenderBlendMultiply - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendReverseSubtract);
        device->SetRenderState(D3DStateSourceBlend, D3DBlendSourceAlpha);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendOne);
        break;

    case RenderBlendReverseSubtract + transition_stride * RenderBlendAlpha - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendReverseSubtract);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendOne);
        break;

    case RenderBlendReverseSubtract + transition_stride * RenderBlendAdditive - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendReverseSubtract);
        break;

    case RenderBlendMultiply + transition_stride * RenderBlendUncached - 1:
    case RenderBlendMultiply + transition_stride * RenderBlendReverseSubtract - 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        // fall through
    case RenderBlendMultiply + transition_stride * RenderBlendAlpha - 1:
    case RenderBlendMultiply + transition_stride * RenderBlendAdditive - 1:
        device->SetRenderState(D3DStateSourceBlend, D3DBlendZero);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendSourceColor);
        break;

    default:
        break;
    }

    render_state.blend_mode = mode;
}

int RenderModeManager::set_depth_state(
    unsigned char test_enable, unsigned char write_enable)
{
    device->SetRenderState(D3DStateDepthEnable, test_enable);
    int result = device->SetRenderState(D3DStateDepthWriteEnable, write_enable);
    render_state.depth_test = test_enable;
    render_state.depth_write = write_enable;
    return result;
}

int RenderModeManager::set_depth_compare(int compare)
{
    int result = device->SetRenderState(D3DStateDepthCompare, compare);
    render_state.depth_compare = compare;
    return result;
}

} // namespace th105
