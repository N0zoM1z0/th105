#include "Collision.hpp"

namespace th105 {

void CBattleManagerBase::resolve_attack_candidate_against_fighter(::AttackObject *candidate,
                                                                  Character *fighter)
{
    if (candidate->attack_state.owner_fighter->defeat_state_at_collision_start !=
        FighterDefeatNone) {
        return;
    }
    if (fighter->defeat_state_at_collision_start == FighterDefeatStory) {
        return;
    }
    if (static_cast<signed char>(has_expired_air_hitstun(fighter)) != 0) {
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
        overlap = test_attack_against_primary_box(static_cast< ::AttackObject *>(candidate),
                                                  static_cast< ::AttackObject *>(fighter));
    } else {
        overlap = test_attack_against_hurt_boxes(static_cast< ::AttackObject *>(candidate),
                                                 static_cast< ::AttackObject *>(fighter));
    }
    if (overlap == 0) {
        return;
    }

    fighter->contact_was_nonprojectile =
        ~(candidate->attack_state.prepared_frame->attack_flags >> PatProjectileBit) & 1;
    if (try_reversal_contact(candidate, fighter)) {
        return;
    }
    if (try_graze_attack(candidate, fighter)) {
        return;
    }
    if (resolve_guard(candidate, fighter)) {
        return;
    }
    resolve_general_attack_hit(candidate, fighter);
}

} // namespace th105
