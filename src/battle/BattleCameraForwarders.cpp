#include "characters/Character.hpp"
#include "BattleCamera.hpp"

// Kept in its own file: with the BattleCamera setters visible, VC8
// inlines them, unlike the linked 1.06a bodies.
namespace th105 {

char Character::force_camera_center_x(
    char enabled,
    float target)
{
    return g_battle_camera.force_center_x(enabled, target);
}

char Character::force_camera_center_y(
    char enabled,
    float target)
{
    return g_battle_camera.force_center_y(enabled, target);
}

char Character::force_camera_scale(
    char enabled,
    float target)
{
    return g_battle_camera.force_scale(enabled, target);
}

} // namespace th105
