#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "Collision.hpp"
#include "battle/collision/CollisionResults.hpp"

namespace th105 {

void CBattleManagerBase::apply_guard_crush(
    ::AttackObject *candidate,
    Character *fighter)
{
    CharacterFrameData *frame = candidate->attack_state.prepared_frame;
    fighter->crush_spirit_orbs(1);
    reset_hit_exchange_scratch(candidate->attack_state.credited_fighter, fighter);

    candidate->attack_state.collision_result = CollisionGuardContact;
    candidate->attack_state.remaining_hits = candidate->attack_state.prepared_remaining_hits - 1;
    candidate->attack_state.hit_stop = frame->source_guard_hitstop;
    candidate->attack_state.credited_fighter->combo_modifiers |= ComboGuardCrush;

    fighter->attack_state.hit_stop = frame->target_guard_hitstop;
    fighter->attack_state.hit_velocity_x = frame->target_hit_velocity_x;
    fighter->attack_state.hit_velocity_y = frame->target_hit_velocity_y;
    fighter->untech_time = 0x4000;

    candidate->attack_state.credited_fighter->add_card_gauge(frame->guard_card_gain);

    if (candidate->attack_state.credited_fighter->card_gauge_drain_fraction > 0.0f) {
        collision_card_drain_by_side[fighter->player_index] +=
            static_cast<short>(
                (static_cast<short>(frame->guard_card_gain) / 2) *
                candidate->attack_state.credited_fighter->card_gauge_drain_fraction);
    }

    update_fighter_facing_from_other_x(fighter);
    dispatch_indexed_event(SystemSoundGuard);
    emit_effect_at_collision_center(CommonEffectBorderCrash, fighter->facing);
    reset_collision_extents();
}

} // namespace th105
