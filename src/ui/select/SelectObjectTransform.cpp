#include "battle/effects/EffectObjectHierarchy.hpp"

// Character-select portraits: place the frame by its pivot, mirrored by facing.
void CSelectObject::prepare_render_transform()
{
    const float &pivot_x = static_cast<short>(render_frame->pivot_x_bits);
    const float &pivot_y = static_cast<short>(render_frame->pivot_y_bits);
    sprite.reset_transform();
    sprite.translate(static_cast<float>(-facing) * pivot_x, -pivot_y, 0.0f);
    sprite.translate(position_x, position_y, 0.0f);
}
