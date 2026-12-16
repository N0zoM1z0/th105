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

    effect_000.sprite_000.reset_transform();
    effect_000.sprite_000.scale_x(static_cast<float>(effect_000.object_facing_100));

    effect_000.sprite_000.scale_x(
        effect_000.reset_one_118,
        (effect_000.reset_zero_104 + pivot_x) *
            static_cast<float>(effect_000.object_facing_100));

    effect_000.sprite_000.scale_y(
        effect_000.reset_one_11c,
        pivot_y - effect_000.reset_zero_108);

    effect_000.sprite_000.rotate_xyz(
        effect_000.reset_zero_120,
        effect_000.reset_zero_124,
        static_cast<float>(effect_000.object_facing_100) * effect_000.reset_zero_128,
        (effect_000.reset_zero_104 + pivot_x) *
            static_cast<float>(effect_000.object_facing_100),
        pivot_y - effect_000.reset_zero_108,
        0.0f);

    effect_000.sprite_000.translate(
        static_cast<float>(-effect_000.object_facing_100) * pivot_x,
        -pivot_y,
        0.0f);

    if (flag_004) {
        effect_000.sprite_000.translate(effect_000.object_x_0e8, effect_000.object_y_0ec, 0.0f);
    } else {
        effect_000.sprite_000.translate(effect_000.object_x_0e8, -effect_000.object_y_0ec, 0.0f);
        g_battle_background_layout.transform_sprite(&effect_000.sprite_000);
    }
}

void AnimationObject::render_to_battle_scene()
{
    if (!flag_005)
        return;

    AnimationRenderFrame *const frame = static_cast<AnimationRenderFrame *>(frame_150);
    const float &pivot_x = frame->pivot_x_04;
    const float &pivot_y = frame->pivot_y_06;

    effect_000.sprite_000.reset_transform();
    effect_000.sprite_000.scale_x(static_cast<float>(effect_000.object_facing_100));

    effect_000.sprite_000.scale_x(
        effect_000.reset_one_118,
        (effect_000.reset_zero_104 + pivot_x) *
            static_cast<float>(effect_000.object_facing_100));

    effect_000.sprite_000.scale_y(
        effect_000.reset_one_11c,
        pivot_y - effect_000.reset_zero_108);

    effect_000.sprite_000.rotate_xyz(
        effect_000.reset_zero_120,
        effect_000.reset_zero_124,
        static_cast<float>(effect_000.object_facing_100) * effect_000.reset_zero_128,
        (effect_000.reset_zero_104 + pivot_x) *
            static_cast<float>(effect_000.object_facing_100),
        pivot_y - effect_000.reset_zero_108,
        0.0f);

    effect_000.sprite_000.translate(
        static_cast<float>(-effect_000.object_facing_100) * pivot_x,
        -pivot_y,
        0.0f);
    effect_000.sprite_000.translate(
        effect_000.object_x_0e8,
        -effect_000.object_y_0ec - battle_y_offset_138,
        0.0f);

    g_battle_object_manager_render->dispatch_render_sprite(&effect_000.sprite_000);
    g_battle_background_layout.transform_sprite(&effect_000.sprite_000);
    effect_000.sprite_000.finalize_render();
}
