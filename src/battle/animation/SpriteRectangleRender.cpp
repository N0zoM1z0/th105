#include "battle/animation/EffectSprite.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/scene/Title.hpp"
using th105::g_title_resource_manager;
using th105::g_render_mode_manager;
void CSprite::render_rectangle(float left,float top,float right,float bottom)
{
    vertices[0].x=left-0.5f;
    vertices[0].y=top-0.5f;
    vertices[1].x=right-0.5f;
    vertices[1].y=top-0.5f;
    vertices[2].x=left-0.5f;
    vertices[2].y=bottom-0.5f;
    vertices[3].x=right-0.5f;
    vertices[3].y=bottom-0.5f;
    th105::DesignTextureHandle texture = value_04;
    g_title_resource_manager.bind_texture(texture, 0);
    g_render_mode_manager.device->SetFVF(0x144);
    g_render_mode_manager.device->DrawPrimitiveUP(5,2,vertices,sizeof(SpriteVertex28));
}
