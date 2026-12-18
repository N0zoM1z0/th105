#include "battle/AnimationSpriteFrame.hpp"

namespace th105 {
void AnimationSpriteFrameView::prepare_select_transform()
{
    const float &pivot_x = static_cast<short>(frame_150->pivot_x_bits_04);
    const float &pivot_y = static_cast<short>(frame_150->pivot_y_bits_06);
    sprite_004.sprite.reset_transform();
    sprite_004.sprite.translate(
        static_cast<float>(-sprite_004.facing) * pivot_x, -pivot_y, 0.0f);
    sprite_004.sprite.translate(sprite_004.position_x, sprite_004.position_y, 0.0f);
}
}
