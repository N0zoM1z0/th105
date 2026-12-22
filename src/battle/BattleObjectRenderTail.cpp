#include "battle/BattleObjectManagerRuntime.hpp"
#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"
#include "battle/animation/D3DXEffectInterface.hpp"
#include "engine/D3DRenderStates.hpp"

namespace th105 {

namespace {
enum { BATTLE_OVERLAY_FVF = 0x244 }; // XYZRHW, diffuse color, two UV pairs
}

void BattleObjectManager::render_tail()
{
    if (overlay_transparency == 0xff)
        return;

    if (overlay_texture_handles[0] == 0)
        overlay_texture_handles[0] = overlay_texture_handles[1];

    unsigned width;
    unsigned height;
    g_title_resource_manager.get_texture_size(overlay_texture_handles[0], &width, &height);

    overlay_quad[0].u0 = overlay_u0_scroll;
    const float top = overlay_v0_scroll;
    overlay_quad[0].v0 = top;
    const float right = static_cast<float>(640.0 / static_cast<float>(width) + overlay_u0_scroll);
    overlay_quad[1].u0 = right;
    overlay_quad[1].v0 = top;
    overlay_quad[2].u0 = overlay_quad[0].u0;
    const float bottom = static_cast<float>(480.0 / static_cast<float>(height) + overlay_v0_scroll);
    overlay_quad[2].v0 = bottom;
    overlay_quad[3].v0 = bottom;
    overlay_quad[3].u0 = right;

    if (overlay_texture_handles[1] == 0)
        overlay_texture_handles[1] = overlay_texture_handles[0];
    g_title_resource_manager.get_texture_size(overlay_texture_handles[1], &width, &height);

    const float u_right = static_cast<float>(640.0 / static_cast<float>(width) + overlay_u1_scroll);
    overlay_quad[0].u1 = u_right;
    const float v_top = overlay_v1_scroll;
    overlay_quad[0].v1 = v_top;
    const float u_left = overlay_u1_scroll;
    overlay_quad[1].u1 = u_left;
    overlay_quad[1].v1 = v_top;
    overlay_quad[2].u1 = u_right;
    const float v_bottom = static_cast<float>(480.0 / static_cast<float>(height) + overlay_v1_scroll);
    overlay_quad[2].v1 = v_bottom;
    overlay_quad[3].v1 = v_bottom;
    overlay_quad[3].u1 = u_left;

    g_title_resource_manager.bind_texture(overlay_texture_handles[0], 0);
    g_title_resource_manager.bind_texture(overlay_texture_handles[1], 1);

    float arg0[4] = {0.5f, 0.5f, 1.0f, 1.0f};
    D3DXEffectInterface *service = effect.effect();
    float arg1[4];
    int alpha = 3 * (255 - static_cast<int>(overlay_transparency));
    alpha >>= 2;
    arg1[2] = 1.0f;
    arg1[3] = 1.0f;
    const unsigned color = (static_cast<unsigned>(alpha) << 24) | 0x00ffffffu;
    arg1[0] = 0.5f;
    arg1[1] = 0.5f;
    overlay_quad[3].diffuse_argb = color;
    overlay_quad[2].diffuse_argb = color;
    overlay_quad[1].diffuse_argb = color;
    overlay_quad[0].diffuse_argb = color;
    service->SetVector("v4Arg0", reinterpret_cast<const D3DXVECTOR4 *>(arg0));
    service->SetVector("v4Arg1", reinterpret_cast<const D3DXVECTOR4 *>(arg1));
    service->CommitChanges();
    service->Begin(0, 0);
    service->BeginPass(0);
    g_renderer.submit_primitive(
        D3DPrimitiveTriangleStrip, 2, overlay_quad, sizeof(BattleOverlayVertex), BATTLE_OVERLAY_FVF);
    service->EndPass();
    service->End();
}

} // namespace th105
