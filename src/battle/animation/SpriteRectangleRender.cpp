#include "battle/animation/EffectSprite.hpp"
#include "engine/CRenderer.hpp"
#include "ui/scene/Title.hpp"
#include "engine/D3DRenderStates.hpp"
using th105::g_title_resource_manager;
using th105::g_renderer;
void CSprite::render_rectangle(float left, float top, float right, float bottom)
{
    vertices[0].x = left - 0.5f;
    vertices[0].y = top - 0.5f;
    vertices[1].x = right - 0.5f;
    vertices[1].y = top - 0.5f;
    vertices[2].x = left - 0.5f;
    vertices[2].y = bottom - 0.5f;
    vertices[3].x = right - 0.5f;
    vertices[3].y = bottom - 0.5f;
    th105::DesignTextureHandle texture = texture_handle;
    g_title_resource_manager.bind_texture(texture, 0);
    g_renderer.device->SetFVF(th105::D3DVertexScreenColorTexture);
    g_renderer.device->DrawPrimitiveUP(th105::D3DPrimitiveTriangleStrip, 2, vertices,
                                       sizeof(SpriteVertex));
}
