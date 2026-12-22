// Attack-box against hurt-box traversal with native per-call descriptor reloads.
#include "battle/collision/Collision.hpp"
#include <stddef.h>
namespace th105 {
int CBattleManagerBase::test_attack_against_hurt_boxes(
    ::AttackObject *first,
    ::AttackObject *second)
{
    const signed char &second_count = second->attack_state.hurt_box_count;
    int result = 0;
    for (signed char first_index = 0; first_index < first->attack_state.attack_box_count; ++first_index) {
        if (first->attack_state.attack_box_shape_ptrs[first_index] != 0) {
            for (signed char second_index = 0; second_index < second_count; ++second_index) {
                ShapeWords *second_descriptor =
                    second->attack_state.hurt_box_shape_ptrs[second_index];
                if (second_descriptor != 0)
                    result |= test_descriptor_shapes_overlap(
                        (&first->attack_state.attack_boxes[first_index]), first->attack_state.attack_box_shape_ptrs[first_index],
                        (&second->attack_state.hurt_boxes[second_index]), second_descriptor);
                else
                    result |= test_aabb_against_descriptor_shape(
                        (&first->attack_state.attack_boxes[first_index]),
                        first->attack_state.attack_box_shape_ptrs[first_index],
                        (&second->attack_state.hurt_boxes[second_index]));
            }
        } else {
            for (signed char second_index = 0; second_index < second_count; ++second_index) {
                ShapeWords *second_descriptor =
                    second->attack_state.hurt_box_shape_ptrs[second_index];
                int hit;
                if (second_descriptor != 0) {
                    hit = test_aabb_against_descriptor_shape(
                        (&second->attack_state.hurt_boxes[second_index]), second_descriptor,
                        (&first->attack_state.attack_boxes[first_index]));
                } else {
                    LocalAabb *second_box = (&second->attack_state.hurt_boxes[second_index]);
                    LocalAabb *first_box = (&first->attack_state.attack_boxes[first_index]);
                    unsigned overlap = static_cast<unsigned>(second_box->top) - first_box->bottom;
                    overlap &= static_cast<unsigned>(first_box->top) - second_box->bottom;
                    overlap &= static_cast<unsigned>(first_box->left) - second_box->right;
                    overlap &= static_cast<unsigned>(second_box->left) - first_box->right;
                    if ((overlap & 0x80000000u) != 0) {
                        accumulate_collision_extents(first_box, second_box);
                        hit = 1;
                    } else {
                        hit = 0;
                    }
                }
                result |= hit;
            }
        }
    }
    return result;
}
}
