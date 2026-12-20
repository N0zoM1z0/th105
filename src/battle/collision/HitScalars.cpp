#include "Collision.hpp"

using namespace th105;

float AttackObject::calculate_forwarded_quantity()
{
    float result = attack_state.owner_fighter->attack_multiplier *
        attack_state.opponent->damage_taken_multiplier;
    result = result * attack_state.related_object->combo_rate;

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
    if ((flags & 0x1000) != 0) {
        result = attack_state.owner_fighter->source_modifier_4c8 * result;
    }
    if ((flags & 0x800) != 0) {
        result = attack_state.owner_fighter->source_modifier_4cc * result;
    }

    const unsigned char modifiers = attack_state.related_object->combo_modifiers;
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

float AttackObject::calculate_base_hit_quantity()
{
    float result = attack_state.owner_fighter->attack_multiplier *
        attack_state.opponent->damage_taken_multiplier;
    result = result * attack_state.related_object->combo_rate;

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
    if ((flags & 0x1000) != 0) {
        result = attack_state.owner_fighter->source_modifier_4c8 * result;
    }
    if ((flags & 0x800) != 0) {
        result = attack_state.owner_fighter->source_modifier_4cc * result;
    }

    const unsigned char modifiers = attack_state.related_object->combo_modifiers;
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
