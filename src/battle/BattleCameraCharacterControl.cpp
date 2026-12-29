#include "characters/Character.hpp"
#include "BattleCamera.hpp"

// In their own file so the camera setters are not inlined.
namespace th105 {

bool Character::force_camera_center_x(bool enabled, float target)
{
    return g_battle_camera.force_center_x(enabled, target);
}

bool Character::force_camera_center_y(bool enabled, float target)
{
    return g_battle_camera.force_center_y(enabled, target);
}

bool Character::force_camera_scale(bool enabled, float target)
{
    return g_battle_camera.force_scale(enabled, target);
}

} // namespace th105
