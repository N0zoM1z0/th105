#include "Collision.hpp"

namespace th105 {

bool CollisionContext::try_group_a_vs_group_b_interaction(
    CollisionObject *source,
    CollisionObject *other)
{
    if ((other->frame_158->flags_4c & 0x40) == 0) {
        return false;
    }
    if (!test_group_a_against_group_b(source, other)) {
        return false;
    }

    source->result_180 = 9;
    source->remaining_hits_184 = source->snapshot_remaining_hits_1a0 - 1;
    source->hitstop_186 = source->prepared_frame_1a4->source_hitstop_2a;
    other->value_174 -= source->prepared_frame_1a4->quantity_1c;
    dispatch_indexed_event(source->prepared_frame_1a4->indexed_event_44);
    emit_effect_at_collision_center(
        source->prepared_frame_1a4->effect_46,
        static_cast<unsigned char>(source->facing_104));
    reset_collision_extents();
    return true;
}

bool CollisionContext::try_group_b_pair_response(
    CollisionObject *source,
    CollisionObject *other)
{
    if ((source->prepared_frame_1a4->flags_4c & 0x80000) == 0) {
        return false;
    }
    if ((other->frame_158->flags_50 & 0x20000) != 0) {
        return false;
    }
    if (other->gate_189 != 0) {
        return false;
    }
    if (!test_group_b_against_group_b(source, other)) {
        return false;
    }

    other->facing_104 = -other->facing_104;
    other->owner_16c = source->owner_16c;
    other->owner_170 = source->owner_170;
    ++source->counter_188;
    ++other->counter_188;
    reset_collision_extents();
    return true;
}

void CollisionContext::resolve_group_b_object_clash(
    CollisionObject *left,
    CollisionObject *right)
{
    if (!test_group_b_against_group_b(left, right)) {
        return;
    }

    short left_value_12 = left->frame_1a8->value_12;
    if (left_value_12 != 0) {
        short right_value_12 = right->frame_1a8->value_12;
        if (left_value_12 == right_value_12) {
            left->result_180 = 4;
            left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
            right->result_180 = 4;
            right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
        } else if (left_value_12 < right_value_12) {
            left->result_180 = 4;
            left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
            right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
            right->result_180 = 8;
        } else if (right_value_12 != 0) {
            left->result_180 = 8;
            left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
            right->result_180 = 4;
            right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
        } else if (left_value_12 < right->frame_1a8->value_10) {
            // Observed 1.06a cross-source slot; this branch is asymmetric.
            left->result_180 = 4;
            left->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
        } else {
            left->result_180 = 8;
            left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
            right->result_180 = 5;
            right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
        }
    } else {
        CollisionObjectClashFrame *right_frame = right->frame_1a8;
        if (right_frame->value_12 != 0) {
            if (right_frame->value_10 < 0) {
                right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
                right->result_180 = 4;
            } else {
                left->result_180 = 5;
                left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
                right->result_180 = 8;
                right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
            }
        } else {
            short left_value_10 = left->frame_1a8->value_10;
            if (left_value_10 > right_frame->value_10) {
                right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
                right->result_180 = 4;
            } else if (left_value_10 < right_frame->value_10) {
                left->result_180 = 4;
                left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
            } else {
                left->result_180 = 8;
                left->remaining_hits_184 = left->snapshot_remaining_hits_1a0 - 1;
                right->result_180 = 8;
                right->remaining_hits_184 = right->snapshot_remaining_hits_1a0 - 1;
            }
        }
    }
    reset_collision_extents();
}

} // namespace th105
