#include "Collision.hpp"

namespace th105 {

float AttackCandidate::calculate_forwarded_quantity()
{
    float result = owner_fighter->attack_multiplier *
        related_fighter_170->damage_taken_multiplier;
    result = result * related_object->combo_rate;

    if (related_fighter_170->attack_state.health < 0) {
        result = result * 0.7f;
    } else if (related_fighter_170->attack_state.max_health > related_fighter_170->attack_state.health) {
        result =
            ((static_cast<float>(related_fighter_170->attack_state.health) /
              static_cast<float>(related_fighter_170->attack_state.max_health)) * 0.3f + 0.7f) *
            result;
    }

    if (skill_index >= 0 && skill_index < 0x20) {
        result =
            ((static_cast<float>(owner_fighter->skill_levels[
                  skill_index]) / 10.0f) + 1.0f) * result;
    }

    const unsigned flags = collision_frame->flags_50;
    if ((flags & 0x1000) != 0) {
        result = owner_fighter->source_modifier_4c8 * result;
    }
    if ((flags & 0x800) != 0) {
        result = owner_fighter->source_modifier_4cc * result;
    }

    const unsigned char modifiers = related_object->combo_modifiers;
    if ((modifiers & 1) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 2) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 4) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 8) != 0) {
        result = result * 0.85f;
    }
    if ((modifiers & 0x10) != 0) {
        result = result * 0.85f;
    }
    return result;
}

float AttackCandidate::calculate_base_hit_quantity()
{
    float result = owner_fighter->attack_multiplier *
        related_fighter_170->damage_taken_multiplier;
    result = result * related_object->combo_rate;

    if (related_fighter_170->attack_state.prepared_health < 0) {
        result = result * 0.7f;
    } else if (related_fighter_170->attack_state.max_health > related_fighter_170->attack_state.prepared_health) {
        result =
            ((static_cast<float>(related_fighter_170->attack_state.prepared_health) /
              static_cast<float>(related_fighter_170->attack_state.max_health)) * 0.3f + 0.7f) *
            result;
    }

    if (skill_index >= 0 && skill_index < 0x20) {
        result =
            ((static_cast<float>(owner_fighter->skill_levels[
                  skill_index]) / 10.0f) + 1.0f) * result;
    }

    const unsigned flags = prepared_frame->flags_50;
    if ((flags & 0x1000) != 0) {
        result = owner_fighter->source_modifier_4c8 * result;
    }
    if ((flags & 0x800) != 0) {
        result = owner_fighter->source_modifier_4cc * result;
    }

    const unsigned char modifiers = related_object->combo_modifiers;
    if ((modifiers & 1) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 2) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 4) != 0) {
        result = result * 0.8f;
    }
    if ((modifiers & 8) != 0) {
        result = result * 0.85f;
    }
    if ((modifiers & 0x10) != 0) {
        result = result * 0.85f;
    }
    return result;
}

} // namespace th105
