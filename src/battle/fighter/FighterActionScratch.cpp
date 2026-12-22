#include "battle/animation/AttackObject.hpp"

void AnimationObjectBase::reset_transform()
{
    color_mode = ColorModeNormal;
    center_y = 0.0f;
    color = -1;
    center_x = 0.0f;
    scale_y = 1.0f;
    scale_x = 1.0f;
    rotation_z = 0.0f;
    rotation_y = 0.0f;
    rotation_x = 0.0f;
}
