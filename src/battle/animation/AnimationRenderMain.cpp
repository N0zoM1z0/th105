#include "AnimationRenderVirtuals.hpp"
#include "AttackObject.hpp"
#include "engine/RenderModeManager.hpp"

using namespace th105;

void AnimationObject::render_main()
{
    if (aux_sprite)
        aux_sprite->render_auxiliary();

    prepare_render_transform();

    th105::FrameData *const frame = render_frame;
    switch (static_cast<signed char>(frame->tag)) {
    case 0:
        g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
        sprite.set_color(color);
        break;
    case 1:
        g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
        sprite.set_color(color);
        break;
    case 2:
        g_render_mode_manager.set_blend_mode(frame->optional_mode_payload->blend_mode);
        sprite.set_color(frame->optional_mode_payload->color);
        sprite.multiply_color(color);
        break;
    default:
        break;
    }

    render_color_mode();

    if (aux_sprite) {
        g_render_mode_manager.apply_stencil_pass(StencilToggle, 0);
        g_battle_render_pass += 2;
    }
}
