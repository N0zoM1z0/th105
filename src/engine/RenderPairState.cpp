#include "engine/RenderModeManager.hpp"

namespace th105 {
void RenderModeManager::set_alpha_state(
    unsigned char blend_enable, unsigned char test_enable)
{
    device->SetRenderState(D3DStateAlphaBlendEnable, blend_enable);
    device->SetRenderState(D3DStateAlphaTestEnable, test_enable);
    device->SetRenderState(D3DStateAlphaReference, 1);
    device->SetRenderState(D3DStateAlphaCompare, D3DCompareGreaterEqual);
    device->SetTextureStageState(0, D3DTextureStageAlphaOp, D3DTextureOpModulate);
    render_state.alpha_blend = blend_enable;
    render_state.alpha_test = test_enable;
}
} // namespace th105
