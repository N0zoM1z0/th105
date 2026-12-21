#include "battle/collision/Collision.hpp"

namespace th105 {

static void add_fighter_health(Character *owner, short amount);

void CBattleManagerBase::apply_forwarded_damage(
    ::AttackObject *candidate,
    Character *fighter,
    int base_damage,
    int combo_rate_per_thousand,
    short combo_hit_delta,
    signed char use_live_damage_scale)
{
    if (static_cast<signed char>(
            is_in_hit_reaction(fighter)) == 0 &&
        fighter->hit_exchange_hold_frames == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.related_object, fighter);
    }

    int applied_damage = base_damage;
    if (use_live_damage_scale != 0) {
        applied_damage = static_cast<int>(
            candidate->calculate_live_damage_scale() * applied_damage);
    }

    fighter->add_card_gauge(
        static_cast<short>(applied_damage / 20));
    candidate->attack_state.related_object->combo_hits += combo_hit_delta;
    candidate->attack_state.related_object->combo_rate =
        (static_cast<float>(combo_rate_per_thousand) / 1000.0f) *
        candidate->attack_state.related_object->combo_rate;
    candidate->attack_state.related_object->combo_damage +=
        static_cast<short>(applied_damage);

    // Scripted damage credits healing immediately, outside the collision totals.
    if (candidate->attack_state.related_object->damage_heal_fraction > 0.0f) {
        Character *owner = candidate->attack_state.related_object;
        add_fighter_health(
            owner,
            static_cast<short>(owner->damage_heal_fraction * applied_damage));
    }

    fighter->attack_state.health -= static_cast<short>(applied_damage);
    if (fighter->attack_state.health <= 0) {
        fighter->attack_state.health = 0;
        on_fighter_defeated(fighter);
    }
    fighter->attack_state.round_damage += applied_damage;
}

static void add_fighter_health(Character *owner, short amount)
{
    owner->attack_state.health = static_cast<short>(
        owner->attack_state.health + amount >= owner->attack_state.max_health
            ? owner->attack_state.max_health
            : owner->attack_state.health + amount);
}

} // namespace th105
