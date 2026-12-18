#include "battle/BattleObjectManagerRuntime.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/scene/Title.hpp"
#include "battle/animation/D3DXEffectInterface.hpp"

namespace th105 {

void BattleObjectManager::render_tail()
{
    if (effect_level == 0xff)
        return;

    if (textures[0] == 0)
        textures[0] = textures[1];

    unsigned width;
    unsigned height;
    g_title_resource_manager.get_texture_size(textures[0], &width, &height);

    vertices[0].x_14 = drift_e0;
    const float top = drift_e8;
    vertices[0].y_18 = top;
    const float right = static_cast<float>(640.0 / static_cast<float>(width) + drift_e0);
    vertices[1].x_14 = right;
    vertices[1].y_18 = top;
    vertices[2].x_14 = vertices[0].x_14;
    const float bottom = static_cast<float>(480.0 / static_cast<float>(height) + drift_e8);
    vertices[2].y_18 = bottom;
    vertices[3].y_18 = bottom;
    vertices[3].x_14 = right;

    if (textures[1] == 0)
        textures[1] = textures[0];
    g_title_resource_manager.get_texture_size(textures[1], &width, &height);

    const float u_right = static_cast<float>(640.0 / static_cast<float>(width) + drift_e4);
    vertices[0].u_1c = u_right;
    const float v_top = drift_ec;
    vertices[0].v_20 = v_top;
    const float u_left = drift_e4;
    vertices[1].u_1c = u_left;
    vertices[1].v_20 = v_top;
    vertices[2].u_1c = u_right;
    const float v_bottom = static_cast<float>(480.0 / static_cast<float>(height) + drift_ec);
    vertices[2].v_20 = v_bottom;
    vertices[3].v_20 = v_bottom;
    vertices[3].u_1c = u_left;

    g_title_resource_manager.bind_texture(textures[0], 0);
    g_title_resource_manager.bind_texture(textures[1], 1);

    float arg0[4] = {0.5f, 0.5f, 1.0f, 1.0f};
    D3DXEffectInterface *service = effect.effect();
    float arg1[4];
    int fade = 3 * (255 - static_cast<int>(effect_level));
    fade >>= 2;
    arg1[2] = 1.0f;
    arg1[3] = 1.0f;
    const unsigned color = (static_cast<unsigned>(fade) << 24) | 0x00ffffffu;
    arg1[0] = 0.5f;
    arg1[1] = 0.5f;
    vertices[3].color_10 = color;
    vertices[2].color_10 = color;
    vertices[1].color_10 = color;
    vertices[0].color_10 = color;
    service->SetVector("v4Arg0", reinterpret_cast<const D3DXVECTOR4 *>(arg0));
    service->SetVector("v4Arg1", reinterpret_cast<const D3DXVECTOR4 *>(arg1));
    service->CommitChanges();
    service->Begin(0, 0);
    service->BeginPass(0);
    g_render_mode_manager.submit_primitive(5, 2, vertices, 36, 580);
    service->EndPass();
    service->End();
}

} // namespace th105
