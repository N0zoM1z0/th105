#include "battle/collision/Collision.hpp"
#include "battle/fighter/FighterGates.hpp"

namespace th105 {

bool __fastcall is_in_hit_reaction(Character *fighter)
{
    return fighter->current_action >= FighterHitReactionFirst &&
           fighter->current_action < FighterGuardOrRecoveryFirst;
}

bool __fastcall is_in_guard_or_recovery_range(Character *fighter)
{
    return fighter->current_action >= FighterGuardOrRecoveryFirst &&
           fighter->current_action < FighterGuardOrRecoveryEnd;
}

bool __fastcall has_expired_air_hitstun(Character *fighter)
{
    return fighter->position_y > 0.0f && fighter->untech_time == 0 &&
           fighter->current_action >= FighterHitReactionFirst &&
           fighter->current_action < FighterGuardOrRecoveryFirst;
}

bool __fastcall is_y_at_or_below_stage_surface(::AnimationObject *object)
{
    return object->position_y <= stage_surface_height_at_x(object);
}

} // namespace th105
