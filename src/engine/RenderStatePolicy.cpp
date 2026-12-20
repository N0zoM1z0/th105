#include "RenderModeManager.hpp"

namespace th105 {

void RenderModeManager::set_blend_mode(int mode)
{
    int old_mode = render_state.blend_mode;
    if (old_mode == mode)
        return;

    switch (mode + 8 * old_mode - 1) {
    case 0:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        // fall through
    case 32:
        device->SetRenderState(D3DStateSourceBlend, D3DBlendSourceAlpha);
        // fall through
    case 16:
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendInverseSourceAlpha);
        break;

    case 24:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendInverseSourceAlpha);
        break;

    case 1:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        // fall through
    case 33:
        device->SetRenderState(D3DStateSourceBlend, D3DBlendSourceAlpha);
        // fall through
    case 9:
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendOne);
        break;

    case 25:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        break;

    case 2:
    case 34:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendReverseSubtract);
        device->SetRenderState(D3DStateSourceBlend, D3DBlendSourceAlpha);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendOne);
        break;

    case 10:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendReverseSubtract);
        device->SetRenderState(D3DStateDestinationBlend, D3DBlendOne);
        break;

    case 18:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendReverseSubtract);
        break;

    case 3:
    case 27:
        device->SetRenderState(D3DStateBlendOperation, D3DBlendAdd);
        // fall through
    case 11:
    case 19:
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
