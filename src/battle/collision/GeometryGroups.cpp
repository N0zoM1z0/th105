#include "Collision.hpp"

namespace th105 {

namespace {

CollisionAabb *prepared_box(CollisionObject *object, int base, signed char index)
{
    return reinterpret_cast<CollisionAabb *>(
        reinterpret_cast<unsigned char *>(object) + base + index * 0x10);
}

ShapeWords *prepared_descriptor(
    CollisionObject *object,
    int base,
    signed char index)
{
    return reinterpret_cast<ShapeWords **>(
        reinterpret_cast<unsigned char *>(object) + base)[index];
}

CollisionAabb *primary_box(CollisionObject *object)
{
    return *reinterpret_cast<CollisionAabb **>(
        reinterpret_cast<unsigned char *>(object) + 0x32c);
}

} // namespace

int CBattleManagerBase::test_group_a_against_primary_box(
    CollisionObject *first,
    CollisionObject *second)
{
    const signed char &count = *reinterpret_cast<const signed char *>(
        reinterpret_cast<const unsigned char *>(first) + 0x1af);
    int result = 0;
    if (primary_box(second) == 0) {
        return 0;
    }

    for (signed char index = 0;
         index < count;
         ++index) {
        ShapeWords *descriptor = prepared_descriptor(first, 0x304, index);

        if (descriptor != 0) {
            CollisionAabb *aabb = prepared_box(first, 0x204, index);
            const int shaped_hit = test_aabb_against_descriptor_shape(
                aabb, descriptor, primary_box(second));
            result |= shaped_hit;
        } else {
            CollisionAabb *const primary = primary_box(second);
            CollisionAabb *aabb = prepared_box(first, 0x204, index);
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
