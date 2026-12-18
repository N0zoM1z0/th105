#include "battle/collision/Collision.hpp"

namespace th105 {

void FighterActionScratch::reset_fighter_action_scratch()
{
    color_mode = 0;
    center_y = 0.0f;
    color = -1;
    center_x = 0.0f;
    scale_y = 1.0f;
    scale_x = 1.0f;
    rotation_z = 0.0f;
    rotation_y = 0.0f;
    rotation_x = 0.0f;
}

} // namespace th105
