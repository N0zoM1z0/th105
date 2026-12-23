#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/iku/IkuActions.hpp"
#include "battle/BattleState.hpp"
#include "battle/StageGeometry.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/fighter/FighterGates.hpp"
#include "engine/AbsoluteScalarFloat.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"

using namespace th105;

__forceinline int Iku::signed_facing()
{
    return facing;
}

__forceinline signed char Iku::reverse_facing()
{
    return -facing;
}

__forceinline unsigned Iku::random_roll(int limit)
{
    return selector_random_roll(limit);
}

__forceinline bool Iku::sequence_entry(short sequence)
{
    return sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == sequence;
}

__forceinline void Iku::advance_or_action(short action)
{
    if (advance_frame_and_dispatch())
        set_action(action);
}

__forceinline void Iku::begin_effect()
{
    pending_time_stop = 40;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
}

__forceinline void Iku::finish_effect(int outcome)
{
    dispatch_indexed_sequence_window(0, outcome, 60);
    advance_secondary_event_effect_cycle();
}

__forceinline void Iku::emit_ryuuguu_messenger_swarm_triplet(bool reverse_first)
{
    dispatch_character_wave_handle(14);
    float payload[3];
    payload[0] = random_roll(360);
    payload[1] = 12.0f;
    payload[2] = 0.0f;
    spawn_owned_object_via_manager(IkuObjectRyuuguuMessengerSwarm, position_x, position_y + 275.0,
                                   reverse_first ? reverse_facing() : facing, 1, payload, 3);
    payload[2] = 5.0f;
    spawn_owned_object_via_manager(IkuObjectRyuuguuMessengerSwarm, position_x, position_y + 275.0,
                                   reverse_facing(), 1, payload, 3);
    payload[2] = 6.0f;
    spawn_owned_object_via_manager(IkuObjectRyuuguuMessengerSwarm, position_x, position_y + 275.0,
                                   reverse_facing(), 1, payload, 3);
}

__forceinline void Iku::emit_six_ring(float speed, bool ahead, float *payload)
{
    for (int angle = 0; angle < 360; angle += 60) {
        unsigned roll = random_roll(30);
        payload[0] = angle + 30.0 + static_cast<float>(roll);
        payload[1] = speed;
        payload[2] = 2.0f;
        if (payload[0] >= 0.0f && payload[0] <= 180.0f) {
            spawn_owned_object_via_manager(IkuObjectHagoromoWaterB,
                                           ahead ? (signed_facing() * 55) + position_x : position_x,
                                           position_y, facing, 1, payload, 3);
        } else {
            spawn_owned_object_via_manager(IkuObjectHagoromoWaterB,
                                           ahead ? (signed_facing() * 55) + position_x : position_x,
                                           position_y, facing, -1, payload, 3);
        }
    }
}

__forceinline void Iku::emit_six_ring(float speed, bool ahead)
{
    float payload[3];
    emit_six_ring(speed, ahead, payload);
}

__forceinline void Iku::emit_story_thunder_thornfish_ring(float speed, double offset,
                                                          float *payload)
{
    // Unlike the integer ring above, this counter is a float.
    for (float ray = 0.0f; ray < 12.0f; ray += 1.0f) {
        payload[0] = offset == 0.0 ? ray * 30.0 : ray * 30.0 + offset;
        payload[1] = speed;
        payload[2] = 7.0f;
        spawn_owned_object_via_manager(IkuStoryObjectThunderThornfish, position_x,
                                       position_y + 100.0, facing, 1, payload, 3);
    }
}

__forceinline void Iku::clamp_x(float upper, float lower)
{
    if (velocity_x > upper)
        velocity_x = upper;
    if (velocity_x < lower)
        velocity_x = lower;
}

__forceinline void Iku::clamp_y(float upper, float lower)
{
    if (velocity_y > upper)
        velocity_y = upper;
    if (velocity_y < lower)
        velocity_y = lower;
}

__forceinline void Iku::steer(bool fixed_limit)
{
    ++count_2;
    float x = signed_facing() * (attack_state.opponent->position_x - position_x);
    // Keep X's rounded argument ahead of Y evaluation. The peer Y field
    // is a reference, without an accessor-return temporary.
    const float &peer_y = attack_state.opponent->position_y;
    angle_2 = -atan2_degrees(peer_y - position_y, x);
    // Raw code uses FCHS twice, with no subtraction/decrement by one.
    velocity_x = lookup_orientation_cosine_quantized_abs(-angle_2) * 0.5 + velocity_x;
    if (fixed_limit)
        clamp_x(5.0f, -5.0f);
    velocity_y = lookup_orientation_sine_quantized_abs(-angle_2) * 0.5 + velocity_y;
    if (fixed_limit) {
        clamp_y(5.0f, -5.0f);
    } else {
        // Each mode tests the X upper bound before the remaining clamps.
        if (g_battle_difficulty == DifficultyLunatic) {
            clamp_x(6.0f, -6.0f);
            clamp_y(6.0f, -6.0f);
        } else if (g_battle_difficulty == DifficultyEasy) {
            clamp_x(4.0f, -4.0f);
            clamp_y(4.0f, -4.0f);
        } else {
            clamp_x(5.0f, -5.0f);
            clamp_y(5.0f, -5.0f);
        }
    }
    face_opponent_and_flip_horizontal_velocity();
}

__forceinline void Iku::restore_surface_motion()
{
    position_y = stage_surface_height_at_x(this);
    zero_velocity_acceleration();
}

__forceinline void Iku::emit_ryuujin_lightning(float *payload)
{
    // Each coordinate is rounded to float before it is passed; facing is signed
    // for the offset and its raw byte is the direction.
    spawn_owned_object_via_manager(IkuObjectRyuujinLightning, (facing * 99) + position_x,
                                   position_y + 145.0, facing, 1, payload, 3);
}

__forceinline void Iku::emit_ryuujin_lightning_phase(int count)
{
    if (count_1 % 6 == 0 && count_2 < count) {
        float payload[3];
        payload[2] = 0.0f;
        // Separate tests that re-read the state and coordinates after each call.
        if (count_2 == 0) {
            payload[0] = -30.0f;
            payload[1] = 10.0f;
            emit_ryuujin_lightning(payload);
            payload[0] = -15.0f;
            emit_ryuujin_lightning(payload);
        }
        if (count_2 == 1) {
            payload[0] = -20.0f;
            payload[1] = 20.0f;
            emit_ryuujin_lightning(payload);
            payload[0] = -10.0f;
            emit_ryuujin_lightning(payload);
        }
        if (count_2 == 2) {
            payload[0] = -10.0f;
            payload[1] = 30.0f;
            emit_ryuujin_lightning(payload);
            payload[0] = -5.0f;
            emit_ryuujin_lightning(payload);
        }
        if (count == 4 && count_2 == 3) {
            payload[0] = -5.0f;
            payload[1] = 40.0f;
            emit_ryuujin_lightning(payload);
            payload[0] = -2.5f;
            emit_ryuujin_lightning(payload);
        }
        ++count_2;
    }
    ++count_1;
}

__forceinline void Iku::start_ryuujin_lightning_emission(bool second_variant)
{
    flag_0 = 1;
    consume_spirit(200, 120);
    // 566 and 568 store +180 before the counter helper, 565 and 567 after it.
    if (second_variant)
        attack_state.collision_result = th105::CollisionHitConfirm;
    charge_card_gauge(50);
    if (!second_variant)
        attack_state.collision_result = th105::CollisionHitConfirm;
    dispatch_character_wave_handle(18);
}

__forceinline void Iku::advance_spell_frame()
{
    if (advance_frame_and_dispatch())
        set_action(FighterStand);
}

__forceinline void Iku::begin_spell_effect()
{
    pending_time_stop = 40;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
}

__forceinline void Iku::finish_spell_effect(int outcome)
{
    dispatch_indexed_sequence_window(0, outcome, 60);
    advance_secondary_event_effect_cycle();
}

__forceinline void Iku::emit_upper_object(int object, float *payload)
{
    spawn_owned_object_via_manager(object, (signed_facing() * 99) + position_x, position_y + 145.0,
                                   facing, 1, payload, 3);
}

__forceinline void Iku::emit_static_homing_bullet_aimed(int variant)
{
    float x = signed_facing() * (attack_state.opponent->position_x - position_x);
    const float &peer_y = attack_state.opponent->position_y;
    angle_2 = -atan2_degrees(peer_y - position_y, x);
    if (variant == 1) {
        if (angle_2 < -60.0)
            angle_2 = -60.0f;
        if (angle_2 > -45.0f)
            angle_2 = -45.0f;
    } else if (variant == 2) {
        if (angle_2 < 45.0f)
            angle_2 = 45.0f;
        if (angle_2 > 60.0)
            angle_2 = 60.0f;
    } else {
        if (angle_2 < -10.0f)
            angle_2 = -10.0f;
        if (angle_2 > 10.0f)
            angle_2 = 10.0f;
    }
    charge_card_gauge(50);
    float payload[3] = {variant == 1 ? -45.0f : variant == 2 ? 45.0f : 0.0f, 17.5f, 0.0f};
    emit_upper_object(IkuObjectStaticHomingBullet, payload);
    attack_state.collision_result = th105::CollisionHitConfirm;
    dispatch_character_wave_handle(14);
    consume_spirit(200, 120);
}

__forceinline void Iku::emit_upper_burst(bool second, bool wave_first)
{
    float payload[3] = {second ? -2.0f : 2.0f, 0.0f, 2.0f};
    emit_upper_object(IkuObjectDragonEye, payload);
    attack_state.collision_result = th105::CollisionHitConfirm;
    // Only airborne573 publishes the wave before the scaled counter.
    if (wave_first)
        dispatch_character_wave_handle(22);
    charge_card_gauge(50);
    if (!wave_first)
        dispatch_character_wave_handle(22);
    consume_spirit(200, 120);
}

__forceinline bool Iku::middle_frame(short frame)
{
    return frame_timer == 0 && frame_index == frame;
}

__forceinline void Iku::middle_decelerate(double amount)
{
    velocity_x = velocity_x - amount;
    if (velocity_x < 0.0f)
        velocity_x = 0.0f;
}

__forceinline void Iku::middle_cost(int floor, int scaled)
{
    consume_spirit(200, floor);
    charge_card_gauge(scaled);
}

__forceinline void Iku::spawn_middle(int object, int ahead, double height, float *payload)
{
    spawn_owned_object_via_manager(object,
                                   ahead == 0 ? position_x : (signed_facing() * ahead) + position_x,
                                   position_y + height, facing, 1, payload, 3);
}

