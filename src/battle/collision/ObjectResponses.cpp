#include "battle/collision/CollisionResults.hpp"
#include "Collision.hpp"

namespace th105 {

bool CBattleManagerBase::try_damage_object(::AttackObject *source, ::AttackObject *other)
{
    if ((other->attack_state.collision_frame->state_flags & PatObjectDamageTarget) == 0) {
        return false;
    }
    if (!test_attack_against_hurt_boxes(source, other)) {
        return false;
    }

    source->attack_state.collision_result = CollisionHitObject;
    source->attack_state.remaining_hits = source->attack_state.prepared_remaining_hits - 1;
    source->attack_state.hit_stop = source->attack_state.prepared_frame->source_hitstop;
    // Damage the object's live health directly; do not give it a fighter hit result.
    other->attack_state.health -= source->attack_state.prepared_frame->base_hit_damage;
    dispatch_indexed_event(source->attack_state.prepared_frame->indexed_event);
    emit_effect_at_collision_center(source->attack_state.prepared_frame->effect, source->facing);
    reset_collision_extents();
    return true;
}

bool CBattleManagerBase::try_reflect_object(::AttackObject *source, ::AttackObject *other)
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
    if (!test_hurt_boxes_overlap(source, other)) {
        return false;
    }

    other->facing = -other->facing;
    // Retarget and recredit the projectile, but keep its spawning owner.
    other->attack_state.credited_fighter = source->attack_state.credited_fighter;
    other->attack_state.opponent = source->attack_state.opponent;
    ++source->attack_state.reflection_count;
    ++other->attack_state.reflection_count;
    reset_collision_extents();
    return true;
}

void CBattleManagerBase::resolve_object_clash(::AttackObject *left, ::AttackObject *right)
{
    if (!test_hurt_boxes_overlap(left, right)) {
        return;
    }

    short left_clash_rank = left->attack_state.prepared_sequence->input_window_or_clash_rank;
    if (left_clash_rank != 0) {
        short right_clash_rank = right->attack_state.prepared_sequence->input_window_or_clash_rank;
        if (left_clash_rank == right_clash_rank) {
            left->attack_state.collision_result = CollisionClashInterrupted;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = CollisionClashInterrupted;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        } else if (left_clash_rank < right_clash_rank) {
            left->attack_state.collision_result = CollisionClashInterrupted;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = CollisionClashResisted;
        } else if (right_clash_rank != 0) {
            left->attack_state.collision_result = CollisionClashResisted;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = CollisionClashInterrupted;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        } else if (left_clash_rank <
                   right->attack_state.prepared_sequence->command_gate_or_clash_value) {
            // The cross-source slot makes this branch asymmetric.
            left->attack_state.collision_result = CollisionClashInterrupted;
            left->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        } else {
            left->attack_state.collision_result = CollisionClashResisted;
            left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            right->attack_state.collision_result = CollisionClashOverpowered;
            right->attack_state.remaining_hits = right->attack_state.prepared_remaining_hits - 1;
        }
    } else {
        PatGroup *right_sequence = right->attack_state.prepared_sequence;
        if (right_sequence->input_window_or_clash_rank != 0) {
            if (right_sequence->command_gate_or_clash_value < 0) {
                right->attack_state.remaining_hits =
                    right->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = CollisionClashInterrupted;
            } else {
                left->attack_state.collision_result = CollisionClashOverpowered;
                left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = CollisionClashResisted;
                right->attack_state.remaining_hits =
                    right->attack_state.prepared_remaining_hits - 1;
            }
        } else {
            short left_fallback_clash_value =
                left->attack_state.prepared_sequence->command_gate_or_clash_value;
            if (left_fallback_clash_value > right_sequence->command_gate_or_clash_value) {
                right->attack_state.remaining_hits =
                    right->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = CollisionClashInterrupted;
            } else if (left_fallback_clash_value < right_sequence->command_gate_or_clash_value) {
                left->attack_state.collision_result = CollisionClashInterrupted;
                left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
            } else {
                left->attack_state.collision_result = CollisionClashResisted;
                left->attack_state.remaining_hits = left->attack_state.prepared_remaining_hits - 1;
                right->attack_state.collision_result = CollisionClashResisted;
                right->attack_state.remaining_hits =
                    right->attack_state.prepared_remaining_hits - 1;
            }
        }
    }
    reset_collision_extents();
}

} // namespace th105
