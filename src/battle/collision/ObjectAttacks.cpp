#include "Collision.hpp"

namespace th105 {

namespace {

unsigned frame_flags_50(const CollisionObject *object)
{
    return object->prepared_frame->flags_50;
}

} // namespace

// 0x0046DB30: each side's attacking objects against the other side's
// hittable objects, and against their own side's when the frame allows it.
void CBattleManagerBase::resolve_attacks_on_objects()
{
    typedef std::list<void *> ObjectList;
    Character **fighter = fighters;
    int fighter_count = 2;

    do {
        const int source_slot =
            static_cast<int>((*fighter)->player_index);
        for (ObjectList::iterator source = object_attackers[source_slot].begin(),
                 source_end = object_attackers[source_slot].end();
             source != source_end; ++source) {
            if (static_cast<CollisionObject *>(*source)->collision_result == 0 &&
                static_cast<CollisionObject *>(*source)->remaining_hits != 0) {
                Character *other_fighter = (*fighter)->attack_state.opponent;
                const int other_slot =
                    static_cast<int>(other_fighter->player_index);
                for (ObjectList::iterator other = hittable_objects[other_slot].begin(),
                         other_end = hittable_objects[other_slot].end();
                     other != other_end; ++other) {
                    if (!try_group_b_pair_response(
                            static_cast<CollisionObject *>(*source),
                            static_cast<CollisionObject *>(*other)))
                        try_group_a_vs_group_b_interaction(
                            static_cast<CollisionObject *>(*source),
                            static_cast<CollisionObject *>(*other));
                }

                if ((frame_flags_50(static_cast<CollisionObject *>(*source)) &
                     0x100000) != 0) {
                    for (ObjectList::iterator same = hittable_objects[source_slot].begin(),
                             same_end = hittable_objects[source_slot].end();
                         same != same_end; ++same) {
                        if (*source != *same) {
                            if (!try_group_b_pair_response(
                                    static_cast<CollisionObject *>(*source),
                                    static_cast<CollisionObject *>(*same)))
                                try_group_a_vs_group_b_interaction(
                                    static_cast<CollisionObject *>(*source),
                                    static_cast<CollisionObject *>(*same));
                        }
                    }
                }
            }
        }
        ++fighter;
    } while (--fighter_count != 0);
}

} // namespace th105
