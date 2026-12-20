#include "Collision.hpp"

#include <cstring>

namespace th105 {

void CBattleManagerBase::reset_collision_extents()
{
    overlap_left = -10000;
    overlap_top = -10000;
    overlap_right = 10000;
    overlap_bottom = 10000;
}

void CBattleManagerBase::accumulate_collision_extents(
    const LocalAabb *first,
    const LocalAabb *second)
{
    // X endpoints may arrive reversed; narrow the running intersection with
    // the lesser and greater endpoint of each box in turn.
    int first_x = first->left;
    int first_x2 = first->right;
    if (first_x < first_x2) {
        if (overlap_left < first_x) {
            overlap_left = first_x;
        }
        first_x = first->right;
    } else {
        if (overlap_left < first_x2) {
            overlap_left = first_x2;
        }
        first_x = first->left;
    }
    if (overlap_right > first_x) {
        overlap_right = first_x;
    }

    int second_x = second->left;
    int second_x2 = second->right;
    if (second_x < second_x2) {
        if (overlap_left < second_x) {
            overlap_left = second_x;
        }
        second_x = second->right;
    } else {
        if (overlap_left < second_x2) {
            overlap_left = second_x2;
        }
        second_x = second->left;
    }
    if (overlap_right > second_x) {
        overlap_right = second_x;
    }

    if (overlap_top < first->top) {
        overlap_top = first->top;
    }
    if (overlap_top < second->top) {
        overlap_top = second->top;
    }
    if (overlap_bottom > first->bottom) {
        overlap_bottom = first->bottom;
    }
    if (overlap_bottom > second->bottom) {
        overlap_bottom = second->bottom;
    }
}

int CBattleManagerBase::test_and_accumulate_float_aabb_overlap(
    WorldAabb *first,
    WorldAabb *second)
{
    float differences[4];
    differences[0] = second->left - first->right;
    differences[2] = first->left - second->right;
    differences[1] = second->top - first->bottom;
    differences[3] = first->top - second->bottom;

    // The target tests sign bits after float subtraction, including signed
    // zero and NaN representations; this is not a generic <= overlap test.
    typedef char FloatBitsHaveSameSize[sizeof(float) == sizeof(unsigned) ? 1 : -1];
    unsigned second_left_gap_bits, first_left_gap_bits;
    unsigned second_top_gap_bits, first_top_gap_bits;
    std::memcpy(&second_left_gap_bits, &differences[0], sizeof(second_left_gap_bits));
    std::memcpy(&first_left_gap_bits, &differences[2], sizeof(first_left_gap_bits));
    std::memcpy(&second_top_gap_bits, &differences[1], sizeof(second_top_gap_bits));
    std::memcpy(&first_top_gap_bits, &differences[3], sizeof(first_top_gap_bits));
    unsigned sign_bits = second_left_gap_bits & first_left_gap_bits &
                         second_top_gap_bits & first_top_gap_bits;
    if (sign_bits & 0x80000000u) {
        accumulate_float_collision_extents(first, second);
        return 1;
    }
    return 0;
}

void CBattleManagerBase::transform_local_aabb_to_world(
    const ::AnimationObject *actor,
    const LocalAabb *local,
    WorldAabb *world)
{
    if (actor->facing == 1) {
        world->left = static_cast<float>(local->left) + actor->position_x;
        world->right = static_cast<float>(local->right) + actor->position_x;
    } else {
        world->left = actor->position_x - static_cast<float>(local->right);
        world->right = actor->position_x - static_cast<float>(local->left);
    }
    world->top = static_cast<float>(local->top) - actor->position_y;
    world->bottom = static_cast<float>(local->bottom) - actor->position_y;
}

} // namespace th105
