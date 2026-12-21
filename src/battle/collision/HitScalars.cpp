#include "Collision.hpp"

using namespace th105;

float AttackObject::calculate_live_damage_scale()
{
    float result = attack_state.owner_fighter->attack_multiplier *
        attack_state.opponent->damage_taken_multiplier;
    result = result * attack_state.credited_fighter->combo_rate;

    if (attack_state.opponent->attack_state.health < 0) {
        result = result * 0.7f;
    } else if (attack_state.opponent->attack_state.max_health > attack_state.opponent->attack_state.health) {
        result =
            ((static_cast<float>(attack_state.opponent->attack_state.health) /
              static_cast<float>(attack_state.opponent->attack_state.max_health)) * 0.3f + 0.7f) *
            result;
    }

    if (attack_state.skill_index >= 0 && attack_state.skill_index < 0x20) {
        result =
            ((static_cast<float>(attack_state.owner_fighter->skill_levels[
                  attack_state.skill_index]) / 10.0f) + 1.0f) * result;
    }

    const unsigned flags = attack_state.collision_frame->attack_flags;
    if ((flags & PatUseDrizzleDamageScale) != 0) {
        result = attack_state.owner_fighter->drizzle_damage_multiplier * result;
    }
    if ((flags & PatUseHailDamageScale) != 0) {
        result = attack_state.owner_fighter->hail_damage_multiplier * result;
    }

    const unsigned char modifiers = attack_state.credited_fighter->combo_modifiers;
    if ((modifiers & 1) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 2) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & ComboGuardCrush) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & ComboSkillCancel) != 0) {
        result = result * 0.85f;
    }
    if ((modifiers & ComboSpellCardCancel) != 0) {
        result = result * 0.85f;
    }
    return result;
}

float AttackObject::calculate_prepared_damage_scale()
{
    float result = attack_state.owner_fighter->attack_multiplier *
        attack_state.opponent->damage_taken_multiplier;
    result = result * attack_state.credited_fighter->combo_rate;

    if (attack_state.opponent->attack_state.prepared_health < 0) {
        result = result * 0.7f;
    } else if (attack_state.opponent->attack_state.max_health > attack_state.opponent->attack_state.prepared_health) {
        result =
            ((static_cast<float>(attack_state.opponent->attack_state.prepared_health) /
              static_cast<float>(attack_state.opponent->attack_state.max_health)) * 0.3f + 0.7f) *
            result;
    }

    if (attack_state.skill_index >= 0 && attack_state.skill_index < 0x20) {
        result =
            ((static_cast<float>(attack_state.owner_fighter->skill_levels[
                  attack_state.skill_index]) / 10.0f) + 1.0f) * result;
    }

    const unsigned flags = attack_state.prepared_frame->attack_flags;
    if ((flags & PatUseDrizzleDamageScale) != 0) {
        result = attack_state.owner_fighter->drizzle_damage_multiplier * result;
    }
    if ((flags & PatUseHailDamageScale) != 0) {
        result = attack_state.owner_fighter->hail_damage_multiplier * result;
    }

    const unsigned char modifiers = attack_state.credited_fighter->combo_modifiers;
    if ((modifiers & 1) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 2) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & ComboGuardCrush) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & ComboSkillCancel) != 0) {
        result = result * 0.85f;
    }
    if ((modifiers & ComboSpellCardCancel) != 0) {
        result = result * 0.85f;
    }
    return result;
}
