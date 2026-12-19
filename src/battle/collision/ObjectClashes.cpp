#include "Collision.hpp"

namespace th105 {

// 0x0046DD40: clashes between hittable objects, first within each side
// (only an initiator with flags_50 bit 0x100000), then across sides.
void CBattleManagerBase::resolve_object_clashes()
{
    // Same-side pass: only an object with flags_50 bit 0x100000 can
    // initiate a clash. Ordered pairs are visited, except self-pairs.
    for (int slot=0;slot<2;++slot) {
        std::list<void *>::iterator outer=hittable_objects[slot].begin();
        std::list<void *>::iterator end=hittable_objects[slot].end();
        for (;outer!=end;++outer) {
            if ((static_cast<AttackObject *>(*outer)->attack_state.prepared_frame->flags_50&0x100000)!=0 &&
                (static_cast<AttackObject *>(*outer)->attack_state.prepared_frame->flags_4c&0x40)==0 &&
                static_cast<AttackObject *>(*outer)->attack_state.prepared_remaining_hits!=0 &&
                (static_cast<AttackObject *>(*outer)->attack_state.prepared_frame->flags_4c&0x80000)==0) {
                std::list<void *>::iterator inner=hittable_objects[slot].begin();
                std::list<void *>::iterator inner_end=hittable_objects[slot].end();
                for (;inner!=inner_end;++inner) {
                    if ((static_cast<AttackObject *>(*inner)->attack_state.prepared_frame->flags_4c&0x40)==0 &&
                        static_cast<AttackObject *>(*inner)->attack_state.prepared_remaining_hits!=0 &&
                        (static_cast<AttackObject *>(*inner)->attack_state.prepared_frame->flags_4c&0x80000)==0 &&
                        *inner!=*outer) {
                        resolve_group_b_object_clash(static_cast<CollisionObject *>(*outer),static_cast<CollisionObject *>(*inner));
                    }
                }
            }
        }
    }
    // Cross-side pass: visit family 1 slot 0 against slot 1 once.
    // Both sides use the same frame-flag and snapshot-slot gates as above;
    // this pass does not require the initiator bit used in the first pass.
    std::list<void *>::iterator outer=hittable_objects[0].begin();
    std::list<void *>::iterator left_end=hittable_objects[0].end();
    for (;outer!=left_end;++outer) {
        if ((static_cast<AttackObject *>(*outer)->attack_state.prepared_frame->flags_4c&0x40)==0 &&
            static_cast<AttackObject *>(*outer)->attack_state.prepared_remaining_hits!=0 &&
            (static_cast<AttackObject *>(*outer)->attack_state.prepared_frame->flags_4c&0x80000)==0) {
            std::list<void *>::iterator inner=hittable_objects[1].begin();
            std::list<void *>::iterator right_end=hittable_objects[1].end();
            for (;inner!=right_end;++inner) {
                if ((static_cast<AttackObject *>(*inner)->attack_state.prepared_frame->flags_4c&0x40)==0 &&
                    static_cast<AttackObject *>(*inner)->attack_state.prepared_remaining_hits!=0 &&
                    (static_cast<AttackObject *>(*inner)->attack_state.prepared_frame->flags_4c&0x80000)==0) {
                    resolve_group_b_object_clash(static_cast<CollisionObject *>(*outer),static_cast<CollisionObject *>(*inner));
                }
            }
        }
    }
}
} // namespace th105
