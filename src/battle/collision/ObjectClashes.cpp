#include "Collision.hpp"

namespace th105 {

// 0x0046DD40: clashes between hittable objects, first within each side
// (only an initiator with PatCanHitOwnSide), then across sides.
void CBattleManagerBase::resolve_object_clashes()
{
    // Same-side pass: only an object with PatCanHitOwnSide can
    // initiate a clash. Ordered pairs are visited, except self-pairs.
    for (int slot = 0; slot < 2; ++slot) {
        std::list< ::AttackObject *>::iterator outer = objects_with_hurt_boxes[slot].begin();
        std::list< ::AttackObject *>::iterator end = objects_with_hurt_boxes[slot].end();
        for (; outer != end; ++outer) {
            if (((*outer)->attack_state.prepared_frame->attack_flags & PatCanHitOwnSide) != 0 &&
                ((*outer)->attack_state.prepared_frame->state_flags & PatObjectDamageTarget) == 0 &&
                (*outer)->attack_state.prepared_remaining_hits != 0 &&
                ((*outer)->attack_state.prepared_frame->state_flags & PatObjectReflector) == 0) {
                std::list< ::AttackObject *>::iterator inner =
                    objects_with_hurt_boxes[slot].begin();
                std::list< ::AttackObject *>::iterator inner_end =
                    objects_with_hurt_boxes[slot].end();
                for (; inner != inner_end; ++inner) {
                    if (((*inner)->attack_state.prepared_frame->state_flags &
                         PatObjectDamageTarget) == 0 &&
                        (*inner)->attack_state.prepared_remaining_hits != 0 &&
                        ((*inner)->attack_state.prepared_frame->state_flags & PatObjectReflector) ==
                            0 &&
                        *inner != *outer) {
                        resolve_object_clash(*outer, *inner);
                    }
                }
            }
        }
    }
    // Cross-side pass: visit side 0 against side 1 once.
    // Both sides use the same frame-flag and snapshot-slot gates as above;
    // this pass does not require the initiator bit used in the first pass.
    std::list< ::AttackObject *>::iterator outer = objects_with_hurt_boxes[0].begin();
    std::list< ::AttackObject *>::iterator left_end = objects_with_hurt_boxes[0].end();
    for (; outer != left_end; ++outer) {
        if (((*outer)->attack_state.prepared_frame->state_flags & PatObjectDamageTarget) == 0 &&
            (*outer)->attack_state.prepared_remaining_hits != 0 &&
            ((*outer)->attack_state.prepared_frame->state_flags & PatObjectReflector) == 0) {
            std::list< ::AttackObject *>::iterator inner = objects_with_hurt_boxes[1].begin();
            std::list< ::AttackObject *>::iterator right_end = objects_with_hurt_boxes[1].end();
            for (; inner != right_end; ++inner) {
                if (((*inner)->attack_state.prepared_frame->state_flags & PatObjectDamageTarget) ==
                        0 &&
                    (*inner)->attack_state.prepared_remaining_hits != 0 &&
                    ((*inner)->attack_state.prepared_frame->state_flags & PatObjectReflector) ==
                        0) {
                    resolve_object_clash(*outer, *inner);
                }
            }
        }
    }
}
} // namespace th105
