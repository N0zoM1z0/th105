#include "battle/animation/AttackObject.hpp"
#include "battle/BattleRenderHelpers.hpp"

namespace {

struct AnimationRenderFrame {
    unsigned char unknown_00[0x04];
    short pivot_x_04;
    short pivot_y_06;
    unsigned char unknown_08[0x80];
};

} // namespace

using namespace th105;

void AnimationObject::prepare_render_transform()
{
    AnimationRenderFrame *const frame = static_cast<AnimationRenderFrame *>(render_frame);
    const float &pivot_x = frame->pivot_x_04;
    const float &pivot_y = frame->pivot_y_06;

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

    if (flag_004) {
        sprite.translate(position_x, position_y, 0.0f);
    } else {
        sprite.translate(position_x, -position_y, 0.0f);
        g_battle_background_layout.transform_sprite(&sprite);
    }
}

void AnimationObject::render_to_battle_scene()
{
    if (!flag_005)
        return;

    AnimationRenderFrame *const frame = static_cast<AnimationRenderFrame *>(render_frame);
    const float &pivot_x = frame->pivot_x_04;
    const float &pivot_y = frame->pivot_y_06;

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
        -position_y - battle_y_offset,
        0.0f);

    g_battle_object_manager_render->dispatch_render_sprite(&sprite);
    g_battle_background_layout.transform_sprite(&sprite);
    sprite.finalize_render();
}
