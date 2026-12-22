#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"

namespace th105 {

unsigned char Character::try_directional_high_jump(
    int option)
{
    if (weather != WEATHER_WIND_AND_RAIN || weather_seal_time != 0)
        return 0;

    const int action_mode = attack_state.collision_result;
    if ((!action_mode || option) &&
        ((action_mode != 1 && action_mode != 7 && action_mode != 9) || option != 1))
        return 0;

    if (input_vertical < 0 &&
        static_cast<int>(facing) * input_horizontal > 0) {
        set_action(FighterHighJumpForward);
        return 1;
    }
    if (input_vertical < 0 &&
        static_cast<int>(facing) * input_horizontal < 0) {
        set_action(FighterHighJumpBack);
        return 1;
    }
    if (input_vertical < 0 && input_horizontal == 0) {
        set_action(FighterHighJumpNeutral);
        return 1;
    }
    return 0;
}

} // namespace th105
