#include "battle/animation/AttackObject.hpp"
#include "battle/BattleRenderHelpers.hpp"
#include "battle/BattleObjectManagerRuntime.hpp"

using namespace th105;

void AnimationObject::prepare_render_transform()
{
    const float &pivot_x = static_cast<short>(render_frame->pivot_x_bits);
    const float &pivot_y = static_cast<short>(render_frame->pivot_y_bits);

    sprite.reset_transform();
    sprite.scale_x(static_cast<float>(facing));

    sprite.scale_x(
        scale_x,
        (center_x + pivot_x) *
            static_cast<float>(facing));

    sprite.scale_y(
        scale_y,
        pivot_y - center_y);

    sprite.rotate_xyz(
        rotation_x,
        rotation_y,
        static_cast<float>(facing) * rotation_z,
        (center_x + pivot_x) *
            static_cast<float>(facing),
        pivot_y - center_y,
        0.0f);

    sprite.translate(
        static_cast<float>(-facing) * pivot_x,
        -pivot_y,
        0.0f);

    if (screen_space) {
        sprite.translate(position_x, position_y, 0.0f);
    } else {
        sprite.translate(position_x, -position_y, 0.0f);
        g_battle_camera.apply_to_sprite(&sprite);
    }
}

void AnimationObject::render_stage_projection()
{
    if (!stage_projection_enabled)
        return;

    const float &pivot_x = static_cast<short>(render_frame->pivot_x_bits);
    const float &pivot_y = static_cast<short>(render_frame->pivot_y_bits);

    sprite.reset_transform();
    sprite.scale_x(static_cast<float>(facing));

    sprite.scale_x(
        scale_x,
        (center_x + pivot_x) *
            static_cast<float>(facing));

    sprite.scale_y(
        scale_y,
        pivot_y - center_y);

    sprite.rotate_xyz(
        rotation_x,
        rotation_y,
        static_cast<float>(facing) * rotation_z,
        (center_x + pivot_x) *
            static_cast<float>(facing),
        pivot_y - center_y,
        0.0f);

    sprite.translate(
        static_cast<float>(-facing) * pivot_x,
        -pivot_y,
        0.0f);
    sprite.translate(
        position_x,
        -position_y - stage_projection_y_offset,
        0.0f);

    g_battle_object_manager->apply_stage_projection(&sprite);
    g_battle_camera.apply_to_sprite(&sprite);
    sprite.finalize_render();
}
