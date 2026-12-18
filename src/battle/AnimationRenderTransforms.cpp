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

    sprite_state.sprite.reset_transform();
    sprite_state.sprite.scale_x(static_cast<float>(sprite_state.facing));

    sprite_state.sprite.scale_x(
        sprite_state.scale_x,
        (sprite_state.center_x + pivot_x) *
            static_cast<float>(sprite_state.facing));

    sprite_state.sprite.scale_y(
        sprite_state.scale_y,
        pivot_y - sprite_state.center_y);

    sprite_state.sprite.rotate_xyz(
        sprite_state.rotation_x,
        sprite_state.rotation_y,
        static_cast<float>(sprite_state.facing) * sprite_state.rotation_z,
        (sprite_state.center_x + pivot_x) *
            static_cast<float>(sprite_state.facing),
        pivot_y - sprite_state.center_y,
        0.0f);

    sprite_state.sprite.translate(
        static_cast<float>(-sprite_state.facing) * pivot_x,
        -pivot_y,
        0.0f);

    if (flag_004) {
        sprite_state.sprite.translate(sprite_state.position_x, sprite_state.position_y, 0.0f);
    } else {
        sprite_state.sprite.translate(sprite_state.position_x, -sprite_state.position_y, 0.0f);
        g_battle_background_layout.transform_sprite(&sprite_state.sprite);
    }
}

void AnimationObject::render_to_battle_scene()
{
    if (!flag_005)
        return;

    AnimationRenderFrame *const frame = static_cast<AnimationRenderFrame *>(frame_150);
    const float &pivot_x = frame->pivot_x_04;
    const float &pivot_y = frame->pivot_y_06;

    sprite_state.sprite.reset_transform();
    sprite_state.sprite.scale_x(static_cast<float>(sprite_state.facing));

    sprite_state.sprite.scale_x(
        sprite_state.scale_x,
        (sprite_state.center_x + pivot_x) *
            static_cast<float>(sprite_state.facing));

    sprite_state.sprite.scale_y(
        sprite_state.scale_y,
        pivot_y - sprite_state.center_y);

    sprite_state.sprite.rotate_xyz(
        sprite_state.rotation_x,
        sprite_state.rotation_y,
        static_cast<float>(sprite_state.facing) * sprite_state.rotation_z,
        (sprite_state.center_x + pivot_x) *
            static_cast<float>(sprite_state.facing),
        pivot_y - sprite_state.center_y,
        0.0f);

    sprite_state.sprite.translate(
        static_cast<float>(-sprite_state.facing) * pivot_x,
        -pivot_y,
        0.0f);
    sprite_state.sprite.translate(
        sprite_state.position_x,
        -sprite_state.position_y - battle_y_offset,
        0.0f);

    g_battle_object_manager_render->dispatch_render_sprite(&sprite_state.sprite);
    g_battle_background_layout.transform_sprite(&sprite_state.sprite);
    sprite_state.sprite.finalize_render();
}
