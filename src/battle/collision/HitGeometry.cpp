#include "Collision.hpp"

namespace th105 {

void CBattleManagerBase::accumulate_rotated_extents(const LocalAabb *first,
                                                    const RotatedBoxEdges *edges,
                                                    const LocalAabb *second)
{
    LocalAabb local;
    local.left = first->left;
    local.right = first->right;
    local.top = edges->y0 + first->top;
    local.bottom = edges->y1 + first->top;
    accumulate_collision_extents(&local, second);
}

void CBattleManagerBase::accumulate_rotated_pair_extents(const LocalAabb *first,
                                                         const RotatedBoxEdges *first_edges,
                                                         const LocalAabb *second,
                                                         const RotatedBoxEdges *second_edges)
{
    LocalAabb first_local;
    LocalAabb second_local;
    first_local.left = first->left;
    first_local.right = first->right;
    first_local.top = first_edges->y0 + first->top;
    first_local.bottom = first_edges->y1 + first->top;
    second_local.left = second->left;
    second_local.right = second->right;
    second_local.top = second_edges->y0 + second->top;
    second_local.bottom = second_edges->y1 + second->top;
    accumulate_collision_extents(&first_local, &second_local);
}

int CBattleManagerBase::test_point_in_rotated_box(const LocalAabb *aabb,
                                                  const RotatedBoxEdges *edges, int x, int y)
{
    const int q0 = edges->y0 * (aabb->top - y) - 1 + edges->x0 * (aabb->left - x);
    const int q1 = edges->y0 * (y - aabb->bottom) - 1 + edges->x0 * (x - aabb->right);
    const int q2 = (aabb->top - y) * edges->y1 - 1 + (aabb->left - x) * edges->x1;
    const int q3 = edges->y1 * (y - aabb->bottom) - 1 + edges->x1 * (x - aabb->right);
    // Each sign mask is -1 for a negative edge value; the point is inside when
    // all four are negative.
    return (q0 >> 31) & (q1 >> 31) & (q2 >> 31) & (q3 >> 31);
}

int CBattleManagerBase::test_aabb_against_rotated_box(const LocalAabb *first,
                                                      const RotatedBoxEdges *edges,
                                                      const LocalAabb *second)
{
    // The broad phase ANDs four wrapping 32-bit endpoint differences.
    unsigned overlap = edges->y0 - second->bottom + first->top;
    overlap &= second->top - edges->y1 - first->top;
    overlap &= first->left - second->right;
    overlap &= second->left - first->right;
    if ((overlap & 0x80000000u) == 0) {
        return 0;
    }

    if ((second->bottom - first->top) * edges->y1 + edges->x1 * (second->right - first->left) < 0) {
        return 0;
    }
    if ((second->top - first->top) * edges->y0 + edges->x0 * (second->right - first->left) < 0) {
        return 0;
    }
    if ((second->bottom - first->bottom) * edges->y0 + edges->x0 * (second->left - first->right) >
        0) {
        return 0;
    }
    if ((second->top - first->bottom) * edges->y1 + edges->x1 * (second->left - first->right) > 0) {
        return 0;
    }

    accumulate_rotated_extents(first, edges, second);
    return 1;
}

int CBattleManagerBase::test_rotated_boxes_overlap(const LocalAabb *first,
                                                   const RotatedBoxEdges *first_edges,
                                                   const LocalAabb *second,
                                                   const RotatedBoxEdges *second_edges)
{
    // Like the single-edges gate, combine wrapped endpoint differences.
    if (((((second_edges->y0 + second->top) - (first_edges->y1 + first->top)) &
          (second->left - first->right) &
          ((first_edges->y0 + first->top) - (second_edges->y1 + second->top)) &
          (first->left - second->right)) &
         0x80000000u) != 0) {
        if (test_point_in_rotated_box(first, first_edges, second->left, second->top) ||
            test_point_in_rotated_box(first, first_edges, second->right, second->bottom) ||
            test_point_in_rotated_box(first, first_edges, second->left + second_edges->x0,
                                      second->top + second_edges->y0) ||
            test_point_in_rotated_box(first, first_edges, second->left + second_edges->x1,
                                      second->top + second_edges->y1) ||
            test_point_in_rotated_box(second, second_edges, first->left, first->top)) {
            accumulate_rotated_pair_extents(first, first_edges, second, second_edges);
            return 1;
        }
    }
    return 0;
}

} // namespace th105
