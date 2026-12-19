#include "BattleCamera.hpp"

namespace th105 {

char BattleCamera::force_center_x(char enabled, float target)
{
    forced_center_x = target;
    center_x_forced = enabled;
    return enabled;
}

char BattleCamera::force_center_y(char enabled, float target)
{
    forced_center_y = target;
    center_y_forced = enabled;
    return enabled;
}

char BattleCamera::force_scale(char enabled, float target)
{
    forced_scale = target;
    scale_forced = enabled;
    return enabled;
}

void BattleCamera::snap_to_target()
{
    compute_target();
    center_x = target_center_x;
    center_y = target_center_y;
    scale = target_scale;
    compute_target();
}

} // namespace th105
