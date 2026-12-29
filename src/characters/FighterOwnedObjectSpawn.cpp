#include "characters/Character.hpp"
#include "characters/CharacterObjectManager.hpp"

namespace th105 {

// 0x00465190: spawn one of this fighter's objects through its manager, with
// the fighter as the related object.
CharacterObject *Character::spawn_owned_object_via_manager(int action, float x, float y,
                                                           signed char facing, signed char group,
                                                           const float *params, int param_count)
{
    return object_manager->spawn_object(0, this, action, x, y, facing, group, params, param_count);
}

} // namespace th105
