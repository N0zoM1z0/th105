#include "battle/animation/AnimationSpriteState.hpp"
#include "battle/collision/Collision.hpp"
#include "battle/BattleRenderHelpers.hpp"
#include "FighterPhaseRenderState.hpp"
#include "battle/animation/PatResourceContracts.hpp"
#include "characters/CharacterEx.hpp"

namespace th105 {

typedef char HistorySize[sizeof(FighterPhaseRenderState) == 0x14 ? 1 : -1];
void Character::prepare_render_transform()
{
    const float &frame_x = static_cast<short>(attack_state.collision_frame->pivot_x_bits);
    const float &frame_y = static_cast<short>(attack_state.collision_frame->pivot_y_bits);
    sprite.reset_transform();
    sprite.scale_x(facing);
    sprite.scale_x(scale_x, (frame_x + center_x) * facing);
    sprite.scale_y(scale_y, frame_y - center_y);
    sprite.rotate_xyz(rotation_x, rotation_y, rotation_z * facing, (frame_x + center_x) * facing,
                      frame_y - center_y, 0.0f);
    sprite.translate(-facing * frame_x, -frame_y, 0.0f);
    if (attack_state.hit_stop > 0 && is_in_hit_reaction(this))
        sprite.translate(position_x + (2 - 4 * (attack_state.hit_stop % 2)), -position_y, 0.0f);
    else
        sprite.translate(position_x, -position_y, 0.0f);
    if (attack_state.hit_stop == 0 && attack_state.opponent->time_stop == 0) {
        render_history.enqueue(&sprite, 2);
        if (render_countdown <= 0) {
            render_history.pop_front_if_any();
            render_history.pop_front_if_any();
        }
    }
    g_battle_camera.apply_to_sprite(&sprite);
}
}
