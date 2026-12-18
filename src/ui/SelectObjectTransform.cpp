#include "battle/animation/AnimationSpriteFrame.hpp"

namespace th105 {
void AnimationSpriteFrameView::prepare_select_transform()
{
    const float &pivot_x = static_cast<short>(render_frame->pivot_x_bits);
    const float &pivot_y = static_cast<short>(render_frame->pivot_y_bits);
    sprite_state.sprite.reset_transform();
    sprite_state.sprite.translate(
        static_cast<float>(-sprite_state.facing) * pivot_x, -pivot_y, 0.0f);
    sprite_state.sprite.translate(sprite_state.position_x, sprite_state.position_y, 0.0f);
}
}
