#include "Collision.hpp"

namespace th105 {

void CBattleManagerBase::accumulate_descriptor_extents(const LocalAabb *first,
                                                       const ShapeWords *descriptor,
                                                       const LocalAabb *second)
{
    LocalAabb local;
    local.left = first->left;
    local.right = first->right;
    local.top = descriptor->y0 + first->top;
    local.bottom = descriptor->y1 + first->top;
    accumulate_collision_extents(&local, second);
}

void CBattleManagerBase::accumulate_descriptor_pair_extents(const LocalAabb *first,
                                                            const ShapeWords *first_descriptor,
                                                            const LocalAabb *second,
                                                            const ShapeWords *second_descriptor)
{
    LocalAabb first_local;
    LocalAabb second_local;
    first_local.left = first->left;
    first_local.right = first->right;
    first_local.top = first_descriptor->y0 + first->top;
    first_local.bottom = first_descriptor->y1 + first->top;
    second_local.left = second->left;
    second_local.right = second->right;
    second_local.top = second_descriptor->y0 + second->top;
    second_local.bottom = second_descriptor->y1 + second->top;
    accumulate_collision_extents(&first_local, &second_local);
}

int CBattleManagerBase::test_descriptor_point_inside(const LocalAabb *aabb,
                                                     const ShapeWords *descriptor, int x, int y)
{
    const int q0 = descriptor->y0 * (aabb->top - y) - 1 + descriptor->x0 * (aabb->left - x);
    const int q1 = descriptor->y0 * (y - aabb->bottom) - 1 + descriptor->x0 * (x - aabb->right);
    const int q2 = (aabb->top - y) * descriptor->y1 - 1 + (aabb->left - x) * descriptor->x1;
    const int q3 = descriptor->y1 * (y - aabb->bottom) - 1 + descriptor->x1 * (x - aabb->right);
    // Each sign mask is -1 for a negative edge value; the point is inside when
    // all four are negative.
    return (q0 >> 31) & (q1 >> 31) & (q2 >> 31) & (q3 >> 31);
}

int CBattleManagerBase::test_aabb_against_descriptor_shape(const LocalAabb *first,
                                                           const ShapeWords *descriptor,
                                                           const LocalAabb *second)
{
    // The broad phase ANDs four wrapping 32-bit endpoint differences.
    unsigned overlap = descriptor->y0 - second->bottom + first->top;
    overlap &= second->top - descriptor->y1 - first->top;
    overlap &= first->left - second->right;
    overlap &= second->left - first->right;
    if ((overlap & 0x80000000u) == 0) {
        return 0;
    }

    if ((second->bottom - first->top) * descriptor->y1 +
            descriptor->x1 * (second->right - first->left) <
        0) {
        return 0;
    }
    if ((second->top - first->top) * descriptor->y0 +
            descriptor->x0 * (second->right - first->left) <
        0) {
        return 0;
    }
    if ((second->bottom - first->bottom) * descriptor->y0 +
            descriptor->x0 * (second->left - first->right) >
        0) {
        return 0;
    }
    if ((second->top - first->bottom) * descriptor->y1 +
            descriptor->x1 * (second->left - first->right) >
        0) {
        return 0;
    }

    accumulate_descriptor_extents(first, descriptor, second);
    return 1;
}

int CBattleManagerBase::test_descriptor_shapes_overlap(const LocalAabb *first,
                                                       const ShapeWords *first_descriptor,
                                                       const LocalAabb *second,
                                                       const ShapeWords *second_descriptor)
{
    // Like the single-descriptor gate, combine wrapped endpoint differences.
    if (((((second_descriptor->y0 + second->top) - (first_descriptor->y1 + first->top)) &
          (second->left - first->right) &
          ((first_descriptor->y0 + first->top) - (second_descriptor->y1 + second->top)) &
          (first->left - second->right)) &
         0x80000000u) != 0) {
        if (test_descriptor_point_inside(first, first_descriptor, second->left, second->top) ||
            test_descriptor_point_inside(first, first_descriptor, second->right, second->bottom) ||
            test_descriptor_point_inside(first, first_descriptor,
                                         second->left + second_descriptor->x0,
                                         second->top + second_descriptor->y0) ||
            test_descriptor_point_inside(first, first_descriptor,
                                         second->left + second_descriptor->x1,
                                         second->top + second_descriptor->y1) ||
            test_descriptor_point_inside(second, second_descriptor, first->left, first->top)) {
            accumulate_descriptor_pair_extents(first, first_descriptor, second, second_descriptor);
            return 1;
        }
    }
    return 0;
}

} // namespace th105
