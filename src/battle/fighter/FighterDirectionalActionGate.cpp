#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"

namespace th105 {

unsigned char Character::try_directional_high_jump(
    int option)
{
    if (weather != WEATHER_WIND_AND_RAIN || weather_seal_time != 0)
        return 0;

    const int contact = attack_state.collision_result;
    if ((!contact || option) &&
        ((contact != CollisionHitConfirm &&
          contact != CollisionHitBelowReactionThreshold && contact != CollisionHitObject) || option != 1))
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
