#include "Collision.hpp"

namespace th105 {

bool CBattleManagerBase::try_candidate_flag_outcome(
    ::AttackObject *candidate,
    Character *fighter)
{
    const unsigned flags = candidate->attack_state.prepared_frame->flags_50;
    if ((flags & 0x00400000) == 0) {
        return false;
    }
    if ((flags & 0x00800000) != 0) {
        return false;
    }
    if ((fighter->attack_state.collision_frame->flags_4c & 0x400) == 0 &&
        fighter->graze_time == 0) {
        return false;
    }
    if ((flags & 0x01000000) != 0) {
        if (fighter->spirit < 4) {
            return false;
        }
        fighter->consume_spirit(4, 30);
    }
    candidate->attack_state.collision_result = 6;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    ++fighter->graze_count;
    emit_effect_at_collision_center(0x34, fighter->facing);
    reset_collision_extents();
    return true;
}

} // namespace th105
