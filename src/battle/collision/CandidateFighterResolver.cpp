#include "Collision.hpp"

namespace th105 {

void CBattleManagerBase::resolve_attack_candidate_against_fighter(
    ::AttackObject *candidate,
    Character *fighter)
{
    if (candidate->attack_state.owner_fighter->state_4ea != 0) {
        return;
    }
    if (fighter->state_4ea == 2) {
        return;
    }
    if (static_cast<signed char>(
            is_positive_y_and_state_window(fighter)) != 0) {
        return;
    }
    if (fighter->limit >= 100) {
        return;
    }

    const unsigned flags = candidate->attack_state.prepared_frame->attack_flags;
    if ((flags & PatProjectile) != 0) {
        if ((flags & PatBypassProjectileImmunity) == 0) {
            if (fighter->bullet_invulnerable_time != 0 ||
                (fighter->attack_state.collision_frame->state_flags & PatProjectileImmune) != 0) {
                return;
            }
        }
    } else if (fighter->melee_invulnerable_time != 0 ||
               (fighter->attack_state.collision_frame->state_flags & PatMeleeImmune) != 0) {
        return;
    }

    int overlap;
    if ((flags & PatThrowUsesBodyBox) != 0) {
        if (fighter->grab_invulnerable_time != 0 ||
            (fighter->attack_state.collision_frame->state_flags & PatThrowImmuneMask) != 0) {
            return;
        }
        overlap = test_group_a_against_primary_box(
            reinterpret_cast<::AttackObject *>(candidate),
            reinterpret_cast<::AttackObject *>(fighter));
    } else {
        overlap = test_group_a_against_group_b(
            reinterpret_cast<::AttackObject *>(candidate),
            reinterpret_cast<::AttackObject *>(fighter));
    }
    if (overlap == 0) {
        return;
    }

    fighter->hit_by_melee = static_cast<unsigned char>(
        ~(candidate->attack_state.prepared_frame->attack_flags >> PatProjectileBit) & 1);
    if (try_frame_flag_pair_outcome(candidate, fighter)) {
        return;
    }
    if (try_graze_attack(candidate, fighter)) {
        return;
    }
    if (dispatch_outcome_path(candidate, fighter)) {
        return;
    }
    resolve_general_attack_hit(candidate, fighter);
}

} // namespace th105
