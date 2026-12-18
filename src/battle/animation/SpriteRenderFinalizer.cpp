#include "EffectSprite.hpp"
#include "engine/RenderModeManager.hpp"
#include "ui/scene/Title.hpp"

#pragma float_control(except, off, push)
void CSpriteEx::finalize_render()
{
    vertices[0].x = working_quad[0].x - 0.5f;
    vertices[0].y = working_quad[0].y - 0.5f;
    vertices[1].x = working_quad[1].x - 0.5f;
    vertices[1].y = working_quad[1].y - 0.5f;
    vertices[2].x = working_quad[2].x - 0.5f;
    vertices[2].y = working_quad[2].y - 0.5f;
    vertices[3].x = working_quad[3].x - 0.5f;
    vertices[3].y = working_quad[3].y - 0.5f;

    vertices[0].z = working_quad[0].z + 0.5f;
    vertices[1].z = working_quad[1].z + 0.5f;
    vertices[2].z = working_quad[2].z + 0.5f;
    vertices[3].z = working_quad[3].z + 0.5f;
    vertices[0].rhw = vertices[1].rhw =
        vertices[2].rhw = vertices[3].rhw = 1.0f;

    th105::DesignTextureHandle texture = value_04;
    th105::g_title_resource_manager.bind_texture(texture, 0);
    th105::g_render_mode_manager.device->SetFVF(0x144);
    th105::g_render_mode_manager.device->DrawPrimitiveUP(
        5, 2, vertices, sizeof(SpriteVertex28));
}
#pragma float_control(pop)