__forceinline void Iku::middle_ring(int object, int ahead, float speed, bool on_surface,
                                    float *payload)
{
    for (int angle = 0; angle < 360; angle += 60) {
        unsigned roll = random_roll(30);
        payload[0] = angle + 30.0 + static_cast<float>(roll);
        payload[1] = speed;
        payload[2] = 2.0f;
        if (payload[0] >= 0.0f && payload[0] <= 180.0f) {
            spawn_owned_object_via_manager(
                object, ahead == 0 ? position_x : (signed_facing() * ahead) + position_x,
                on_surface ? stage_surface_height_at_x(this) : position_y, facing, 1, payload, 3);
        } else {
            spawn_owned_object_via_manager(
                object, ahead == 0 ? position_x : (signed_facing() * ahead) + position_x,
                on_surface ? stage_surface_height_at_x(this) : position_y, facing, -1, payload, 3);
        }
    }
}

__forceinline void Iku::middle_ring(int object, int ahead, float speed, bool on_surface)
{
    float payload[3];
    middle_ring(object, ahead, speed, on_surface, payload);
}

__forceinline void Iku::middle_fan_shot_b(int ahead, double height, double first, int step,
                                          int limit)
{
    float payload[3] = {0.0f, 8.0f, 0.0f};
    for (int ray = 0; ray < limit; ray += step) {
        payload[0] = first - ray;
        spawn_owned_object_via_manager(IkuObjectShotB, (signed_facing() * ahead) + position_x,
                                       position_y + height, facing, 1, payload, 3);
    }
}

__forceinline void Iku::middle_scatter_shot_c(bool second_sequence)
{
    float payload[3] = {second_sequence ? 15.0f : 10.0f, 35.0f, 3.0f};
    spawn_middle(IkuObjectShotC, 70, 140.0, payload);
    payload[0] = second_sequence ? 0.0f : -10.0f;
    spawn_middle(IkuObjectShotC, 70, 140.0, payload);
    payload[0] = second_sequence ? -15.0f : 20.0f;
    spawn_middle(IkuObjectShotC, 70, 140.0, payload);
    payload[0] = second_sequence ? 35.0f : -20.0f;
    spawn_middle(IkuObjectShotC, 70, 140.0, payload);
    if (second_sequence) {
        payload[0] = -35.0f;
        spawn_middle(IkuObjectShotC, 70, 140.0, payload);
    }
}

__forceinline void Iku::opening_brake(double amount, bool clear_motion)
{
    if (velocity_x > 0.0f) {
        velocity_x = velocity_x - amount;
        if (velocity_x < 0.0f) {
            if (clear_motion)
                zero_velocity_acceleration();
            else
                velocity_x = 0.0f;
            if (clear_motion)
                carry_dash_momentum = 0;
        }
    }
    // Keep this second independent test after the first possible store/call.
    if (velocity_x < 0.0f) {
        velocity_x = velocity_x + amount;
        if (velocity_x > 0.0f) {
            if (clear_motion)
                zero_velocity_acceleration();
            else
                velocity_x = 0.0f;
            if (clear_motion)
                carry_dash_momentum = 0;
        }
    }
}

__forceinline void Iku::opening_periodic_effect(bool reverse)
{
    emit_effect(CommonEffectDashLineAlternate,
                (position_x + 50.0) - static_cast<float>(mt19937_next_u32() % 100U),
                (mt19937_next_u32() % 200U) + position_y, reverse ? reverse_facing() : facing, 1);
}

__forceinline void Iku::opening_effect_pair(bool reverse, bool ahead, double height)
{
    emit_effect(CommonEffectDashRing, ahead ? (signed_facing() * 80) + position_x : position_x,
                position_y + height, reverse ? reverse_facing() : facing, 1);
    emit_effect(CommonEffectDashBurst, position_x, position_y + height,
                reverse ? reverse_facing() : facing, 1);
    dispatch_indexed_event_member(SystemSoundDash);
}

__forceinline void Iku::opening_face_and_select_exit(int sequence)
{
    if (facing == 1) {
        if (position_x > attack_state.opponent->position_x) {
            facing = -1;
            velocity_x = -velocity_x;
            select_sequence(sequence);
        } else {
            select_sequence(sequence);
        }
    } else {
        if (position_x < attack_state.opponent->position_x) {
            facing = reverse_facing();
            velocity_x = -velocity_x;
            select_sequence(sequence);
        } else {
            select_sequence(sequence);
        }
    }
}

__forceinline void Iku::opening_face_and_select_exit_frame(int sequence)
{
    if (facing == 1) {
        if (position_x > attack_state.opponent->position_x) {
            facing = -1;
            velocity_x = -velocity_x;
            select_sequence(sequence);
            set_sequence_frame(frame_0);
        } else {
            select_sequence(sequence);
            set_sequence_frame(frame_0);
        }
    } else {
        if (position_x < attack_state.opponent->position_x) {
            facing = reverse_facing();
            velocity_x = -velocity_x;
            select_sequence(sequence);
            set_sequence_frame(frame_0);
        } else {
            select_sequence(sequence);
            set_sequence_frame(frame_0);
        }
    }
}

