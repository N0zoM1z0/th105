#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterFacing.hpp"

namespace th105 {

bool __fastcall update_fighter_facing_from_other_x(Character *fighter)
{
    const signed char previous_facing = fighter->facing;
    if (fighter->position_x < fighter->attack_state.opponent->position_x) {
        fighter->facing = 1;
        return previous_facing != 1;
    }
    if (fighter->position_x > fighter->attack_state.opponent->position_x) {
        fighter->facing = -1;
        return previous_facing != -1;
    }
    return false;
}

} // namespace th105
