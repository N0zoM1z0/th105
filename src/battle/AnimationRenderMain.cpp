#include "AnimationRenderVirtuals.hpp"
#include "AttackObject.hpp"
#include "engine/RenderModeManager.hpp"

using namespace th105;

void AnimationObject::render_main()
{
    if (pointer_154)
        pointer_154->render_auxiliary();

    prepare_render_transform();

    AnimationRenderFrameView *const frame = static_cast<AnimationRenderFrameView *>(frame_150);
    switch (frame->render_mode_14) {
    case 0:
        g_render_mode_manager.set_blend_mode(1);
        effect_000.sprite_000.set_color(effect_000.color_10c);
        break;
    case 1:
        g_render_mode_manager.set_blend_mode(1);
        effect_000.sprite_000.set_color(effect_000.color_10c);
        break;
    case 2:
        g_render_mode_manager.set_blend_mode(frame->mode_values_18[0]);
        effect_000.sprite_000.set_color(frame->mode_values_18[1]);
        effect_000.sprite_000.multiply_color(effect_000.color_10c);
        break;
    default:
        break;
    }

    render_color_mode();

    if (pointer_154) {
        g_render_mode_manager.apply_render_mode(1, 0);
        g_battle_render_pass += 2;
    }
}
