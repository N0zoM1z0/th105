#include "battle/AnimationSpriteFrame.hpp"

namespace th105 {
void AnimationSpriteFrameView::prepare_select_transform()
{
    const float &pivot_x = static_cast<short>(frame_150->pivot_x_bits_04);
    const float &pivot_y = static_cast<short>(frame_150->pivot_y_bits_06);
    sprite_004.sprite_000.reset_transform();
    sprite_004.sprite_000.translate(
        static_cast<float>(-sprite_004.object_facing_100) * pivot_x, -pivot_y, 0.0f);
    sprite_004.sprite_000.translate(sprite_004.object_x_0e8, sprite_004.object_y_0ec, 0.0f);
}
}
