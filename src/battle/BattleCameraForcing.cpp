#include "BattleCamera.hpp"

namespace th105 {

bool BattleCamera::force_center_x(bool enabled, float target)
{
    forced_center_x = target;
    center_x_forced = enabled;
    return enabled;
}

bool BattleCamera::force_center_y(bool enabled, float target)
{
    forced_center_y = target;
    center_y_forced = enabled;
    return enabled;
}

bool BattleCamera::force_scale(bool enabled, float target)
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
