#include "Collision.hpp"

namespace th105 {

void CollisionContext::apply_terminal_outcome(
    AttackCandidate *candidate,
    Fighter *fighter)
{
    AttackCandidateFrame *frame = candidate->prepared_frame_1a4;
    fighter->consume_counter_484_steps(1);
    reset_hit_exchange_scratch(candidate->owner_16c, fighter);

    candidate->collision_result = 2;
    candidate->remaining_hits = candidate->prepared_remaining_hits - 1;
    candidate->hit_stop = frame->result_2e;
    candidate->owner_16c->combo_modifiers |= 4;

    fighter->hit_stop = frame->result_30;
    fighter->hit_velocity_x = frame->response_3c;
    fighter->hit_velocity_y = frame->response_40;
    fighter->untech_time = 0x4000;

    candidate->owner_16c->adjust_capped_counter_558(frame->amount_34);

    if (candidate->owner_16c->scale_4d8 > 0.0f) {
        deferred_7c[fighter->player_index] +=
            static_cast<short>(
                (static_cast<short>(frame->amount_34) / 2) *
                candidate->owner_16c->scale_4d8);
    }

    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(0x14);
    emit_effect_at_collision_center(0x35, fighter->facing);
    reset_collision_extents();
}

} // namespace th105
