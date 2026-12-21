#include "Collision.hpp"
#include "CollisionResults.hpp"

namespace th105 {

bool CBattleManagerBase::try_reversal_contact(
    ::AttackObject *candidate,
    Character *fighter)
{
    const unsigned candidate_flags = candidate->attack_state.prepared_frame->attack_flags;

    if ((candidate_flags & PatReversalContactA) &&
        (fighter->attack_state.collision_frame->state_flags & PatReversalWindowA)) {
        goto matched;
    }
    if ((candidate_flags & PatReversalContactB) &&
        (fighter->attack_state.collision_frame->state_flags & PatReversalWindowB)) {
        goto matched;
    }
    if ((candidate_flags & PatReversalContactC) &&
        (fighter->attack_state.collision_frame->state_flags & PatReversalWindowC)) {
        goto matched;
    }
    if ((candidate_flags & PatReversalContactProjectile) &&
        (fighter->attack_state.collision_frame->state_flags & PatReversalWindowProjectile)) {
        goto matched;
    }
    return false;

matched:
    candidate->attack_state.collision_result = CollisionReversalContact;
    fighter->attack_state.collision_result = CollisionReversalContact;
    reset_collision_extents();
    return true;
}

} // namespace th105
