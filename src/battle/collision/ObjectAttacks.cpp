#include "Collision.hpp"
#include "CollisionResults.hpp"

namespace th105 {

namespace {

unsigned prepared_attack_flags(const ::AttackObject *object)
{
    return object->attack_state.prepared_frame->attack_flags;
}

} // namespace

// 0x0046DB30: each side's attacking objects against the other side's
// hittable objects, and against their own side's when the frame allows it.
void CBattleManagerBase::resolve_attacks_on_objects()
{
    typedef std::list< ::AttackObject *> ObjectList;
    Character **fighter = fighters;
    int fighter_count = 2;

    do {
        const int source_slot =
            static_cast<int>((*fighter)->player_index);
        for (ObjectList::iterator source = object_hit_candidates[source_slot].begin(),
                 source_end = object_hit_candidates[source_slot].end();
             source != source_end; ++source) {
            // Test once per source: a contact does not end the target scan.
            if ((*source)->attack_state.collision_result == CollisionNone &&
                (*source)->attack_state.remaining_hits != 0) {
                Character *other_fighter = (*fighter)->attack_state.opponent;
                const int other_slot =
                    static_cast<int>(other_fighter->player_index);
                for (ObjectList::iterator other = objects_with_hurt_boxes[other_slot].begin(),
                         other_end = objects_with_hurt_boxes[other_slot].end();
                     other != other_end; ++other) {
                    if (!try_reflect_object(
                            (*source),
                            (*other)))
                        try_damage_object(
                            (*source),
                            (*other));
                }

                if ((prepared_attack_flags((*source)) &
                     PatCanHitOwnSide) != 0) {
                    for (ObjectList::iterator same = objects_with_hurt_boxes[source_slot].begin(),
                             same_end = objects_with_hurt_boxes[source_slot].end();
                         same != same_end; ++same) {
                        if (*source != *same) {
                            if (!try_reflect_object(
                                    (*source),
                                    (*same)))
                                try_damage_object(
                                    (*source),
                                    (*same));
                        }
                    }
                }
            }
        }
        ++fighter;
    } while (--fighter_count != 0);
}

} // namespace th105
