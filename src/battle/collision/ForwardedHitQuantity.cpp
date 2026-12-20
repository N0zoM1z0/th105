#include "battle/collision/Collision.hpp"

namespace th105 {

static void add_fighter_health(Character *owner, short amount);

void CBattleManagerBase::apply_forwarded_quantity_to_pair(
    ::AttackObject *candidate,
    Character *fighter,
    int quantity,
    int scalar_per_thousand,
    short forwarded_counter_delta,
    signed char use_dynamic_scalar)
{
    if (static_cast<signed char>(
            is_in_hit_reaction(fighter)) == 0 &&
        fighter->hit_exchange_hold_frames == 0) {
        reset_hit_exchange_scratch(candidate->attack_state.related_object, fighter);
    }

    int applied_quantity = quantity;
    if (use_dynamic_scalar != 0) {
        applied_quantity = static_cast<int>(
            candidate->calculate_forwarded_quantity() * applied_quantity);
    }

    fighter->add_card_gauge(
        static_cast<short>(applied_quantity / 20));
    candidate->attack_state.related_object->combo_hits += forwarded_counter_delta;
    candidate->attack_state.related_object->combo_rate =
        (static_cast<float>(scalar_per_thousand) / 1000.0f) *
        candidate->attack_state.related_object->combo_rate;
    candidate->attack_state.related_object->combo_damage +=
        static_cast<short>(applied_quantity);

    if (candidate->attack_state.related_object->damage_heal_fraction > 0.0f) {
        Character *owner = candidate->attack_state.related_object;
        add_fighter_health(
            owner,
            static_cast<short>(owner->damage_heal_fraction * applied_quantity));
    }

    fighter->attack_state.health -= static_cast<short>(applied_quantity);
    if (fighter->attack_state.health <= 0) {
        fighter->attack_state.health = 0;
        on_fighter_defeated(fighter);
    }
    fighter->attack_state.round_damage += applied_quantity;
}

static void add_fighter_health(Character *owner, short amount)
{
    owner->attack_state.health = static_cast<short>(
        owner->attack_state.health + amount >= owner->attack_state.max_health
            ? owner->attack_state.max_health
            : owner->attack_state.health + amount);
}

} // namespace th105
