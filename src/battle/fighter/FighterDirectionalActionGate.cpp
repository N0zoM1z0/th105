#include <stddef.h>
#include "characters/CharacterEx.hpp"

namespace th105 {

unsigned char Character::try_dispatch_directional_action_208_210(
    int option)
{
    if (weather != 10 || weather_seal_time != 0)
        return 0;

    const int action_mode = attack_state.collision_result;
    if ((!action_mode || option) &&
        ((action_mode != 1 && action_mode != 7 && action_mode != 9) || option != 1))
        return 0;

    if (input_vertical < 0 &&
        static_cast<int>(facing) * input_horizontal > 0) {
        set_action(209);
        return 1;
    }
    if (input_vertical < 0 &&
        static_cast<int>(facing) * input_horizontal < 0) {
        set_action(210);
        return 1;
    }
    if (input_vertical < 0 && input_horizontal == 0) {
        set_action(208);
        return 1;
    }
    return 0;
}

} // namespace th105
