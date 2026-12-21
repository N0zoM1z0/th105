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
    switch (static_cast<signed char>(frame->render_style)) {
    case PAT_FRAME_DOUBLE_SCALE:
        g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
        sprite.set_color(color);
        break;
    case PAT_FRAME_UNSCALED:
        g_render_mode_manager.set_blend_mode(RenderBlendAlpha);
        sprite.set_color(color);
        break;
    case PAT_FRAME_CUSTOM_RENDER:
        g_render_mode_manager.set_blend_mode(frame->render_options->blend_mode);
        sprite.set_color(frame->render_options->tint_argb);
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
