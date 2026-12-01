#include "battle/Collision.hpp"
#include "battle/BattleManagerVirtuals.hpp"

namespace th105 {

static void add_fighter_health(Fighter *owner, short amount);

void CollisionContext::apply_forwarded_quantity_to_pair(
    AttackCandidate *candidate,
    Fighter *fighter,
    int quantity,
    int scalar_per_thousand,
    short forwarded_counter_delta,
    signed char use_dynamic_scalar)
{
    if (static_cast<signed char>(
            is_state_13c_in_32_95(fighter)) == 0 &&
        fighter->field_4a4 == 0) {
        reset_hit_exchange_scratch(candidate->owner_16c, fighter);
    }

    int applied_quantity = quantity;
    if (use_dynamic_scalar != 0) {
        applied_quantity = static_cast<int>(
            candidate->calculate_forwarded_quantity() * applied_quantity);
    }

    fighter->adjust_capped_counter_558(
        static_cast<short>(applied_quantity / 20));
    candidate->owner_16c->value_498 += forwarded_counter_delta;
    candidate->owner_16c->scalar_494 =
        (static_cast<float>(scalar_per_thousand) / 1000.0f) *
        candidate->owner_16c->scalar_494;
    candidate->owner_16c->value_49a +=
        static_cast<short>(applied_quantity);

    if (candidate->owner_16c->factor_4d4 > 0.0f) {
        Fighter *owner = candidate->owner_16c;
        add_fighter_health(
            owner,
            static_cast<short>(owner->factor_4d4 * applied_quantity));
    }

    fighter->health_174 -= static_cast<short>(applied_quantity);
    if (fighter->health_174 <= 0) {
        fighter->health_174 = 0;
        reinterpret_cast<CBattleManager *>(this)
            ->mark_terminal_pending_if_state_not_3_472490(fighter);
    }
    fighter->accumulated_hit_quantity_178 += applied_quantity;
}

static void add_fighter_health(Fighter *owner, short amount)
{
    owner->health_174 = static_cast<short>(
        owner->health_174 + amount >= owner->max_health_176
            ? owner->max_health_176
            : owner->health_174 + amount);
}

} // namespace th105
