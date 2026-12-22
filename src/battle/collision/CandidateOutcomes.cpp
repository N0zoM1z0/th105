#include "battle/effects/EffectIds.hpp"
#include "Collision.hpp"
#include "CollisionResults.hpp"

namespace th105 {

bool CBattleManagerBase::try_graze_attack(
    ::AttackObject *candidate,
    Character *fighter)
{
    const unsigned flags = candidate->attack_state.prepared_frame->attack_flags;
    if ((flags & PatProjectile) == 0) {
        return false;
    }
    if ((flags & PatUngrazeable) != 0) {
        return false;
    }
    if ((fighter->attack_state.collision_frame->state_flags & PatGrazing) == 0 &&
        fighter->graze_time == 0) {
        return false;
    }
    if ((flags & PatGrazeCostsSpirit) != 0) {
        if (fighter->spirit < 4) {
            return false;
        }
        fighter->consume_spirit(4, 30);
    }
    candidate->attack_state.collision_result = CollisionGrazed;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    ++fighter->graze_count;
    emit_effect_at_collision_center(CommonEffectGraze, fighter->facing);
    reset_collision_extents();
    return true;
}

} // namespace th105
