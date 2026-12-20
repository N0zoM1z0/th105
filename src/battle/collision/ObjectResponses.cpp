#include "Collision.hpp"

namespace th105 {

bool CBattleManagerBase::try_damage_object(
    ::AttackObject *source,
    ::AttackObject *other)
{
    if ((other->attack_state.collision_frame->state_flags & PatObjectDamageTarget) == 0) {
        return false;
    }
    if (!test_group_a_against_group_b(source, other)) {
        return false;
    }

    source->attack_state.collision_result = 9;
    source->attack_state.remaining_hits = source->attack_state.prepared_remaining_hits - 1;
    source->attack_state.hit_stop = source->attack_state.prepared_frame->source_hitstop;
    other->attack_state.health -= source->attack_state.prepared_frame->quantity_1c;
    dispatch_indexed_event(source->attack_state.prepared_frame->indexed_event);
    emit_effect_at_collision_center(
        source->attack_state.prepared_frame->effect,
        static_cast<unsigned char>(source->facing));
    reset_collision_extents();
    return true;
}

bool CBattleManagerBase::try_reflect_object(
    ::AttackObject *source,
    ::AttackObject *other)
{
    if ((source->attack_state.prepared_frame->state_flags & PatObjectReflector) == 0) {
        return false;
    }
    if ((other->attack_state.collision_frame->attack_flags & PatUnreflectable) != 0) {
        return false;
    }
    if (other->attack_state.reflection_disabled != 0) {
        return false;
    }
    if (!test_group_b_against_group_b(source, other)) {
        return false;
    }

    other->facing = -other->facing;
    other->attack_state.related_object = source->attack_state.related_object;
    other->attack_state.opponent = source->attack_state.opponent;
    ++source->attack_state.reflection_count;
    ++other->attack_state.reflection_count;
    reset_collision_extents();
    return true;
}

void CBattleManagerBase::resolve_group_b_object_clash(
    ::AttackObject *left,
    ::AttackObject *right)
{
    if (!test_group_b_against_group_b(left, right)) {
        return;
    }

    short left_value_12 = left->attack_state.prepared_sequence->field_12;
    if (left_value_12 != 0) {
        short right_value_12 = right->attack_state.prepared_sequence->field_12;
        if (left_value_12 == right_value_12) {
            left->attack_state.collision_result = 4;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = 4;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        } else if (left_value_12 < right_value_12) {
            left->attack_state.collision_result = 4;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = 8;
        } else if (right_value_12 != 0) {
            left->attack_state.collision_result = 8;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = 4;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        } else if (left_value_12 < right->attack_state.prepared_sequence->field_10) {
            // Observed 1.06a cross-source slot; this branch is asymmetric.
            left->attack_state.collision_result = 4;
            left->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        } else {
            left->attack_state.collision_result = 8;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = 5;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        }
    } else {
        PatGroup *right_frame = right->attack_state.prepared_sequence;
        if (right_frame->field_12 != 0) {
            if (right_frame->field_10 < 0) {
                right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = 4;
            } else {
                left->attack_state.collision_result = 5;
                left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = 8;
                right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
            }
        } else {
            short left_value_10 = left->attack_state.prepared_sequence->field_10;
            if (left_value_10 > right_frame->field_10) {
                right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = 4;
            } else if (left_value_10 < right_frame->field_10) {
                left->attack_state.collision_result = 4;
                left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            } else {
                left->attack_state.collision_result = 8;
                left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = 8;
                right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
            }
        }
    }
    reset_collision_extents();
}

} // namespace th105
