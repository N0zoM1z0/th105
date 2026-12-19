#include "Collision.hpp"

namespace th105 {

void CBattleManagerBase::apply_terminal_outcome(
    AttackCandidate *candidate,
    Character *fighter)
{
    AttackCandidateFrame *frame = candidate->prepared_frame;
    fighter->crush_spirit_orbs(1);
    reset_hit_exchange_scratch(candidate->related_object, fighter);

    candidate->collision_result = 2;
    candidate->remaining_hits = candidate->prepared_remaining_hits - 1;
    candidate->hit_stop = frame->result_2e;
    candidate->related_object->combo_modifiers |= 4;

    fighter->attack_state.hit_stop = frame->result_30;
    fighter->attack_state.hit_velocity_x = frame->response_3c;
    fighter->attack_state.hit_velocity_y = frame->response_40;
    fighter->untech_time = 0x4000;

    candidate->related_object->add_card_gauge(frame->amount_34);

    if (candidate->related_object->scale_4d8 > 0.0f) {
        deferred_7c[fighter->player_index] +=
            static_cast<short>(
                (static_cast<short>(frame->amount_34) / 2) *
                candidate->related_object->scale_4d8);
    }

    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(0x14);
    emit_effect_at_collision_center(0x35, fighter->facing);
    reset_collision_extents();
}

} // namespace th105
