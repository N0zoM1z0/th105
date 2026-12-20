#include "Collision.hpp"

namespace th105 {

int CBattleManagerBase::test_group_a_against_primary_box(
    ::AttackObject *first,
    ::AttackObject *second)
{
    const signed char &count = first->attack_state.attack_box_count;
    int result = 0;
    if (second->attack_state.collision_box_ptr == 0) {
        return 0;
    }

    for (signed char index = 0;
         index < count;
         ++index) {
        ShapeWords *descriptor = first->attack_state.attack_box_shape_ptrs[index];

        if (descriptor != 0) {
            LocalAabb *aabb = &first->attack_state.attack_boxes[index];
            const int shaped_hit = test_aabb_against_descriptor_shape(
                aabb, descriptor, second->attack_state.collision_box_ptr);
            result |= shaped_hit;
        } else {
            LocalAabb *const primary = second->attack_state.collision_box_ptr;
            LocalAabb *aabb = &first->attack_state.attack_boxes[index];
            int hit;
            unsigned overlap = static_cast<unsigned>(primary->top) - aabb->bottom;
            overlap &= static_cast<unsigned>(aabb->top) - primary->bottom;
            overlap &= static_cast<unsigned>(aabb->left) - primary->right;
            overlap &= static_cast<unsigned>(primary->left) - aabb->right;
            if ((overlap & 0x80000000u) != 0) {
                accumulate_collision_extents(aabb, primary);
                hit = 1;
            } else {
                hit = 0;
            }
            result |= hit;
        }
    }
    return result;
}

} // namespace th105
