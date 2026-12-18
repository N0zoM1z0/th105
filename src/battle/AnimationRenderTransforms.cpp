#include "battle/AttackObject.hpp"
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
    AnimationRenderFrame *const frame = static_cast<AnimationRenderFrame *>(frame_150);
    const float &pivot_x = frame->pivot_x_04;
    const float &pivot_y = frame->pivot_y_06;

    effect_000.sprite.reset_transform();
    effect_000.sprite.scale_x(static_cast<float>(effect_000.facing));

    effect_000.sprite.scale_x(
        effect_000.scale_x,
        (effect_000.center_x + pivot_x) *
            static_cast<float>(effect_000.facing));

    effect_000.sprite.scale_y(
        effect_000.scale_y,
        pivot_y - effect_000.center_y);

    effect_000.sprite.rotate_xyz(
        effect_000.rotation_x,
        effect_000.rotation_y,
        static_cast<float>(effect_000.facing) * effect_000.rotation_z,
        (effect_000.center_x + pivot_x) *
            static_cast<float>(effect_000.facing),
        pivot_y - effect_000.center_y,
        0.0f);

    effect_000.sprite.translate(
        static_cast<float>(-effect_000.facing) * pivot_x,
        -pivot_y,
        0.0f);

    if (flag_004) {
        effect_000.sprite.translate(effect_000.position_x, effect_000.position_y, 0.0f);
    } else {
        effect_000.sprite.translate(effect_000.position_x, -effect_000.position_y, 0.0f);
        g_battle_background_layout.transform_sprite(&effect_000.sprite);
    }
}

void AnimationObject::render_to_battle_scene()
{
    if (!flag_005)
        return;

    AnimationRenderFrame *const frame = static_cast<AnimationRenderFrame *>(frame_150);
    const float &pivot_x = frame->pivot_x_04;
    const float &pivot_y = frame->pivot_y_06;

    effect_000.sprite.reset_transform();
    effect_000.sprite.scale_x(static_cast<float>(effect_000.facing));

    effect_000.sprite.scale_x(
        effect_000.scale_x,
        (effect_000.center_x + pivot_x) *
            static_cast<float>(effect_000.facing));

    effect_000.sprite.scale_y(
        effect_000.scale_y,
        pivot_y - effect_000.center_y);

    effect_000.sprite.rotate_xyz(
        effect_000.rotation_x,
        effect_000.rotation_y,
        static_cast<float>(effect_000.facing) * effect_000.rotation_z,
        (effect_000.center_x + pivot_x) *
            static_cast<float>(effect_000.facing),
        pivot_y - effect_000.center_y,
        0.0f);

    effect_000.sprite.translate(
        static_cast<float>(-effect_000.facing) * pivot_x,
        -pivot_y,
        0.0f);
    effect_000.sprite.translate(
        effect_000.position_x,
        -effect_000.position_y - battle_y_offset,
        0.0f);

    g_battle_object_manager_render->dispatch_render_sprite(&effect_000.sprite);
    g_battle_background_layout.transform_sprite(&effect_000.sprite);
    effect_000.sprite.finalize_render();
}
