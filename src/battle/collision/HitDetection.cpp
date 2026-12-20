#include "Collision.hpp"

namespace th105 {

bool CBattleManagerBase::try_frame_flag_pair_outcome(
    ::AttackObject *candidate,
    Character *fighter)
{
    const unsigned candidate_flags = candidate->attack_state.prepared_frame->attack_flags;

    if ((candidate_flags & 0x2000) &&
        (fighter->attack_state.collision_frame->state_flags & 0x8000)) {
        goto matched;
    }
    if ((candidate_flags & 0x4000) &&
        (fighter->attack_state.collision_frame->state_flags & 0x10000)) {
        goto matched;
    }
    if ((candidate_flags & 0x8000) &&
        (fighter->attack_state.collision_frame->state_flags & 0x20000)) {
        goto matched;
    }
    if ((candidate_flags & 0x10000) &&
        (fighter->attack_state.collision_frame->state_flags & 0x40000)) {
        goto matched;
    }
    return false;

matched:
    candidate->attack_state.collision_result = 3;
    fighter->attack_state.collision_result = 3;
    reset_collision_extents();
    return true;
}

} // namespace th105
