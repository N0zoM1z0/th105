#include <stddef.h>
#include "battle/WeatherIds.hpp"
#include "characters/CharacterEx.hpp"
#include "characters/FighterCommandBits.hpp"
#include "battle/collision/CollisionResults.hpp"

namespace th105 {

bool Character::try_directional_high_jump(int condition)
{
    if (weather != WEATHER_WIND_AND_RAIN || weather_seal_time != 0)
        return false;

    const int contact = attack_state.collision_result;
    if ((!contact || condition != HighJumpBeforeContact) &&
        ((contact != CollisionHitConfirm && contact != CollisionHitBelowReactionThreshold &&
          contact != CollisionHitObject) ||
         condition != HighJumpAfterHit))
        return false;

    if (input_vertical < 0 && facing * input_horizontal > 0) {
        set_action(FighterHighJumpForward);
        return true;
    }
    if (input_vertical < 0 && facing * input_horizontal < 0) {
        set_action(FighterHighJumpBack);
        return true;
    }
    if (input_vertical < 0 && input_horizontal == 0) {
        set_action(FighterHighJumpNeutral);
        return true;
    }
    return false;
}

} // namespace th105