void Iku::update_action()
{
    default_center_x = 0;
    default_center_y = 117;
    if (attack_state.health <= 0 || attack_state.opponent->attack_state.health < 0)
        melee_ward_ticks = 0;
    if (melee_ward_ticks > 0)
        --melee_ward_ticks;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        guard_barrier_spawned == 0) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast &&
            current_action < FighterCrouchingGuardFirst) {
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           (signed_facing() * 71) + position_x, position_y + 137.0,
                                           facing, 1, 0, 0);
        }
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard) {
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           (signed_facing() * 58) + position_x, position_y + 87.0,
                                           facing, 1, 0, 0);
        }
        if (current_action == FighterAirGuard) {
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           (signed_facing() * 43) + position_x, position_y + 136.0,
                                           facing, 1, 0, 0);
        }
    }
    if (attack_state.hit_stop != 0 || attack_state.opponent->time_stop != 0)
        return;
    switch (current_action) {
    case FighterStand: {
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f)
            carry_dash_momentum = 0;
        if (!carry_dash_momentum)
            zero_velocity_acceleration();
        else
            opening_brake(0.5, true);
        break;
    }

    case FighterCrouchDown: {
        resolve_stage_surface_landing_transition();

        if (!carry_dash_momentum)
            zero_velocity_acceleration();
        else
            opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) {
            set_action(FighterCrouch);
        }
        return;
    }

    case FighterCrouch: {
        resolve_stage_surface_landing_transition();

        if (!carry_dash_momentum)
            zero_velocity_acceleration();
        else
            opening_brake(0.5, true);
        break;
    }

    case FighterStandUp: {
        resolve_stage_surface_landing_transition();

        if (!carry_dash_momentum)
            zero_velocity_acceleration();
        else
            opening_brake(0.5, true);
        if (advance_frame_and_dispatch() && frame_index == 0) {
            set_action(FighterStand);
        }
        return;
    }

    case FighterWalkForward: {
        resolve_stage_surface_landing_transition();
        velocity_x = 2.5f;
        break;
    }

    case FighterWalkBackward: {
        resolve_stage_surface_landing_transition();
        velocity_x = -3.0f;
        break;
    }

    case FighterNeutralJump: {
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    restore_surface_motion();
                    return;
                }
            }
        }
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.35f;
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterForwardJump: {
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    restore_surface_motion();
                    return;
                }
            }
        }
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 3.5f;
            velocity_y = 11.0f;
            acceleration_y = 0.35f;
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterBackwardJump: {
        if (sequence_index == 0) {
            resolve_stage_surface_landing_transition();
            if (sequence_index == 0 && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    restore_surface_motion();
                    return;
                }
            }
        }
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = -3.5f;
            velocity_y = 11.0f;
            acceleration_y = 0.35f;
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterFall: {
        if (acceleration_y == 0.0f)
            acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        break;
    }

    case FighterLand: {
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (input_vertical == 0) {
                set_action(FighterStand);
                return;
            }
            set_action(FighterCrouch);
            return;
        }
        return;
    }

    case FighterGetUpForward: {
        if ((sequence_index == 0) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1) && sequence_time >= 40) {
            zero_velocity_acceleration();
            select_sequence(2);
            return;
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_entry(1))
            velocity_x = 14.5f;
        return;
    }

    case FighterGetUpBack: {
        if ((sequence_index == 0) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1) && sequence_time >= 40) {
            zero_velocity_acceleration();
            select_sequence(2);
            return;
        }
        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_entry(1))
            velocity_x = -14.5f;
        return;
    }

    case FighterGetUp: {
        resolve_stage_surface_landing_transition();

        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterStand);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (sequence_index == 0 && frame_index == 5 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }

        return;
    }

    case FighterGroundDashForward: {
        if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;

        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                opening_periodic_effect(false);
            if (input_vertical < 0) {
                if (signed_facing() * input_horizontal > 0) {
                    set_action(FighterDashHighJumpForward);
                    return;
                }
                set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((signed_facing() * input_horizontal <= 0 && count_0 > (1)) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_x = 8.5f;
            opening_effect_pair(false, true, 80.0);
        }
        return;
    }

    case FighterGroundDashBack: {
        if (melee_ward_ticks > 0 && sequence_index < 3)
            melee_invulnerable_time = 2;
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = velocity_x + 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            opening_periodic_effect(true);
        if (sequence_index < 3) {
            velocity_y = (velocity_y - acceleration_y);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (sequence_entry(1)) {
            ++count_0;
            velocity_x = -8.5f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            opening_effect_pair(true, false, 80.0);
        }
        return;
    }

    case FighterAirDashForward: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            opening_periodic_effect(false);
        advance_frame_and_dispatch();
        if (sequence_index == 0 && middle_frame(2)) {
            work_short_0 = 0;
            velocity_x = 9.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.35f;
            opening_effect_pair(false, true, 110.0);
        }
        if (sequence_entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterAirDashBack: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        if (((sequence_index < 3)) && sequence_time % 5 == 0)
            opening_periodic_effect(true);
        advance_frame_and_dispatch();
        if (sequence_index == 0 && middle_frame(2)) {
            velocity_x = -9.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.35f;
            opening_effect_pair(true, false, 120.0);
        }
        if (sequence_entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterGroundDashForwardBrake: {
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.35f;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterHighJumpNeutral: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 18.5f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterHighJumpForward: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 7.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterHighJumpBack: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = ((-7.0f));
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterDashHighJump: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = (((2.0f)));
            velocity_y = 17.5f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterDashHighJumpForward: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = (((8.0f)));
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(1)) {
            dispatch_indexed_event_member(SystemSoundDash);
            if (angle_1 >= 135.0f || angle_1 <= -135.0f) {
                select_sequence(6);
                return;
            }
            if (angle_1 > 45.0f || angle_1 < -45.0f) {
                select_sequence(4);
                return;
            }
        }
        if (sequence_entry(9))
            select_sequence(5);
        if (sequence_entry(10)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(11)) {
            set_action(FighterFall);
            return;
        }
        if (input_vertical > 0) {
            if (signed_facing() * input_horizontal > 0)
                heading_1 = -45;
            else if (signed_facing() * input_horizontal < 0)
                heading_1 = -135;
            else
                heading_1 = -90;
        } else if (input_vertical < 0) {
            if (signed_facing() * input_horizontal > 0)
                heading_1 = 45;
            else if (signed_facing() * input_horizontal < 0)
                heading_1 = 135;
            else
                heading_1 = 90;
        } else {
            if (signed_facing() * input_horizontal > 0)
                heading_1 = 0;
            else if (signed_facing() * input_horizontal < 0)
                heading_1 = 180;
        }
        if (sequence_index == 9 || sequence_index == 10 || sequence_index == 11)
            velocity_y -= acceleration_y;
        else if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        if (sequence_index > 0 && sequence_index < 9) {
            ++count_3;
            turn_2 = heading_1 - (static_cast<int>(angle_1));
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (angle_1 > 180.0f)
                angle_1 = angle_1 - 360.0;
            if (angle_1 < -180.0f)
                angle_1 = angle_1 + 360.0;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 + 3.0;
                else
                    angle_1 = angle_1 + 2.5;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 - 3.0;
                else
                    angle_1 = angle_1 - 2.5;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(4, 1);
            else
                consume_spirit(8, 1);
            if ((sequence_index == 1 || sequence_index == 2) &&
                (angle_1 > 60.0 || angle_1 < -60.0)) {
                select_sequence(3);
                return;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                if (angle_1 <= 45.0f && angle_1 >= -45.0f) {
                    select_sequence(1);
                    return;
                }
                if (angle_1 >= 135.0f || angle_1 <= -135.0f) {
                    select_sequence(6);
                    return;
                }
            }
            if ((sequence_index == 6 || sequence_index == 7) && angle_1 < 120.0 &&
                angle_1 > -120.0) {
                select_sequence(8);
                return;
            }
            if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                    if (sequence_index == 1 || sequence_index == 2) {
                        opening_face_and_select_exit(9);
                    }
                    if (sequence_index == 3) {
                        frame_0 = frame_index;
                        opening_face_and_select_exit_frame(9);
                    }
                    if (sequence_index == 4 || sequence_index == 5) {
                        opening_face_and_select_exit(10);
                    }
                    if (sequence_index == 6 || sequence_index == 7) {
                        opening_face_and_select_exit(11);
                    }
                    if (sequence_index == 8) {
                        frame_0 = frame_index;
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(11);
                                set_sequence_frame(frame_0);
                                return;
                            } else {
                                select_sequence(11);
                                set_sequence_frame(frame_0);
                                return;
                            }
                        } else {
                            if (position_x < attack_state.opponent->position_x) {
                                facing = reverse_facing();
                                velocity_x = -velocity_x;
                                select_sequence(11);
                                set_sequence_frame(frame_0);
                                return;
                            } else {
                                select_sequence(11);
                                set_sequence_frame(frame_0);
                                return;
                            }
                        }
                    }
                    return;
                }
            }
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            if (sequence_index < 9) {
                reset_transform();
                set_action(FighterFlightLanding);
            } else {
                set_action(FighterLand);
                zero_velocity_acceleration();
            }
        }
        return;
    }

    case FighterFlightLanding: {
        resolve_stage_surface_landing_transition();
        opening_brake(0.75, false);
        advance_or_action(FighterStand);
        return;
    }

    case FighterBorderEscapeJump: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            {
                restore_surface_motion();
                return;
            }
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 18.5f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterBorderEscapeJumpForward: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = 7.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterBorderEscapeJumpBack: {
        if (sequence_index == 0)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            restore_surface_motion();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f) {
            if (melee_ward_ticks > 0)
                melee_invulnerable_time = 2;
            graze_time = 2;
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (sequence_entry(1)) {
            velocity_x = ((-7.0f));
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }

    case FighterGroundBorderEscapeForward: {
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                opening_periodic_effect(false);

            ++count_0;
            if ((signed_facing() * input_horizontal <= 0 && count_0 > (11)) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 2 && frame_timer == 0) {
            velocity_x = 4.25f;
            opening_effect_pair(false, true, 80.0);
        }
        return;
    }

    case FighterGroundBorderEscapeBack: {
        if (melee_ward_ticks > 0 && sequence_index < 3)
            melee_invulnerable_time = 2;
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x = velocity_x + 1.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            opening_periodic_effect(true);
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (sequence_entry(1)) {
            ++count_0;
            velocity_x = -8.5f;
            velocity_y = 4.0f;

            opening_effect_pair(true, false, 80.0);
        }
        return;
    }

    case FighterAirBorderEscapeBack: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        if ((((frame_index <= 7))) && sequence_time % 5 == 0)
            opening_periodic_effect(true);
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
        }
        if (sequence_entry(1)) {
            velocity_x = -7.5f;
            velocity_y = 3.5f;
            acceleration_y = 0.45f;
            opening_effect_pair(true, false, 120.0);
        }

        return;
    }

    case FighterAirBorderEscapeForward: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (melee_ward_ticks > 0)
            melee_invulnerable_time = 2;
        if ((((sequence_index == 2))) && sequence_time % 5 == 0)
            opening_periodic_effect(false);
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(1)) {
            work_short_0 = 0;
            velocity_x = 9.0f;
            velocity_y = 3.0f;
            acceleration_y = 0.35f;
            opening_effect_pair(false, true, 110.0);
        }
        if (sequence_entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterAttackA: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(0))
                return;
            {
                bool braking = (carry_dash_momentum != 0);
                if (braking) {
                    velocity_x = velocity_x - (0.5);
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        carry_dash_momentum = 0;
                    }
                }
            }

            advance_or_action(FighterStand);
            if (middle_frame(4)) {
                float payload[3] = {0.0f, 0.0f, 6.0f};
                spawn_middle(IkuObjectMelee, 96, 129.0, payload);
                dispatch_indexed_event_member(SystemSoundSwingLight);
                carry_dash_momentum = 0;
            }

            return;
        }
    }

    case FighterAttackFarA: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(0))
                return;
            {
                bool braking = (carry_dash_momentum != 0);
                if (braking) {
                    velocity_x = velocity_x - (0.5);
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        carry_dash_momentum = 0;
                    }
                }
                if (frame_index > 4)
                    middle_decelerate(1.5);
            }

            advance_or_action(FighterStand);

            {
                if (middle_frame(3))
                    velocity_x = 10.0f;
                if (middle_frame(4)) {
                    middle_ring(IkuObjectHagoromoWaterB, 155, 25.0f, false);
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                    carry_dash_momentum = 0;
                }
            }

            return;
        }
    }

    case FighterAttack6A: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(1))
                return;

            {
                if (input_a == 0)
                    button_held = 0;
                if (sequence_index == 0) {
                    if (velocity_x > 0.0f)
                        velocity_x -= 0.5;
                    if (velocity_x < 0.0f)
                        velocity_x = 0.0f;
                }
                if (sequence_index == 1) {
                    if (velocity_x > 0.0f)
                        velocity_x -= 1.0;
                    if (velocity_x < 0.0f)
                        velocity_x = 0.0f;
                }
            }

            advance_or_action(FighterStand);

            {
                if (sequence_entry(1)) {
                    set_action(FighterStand);
                    return;
                }
                if (sequence_index == 0) {
                    if (middle_frame(5)) {
                        if (button_held) {
                            next_sequence_block();
                            emit_effect(CommonEffectShockwave, position_x, position_y + 150.0,
                                        facing, 1);
                            return;
                        }
                        velocity_x = 11.0f;
                    }
                    if (middle_frame(6)) {
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                        middle_ring(IkuObjectHagoromoWaterB, 125, 25.0f, false);
                    }
                }
                if (sequence_index == 1) {
                    if (middle_frame(1))
                        velocity_x = 20.0f;
                    if (middle_frame(2)) {
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                        middle_ring(IkuObjectHagoromoWaterB, 125, 25.0f, false);
                    }
                }
            }

            return;
        }
    }

    case FighterAttack2A: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(0))
                return;
            {
                bool braking = (carry_dash_momentum > 0);
                if (braking) {
                    velocity_x = velocity_x - (0.6f);
                    if (velocity_x < 0.0f) {
                        velocity_x = 0.0f;
                        carry_dash_momentum = 0;
                    }
                }
            }

            advance_or_action(FighterCrouch);

            if (middle_frame(5))
                dispatch_indexed_event_member(SystemSoundSwingMedium);

            return;
        }
    }

    case FighterAttack3A: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(1))
                return;

            {
                if (input_a == 0)
                    button_held = 0;
                middle_decelerate(0.5);
            }

            advance_or_action(FighterCrouch);

            {
                if (sequence_entry(1)) {
                    set_action(FighterCrouch);
                    return;
                }
                if (sequence_index == 0) {
                    if (middle_frame(3) && button_held == 1) {
                        next_sequence_block();
                        emit_effect(CommonEffectShockwave, (signed_facing() * 11) + position_x,
                                    position_y + 88.0, facing, 1);
                        return;
                    }
                    if (middle_frame(4)) {
                        velocity_x = 15.0f;
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    }
                    if (middle_frame(5))
                        velocity_x = 7.5f;
                }
                if (sequence_index == 1) {
                    if (middle_frame(2)) {
                        velocity_x = 25.0f;
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    }
                    if (middle_frame(3)) {
                        velocity_x = 10.0f;
                        middle_ring(IkuObjectHagoromoWaterB, 155, 25.0f, false);
                    }
                }
            }

            return;
        }
    }

    case FighterDashAttackA: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(1))
                return;

            if (frame_index >= 4)
                middle_decelerate(0.5);

            advance_or_action(FighterStand);

            if (middle_frame(4))
                dispatch_indexed_event_member(SystemSoundSwingHeavy);

            return;
        }
    }

    case FighterAirAttackA: {
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    position_y = stage_surface_height_at_x(this);
                    acceleration_y = 0.0f;
                    velocity_y = 0.0f;
                }
                return;
            }

            advance_or_action(FighterFall);
            if ((sequence_index == 0) && frame_index == 4 && frame_timer == 0)
                dispatch_indexed_event_member(SystemSoundSwingMedium);

            return;
        }
    }

    case FighterAirAttack6A: {
        {
            if (input_a == 0)
                button_held = 0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    restore_surface_motion();
                    return;
                }
            }

            advance_or_action(FighterFall);

            {
                if (sequence_entry(1)) {
                    set_action(FighterFall);
                    return;
                }
                if (sequence_index == 0) {
                    if (middle_frame(2)) {
                        velocity_x = 3.0f;
                        velocity_y = 5.0f;
                        acceleration_y = 0.3f;
                    }
                    if (middle_frame(4))
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    if (middle_frame(7))
                        acceleration_y = 0.6f;
                }
            }

            return;
        }
    }

    case FighterAirAttack2A: {
        {
            if (input_a == 0)
                button_held = 0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    restore_surface_motion();
                    return;
                }
            }

            advance_or_action(FighterFall);

            {
                if (sequence_entry(1)) {
                    set_action(FighterFall);
                    return;
                }
                if (sequence_index == 0) {
                    if (middle_frame(4))
                        dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    if (middle_frame(7))
                        acceleration_y = 0.6f;
                }
            }

            return;
        }
    }

    case FighterAirAttack8A: {
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    restore_surface_motion();
                    return;
                }
            }
            if (sequence_index == 1) {
                velocity_x = velocity_0 * 0.3f;
                velocity_y = velocity_0;
                velocity_0 = velocity_0 - 1.0;
                if (velocity_0 <= 4.0f)
                    velocity_0 = 4.0f;
                if (attack_state.remaining_hits > 0 && attack_state.collision_result != 0) {
                    if (++count_0 >= 4) {
                        attack_state.collision_result = 0;
                        count_0 = 0;
                    }
                }
                if (sequence_time >= 15) {
                    next_sequence_block();
                    acceleration_y = 0.6f;
                    return;
                }
            }
            advance_or_action(FighterFall);

            if (sequence_entry(1)) {
                velocity_0 = 15.0f;
                acceleration_y = 0.0f;
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
            return;
        }
    }

    case FighterAirDiveAttack: {
        if (attack_state.collision_result != 0 && ++count_0 > 5) {
            attack_state.collision_result = 0;
            count_0 = 0;
        }
        if (sequence_index == 1) {
            if (sequence_time == 0)
                velocity_x = 15.0f;
            if (sequence_time % 8 == 0)
                dispatch_indexed_event_member(SystemSoundSwingLight);
            // The second increment in sequence1 is distinct and intentional.
            if (attack_state.collision_result != 0 && ++count_0 > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0f;
                velocity_x = velocity_x * 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            double projected_y = velocity_y + position_y;
            float surface = stage_surface_height_at_x(this);
            if (projected_y <= surface && velocity_y < 0.0f) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        advance_or_action(FighterFall);
        return;
    }

    case FighterAttackAA: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(0))
                return;

            if (frame_index > 1)
                middle_decelerate(2.0);

            advance_or_action(FighterStand);

            if (middle_frame(5)) {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                carry_dash_momentum = 0;
            }

            return;
        }
    }

    case FighterAttackAAA: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(0))
                return;

            if (frame_index > 3)
                middle_decelerate(0.5);

            advance_or_action(FighterStand);

            if (middle_frame(5)) {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                carry_dash_momentum = 0;
            }
            if (middle_frame(10)) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }

            return;
        }
    }

    case FighterAttackAAAA: {
        {
            resolve_stage_surface_landing_transition();

            if (try_directional_high_jump(1))
                return;

            if (frame_index > 5)
                middle_decelerate(3.0);
            advance_or_action(FighterStand);

            {
                if (middle_frame(5)) {
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                    velocity_x = 15.0f;
                    carry_dash_momentum = 0;
                }
                if (middle_frame(6)) {
                    float payload[3] = {0.0f, 0.0f, 5.0f};
                    spawn_middle(IkuObjectMelee, 166, 137.0, payload);
                }
                if (middle_frame(7))
                    velocity_x = 0.0f;
            }
            return;
        }
    }

    case FighterShotB: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && button_held) {
                emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 30),
                            position_y + 112.0, facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                dispatch_character_wave_handle(0);
                middle_cost(45, 30);
                attack_state.collision_result = th105::CollisionHitConfirm;
                middle_fan_shot_b(60, 132.0, 40.0, 20, 100);
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(60, 132.0, 60.0, 15, 135);
            }
        }
        return;
    }

    case FighterShot6B: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && button_held) {
                emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 30),
                            position_y + 112.0, facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                middle_cost(45, 30);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(60, 132.0, 40.0, 20, 100);
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(60, 132.0, 60.0, 15, 135);
            }
        }
        return;
    }

    case FighterShot2B: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        advance_or_action(FighterCrouch);
        if (sequence_entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && button_held) {
                emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 30),
                            position_y + 70.0, facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                middle_cost(45, 30);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(55, 85.0, 12.0, 12, 36);
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(55, 85.0, 10.0, 10, 50);
            }
        }
        return;
    }

    case FighterAirShotB: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            restore_surface_motion();
            return;
        }
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && button_held) {
                emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 30),
                            position_y + 135.0, facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                middle_cost(45, 30);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(52, 150.0, 40.0, 20, 100);
            }
            if (frame_timer == 0) {
                if (frame_index == 14)
                    acceleration_y = 0.5f;
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                middle_cost(45, 50);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(0);
                middle_fan_shot_b(52, 150.0, 60.0, 15, 135);
            }
            if (middle_frame(11))
                acceleration_y = 0.5f;
        }
        return;
    }

    case FighterAirShot2B: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            restore_surface_motion();
            return;
        }
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 4 && button_held) {
                emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 30),
                            position_y + 135.0, facing, 1);
                next_sequence_block();
            }
            if (middle_frame(7)) {
                dispatch_character_wave_handle(0);
                middle_cost(45, 30);
                attack_state.collision_result = th105::CollisionHitConfirm;
                middle_fan_shot_b(52, 150.0, 40.0, 20, 100);
            }
            if (frame_timer == 0) {
                if (frame_index == 14)
                    acceleration_y = 0.5f;
            }
        }
        if (sequence_index == 1) {
            if (middle_frame(4)) {
                dispatch_character_wave_handle(0);
                middle_cost(45, 50);
                attack_state.collision_result = th105::CollisionHitConfirm;
                middle_fan_shot_b(52, 150.0, 60.0, 15, 135);
            }
            if (middle_frame(11))
                acceleration_y = 0.5f;
        }
        return;
    }

    case FighterDashShotB: {
        resolve_stage_surface_landing_transition();
        if (frame_index >= 7)
            velocity_x = velocity_x - 0.75;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        advance_or_action(FighterStand);
        if (middle_frame(6)) {
            float payload[3] = {0.0f, 0.0f, 4.0f};
            spawn_middle(IkuObjectMelee, 166, 137.0, payload);
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterAirShot4B: {
        {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                {
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                }
                return;
            }

            advance_or_action(FighterFall);

            return;
        }
    }

    case FighterShotC: {
        {
            resolve_stage_surface_landing_transition();
            if (input_c == 0)
                button_held = 0;

            advance_or_action(FighterStand);
            if (sequence_entry(1)) {
                set_action(FighterStand);
                return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0) {
                    if (frame_index == (5) && button_held) {
                        float x = (position_x);
                        emit_effect(CommonEffectShockwave, x, position_y + ((160.0)), facing, 1);
                        next_sequence_block();
                    }
                    if (middle_frame(6)) {
                        attack_state.collision_result = th105::CollisionHitConfirm;
                        middle_cost(60, 50);

                        dispatch_character_wave_handle(1);
                        {
                            float payload[3] = {(0.0f), 15.0f, 0.0f};
                            spawn_middle(IkuObjectShotC, (130), ((140.0)), payload);
                        }
                    }
                }
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {(0.0f), 22.5f, 0.0f};
                        spawn_middle(IkuObjectShotC, (130), ((140.0)), payload);
                    }
                }
            }
            return;
        }
    }

    case FighterShot6C: {
        {
            resolve_stage_surface_landing_transition();
            if (input_c == 0)
                button_held = 0;

            advance_or_action(FighterStand);
            if (sequence_entry(1)) {
                set_action(FighterStand);
                return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0) {
                    if (frame_index == (5) && button_held) {
                        float x = (position_x);
                        emit_effect(CommonEffectShockwave, x, position_y + ((160.0)), facing, 1);
                        next_sequence_block();
                    }
                    if (middle_frame(6)) {
                        attack_state.collision_result = th105::CollisionHitConfirm;
                        middle_cost(60, 50);

                        dispatch_character_wave_handle(1);
                        middle_scatter_shot_c(false);
                    }
                }
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    middle_scatter_shot_c(true);
                }
            }
            return;
        }
    }

    case FighterShot2C: {
        if ((sequence_index == 0 && frame_index >= 2) || sequence_index == 1) {
            velocity_y -= acceleration_y;
            velocity_x = velocity_x - 0.1f;
            if (velocity_x < 1.0f)
                velocity_x = 1.0f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                {
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    select_sequence(2);
                    return;
                }
            }
        } else
            resolve_stage_surface_landing_transition();
        advance_or_action(FighterStand);
        if (sequence_index == 0) {
            if (middle_frame(2)) {
                velocity_x = 6.0f;
                velocity_y = 6.0f;
                acceleration_y = 0.2f;
            }
            if (middle_frame(9)) {
                middle_cost(60, 50);
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(16);
                float payload[3] = {-20.0f, 13.0f, 0.0f};
                spawn_middle(IkuObjectShot2C, 75, 168.0, payload);
                middle_ring(IkuObjectShot2C, 0, 15.0f, true, payload);
            }
        }
        return;
    }

    case FighterAirShotC: {
        {
            if (sequence_index == 2)
                resolve_stage_surface_landing_transition();
            if (input_c == 0)
                button_held = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    {
                        restore_surface_motion();
                        return;
                    }
                }
            }
            advance_or_action(FighterStand);
            if (sequence_entry(1)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_entry(2)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 5 && button_held) {
                    emit_effect(CommonEffectShockwave, position_x, position_y + 155.0, facing, 1);
                    next_sequence_block();
                }
                if (middle_frame(6)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {0.0f, 15.0f, 0.0f};
                        spawn_middle(IkuObjectShotC, 130, 145.0, payload);
                    }
                }
                if (middle_frame(9))
                    acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {(0.0f), 22.5f, 0.0f};
                        spawn_middle(IkuObjectShotC, (130), ((145.0)), payload);
                    }
                }
                if (middle_frame(5))
                    acceleration_y = 0.5f;
            }
            return;
        }
    }

    case FighterAirShot6C: {
        {
            if (sequence_index == 2)
                resolve_stage_surface_landing_transition();
            if (input_c == 0)
                button_held = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    {
                        restore_surface_motion();
                        return;
                    }
                }
            }
            advance_or_action(FighterStand);
            if (sequence_entry(1)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_entry(2)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 5 && button_held) {
                    emit_effect(CommonEffectShockwave, position_x, position_y + 155.0, facing, 1);
                    next_sequence_block();
                }
                if (middle_frame(6)) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    middle_cost(60, 50);

                    dispatch_character_wave_handle(1);
                    middle_scatter_shot_c(false);
                }
                if (middle_frame(9))
                    acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    middle_scatter_shot_c(true);
                }
                if (middle_frame(5))
                    acceleration_y = 0.5f;
            }
            return;
        }
    }

    case FighterAirShot2C: {
        {
            if (sequence_index == 2)
                resolve_stage_surface_landing_transition();
            if (input_c == 0)
                button_held = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    {
                        restore_surface_motion();
                        return;
                    }
                }
            }
            advance_or_action(FighterStand);
            if (sequence_entry(1)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_entry(2)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 3 && button_held) {
                    emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 47),
                                position_y + 132.0, facing, 1);
                    next_sequence_block();
                    return;
                }
                if (middle_frame(4)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {30.0f, 15.0f, 5.0f};
                        spawn_middle(IkuObjectShotC, 62, 114.0, payload);
                    }
                }
                if (middle_frame(7))
                    acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {30.0f, 15.0f, 5.0f};
                        spawn_middle(IkuObjectShotC, 62, 114.0, payload);
                        payload[0] = 50.0f;
                        payload[1] = 15.0f;
                        payload[2] = 5.0f;
                        spawn_middle(IkuObjectShotC, 62, 114.0, payload);
                    }
                }
                if (middle_frame(6))
                    acceleration_y = 0.5f;
            }
            return;
        }
    }

    case IkuShot4C: {
        {
            if (sequence_index == 2)
                resolve_stage_surface_landing_transition();
            if (input_c == 0)
                button_held = 0;
            if (sequence_index < 2) {
                velocity_y -= acceleration_y;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    {
                        restore_surface_motion();
                        return;
                    }
                }
            }
            advance_or_action(FighterStand);
            if (sequence_entry(1)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_entry(2)) {
                set_action(FighterFall);
                return;
            }
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 3 && button_held) {
                    emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 47),
                                position_y + 132.0, facing, 1);
                    next_sequence_block();
                    return;
                }
                if (middle_frame(4)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {50.0f, 15.0f, 5.0f};
                        spawn_middle(IkuObjectShotC, 46, 106.0, payload);
                    }
                }
                if (middle_frame(7))
                    acceleration_y = 0.5f;
            }
            if (sequence_index == 1) {
                if (middle_frame(2)) {
                    middle_cost(60, 50);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    dispatch_character_wave_handle(1);
                    {
                        float payload[3] = {50.0f, 15.0f, 5.0f};
                        spawn_middle(IkuObjectShotC, 46, 106.0, payload);
                        payload[0] = 70.0f;
                        payload[1] = 15.0f;
                        payload[2] = 5.0f;
                        spawn_middle(IkuObjectShotC, 46, 106.0, payload);
                    }
                }
                if (middle_frame(6))
                    acceleration_y = 0.5f;
            }
            return;
        }
    }

    case FighterDashShotC: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)))
            velocity_x = velocity_x - 0.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        advance_or_action(FighterStand);
        if (sequence_index == 0) {
            if (middle_frame(2)) {
                velocity_x = 7.5f;
                velocity_y = 5.0f;
                acceleration_y = 0.3f;
            }
            if (middle_frame(9))
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        return;
    }

    case IkuSkillRyuugyoStrike: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index == 0 && frame_index >= 7) {
            velocity_x = velocity_x - 0.75;
            if (frame_index <= 11) {
                if (velocity_x < 1.0f)
                    velocity_x = 1.0f;
            } else {
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (attack_state.collision_result != 0) {
                ++count_0;
                if (attack_state.remaining_hits > 0 && count_0 >= 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
        }
        advance_or_action(FighterStand);
        if (sequence_index == 0) {
            if (middle_frame(8))
                spawn_owned_object_via_manager(IkuObjectRyuugyoStrike,
                                               (signed_facing() * 130) + position_x,
                                               position_y + 125.0, facing, 1, 0, 0);
            if (middle_frame(7)) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                velocity_x = 10.0f;
                dispatch_character_wave_handle(10);
            }
        }
        return;
    }

    case IkuSkillRyuugyoStrike + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index == 0 && frame_index >= 7) {
            velocity_x = velocity_x - 0.75;
            if (frame_index <= 11) {
                if (velocity_x < 1.0f)
                    velocity_x = 1.0f;
            } else {
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (attack_state.collision_result != 0) {
                ++count_0;
                if (attack_state.remaining_hits > 0 && count_0 >= 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
        }
        advance_or_action(FighterStand);
        if (sequence_index == 0) {
            if (middle_frame(8))
                spawn_owned_object_via_manager(IkuObjectRyuugyoStrike,
                                               (signed_facing() * 130) + position_x,
                                               position_y + 125.0, facing, 1, 0, 0);
            if (middle_frame(7)) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                velocity_x = 15.0f;
                dispatch_character_wave_handle(10);
            }
        }
        return;
    }

    case IkuSkillRyuujinStrike: {
        {
            resolve_stage_surface_landing_transition();
            attack_state.skill_index = 4;
            if (input_b == 0)
                button_held = 0;
            advance_or_action(FighterStand);
            if (sequence_entry(1))
                set_action(FighterStand);
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 7 && button_held == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 41),
                                position_y + 192.0, facing, 1);
                    return;
                }
                if (frame_timer == 0 && frame_index == 10) {
                    float payload[3] = {0.0f, 0.0f, 0.0f};
                    spawn_middle(IkuObjectHagoromoWaterB, 150, 120.0, payload);
                    charge_card_gauge(50);
                    consume_spirit(200, 120);
                    middle_ring(IkuObjectHagoromoWaterB, 55, 20.0f, false, payload);
                    dispatch_character_wave_handle(19);
                }
            }
            if (sequence_index == 1 && middle_frame(4)) {
                float payload[3] = {0.0f, 0.0f, 1.0f};
                spawn_middle(IkuObjectHagoromoWaterB, 150, 120.0, payload);
                charge_card_gauge(50);
                consume_spirit(200, 120);
                middle_ring(IkuObjectHagoromoWaterB, 55, 20.0f, false, payload);
                dispatch_character_wave_handle(19);
            }
            return;
        }
    }

    case IkuSkillRyuujinStrike + SkillStrong: {
        {
            resolve_stage_surface_landing_transition();
            attack_state.skill_index = 4;
            if (input_c == 0)
                button_held = 0;
            advance_or_action(FighterStand);
            if (sequence_entry(1))
                set_action(FighterStand);
            if (sequence_index == 0) {
                if (frame_timer == 0 && frame_index == 7 && button_held == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, position_x - (signed_facing() * 41),
                                position_y + 192.0, facing, 1);
                    return;
                }
                if (frame_timer == 0 && frame_index == 10) {
                    float payload[3] = {0.0f, 0.0f, 3.0f};
                    spawn_middle(IkuObjectHagoromoWaterB, 150, 195.0, payload);
                    charge_card_gauge(50);
                    consume_spirit(200, 120);
                    middle_ring(IkuObjectHagoromoWaterB, 55, 20.0f, false, payload);
                    dispatch_character_wave_handle(19);
                }
            }
            if (sequence_index == 1 && middle_frame(4)) {
                float payload[3] = {0.0f, 0.0f, 4.0f};
                spawn_middle(IkuObjectHagoromoWaterB, 150, 195.0, payload);
                charge_card_gauge(50);
                consume_spirit(200, 120);
                middle_ring(IkuObjectHagoromoWaterB, 55, 20.0f, false, payload);
                dispatch_character_wave_handle(19);
            }
            return;
        }
    }

    case IkuSkillHagoromoWater: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 0) {
            if (middle_frame(3))
                consume_spirit(200, 120);
            if (middle_frame(10)) {
                float payload[3];
                middle_ring(IkuObjectHagoromoWaterB, 55, 25.0f, false, payload);
                payload[0] = 0.0f;
                payload[1] = 0.0f;
                payload[2] = 1.0f;
                charge_card_gauge(50);
                spawn_owned_object_via_manager(IkuObjectHagoromoWaterA, position_x, position_y,
                                               facing, -1, payload, 3);
                dispatch_character_wave_handle(11);
            }
        }
        advance_or_action(FighterStand);
        return;
    }

    case IkuSkillHagoromoWater + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 0) {
            if (middle_frame(3))
                consume_spirit(200, 120);
            if (middle_frame(10)) {
                float payload[3];
                middle_ring(IkuObjectHagoromoWaterB, 55, 25.0f, false, payload);
                charge_card_gauge(50);
                payload[0] = 0.0f;
                payload[1] = 0.0f;
                payload[2] = 1.0f;
                spawn_owned_object_via_manager(IkuObjectHagoromoWaterA, position_x, position_y,
                                               facing, -1, payload, 3);
                dispatch_character_wave_handle(11);
            }
        }
        advance_or_action(FighterStand);
        return;
    }

    case IkuSkillHagoromoWind: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        advance_or_action(FighterStand);
        if (sequence_index == 0 && middle_frame(9)) {
            float payload[3] = {0.0f, 10.0f, 0.0f};
            spawn_middle(IkuObjectHagoromoWind, 90, 105.0, payload);
            charge_card_gauge(50);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(16);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        return;
    }

    case IkuSkillHagoromoWind + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        advance_or_action(FighterStand);
        if (sequence_index == 0 && middle_frame(9)) {
            float payload[3] = {0.0f, 10.0f, 6.0f};
            spawn_middle(IkuObjectHagoromoWind, 90, 105.0, payload);
            charge_card_gauge(50);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(16);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        return;
    }

    case IkuSkillRyuugyoWrath: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (input_b == 0)
            button_held = 0;
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (frame_index >= 6 && frame_index <= 13 && skill_levels[IkuLevelRyuugyoWrath] >= 4)
                melee_invulnerable_time = 2;
            if (middle_frame(8)) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                float payload[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                               (position_y + 320.0) + 1000.0, facing, 1, payload,
                                               3);
            }
            if (middle_frame(12)) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                float payload[3] = {0.0f, 0.0f, 2.0f};
                spawn_middle(IkuObjectRyuugyoWrath, 0, 320.0, payload);
                payload[2] = 3.0f;
                spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                               position_y + 320.0, reverse_facing(), 1, payload, 3);
                dispatch_character_wave_handle(13);
                angle_0 = random_roll(360);
                for (int angle = 0; angle < 360; angle += 45) {
                    payload[0] = angle + 22.5 + angle_0;
                    payload[1] = 30.0f;
                    payload[2] = 4.0f;
                    if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                        spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                                       position_y, facing, 1, payload, 3);
                    else
                        spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                                       position_y, facing, -1, payload, 3);
                }
            }
        }
        if (sequence_index == 1 && frame_index == 0 && !button_held) {
            select_sequence(0);
            frame_index = 7;
        }
        return;
    }

    case IkuSkillRyuugyoWrath + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (input_c == 0)
            button_held = 0;
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (frame_index >= 6 && frame_index <= 13 && skill_levels[IkuLevelRyuugyoWrath] >= 4)
                melee_invulnerable_time = 2;
            if (middle_frame(8)) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                float payload[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                               (position_y + 320.0) + 1000.0, facing, 1, payload,
                                               3);
            }
            if (middle_frame(12)) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                float payload[3] = {0.0f, 0.0f, 2.0f};
                spawn_middle(IkuObjectRyuugyoWrath, 0, 320.0, payload);
                payload[2] = 3.0f;
                spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                               position_y + 320.0, reverse_facing(), 1, payload, 3);
                dispatch_character_wave_handle(13);
                angle_0 = random_roll(360);
                for (int angle = 0; angle < 360; angle += 45) {
                    payload[0] = angle + 22.5 + angle_0;
                    payload[1] = 30.0f;
                    payload[2] = 4.0f;
                    if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                        spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                                       position_y, facing, 1, payload, 3);
                    else
                        spawn_owned_object_via_manager(IkuObjectRyuugyoWrath, position_x,
                                                       position_y, facing, -1, payload, 3);
                }
            }
        }
        if (sequence_index == 1 && frame_index == 0 && !button_held) {
            select_sequence(0);
            frame_index = 7;
        }
        return;
    }

    case IkuSkillRyuujinWrath: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0 && middle_frame(12)) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float payload[3] = {0.0f, 0.0f, 0.0f};
            spawn_middle(IkuObjectRyuujinWrath, 0, 320.0, payload);
            payload[2] = 5.0f;
            spawn_middle(IkuObjectRyuujinWrath, 0, 320.0, payload);
            dispatch_character_wave_handle(17);
        }
        return;
    }

    case IkuSkillRyuujinWrath + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0 && middle_frame(12)) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float payload[3] = {0.0f, 1.0f, 0.0f};
            spawn_middle(IkuObjectRyuujinWrath, 0, 320.0, payload);
            payload[2] = 5.0f;
            spawn_middle(IkuObjectRyuujinWrath, 0, 320.0, payload);
            dispatch_character_wave_handle(17);
        }
        return;
    }

    case IkuSkillRyuujinWrath + SkillAirborne: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            double projected_y = velocity_y + position_y;
            float surface = stage_surface_height_at_x(this);
            if (projected_y <= surface && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index <= 1)
            if (input_b == 0)
                button_held = 0;
        advance_or_action(FighterFall);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 8 && button_held == 1) {
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                dispatch_character_wave_handle(7);
                velocity_x = -4.0f;
                velocity_y = 8.0f;
                acceleration_y = 0.5f;
                spawn_owned_object_via_manager(IkuObjectHagoromoWind,
                                               (signed_facing() * 30) + position_x,
                                               position_y + 62.0, facing, 1, 0, 0);
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
        }
        return;
    }

    case IkuSkillStaticHomingBullet: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (input_b == 0)
            button_held = 0;

        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_static_homing_bullet_aimed(0);
            if (frame_timer == 0 && frame_index == 8 && button_held) {
                next_sequence_block();
                return;
            }
        }

        return;
    }

    case IkuSkillStaticHomingBullet + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (input_c == 0)
            button_held = 0;

        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_static_homing_bullet_aimed(((1)));
            if (frame_timer == 0 && frame_index == 8 && button_held) {
                next_sequence_block();
                return;
            }
        }

        return;
    }

    case IkuSkillStaticHomingBullet + SkillAirborne: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (input_b == 0)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_static_homing_bullet_aimed(0);
            if (frame_timer == 0 && frame_index == 8 && button_held) {
                next_sequence_block();
                return;
            }
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if ((sequence_index == 1) && frame_timer == 0 && frame_index == 2)
            acceleration_y = 0.5f;
        return;
    }

    case IkuSkillStaticHomingBullet + SkillAirborneStrong: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (input_c == 0)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 7)
                emit_static_homing_bullet_aimed(((2)));
            if (frame_timer == 0 && frame_index == 8 && button_held) {
                next_sequence_block();
                return;
            }
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if ((sequence_index == 1) && frame_timer == 0 && frame_index == 2)
            acceleration_y = 0.5f;
        return;
    }

    case IkuSkillRyuujinLightning: {
        {
            resolve_stage_surface_landing_transition();
        }

        attack_state.skill_index = 7;
        if (input_b == 0)
            button_held = 0;

        if (flag_0 == 1) {
            if (sequence_index == 0)
                emit_ryuujin_lightning_phase(3);
            if (sequence_index == 1)
                emit_ryuujin_lightning_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action(FighterStand);

        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1) {
                set_action(FighterStand);
                return;
            }
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 150.0, facing, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_ryuujin_lightning_emission(false);
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_ryuujin_lightning_emission(false);
            // The shared tail rechecks the timer after the wave call.
        }
        return;
    }

    case IkuSkillRyuujinLightning + SkillStrong: {
        {
            resolve_stage_surface_landing_transition();
        }

        attack_state.skill_index = 7;
        if (input_c == 0)
            button_held = 0;

        if (flag_0 == 1) {
            if (sequence_index == 0)
                emit_ryuujin_lightning_phase(3);
            if (sequence_index == 1)
                emit_ryuujin_lightning_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action(FighterStand);

        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0) {
            if (sequence_index == 1) {
                set_action(FighterStand);
                return;
            }
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 150.0, facing, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_ryuujin_lightning_emission(true);
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_ryuujin_lightning_emission(true);
            // The shared tail rechecks the timer after the wave call.
        }
        return;
    }

    case IkuSkillRyuujinLightning + SkillAirborne: {
        if (sequence_index == 2) {
            resolve_stage_surface_landing_transition();
        } else {
            velocity_y = velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }

        attack_state.skill_index = 7;
        if (input_b == 0)
            button_held = 0;

        if (flag_0 == 1) {
            if (sequence_index == 0)
                emit_ryuujin_lightning_phase(3);
            if (sequence_index == 1)
                emit_ryuujin_lightning_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action(FighterStand);

        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(2)) {
            set_action(FighterFall);
            return;
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 150.0, facing, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_ryuujin_lightning_emission(false);
            if ((frame_timer == 0) && frame_index == 10)
                acceleration_y = 0.6f;
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_ryuujin_lightning_emission(false);
            // The shared tail rechecks the timer after the wave call.
            if ((frame_timer == 0) && frame_index == 6)
                acceleration_y = 0.6f;
        }
        return;
    }

    case IkuSkillRyuujinLightning + SkillAirborneStrong: {
        if (sequence_index == 2) {
            resolve_stage_surface_landing_transition();
        } else {
            velocity_y = velocity_y - acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }

        attack_state.skill_index = 7;
        if (input_c == 0)
            button_held = 0;

        if (flag_0 == 1) {
            if (sequence_index == 0)
                emit_ryuujin_lightning_phase(3);
            if (sequence_index == 1)
                emit_ryuujin_lightning_phase(4);
        }

        if (advance_frame_and_dispatch())
            set_action(FighterStand);

        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_entry(2)) {
            set_action(FighterFall);
            return;
        }

        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 150.0, facing, 1);
                next_sequence_block();
                return;
            }
            if (frame_timer == 0 && frame_index == 6)
                start_ryuujin_lightning_emission(true);
            if ((frame_timer == 0) && frame_index == 10)
                acceleration_y = 0.6f;
        }

        if (sequence_index == 1) {
            if (frame_timer == 0 && frame_index == 2)
                start_ryuujin_lightning_emission(true);
            // The shared tail rechecks the timer after the wave call.
            if ((frame_timer == 0) && frame_index == 6)
                acceleration_y = 0.6f;
        }
        return;
    }

    case IkuSkillDragonEye: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 11;

        advance_or_action(FighterStand);

        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_upper_burst(false, false);
        }
        return;
    }

    case IkuSkillDragonEye + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 11;

        advance_or_action(FighterStand);

        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_upper_burst(true, false);
        }
        return;
    }

    case IkuSkillDragonEye + SkillAirborne: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 11;
        if (sequence_index < 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_upper_burst(false, false);
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        return;
    }

    case IkuSkillDragonEye + SkillAirborneStrong: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 11;
        if (sequence_index < 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 7)
                emit_upper_burst(true, true);
            if ((frame_timer == 0) && frame_index == 9)
                acceleration_y = 0.5f;
        }
        return;
    }

    case FighterSkillActionLast: {
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35U;
            float payload[3];
            payload[0] = -20 - random_2;
            payload[1] = static_cast<short>(mt19937_next_u32() % 5U + 10U);
            payload[2] = 0.0f;
            spawn_owned_object_via_manager(IkuObjectUnlistedSkill,
                                           ((count_0 + 1) * signed_facing() * 20) + position_x,
                                           position_y, facing, 1, payload, 3);
            payload[0] = mt19937_next_u32() % 360U;
            payload[1] = 0.0f;
            payload[2] = 1.0f;
            spawn_owned_object_via_manager(IkuObjectShotC,
                                           ((count_0 + 1) * signed_facing() * 20) + position_x,
                                           position_y, facing, 1, payload, 3);
            if (count_0 == 1) {
                dispatch_character_wave_handle(0);
                consume_spirit(200, 120);
            }
            ++count_0;
        }
        advance_or_action(FighterStand);
        if (frame_timer == 0 && frame_index == 5)
            count_0 = 1;
        return;
    }

    case IkuSpellRaikoDan: {
        // This 600 reverses the landing/texture call order of its peers.
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        advance_spell_frame();
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_effect(CommonEffectSpellCall, position_x, position_y + 155.0, facing, 1);
            finish_spell_effect(1);
        }
        if (frame_timer == 0 && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(50);
            float payload[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(IkuObjectRaikoDan, (signed_facing() * 130) + position_x,
                                           position_y + 140.0, facing, 1, payload, 3);
        }
        return;
    }

    case IkuSpellRyuugyoDrill: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index >= 7) {
            float adjusted = velocity_x - 0.75;
            velocity_x = adjusted;
            if (frame_index <= 11) {
                if (adjusted < 1.0f)
                    velocity_x = 1.0f;
            } else if (adjusted < 0.0f) {
                velocity_x = 0.0f;
            }
            if (attack_state.collision_result) {
                ++count_0;
                if (attack_state.remaining_hits > 0 && count_0 >= 3) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
        }
        advance_spell_frame();
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_effect(CommonEffectSpellCall, position_x - (signed_facing() * 40),
                        position_y + 190.0, facing, 1);
            finish_spell_effect(3);
        }
        if (frame_timer == 0 && frame_index == 8)
            spawn_owned_object_via_manager(IkuObjectRyuugyoDrill,
                                           (signed_facing() * 130) + position_x, position_y + 125.0,
                                           facing, 1, 0, 0);
        if (frame_timer == 0 && frame_index == 7) {
            velocity_x = 20.0f;
            dispatch_character_wave_handle(10);
            for (int angle = 0; angle < 360; angle += 45) {
                unsigned roll = random_roll(30);
                float payload[3];
                payload[0] = angle + 30.0 + static_cast<float>(roll);
                payload[1] = 20.0f;
                payload[2] = 2.0f;
                if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                    spawn_owned_object_via_manager(IkuObjectHagoromoWaterB,
                                                   (signed_facing() * 55) + position_x, position_y,
                                                   facing, 1, payload, 3);
                else
                    spawn_owned_object_via_manager(IkuObjectHagoromoWaterB,
                                                   (signed_facing() * 55) + position_x, position_y,
                                                   facing, -1, payload, 3);
            }
        }
        return;
    }

    case IkuSpellElekiRyuuguu: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        advance_spell_frame();
        if (sequence_entry(1))
            sequence_time = 0;
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 4) {
                begin_spell_effect();
                emit_effect(CommonEffectSpellCall, (signed_facing() * 58) + position_x,
                            position_y + 85.0, facing, 1);
                finish_spell_effect(3);
            }
            if (frame_timer == 0) {
                if (frame_index == 8) {
                    float payload[3] = {0.0f, 0.0f, 1.0f};
                    spawn_owned_object_via_manager(IkuObjectElekiRyuuguu, position_x,
                                                   position_y + 320.0 + 1000.0, facing, 1, payload,
                                                   3);
                }
                if (frame_timer == 0 && frame_index == 12) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    float payload[3] = {0.0f, 0.0f, 2.0f};
                    spawn_owned_object_via_manager(IkuObjectElekiRyuuguu, position_x, position_y,
                                                   facing, 1, payload, 3);
                    payload[2] = 3.0f;
                    spawn_owned_object_via_manager(IkuObjectElekiRyuuguu, position_x, position_y,
                                                   reverse_facing(), 1, payload, 3);
                    dispatch_character_wave_handle(12);
                    angle_0 = random_roll(360);
                    for (int angle = 0; angle < 360; angle += 45) {
                        payload[0] = angle + 22.5 + angle_0;
                        payload[1] = 40.0f;
                        payload[2] = 4.0f;
                        if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                            spawn_owned_object_via_manager(IkuObjectElekiRyuuguu, position_x,
                                                           position_y, facing, 1, payload, 3);
                        else
                            spawn_owned_object_via_manager(IkuObjectElekiRyuuguu, position_x,
                                                           position_y, facing, -1, payload, 3);
                    }
                }
            }
        }
        if (sequence_index != 1)
            return;
        if (sequence_time % 6 == 0) {
            float payload[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(
                IkuObjectElekiRyuuguu, (selector_random_roll(400) - 200U) + position_x,
                (static_cast<unsigned>(selector_random_roll(500))) + position_y, facing, 1, payload,
                3);
        }
        if (sequence_time >= 60)
            next_sequence_block();
        return;
    }

    case IkuSpellKouryuuBreath: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 32) {
            next_sequence_block();
            return;
        }
        advance_spell_frame();
        if (sequence_entry(1))
            sequence_time = 0;
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_effect(CommonEffectSpellCall, (signed_facing() * 60) + position_x,
                        position_y + 85.0, facing, 1);
            finish_spell_effect(3);
        }
        if (frame_timer == 0 && frame_index == 12) {
            dispatch_character_wave_handle(23);
            float payload[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(IkuObjectKouryuuBreath, position_x, position_y + 360.0,
                                           facing, 1, payload, 3);
        }
        return;
    }

    case IkuSpellThunderFishSwarm: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        advance_spell_frame();
        if (sequence_entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_spell_effect();
            emit_effect(CommonEffectSpellCall, position_x, position_y + 155.0, facing, 1);
            finish_spell_effect(2);
        }
        if (frame_timer == 0 && frame_index == 7) {
            float payload[3] = {0.0f, 20.0f, 0.0f};
            spawn_owned_object_via_manager(IkuObjectThunderFishSwarm,
                                           (signed_facing() * 99) + position_x, position_y + 145.0,
                                           facing, 1, payload, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(13);
        }
        return;
    }

    case CAST_MELEE_WARD: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        // These entry gates precede frame advancement.
        if (sequence_index == 0 && frame_timer == 0) {
            if (frame_index == 5) {
                begin_spell_effect();
                emit_effect(CommonEffectSpellCall, (signed_facing() * 12) + position_x,
                            position_y + 138.0, facing, 1);
                finish_spell_effect(4);
            }
            if (frame_timer == 0 && frame_index == 11) {
                float payload[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(MELEE_WARD_AURA, position_x, position_y, facing, 1,
                                               payload, 3);
                melee_ward_ticks = 900;
                dispatch_character_wave_handle(16);
            }
        }
        advance_spell_frame();
        return;
    }

    case IkuSpellThunderThornfish: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        advance_spell_frame();
        if (sequence_entry(1)) {
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(IkuObjectThunderThornfish, position_x,
                                           position_y + 100.0, facing, -1, payload, 3);
            payload[2] = 2.0f;
            spawn_owned_object_via_manager(IkuObjectThunderThornfish, position_x,
                                           position_y + 100.0, facing, -1, payload, 3);
            dispatch_character_wave_handle(13);
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            begin_spell_effect();
            emit_effect(CommonEffectSpellCall, position_x - (signed_facing() * 20),
                        position_y + 180.0, facing, 1);
            finish_spell_effect(3);
        }
        return;
    }

    case IkuSpellRyuuguuMessengerSwarm: {
        publish_texture_state(2, 2);
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (sequence_time % 20 == 0)
                emit_ryuuguu_messenger_swarm_triplet(false);
            if (sequence_time % 20 == 10)
                emit_ryuuguu_messenger_swarm_triplet(true);
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        advance_spell_frame();
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3) {
                begin_spell_effect();
                emit_effect(CommonEffectSpellCall, position_x - (signed_facing() * 20),
                            position_y + 180.0, facing, 1);
                finish_spell_effect(5);
            }
            if (frame_timer == 0 && frame_index == 5) {
                float payload[3];
                payload[0] = random_roll(360);
                payload[1] = 0.0f;
                payload[2] = 4.0f;
                spawn_owned_object_via_manager(IkuObjectRyuuguuMessengerSwarm, position_x,
                                               position_y + 275.0, facing, 1, payload, 3);
            }
        }
        return;
    }

    case IkuSpellRaikoDan + SpellAirborne: {
        if (sequence_index == 1) {
            resolve_stage_surface_landing_transition();
        } else {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(1);
                return;
            }
        }
        publish_texture_state(2, 2);
        advance_or_action(FighterStand);
        if (sequence_entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 4) {
            begin_effect();
            emit_effect(CommonEffectSpellCall, position_x, position_y + 160.0, facing, 1);
            finish_effect(1);
        }
        if (frame_timer == 0 && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(50);
            float payload[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(IkuObjectRaikoDan, (signed_facing() * 130) + position_x,
                                           position_y + 145.0, facing, 1, payload, 3);
        }
        if (frame_timer == 0 && frame_index == 9)
            acceleration_y = 0.5f;
        return;
    }

    case IkuSpellRyuuguuMessengerSwarm + SpellAirborne: {
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (sequence_time % 20 == 0)
                emit_ryuuguu_messenger_swarm_triplet(false);
            if (sequence_time % 20 == 10)
                emit_ryuuguu_messenger_swarm_triplet(true);
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 3) {
                begin_effect();
                emit_effect(CommonEffectSpellCall, position_x - (signed_facing() * 20),
                            position_y + 180.0, facing, 1);
                finish_effect(5);
            }
            if (frame_timer == 0 && frame_index == 5) {
                float payload[3] = {random_roll(360), 0.0f, 4.0f};
                spawn_owned_object_via_manager(IkuObjectRyuuguuMessengerSwarm, position_x,
                                               position_y + 275.0, facing, 1, payload, 3);
            }
        }
        return;
    }

    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD: {
        resolve_stage_surface_landing_transition();
        advance_or_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 9) {
            dispatch_indexed_event_member(SystemSoundSpiritualStrike);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeAura, position_x, position_y + 100.0, facing,
                        -1);
            emit_effect(CommonEffectSpiritualStrikeBanner, position_x, position_y, facing, -1);
        }
        return;
    }

    case FIGHTER_USE_GUARD_REVERSAL_CARD: {
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            float adjusted = velocity_x - 0.85f;
            velocity_x = adjusted;
            if (adjusted < 0.0f)
                velocity_x = 0.0f;
        }
        advance_or_action(FighterStand);
        if (sequence_index != 0 || frame_timer != 0)
            return;
        if (frame_index == 3)
            velocity_x = 15.0f;
        if (frame_timer == 0 && frame_index == 4)
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        return;
    }

    case IkuDragonEyesPattern: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            float payload[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(IkuStoryObjectDragonEyes,
                                           (signed_facing() * 99) + position_x, position_y + 145.0,
                                           facing, 1, payload, 3);
            dispatch_character_wave_handle(13);
        }
        return;
    }

    case IkuKaminariHomePattern: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (sequence_index == 1 && sequence_time >= 120) {
            next_sequence_block();
            return;
        }
        if (sequence_entry(1)) {
            sequence_time = 0;
            float payload[3] = {0.0f, control_step, 0.0f};
            spawn_owned_object_via_manager(IkuStoryObjectKaminariHome, position_x, position_y,
                                           facing, 1, payload, 3);
            emit_six_ring(25.0f, false, payload);
        }
        return;
    }

    case IkuThunderThornfishPattern: {
        if (sequence_index == 2 || sequence_index == 3)
            velocity_y -= acceleration_y;
        if (sequence_index == 5 && sequence_time >= 60) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 7 || sequence_index == 8)
            steer(false);
        if (sequence_index == 9 || sequence_index == 10) {
            steer(true);
            // The raw positive test excludes unordered; an inverted <= test
            // would incorrectly select sequence7 for a NaN velocity.
            if (velocity_x > 0.0f) {
                select_sequence(7);
                return;
            }
        }
        if (count_2 >= 360 && sequence_index <= 10) {
            set_action(FighterStoryFall);
            acceleration_y = 0.2f;
            return;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            face_opponent_and_flip_horizontal_velocity();
        }
        if (sequence_time != 0)
            return;
        if (sequence_entry(1)) {
            velocity_y = 10.0f;
            acceleration_y = 0.5f;
            velocity_x = 4.0 - static_cast<float>(random_roll(8));
        }
        if (sequence_time != 0)
            return;
        if (sequence_entry(4))
            zero_velocity_acceleration();
        if (sequence_time != 0)
            return;
        if (sequence_entry(5)) {
            sequence_time = 0;
            float payload[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(IkuStoryObjectThunderThornfish, position_x,
                                           position_y + 100.0, facing, -1, payload, 3);
            payload[2] = 2.0f;
            spawn_owned_object_via_manager(IkuStoryObjectThunderThornfish, position_x,
                                           position_y + 100.0, facing, -1, payload, 3);
            switch (g_battle_difficulty) {
            case DifficultyNormal:
                emit_story_thunder_thornfish_ring(6.0f, 0.0, payload);
                break;
            case DifficultyHard:
                emit_story_thunder_thornfish_ring(6.0f, 0.0, payload);
                emit_story_thunder_thornfish_ring(4.0f, 10.0, payload);
                break;
            case DifficultyLunatic:
                emit_story_thunder_thornfish_ring(6.0f, 0.0, payload);
                emit_story_thunder_thornfish_ring(4.0f, 10.0, payload);
                emit_story_thunder_thornfish_ring(2.0f, 20.0, payload);
                break;
            }
            dispatch_character_wave_handle(13);
        }
        if (sequence_entry(7))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case IkuThunderGardenPattern: {
        switch (sequence_index) {
        case 1:
        case 2:
        case 3: {
            ++count_0;
            if (count_0 >= 60) {
                select_sequence(4);
                story_spell_result_eligible = 1;
                set_story_card_banner(-1);
                publish_texture_state(2, -1);
                restore_health_to_max();
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                zero_velocity_acceleration();
                melee_invulnerable_time = 60;
                bullet_invulnerable_time = 60;
                return;
            }
            melee_invulnerable_time = 2;
            bullet_invulnerable_time = 2;
            velocity_y -= acceleration_y;
        } break;
        }
        advance_or_action(FighterStoryIdle);
        if (sequence_time == 0) {
            if (sequence_entry(1)) {
                if (position_x >= 640.0f)
                    facing = -1;
                else
                    facing = 1;
                float distance = 640.0 - position_x;
                velocity_x = absolute_scalar_float(distance) / 60.0;
                velocity_y = 10.0f;
                acceleration_y = 0.25f;
                count_0 = 0;
            }
            if (sequence_entry(5)) {
                count_0 = 0;
                work_short_2 = 0;
                sequence_time = 0;
                break;
            }
        }
        break;
    }

    case FighterStorySpellDeclare: {
        advance_or_action(FighterStoryIdle);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 10) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            publish_texture_state(2, -1);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            control_delay = 0;
            cpu_combo_roll = 0;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
        }
        return;
    }

    case IkuStorySpiralDescent: {
        if (sequence_index <= 3) {
            ++count_3;
            // Multiplies by 0.95f widened to double and truncates without a float store:
            // 20 becomes 18.
            reach_4 = reach_4 * 0.95f;
            if (count_3 <= 180) {
                degrees_1 += 2;
                position_y = lookup_orientation_sine_quantized_abs(degrees_1) * 20.0 +
                             static_cast<float>(reach_4 + 100);
            } else if (state_0 < 3) {
                degrees_1 += 2;
                position_y = lookup_orientation_sine_quantized_abs(degrees_1) * 20.0 + 100.0;
            } else {
                degrees_1 += 2;
                float adjusted = position_y - 1.0;
                position_y = adjusted;
                if (adjusted <= stage_surface_height_at_x(this)) {
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    set_action(FighterStoryIdle);
                    position_x = 800.0f;
                }
            }
            angle_0 = angle_0 + 2.0;
            position_x = lookup_orientation_cosine_quantized_abs(angle_0) * amplitude_1 + 800.0;
            if (sequence_index == 1) {
                double sine = lookup_orientation_sine_quantized_abs(angle_0);
                int direction = signed_facing();
                if (direction * sine > 0.0) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index == 3) {
                double sine = lookup_orientation_sine_quantized_abs(angle_0);
                int direction = signed_facing();
                if (direction * sine < 0.0) {
                    select_sequence(0);
                    return;
                }
            }
            if (state_0 > 0) {
                if (state_0 == 1) {
                    state_0 = 2;
                    float payload[3] = {0.0f, 0.0f, 0.0f};
                    spawn_owned_object_via_manager(IkuStoryObjectSpiralDescent, 800.0f, -100.0f,
                                                   facing, 1, payload, 3);
                    payload[2] = 1.0f;
                    spawn_owned_object_via_manager(IkuStoryObjectSpiralDescent, 800.0f, -100.0f,
                                                   facing, -1, payload, 3);
                    payload[2] = 2.0f;
                    spawn_owned_object_via_manager(IkuStoryObjectSpiralDescent, 800.0f, -100.0f,
                                                   facing, 1, payload, 3);
                    dispatch_character_wave_handle(23);
                }
                if (color_red < 240) {
                    color_red += 15;
                    color_green += 15;
                    color_blue += 15;
                } else {
                    color_red = 255;
                    color_green = 255;
                    color_blue = 255;
                }
                if (state_0 == 3) {
                    float adjusted = amplitude_1 - 2.0;
                    amplitude_1 = adjusted;
                    if (adjusted < 0.0f)
                        amplitude_1 = 0.0f;
                }
            }
        }
        advance_or_action(FighterStoryIdle);
        return;
    }

    case STORY_REVEAL: {
        ++story_reveal_tint;
        if (story_reveal_tint > 255)
            story_reveal_tint = 255;
        switch (sequence_index) {
        case REVEAL_HOLD:
            if (sequence_time % 15 == 0) {
                float payload[3] = {
                    0.0f, 0.0f,
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(2))) + 1.0};
                spawn_owned_object_via_manager(
                    STORY_REVEAL_SCREEN_EFFECT, static_cast<unsigned>(selector_random_roll(640)),
                    -200.0f, 1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) < 50), 1,
                    payload, 3);
                advance_frame_and_dispatch();
                return;
            }
            break;
        case REVEAL_RESTORE_BACKDROP:
            story_effect_phase_done = 1;
            force_camera_center_x(1, 640.0f);
            force_camera_center_y(1, 0.0f);
            force_camera_scale(1, 1.0f);
            if (flag_1 == 0) {
                double step_y = speed_0;
                height_1 = step_y + height_1;
                speed_0 = speed_0 - 0.5;
                story_backdrop_y = height_1;
                if (height_1 <= 0.0f) {
                    height_1 = 0.0f;
                    flag_1 = 1;
                    story_backdrop_y = 0.0f;
                }
            }
            set_background_offset(0.0f, story_backdrop_y);
            if (flag_1 == 1) {
                set_action(FighterStoryIdle);
                return;
            }
            break;
        }
        break;
    }

    case FighterStoryEntranceLeap: {
        if (sequence_index == 0) {
            velocity_y = velocity_y - 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                {
                    restore_surface_motion();
                    return;
                }
            }
        }
        advance_or_action(FighterStoryIdle);
        return;
    }

    case FighterStoryEntrance: {
        {
            if (sequence_index == 0 || sequence_index == 1) {
                if (velocity_y > 0.0f) {
                    select_sequence(2);
                    emit_six_ring(15.0f, true);
                    return;
                }
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x = velocity_x * 0.93f;
                if (velocity_x < 2.0f) {
                    ++count_0;
                    if (count_0 >= 20) {
                        select_sequence(4);
                        return;
                    }
                }
                acceleration_y = acceleration_y * 0.95f;
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                velocity_y = velocity_y - 0.15f;
                velocity_x = velocity_x - 0.1f;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterLand);
                    position_x = 480.0f;
                    {
                        restore_surface_motion();
                        return;
                    }
                }
            }
            advance_frame_and_dispatch();
            return;
        }
    }

    case FighterStoryAltEntrance: {
        {
            if (sequence_index == 0 || sequence_index == 1) {
                if (velocity_y > 0.0f) {
                    select_sequence(2);
                    emit_six_ring(15.0f, true);
                    return;
                }
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x = velocity_x * 0.93f;
                if (velocity_x < 2.0f) {
                    ++count_0;
                    if (count_0 >= 20) {
                        select_sequence(4);
                        return;
                    }
                }
                acceleration_y = acceleration_y * 0.95f;
                velocity_y -= acceleration_y;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                velocity_y = velocity_y - 0.15f;
                velocity_x = velocity_x - 0.1f;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    set_action(FighterStoryLand);
                    position_x = 800.0f;
                    {
                        restore_surface_motion();
                        return;
                    }
                }
            }
            advance_frame_and_dispatch();
            return;
        }
    }

    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}
