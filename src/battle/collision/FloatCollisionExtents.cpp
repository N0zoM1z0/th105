#include "Collision.hpp"

namespace th105 {

void CBattleManagerBase::accumulate_float_collision_extents(
    WorldAabb *first,
    WorldAabb *second)
{
    if (first->left < first->right) {
        if (overlap_left < first->left)
            overlap_left = first->left;
        if (overlap_right > first->right)
            overlap_right = first->right;
    } else {
        if (overlap_left < first->right)
            overlap_left = first->right;
        if (overlap_right > first->left)
            overlap_right = first->left;
    }

    if (second->left < second->right) {
        if (overlap_left < second->left)
            overlap_left = second->left;
        if (overlap_right > second->right)
            overlap_right = second->right;
    } else {
        if (overlap_left < second->right)
            overlap_left = second->right;
        if (overlap_right > second->left)
            overlap_right = second->left;
    }

    if (overlap_top < first->top)
        overlap_top = first->top;
    if (overlap_top < second->top)
        overlap_top = second->top;
    if (overlap_bottom > first->bottom)
        overlap_bottom = first->bottom;
    if (overlap_bottom > second->bottom)
        overlap_bottom = second->bottom;
}

} // namespace th105
