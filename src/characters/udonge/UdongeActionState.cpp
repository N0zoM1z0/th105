#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/udonge/UdongeActions.hpp"

using namespace th105;

// 0x005BFD50: per-frame behaviour of Udonge's current action.

__forceinline bool Udonge::entry(short seq)
{
    return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
}

__forceinline void Udonge::spawn_offset(int object, int xoff, double height, float *packet,
                                        int count, int layer)
{
    spawn_owned_object_via_manager(object,
                                   xoff == 0  ? position_x
                                   : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                                              : static_cast<float>(xoff * facing + position_x),
                                   height == 0.0  ? position_y
                                   : height < 0.0 ? static_cast<float>(position_y - (-height))
                                                  : static_cast<float>(position_y + height),
                                   facing, layer, packet, count);
}

__forceinline void Udonge::idle_motion()
{
    if (!carry_dash_momentum) {
        zero_velocity_acceleration();
    } else {
        if (velocity_x > 0.0f) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x < 0.0f) {
            velocity_x = velocity_x + 0.5;
            if (velocity_x > 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
    }
}

__forceinline void Udonge::face_without_velocity()
{
    if (position_x > attack_state.opponent->position_x)
        facing = -1;
    if (position_x < attack_state.opponent->position_x)
        facing = 1;
}

__forceinline void Udonge::dash_dust(bool reverse)
{
    emit_effect(CommonEffectDashLineAlternate,
                position_x + 50.0 - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
}

__forceinline void Udonge::dash_effects(bool reverse, double height, bool ahead)
{
    emit_effect(
        CommonEffectDashRing, ahead ? static_cast<float>(80 * facing + position_x) : position_x,
        position_y + height,
        reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
    emit_effect(CommonEffectDashBurst, position_x, position_y + height,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    dispatch_indexed_event_member(SystemSoundDash);
}

__forceinline void Udonge::aim_to_peer()
{
    float dx = (attack_state.opponent->position_x - position_x) * facing;
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx);
}

__forceinline void Udonge::fan_shot_b(int xoff, double height, bool aimed)
{
    float packet[3];
    if (aimed)
        angle_2 =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(9))) - 4.0) + angle_2;
    else
        angle_2 = static_cast<float>(static_cast<unsigned>(selector_random_roll(9))) - 4.0;
    packet[0] = angle_2;
    packet[1] = 25.0f;
    packet[2] = 0.0f;
    spawn_offset(UdongeObjectShotB, xoff, height, packet, 3);
    packet[2] = 1.0f;
    spawn_offset(UdongeObjectShotB, xoff, height, packet, 3);
    packet[0] = angle_2 + 5.0;
    packet[2] = 4.0f;
    spawn_offset(UdongeObjectShotB, xoff, height, packet, 3);
    packet[0] = angle_2 - 5.0;
    packet[2] = 4.0f;
    spawn_offset(UdongeObjectShotB, xoff, height, packet, 3);
    packet[0] = angle_2 + 10.0;
    packet[2] = 4.0f;
    spawn_offset(UdongeObjectShotB, xoff, height, packet, 3);
    packet[0] = angle_2 - 10.0;
    packet[2] = 4.0f;
    spawn_offset(UdongeObjectShotB, xoff, height, packet, 3);
    charge_card_gauge(10);
}

__forceinline void Udonge::aim_short(short lo, short hi)
{
    float dx = (attack_state.opponent->position_x - position_x) * facing;
    tilt_2 = -(static_cast<int>(atan2_degrees(attack_state.opponent->position_y - position_y, dx)));
    if (tilt_2 < lo)
        tilt_2 = lo;
    if (tilt_2 > hi)
        tilt_2 = hi;
}

__forceinline void Udonge::fan_shot_c(int xoff, double height, bool charged, bool air)
{
    float packet[3];
    packet[0] = tilt_2;
    packet[1] = 5.0f;
    packet[2] = charged ? 7.0f : 0.0f;
    spawn_offset(UdongeObjectShotC, xoff, height, packet, 3);
    packet[2] = 4.0f;
    spawn_offset(UdongeObjectShotC, xoff, height, packet, 3);
    packet[0] = tilt_2 + (charged ? 45.0 : 15.0);
    packet[2] = charged ? 9.0f : 8.0f;
    spawn_offset(UdongeObjectShotC, xoff, height, packet, 3);
    packet[0] = tilt_2 - (charged ? 45.0 : 15.0);
    packet[2] = charged ? 9.0f : 8.0f;
    spawn_offset(UdongeObjectShotC, xoff, height, packet, 3);
    if (air) {
        dispatch_character_wave_handle(3);
        velocity_x = -6.0f;
        velocity_y = 5.0f;
        acceleration_y = 0.6f;
        charge_card_gauge(50);
    } else {
        charge_card_gauge(50);
        dispatch_character_wave_handle(3);
    }
}

__forceinline void Udonge::expand_cone()
{
    if (growth_0 > 0.0f) {
        cone_half_angle += growth_0;
        growth_0 = growth_0 - 0.2f;
        if (growth_0 < 0.25f)
            growth_0 = 0.25f;
    }
}

__forceinline void Udonge::spawn_at_peer(int object, float *packet)
{
    spawn_owned_object_via_manager(object, attack_state.opponent->position_x,
                                   attack_state.opponent->position_y + 100.0, facing, 1, packet, 3);
}

__forceinline bool Udonge::peer_in_cone()
{
    if (facing == 1 && attack_state.opponent->position_x > position_x &&
        attack_state.opponent->position_y <
            lookup_orientation_tangent(cone_half_angle) *
                    (attack_state.opponent->position_x - position_x) +
                position_y &&
        attack_state.opponent->position_y >
            lookup_orientation_tangent(-cone_half_angle) *
                    (attack_state.opponent->position_x - position_x) +
                position_y)
        return true;
    if (facing == -1 && attack_state.opponent->position_x < position_x &&
        attack_state.opponent->position_y <
            lookup_orientation_tangent(cone_half_angle) *
                    (position_x - attack_state.opponent->position_x) +
                position_y &&
        attack_state.opponent->position_y >
            lookup_orientation_tangent(-cone_half_angle) *
                    (position_x - attack_state.opponent->position_x) +
                position_y)
        return true;
    return false;
}

__forceinline void Udonge::beam_pair_disorder_eye(float *packet)
{
    spawn_owned_object_via_manager(UdongeObjectDisorderEye, position_x, position_y, facing, 1,
                                   packet, 3);
    spawn_owned_object_via_manager(UdongeObjectDisorderEye, position_x, position_y, -facing, 1,
                                   packet, 3);
}

__forceinline void Udonge::begin_beams_disorder_eye(bool diagonal)
{
    work_short_0 = 0;
    work_float_0 = 0.0f;
    speed_1 = 40.0f;
    dispatch_character_wave_handle(19);
    consume_spirit(200, 120);
    charge_card_gauge(50);
    attack_state.collision_result = th105::CollisionHitConfirm;
    float packet[3];
    if (diagonal) {
        packet[0] = -45.0f;
        packet[1] = 0.0f;
        packet[2] = 1.0f;
        beam_pair_disorder_eye(packet);
        packet[0] = 45.0f;
        packet[1] = 0.0f;
        packet[2] = 1.0f;
        beam_pair_disorder_eye(packet);
        if (skill_levels[UdongeLevelDisorderEye] >= 4) {
            packet[1] = 0.0f;
            packet[2] = 1.0f;
            packet[0] = 90.0f;
            spawn_offset(UdongeObjectDisorderEye, 0, 0.0, packet, 3);
            packet[0] = 90.0f;
            spawn_owned_object_via_manager(UdongeObjectDisorderEye, position_x, position_y, -facing,
                                           1, packet, 3);
        }
    } else {
        packet[0] = 0.0f;
        packet[1] = 0.0f;
        packet[2] = 1.0f;
        beam_pair_disorder_eye(packet);
        if (skill_levels[UdongeLevelDisorderEye] >= 4) {
            packet[0] = -45.0f;
            packet[1] = 0.0f;
            packet[2] = 1.0f;
            beam_pair_disorder_eye(packet);
            packet[0] = 45.0f;
            packet[1] = 0.0f;
            packet[2] = 1.0f;
            beam_pair_disorder_eye(packet);
        }
    }
    packet[2] = 5.0f;
    spawn_offset(UdongeObjectDisorderEye, 0, 100.0, packet, 3);
}

__forceinline void Udonge::spell_flash(int xoff, double height, int window)
{
    pending_time_stop = 40;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
    emit_effect(CommonEffectSpellCall,
                xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                : xoff   ? static_cast<float>(xoff * facing + position_x)
                         : position_x,
                position_y + height, facing, 1);
    dispatch_indexed_sequence_window(0, window, 60);
    advance_secondary_event_effect_cycle();
}

__forceinline void Udonge::orbit_story_obsessioner(float *packet)
{
    spawn_owned_object_via_manager(
        UdongeStoryObjectObsessioner,
        lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 * facing + position_x,
        lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 + position_y + 85.0, facing, 1,
        packet, 3);
}

__forceinline void Udonge::orbit_mind_starmine(float *packet)
{
    spawn_owned_object_via_manager(
        UdongeObjectMindStarmine,
        lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 * facing + position_x,
        lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 + (position_y + 130.0), facing, 1,
        packet, 4);
}

void Udonge::update_action()
{
    default_center_x = 0;
    default_center_y = 95;
    if (illusion_shot_ticks > 0 && !time_stop)
        --illusion_shot_ticks;
    if (bullet_shroud_ticks > 0) {
        ++bullet_invulnerable_time;
        if (!time_stop)
            --bullet_shroud_ticks;
        if (opacity_scale >= 0.5f) {
            opacity_scale = opacity_scale - 0.05f;
            if (opacity_scale <= 0.5f)
                opacity_scale = 0.5f;
        }
    } else {
        if (opacity_scale < 1.0f) {
            opacity_scale = opacity_scale + 0.05f;
            if (opacity_scale > 1.0f)
                opacity_scale = 1.0f;
        }
    }
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        float packet[3];
        packet[0] = 0.0f;
        packet[2] = 0.0f;
        if (current_action > FighterHitReactionLast &&
            current_action < FighterCrouchingGuardFirst) {
            packet[1] = 0.0f;
            spawn_offset(FighterObjectGuardBarrier, 20, 130.0, packet, 3);
            packet[1] = 1.0f;
            spawn_offset(FighterObjectGuardBarrier, 60, 130.0, packet, 3);
        }
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard) {
            packet[1] = 0.0f;
            spawn_offset(FighterObjectGuardBarrier, 30, 80.0, packet, 3);
            packet[1] = 1.0f;
            spawn_offset(FighterObjectGuardBarrier, 70, 80.0, packet, 3);
        }
        if (current_action == FighterAirGuard) {
            packet[1] = 0.0f;
            spawn_offset(FighterObjectGuardBarrier, 30, 150.0, packet, 3);
            packet[1] = 1.0f;
            spawn_offset(FighterObjectGuardBarrier, 70, 150.0, packet, 3);
        }
    }
    if (self_buff_level != 0.0f) {
        if (self_buff_level > 4.0f)
            self_buff_level = 4.0f;
        attack_multiplier = (self_buff_level * 0.05f + 1.05f) * attack_multiplier;
        damage_taken_multiplier = (0.975f - self_buff_level * 0.025f) * damage_taken_multiplier;
        if (self_buff_ticks % 30 == 0) {
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(UdongeObjectKokushiMusouPill, 0, 100.0, packet, 3);
        }
        if (self_buff_level > 1.0f && self_buff_ticks % 45 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(
                UdongeObjectKokushiMusouPill,
                (static_cast<unsigned>(selector_random_roll(200))) + position_x - 100.0,
                (static_cast<unsigned>(selector_random_roll(100))) + position_y - 50.0, facing, 1,
                packet, 3);
        }
        if (self_buff_level > 2.0f && self_buff_ticks % 40 == 0) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(
                UdongeObjectKokushiMusouPill,
                (static_cast<unsigned>(selector_random_roll(200))) + position_x - 100.0,
                (static_cast<unsigned>(selector_random_roll(100))) + position_y - 50.0, facing, 1,
                packet, 3);
        }
        ++self_buff_ticks;
    } else {
        self_buff_ticks = 0;
    }
    if (attack_state.health > 0) {
        float current_opacity_scale = opacity_scale;
        float alpha = current_opacity_scale * opacity;
        color_alpha = alpha;
        if (opacity <= 235)
            opacity = opacity + 20;
        else
            opacity = 255;
    }
    if (attack_state.hit_stop || attack_state.opponent->time_stop)
        return;

    switch (current_action) {
    case FighterStand:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0f)
            carry_dash_momentum = 0;
        idle_motion();
        break;
    case FighterCrouchDown:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_frame_and_dispatch() && !frame_index)
            set_action(FighterCrouch);
        return;
    case FighterCrouch:
        resolve_stage_surface_landing_transition();
        idle_motion();
        break;
    case FighterStandUp:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_frame_and_dispatch() && !frame_index)
            set_action(FighterStand);
        return;
    case FighterWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = 4.0f;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.0f;
        break;
    case FighterNeutralJump:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (!sequence_index && !carry_dash_momentum)
            zero_velocity_acceleration();
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.6f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterForwardJump:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (!sequence_index && !carry_dash_momentum)
            zero_velocity_acceleration();
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.6f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterBackwardJump:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (!sequence_index && !carry_dash_momentum)
            zero_velocity_acceleration();
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = -5.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.6f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterFall:
    case UdongeAirAttackLanding:
        if (acceleration_y == 0.0f)
            acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        break;
    case FighterLand:
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (!input_vertical) {
                set_action(FighterStand);
                return;
            }
            set_action(FighterCrouch);
        }
        return;
    case FighterGetUpForward:
        if ((!sequence_index && frame_index <= 2) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(3);
                return;
            }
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
        if (sequence_index == 3 && frame_index == 2 && !frame_timer)
            face_without_velocity();
        if (entry(1)) {
            velocity_y = 4.5f;
            velocity_x = 12.5f;
            acceleration_y = 0.35f;
        }
        return;
    case FighterGetUpBack:
        if ((!sequence_index && frame_index <= 2) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(3);
                return;
            }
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
        if (sequence_index == 3 && frame_index == 2 && !frame_timer)
            face_without_velocity();
        if (entry(1)) {
            velocity_y = 4.5f;
            velocity_x = -12.5f;
            acceleration_y = 0.35f;
        }
        return;
    case FighterGetUp:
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
        if (!sequence_index && frame_index == 11 && !frame_timer)
            face_without_velocity();
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            if (input_vertical < 0) {
                if (input_horizontal * facing > 0) {
                    set_action(FighterDashHighJumpForward);
                    return;
                }
                set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 5) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (entry(1)) {
            velocity_x = 9.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        if ((!sequence_index && frame_index <= 1) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2) {
            velocity_x = velocity_x + 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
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
        if (!sequence_index && frame_index == 2 && !frame_timer) {
            velocity_x = -12.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirDashForward:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            dash_dust(false);
        advance_frame_and_dispatch();
        if (!sequence_index && !frame_timer && frame_index == 3) {
            work_short_0 = 0;
            velocity_x = 9.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(false, 110.0, true);
        }
        if (entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAirDashBack:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && sequence_time % 5 == 0)
            dash_dust(true);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = -9.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        if (entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x = velocity_x - 0.5;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    case FighterHighJumpNeutral:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterDashHighJump:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 2.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterDashHighJumpForward:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 8.5f;
            velocity_y = 15.5f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(FighterFall);
            return;
        }
        if (entry(6)) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(FighterFall);
            return;
        }
        if (entry(1))
            dispatch_indexed_event_member(SystemSoundDash);
        if (input_vertical > 0) {
            if (input_horizontal * facing > 0)
                heading_1 = -45;
            else if (input_horizontal * facing < 0)
                heading_1 = -135;
            else
                heading_1 = -90;
        } else if (input_vertical < 0) {
            if (input_horizontal * facing > 0)
                heading_1 = 45;
            else if (input_horizontal * facing < 0)
                heading_1 = 135;
            else
                heading_1 = 90;
        } else {
            if (input_horizontal * facing > 0)
                heading_1 = 0;
            else if (input_horizontal * facing < 0)
                heading_1 = 180;
        }
        if (sequence_index == 5 || sequence_index == 6)
            velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 5) {
            ++count_3;
            turn_2 = heading_1 - (static_cast<int>(angle_1));
            if (turn_2 > 180)
                turn_2 = turn_2 - 360;
            if (turn_2 < -180)
                turn_2 = turn_2 + 360;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 + 1.5;
                else
                    angle_1 = angle_1 + 0.5;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 - 1.5;
                else
                    angle_1 = angle_1 - 0.5;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            speed_0 = speed_0 + 0.3f;
            if (speed_0 > 12.0f)
                speed_0 = 12.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(5, 1);
            else
                consume_spirit(10, 1);
            rotation_z = -angle_1;
            if (velocity_x < 0.0f)
                rotation_z = 180.0 - angle_1;
            if (velocity_x < 0.0f && sequence_index == 1)
                select_sequence(3);
            if (velocity_x >= 0.0f && sequence_index == 3)
                select_sequence(1);
            if (velocity_x < 0.0f && sequence_index == 2)
                select_sequence(4);
            if (velocity_x >= 0.0f && sequence_index == 4)
                select_sequence(2);
            if (sequence_time % 5 == 1) {
                emit_effect(
                    CommonEffectDashRing,
                    lookup_orientation_cosine_quantized_abs(angle_1) * 100.0 * facing + position_x,
                    lookup_orientation_sine_quantized_abs(angle_1) * 100.0 + position_y + 100.0,
                    facing, 1);
            }
            if ((!input_d && count_3 > 10) || spirit <= 0) {
                reset_transform();
                if (sequence_index == 1 || sequence_index == 2) {
                    if (facing == 1) {
                        if (position_x > attack_state.opponent->position_x) {
                            facing = -1;
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else
                            select_sequence(5);
                    } else {
                        if (position_x < attack_state.opponent->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else
                            select_sequence(5);
                    }
                }
                if (sequence_index == 3 || sequence_index == 4) {
                    if (facing == 1) {
                        if (position_x > attack_state.opponent->position_x) {
                            facing = -1;
                            velocity_x = -velocity_x;
                            select_sequence(5);
                            return;
                        }
                        select_sequence(6);
                        return;
                    }
                    if (position_x < attack_state.opponent->position_x) {
                        facing = -facing;
                        velocity_x = -velocity_x;
                        select_sequence(5);
                        return;
                    }
                    select_sequence(6);
                    return;
                }
                return;
            }
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            if (sequence_index < 5) {
                reset_transform();
                set_action(FighterFlightLanding);
                return;
            }
            set_action(FighterLand);
            zero_velocity_acceleration();
            return;
        }
        return;
    }
    case FighterFlightLanding:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x = velocity_x + 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterBorderEscapeJump:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 20.0f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterHighJumpForward:
    case FighterBorderEscapeJumpForward:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = 8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterHighJumpBack:
    case FighterBorderEscapeJumpBack:
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = -8.0f;
            velocity_y = 17.5f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 15) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (entry(1)) {
            velocity_x = 4.5f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if ((!sequence_index && frame_index <= 1) || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2) {
            velocity_x = velocity_x + 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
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
        if (!sequence_index && frame_index == 2 && !frame_timer) {
            velocity_x = -12.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirBorderEscapeBack:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && sequence_time % 5 == 0)
            dash_dust(true);
        advance_frame_and_dispatch();
        if (entry(1)) {
            velocity_x = -9.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        if (entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAirBorderEscapeForward:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            dash_dust(false);
        advance_frame_and_dispatch();
        if (!sequence_index && !frame_timer && frame_index == 3) {
            work_short_0 = 0;
            velocity_x = 9.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(false, 110.0, true);
        }
        if (entry(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 4) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum || frame_index >= 4) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 4) {
            float packet[3] = {0.0f, 0.0f, 1.0f};
            spawn_offset(UdongeObjectMeleeB, 0, 0.0, packet, 3);
        }
        if (!frame_timer && frame_index == 5)
            dispatch_character_wave_handle(0);
        if (!frame_timer && frame_index == 4) {
            velocity_x = 7.5f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!input_a)
            button_held = 0;
        if (entry(1))
            velocity_x = 17.5f;
        if (!sequence_index) {
            if (velocity_x > 0.0f)
                velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            if (button_held == 1) {
                select_sequence(3);
                emit_effect(CommonEffectShockwave, position_x - 86 * facing, position_y + 108.0,
                            facing, 1);
                attack_state.remaining_hits = 1;
                return;
            }
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(UdongeObjectMeleeA, 0, 0.0, packet, 3);
            opacity = 0;
            color_alpha = 0;
            velocity_x = -250.0f;
        }
        if (entry(3))
            set_action(FighterStand);
        if (entry(4)) {
            velocity_x = 17.5f;
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        }
        if (sequence_index == 1) {
            velocity_x = velocity_x - 0.05f;
            if (opacity <= 250)
                opacity = opacity + 5;
            else
                opacity = 255;
            if (sequence_time >= 18 || attack_state.collision_result) {
                opacity = 255;
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x = velocity_x - 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 4) {
            velocity_x = velocity_x - 0.1f;
            if (sequence_time >= 24 || attack_state.collision_result) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 5) {
            velocity_x = velocity_x - 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (entry(0)) {
            if (!carry_dash_momentum)
                zero_velocity_acceleration();
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (carry_dash_momentum > 0) {
            velocity_x = velocity_x - 0.6f;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 2)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (entry(0)) {
            carry_dash_momentum = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            button_held = 1;
        }
        if (entry(3)) {
            velocity_x = velocity_0;
            attack_state.remaining_hits = 1;
        }
        if (!input_a)
            button_held = 0;
        if ((!sequence_index || sequence_index == 2 || sequence_index == 4) && velocity_x > 0.0f) {
            velocity_x = velocity_x - 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(3)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 12.5f;
            dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
        if (sequence_index == 1 && sequence_time > 16) {
            if (!button_held) {
                next_sequence_block();
                return;
            }
            float packet[3] = {0.0f, velocity_x, 10.0f};
            spawn_offset(UdongeObjectMeleeA, 0, 0.0, packet, 3);
            opacity = 0;
            color_alpha = 0;
            attack_state.remaining_hits = 0;
            attack_state.collision_result = 0;
            velocity_0 = velocity_x;
            velocity_x = -280.0f;
            select_sequence(3);
            emit_effect(CommonEffectShockwave, position_x - 15 * facing, position_y + 60.0, facing,
                        1);
            return;
        }
        if (sequence_index == 3 && sequence_time > 32) {
            next_sequence_block();
            return;
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index > 5) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_offset(UdongeObjectMeleeB, 0, 0.0, packet, 3);
        }
        if (!frame_timer && frame_index == 5)
            dispatch_character_wave_handle(1);
        return;
    case FighterAirAttackA:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(UdongeAirAttackLanding);
        if (!frame_timer && frame_index == 4)
            dispatch_indexed_event_member(SystemSoundSwingMedium);
        return;
    case FighterAirAttack6A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (entry(1))
            set_action(FighterFall);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5) {
                float packet[3] = {0.0f, 0.0f, 3.0f};
                spawn_offset(UdongeObjectMeleeB, 0, 0.0, packet, 3);
            }
            if (!frame_timer && frame_index == 6) {
                dispatch_character_wave_handle(1);
                velocity_x = -7.0f;
                velocity_y = 6.0f;
                acceleration_y = 0.5f;
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            dispatch_character_wave_handle(1);
            velocity_x = -7.0f;
            velocity_y = 6.0f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterAirAttack2A:
        ++count_0;
        if (count_0 <= 10)
            opacity = 0;
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 9)
            dispatch_indexed_event_member(SystemSoundSwingMedium);
        return;
    case FighterAirAttack8A:
        if (!input_a)
            button_held = 0;
        if (sequence_index != 1)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (entry(2))
            velocity_y = velocity_y * 0.25;
        if (!sequence_index && !frame_timer && frame_index == 5) {
            dispatch_character_wave_handle(1);
            velocity_x = 4.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            float packet[3] = {0.0f, 0.0f, 7.0f};
            spawn_offset(UdongeObjectMeleeB, 0, 0.0, packet, 3);
        }
        return;
    case FighterAirDiveAttack:
        if (entry(0)) {
            velocity_x = 0.0f;
            velocity_y = 0.0f;
            acceleration_y = 0.5f;
            count_0 = 0;
            attack_state.remaining_hits = 99;
            attack_state.collision_result = 0;
        }
        if (attack_state.collision_result) {
            ++count_0;
            if (count_0 > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (sequence_index == 1) {
            if (!sequence_time)
                velocity_x = 15.0f;
            if (sequence_time % 8 == 0)
                dispatch_indexed_event_member(SystemSoundSwingLight);
            if (attack_state.collision_result) {
                ++count_0;
                if (count_0 > 5) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0f;
                velocity_x = velocity_x * 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        return;
    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (!frame_timer && !frame_index) {
            carry_dash_momentum = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (!frame_timer && !frame_index) {
            if (!carry_dash_momentum)
                zero_velocity_acceleration();
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (frame_index > 4) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            float packet[3] = {0.0f, 0.0f, 1.0f};
            spawn_offset(UdongeObjectMeleeB, 0, 0.0, packet, 3);
        }
        if (!frame_timer && frame_index == 4) {
            dispatch_character_wave_handle(0);
            velocity_x = 10.0f;
            carry_dash_momentum = 0;
        }
        if (!frame_timer && frame_index == 6)
            velocity_x = 0.0f;
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!frame_timer && !frame_index) {
            if (!carry_dash_momentum)
                zero_velocity_acceleration();
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (frame_index >= 5) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            velocity_x = 15.0f;
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_offset(UdongeObjectMeleeB, 0, 0.0, packet, 3);
        }
        if (!frame_timer && frame_index == 5) {
            dispatch_character_wave_handle(1);
            velocity_x = 5.0f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterShotB:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 80 * facing + position_x, position_y + 108.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                aim_to_peer();
                if (angle_2 < -20.0f)
                    angle_2 = -20.0f;
                if (angle_2 > 20.0f)
                    angle_2 = 20.0f;
                fan_shot_b(76, 106.0, true);
            }
        }
        if (sequence_index == 1 && !frame_timer &&
            (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 ||
             frame_index == 13)) {
            if (frame_index == 1) {
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            aim_to_peer();
            if (angle_2 < -20.0f)
                angle_2 = -20.0f;
            if (angle_2 > 20.0f)
                angle_2 = 20.0f;
            fan_shot_b(76, 106.0, true);
        }
        return;
    case FighterShot6B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 72 * facing + position_x, position_y + 136.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                aim_to_peer();
                if (angle_2 < -60.0)
                    angle_2 = -60.0f;
                if (angle_2 > -20.0f)
                    angle_2 = -20.0f;
                fan_shot_b(73, 138.0, true);
            }
        }
        if (sequence_index == 1 && !frame_timer &&
            (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 ||
             frame_index == 13)) {
            if (frame_index == 1) {
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            aim_to_peer();
            if (angle_2 < -60.0)
                angle_2 = -60.0f;
            if (angle_2 > -20.0f)
                angle_2 = -20.0f;
            fan_shot_b(73, 138.0, true);
        }
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 70 * facing + position_x, position_y + 64.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                fan_shot_b(70, 64.0, false);
            }
        }
        if (sequence_index == 1 && !frame_timer &&
            (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 ||
             frame_index == 13)) {
            if (frame_index == 1) {
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
            }
            fan_shot_b(70, 64.0, false);
        }
        return;
    case FighterAirShotB:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 66 * facing + position_x, position_y + 129.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                aim_to_peer();
                if (angle_2 < -20.0f)
                    angle_2 = -20.0f;
                if (angle_2 > 20.0f)
                    angle_2 = 20.0f;
                fan_shot_b(67, 130.0, true);
            }
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 ||
                                 frame_index == 10 || frame_index == 13)) {
                if (frame_index == 1) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                aim_to_peer();
                if (angle_2 < -20.0f)
                    angle_2 = -20.0f;
                if (angle_2 > 20.0f)
                    angle_2 = 20.0f;
                fan_shot_b(67, 130.0, true);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.6f;
        }
        return;
    case FighterAirShot2B:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 56 * facing + position_x, position_y + 100.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && (frame_index == 4 || frame_index == 7 || frame_index == 10)) {
                if (frame_index == 4) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                aim_to_peer();
                if (angle_2 < 20.0f)
                    angle_2 = 20.0f;
                if (angle_2 > 60.0)
                    angle_2 = 60.0f;
                fan_shot_b(56, 100.0, true);
            }
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 ||
                                 frame_index == 10 || frame_index == 13)) {
                if (frame_index == 1) {
                    consume_spirit(200, 45);
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                aim_to_peer();
                if (angle_2 < 20.0f)
                    angle_2 = 20.0f;
                if (angle_2 > 60.0)
                    angle_2 = 60.0f;
                fan_shot_b(56, 100.0, true);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.6f;
        }
        return;
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        if (entry(0)) {
            carry_dash_momentum = 0;
            attack_state.remaining_hits = 1;
            velocity_x = 12.0f;
            attack_state.collision_result = 0;
            zero_velocity_acceleration();
            button_held = 1;
        }
        if (!input_a)
            button_held = 0;
        if (sequence_index == 2 && velocity_x > 0.0f) {
            velocity_x = velocity_x - 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 1) {
            velocity_x = 12.0f;
            float packet[3] = {0.0f, 0.0f, 3.0f};
            spawn_offset(UdongeObjectMeleeA, 0, 0.0, packet, 3);
            color_alpha = 0;
            opacity = 0;
        }
        if (sequence_index == 1) {
            if (!sequence_time)
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            if (sequence_time > 12) {
                next_sequence_block();
                return;
            }
        }
        return;
    case FighterAirShot4B:
        if (entry(0)) {
            acceleration_y = 0.35f;
            carry_dash_momentum = 0;
            work_short_0 = 0;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        return;
    case FighterShotC:
        if (entry(0)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            button_held = 1;
        }
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch() || entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 46 * facing, position_y + 128.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 4) {
                consume_spirit(200, 60);
                aim_short(-10, 10);
                fan_shot_c(72, 95.0, false);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            consume_spirit(200, 60);
            aim_short(-10, 10);
            fan_shot_c(72, 95.0, true);
        }
        return;
    case FighterShot6C:
        if (entry(0)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            zero_velocity_acceleration();
            work_short_0 = 0;
            work_short_1 = 0;
            work_short_3 = 0;
            button_held = 1;
        }
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch() || entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 46 * facing, position_y + 128.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 4) {
                consume_spirit(200, 60);
                aim_short(-50, -20);
                fan_shot_c(66, 128.0, false);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            consume_spirit(200, 60);
            aim_short(-50, -20);
            fan_shot_c(66, 128.0, true);
        }
        return;
    case FighterShot2C:
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            dispatch_character_wave_handle(7);
            attack_state.collision_result = th105::CollisionHitConfirm;
            spawn_owned_object_via_manager(UdongeObjectShot2C, position_x, position_y, facing, 1, 0,
                                           0);
            consume_spirit(200, 60);
            charge_card_gauge(50);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        return;
    case FighterAirShotC:
        if (!input_c)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 47 * facing, position_y + 142.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 4) {
                consume_spirit(200, 60);
                aim_short(-10, 10);
                fan_shot_c(62, 127.0, false, true);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            consume_spirit(200, 60);
            aim_short(-10, 10);
            fan_shot_c(62, 127.0, true, true);
        }
        return;
    case FighterAirShot6C:
        if (!input_c)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 47 * facing, position_y + 142.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 4) {
                consume_spirit(200, 60);
                aim_short(-10, 10);
                fan_shot_c(62, 127.0, false, true);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            consume_spirit(200, 60);
            aim_short(-10, 10);
            fan_shot_c(62, 127.0, true, true);
        }
        return;
    case FighterAirShot2C:
        if (!input_c)
            button_held = 0;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            return;
        }
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 47 * facing, position_y + 142.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 4) {
                consume_spirit(200, 60);
                aim_short(20, 50);
                fan_shot_c(64, 105.0, false, true);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            consume_spirit(200, 60);
            aim_short(-10, 10);
            fan_shot_c(64, 105.0, true, true);
        }
        return;
    case FighterDashShotC:
        if ((sequence_index > 0 && sequence_index < 5) || (!sequence_index && frame_index > 0)) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            if (attack_state.collision_result && sequence_index == 1) {
                zero_velocity_acceleration();
                select_sequence(4);
                return;
            }
        }
        if (!sequence_index && !frame_index) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 1 && sequence_time >= 24) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 4) {
            velocity_x = velocity_x + 0.2f;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(5)) {
            select_sequence(3);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer) {
                if (frame_index == 1) {
                    velocity_x = 12.0f;
                    velocity_y = 6.0f;
                    acceleration_y = 0.35f;
                    float packet[3] = {0.0f, velocity_x, 9.0f};
                    spawn_offset(UdongeObjectMeleeA, 0, 0.0, packet, 3);
                }
                if (!frame_timer && frame_index == 8)
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
            if (frame_index >= 1 && frame_index <= 3)
                opacity = 0;
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 3) {
            acceleration_y = 0.5f;
            velocity_x = -10.0f;
            velocity_y = 7.0f;
        }
        return;
    case UdongeSkillMindExplosion:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            aim_to_peer();
            if (angle_2 < -10.0f)
                angle_2 = -10.0f;
            if (angle_2 > 10.0f)
                angle_2 = 10.0f;
            float packet[3] = {angle_2, 1.0f, 0.0f};
            spawn_offset(UdongeObjectMindExplosion, 72, 95.0, packet, 3);
            packet[2] = 5.0f;
            spawn_offset(UdongeObjectMindExplosion, 72, 95.0, packet, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(5);
        }
        return;
    case UdongeSkillMindExplosion + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            aim_to_peer();
            if (angle_2 < -50.0)
                angle_2 = -50.0f;
            if (angle_2 > -30.0)
                angle_2 = -30.0f;
            float packet[3] = {angle_2, 1.0f, 0.0f};
            spawn_offset(UdongeObjectMindExplosion, 68, 127.0, packet, 3);
            packet[2] = 5.0f;
            spawn_offset(UdongeObjectMindExplosion, 68, 127.0, packet, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(5);
        }
        return;
    case UdongeSkillMindBending:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            aim_to_peer();
            if (angle_2 < -10.0f)
                angle_2 = -10.0f;
            if (angle_2 > 10.0f)
                angle_2 = 10.0f;
            float packet[3] = {angle_2, 20.0f, 0.0f};
            spawn_offset(UdongeObjectMindBending, 72, 95.0, packet, 3);
            packet[2] = 4.0f;
            spawn_offset(UdongeObjectMindBending, 72, 95.0, packet, 3);
            dispatch_character_wave_handle(15);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(5);
        }
        return;
    case UdongeSkillMindBending + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            aim_to_peer();
            if (angle_2 < -50.0)
                angle_2 = -50.0f;
            if (angle_2 > -30.0)
                angle_2 = -30.0f;
            float packet[3] = {angle_2, 20.0f, 0.0f};
            spawn_offset(UdongeObjectMindBending, 68, 127.0, packet, 3);
            packet[2] = 4.0f;
            dispatch_character_wave_handle(15);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(5);
        }
        return;
    case UdongeSkillMindDropping:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {-40.0f, 30.0f, 0.0f};
            spawn_offset(UdongeObjectMindDropping, 68, 127.0, packet, 3);
            packet[2] = 5.0f;
            spawn_offset(UdongeObjectMindDropping, 68, 127.0, packet, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(5);
        }
        return;
    case UdongeSkillMindDropping + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {-30.0f, 50.0f, 0.0f};
            spawn_offset(UdongeObjectMindDropping, 68, 127.0, packet, 3);
            packet[2] = 5.0f;
            spawn_offset(UdongeObjectMindDropping, 68, 127.0, packet, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            dispatch_character_wave_handle(5);
        }
        return;
    case UdongeSkillIllusionaryBlast:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(4))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            dispatch_character_wave_handle(7);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectIllusionaryBlast, 60, 108.0, packet, 3);
        }
        if (sequence_index == 2 && sequence_time >= 20)
            next_sequence_block();
        if (sequence_index == 4 && !frame_timer && frame_index == 6) {
            dispatch_character_wave_handle(7);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        if (sequence_index == 6 && sequence_time >= 20)
            next_sequence_block();
        return;
    case UdongeSkillIllusionaryBlast + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(4))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            dispatch_character_wave_handle(7);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {-25.0f, -0.5f, 0.0f};
            spawn_offset(UdongeObjectIllusionaryBlast, 20, 145.0, packet, 3);
        }
        if (sequence_index == 2 && sequence_time >= 30)
            next_sequence_block();
        if (entry(5)) {
            dispatch_character_wave_handle(7);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        if (sequence_index == 6 && sequence_time >= 20)
            next_sequence_block();
        return;
    case UdongeSkillEyesightCleaning:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        expand_cone();
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) {
                float packet[3] = {0.0f, 1.0f, 4.0f};
                spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
                packet[1] = -1.0f;
                packet[2] = 4.0f;
                spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
            }
            if (!button_held || sequence_time >= 180) {
                next_sequence_block();
                flag_0 = 0;
                return;
            }
        }
        if (flag_0 == 1) {
            if (count_1 % 60 == 0)
                dispatch_character_wave_handle(13);
            ++count_1;
        }
        if (entry(2)) {
            float packet[3] = {static_cast<unsigned>(selector_random_roll(360)), 0.0f, 3.0f};
            spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            dispatch_character_wave_handle(14);
            if (peer_in_cone()) {
                packet[2] = 1.0f;
                spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            flag_0 = 1;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
            packet[1] = 1.0f;
            packet[2] = 0.0f;
            spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
            cone_half_angle = 0.0f;
            growth_0 = 1.2f;
        }
        return;
    case UdongeSkillEyesightCleaning + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        expand_cone();
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) {
                float packet[3] = {0.0f, 1.0f, 4.0f};
                spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
                packet[1] = -1.0f;
                packet[2] = 4.0f;
                spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
            }
            if (!button_held || sequence_time >= 180) {
                next_sequence_block();
                flag_0 = 0;
                return;
            }
        }
        if (flag_0 == 1) {
            if (count_1 % 60 == 0)
                dispatch_character_wave_handle(13);
            ++count_1;
        }
        if (entry(2)) {
            float packet[3] = {static_cast<unsigned>(selector_random_roll(360)), 0.0f, 3.0f};
            spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            dispatch_character_wave_handle(14);
            if (peer_in_cone()) {
                packet[2] = 1.0f;
                spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            flag_0 = 1;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
            packet[1] = 1.0f;
            packet[2] = 0.0f;
            spawn_offset(UdongeObjectEyesightCleaning, 50, 110.0, packet, 3);
            cone_half_angle = 0.0f;
            growth_0 = 1.2f;
        }
        return;
    case UdongeSkillEyesightCleaning + SkillAirborne:
        if (!input_b)
            button_held = 0;
        expand_cone();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(UdongeSkillEyesightCleaning + 4);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) {
                float packet[3] = {0.0f, 1.0f, 4.0f};
                spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
                packet[1] = -1.0f;
                packet[2] = 4.0f;
                spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
            }
            if (!button_held || sequence_time >= 180) {
                next_sequence_block();
                flag_0 = 0;
                return;
            }
        }
        if (flag_0 == 1) {
            if (count_1 % 60 == 0)
                dispatch_character_wave_handle(13);
            ++count_1;
        }
        if (entry(2)) {
            float packet[3] = {static_cast<unsigned>(selector_random_roll(360)), 0.0f, 3.0f};
            spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            dispatch_character_wave_handle(14);
            if (peer_in_cone()) {
                packet[2] = 1.0f;
                spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (entry(3))
            acceleration_y = 0.5f;
        if (!sequence_index && !frame_timer && frame_index == 6) {
            flag_0 = 1;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
            packet[1] = 1.0f;
            packet[2] = 0.0f;
            spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
            cone_half_angle = 0.0f;
            growth_0 = 1.2f;
        }
        return;
    case UdongeSkillEyesightCleaning + SkillAirborneStrong:
        if (!input_c)
            button_held = 0;
        expand_cone();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(UdongeSkillEyesightCleaning + 4);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) {
                float packet[3] = {0.0f, 1.0f, 4.0f};
                spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
                packet[1] = -1.0f;
                packet[2] = 4.0f;
                spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
            }
            if (!button_held || sequence_time >= 180) {
                next_sequence_block();
                flag_0 = 0;
                return;
            }
        }
        if (flag_0 == 1) {
            if (count_1 % 60 == 0)
                dispatch_character_wave_handle(13);
            ++count_1;
        }
        if (entry(2)) {
            float packet[3] = {static_cast<unsigned>(selector_random_roll(360)), 0.0f, 3.0f};
            spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            dispatch_character_wave_handle(14);
            if (peer_in_cone()) {
                packet[2] = 1.0f;
                spawn_at_peer(UdongeObjectEyesightCleaning, packet);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (entry(3))
            acceleration_y = 0.5f;
        if (!sequence_index && !frame_timer && frame_index == 6) {
            flag_0 = 1;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
            packet[1] = 1.0f;
            packet[2] = 0.0f;
            spawn_offset(UdongeObjectEyesightCleaning, 50, 140.0, packet, 3);
            cone_half_angle = 0.0f;
            growth_0 = 1.2f;
        }
        return;
    case UdongeSkillEyesightCleaning + 4:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case UdongeSkillRippleVision:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 45 * facing, position_y + 132.0,
                            facing, 1);
            }
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 10.0f, 0.0f};
                spawn_offset(UdongeObjectRippleVision, 60, 100.0, packet, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(12);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            float packet[3] = {0.0f, 10.0f, 1.0f};
            spawn_offset(UdongeObjectRippleVision, 60, 100.0, packet, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(12);
        }
        return;
    case UdongeSkillRippleVision + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 32 * facing + position_x, position_y + 57.0,
                            facing, 1);
            }
            if (!frame_timer && frame_index == 5) {
                float packet[3] = {-30.0f, 10.0f, 0.0f};
                spawn_offset(UdongeObjectRippleVision, 25, 145.0, packet, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 120);
                charge_card_gauge(50);
                dispatch_character_wave_handle(12);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) {
            float packet[3] = {-30.0f, 10.0f, 1.0f};
            spawn_offset(UdongeObjectRippleVision, 25, 145.0, packet, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(12);
        }
        return;
    case UdongeSkillFieldUltraRed:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(4))
            set_action(FighterStand);
        if (entry(1)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {2.5f, skill_levels[UdongeLevelFieldUltraRed] * 45.0 + 120.0, 0.0f};
            spawn_offset(UdongeObjectFieldUltraRed, -8, 120.0, packet, 3);
        }
        if (sequence_index == 2 && sequence_time >= 12)
            next_sequence_block();
        if (entry(5)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        if (sequence_index == 6 && sequence_time >= 20)
            next_sequence_block();
        return;
    case UdongeSkillFieldUltraRed + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(4))
            set_action(FighterStand);
        if (entry(1)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {1.5f, skill_levels[UdongeLevelFieldUltraRed] * 20.0 + 60.0, 0.0f};
            spawn_owned_object_via_manager(
                UdongeObjectFieldUltraRed, attack_state.opponent->position_x,
                attack_state.opponent->position_y + 120.0, facing, 1, packet, 3);
        }
        if (sequence_index == 2 && sequence_time >= 12)
            next_sequence_block();
        if (entry(5)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        if (sequence_index == 6 && sequence_time >= 20)
            next_sequence_block();
        return;
    case UdongeSkillFieldUltraViolet:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(4))
            set_action(FighterStand);
        if (entry(1)) {
            dispatch_character_wave_handle(17);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {skill_levels[UdongeLevelFieldUltraViolet] * 0.3f + 2.2f, 180.0f,
                               0.0f};
            spawn_offset(UdongeObjectFieldUltraViolet, -8, 120.0, packet, 3);
        }
        if (sequence_index == 2 && sequence_time >= 12)
            next_sequence_block();
        if (entry(5)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        if (sequence_index == 6 && sequence_time >= 20)
            next_sequence_block();
        return;
    case UdongeSkillFieldUltraViolet + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(4))
            set_action(FighterStand);
        if (entry(1)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {skill_levels[UdongeLevelFieldUltraViolet] * 0.25 + 1.5, 90.0f, 0.0f};
            spawn_owned_object_via_manager(
                UdongeObjectFieldUltraViolet, attack_state.opponent->position_x,
                attack_state.opponent->position_y + 120.0, facing, 1, packet, 3);
        }
        if (sequence_index == 2 && sequence_time >= 12)
            next_sequence_block();
        if (entry(5)) {
            dispatch_character_wave_handle(8);
            attack_state.collision_result = th105::CollisionHitConfirm;
        }
        if (sequence_index == 6 && sequence_time >= 20)
            next_sequence_block();
        return;
    case UdongeSkillUnderSenseBreak:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (flag_3 && !sequence_index)
            graze_time = 2;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1)
                return;
            dispatch_character_wave_handle(18);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectUnderSenseBreak, 0, 120.0, packet, 3);
        }
        if (sequence_index == 1 && sequence_time >= 25)
            next_sequence_block();
        return;
    case UdongeSkillUnderSenseBreak + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (flag_3 && !sequence_index)
            graze_time = 2;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1)
                return;
            dispatch_character_wave_handle(18);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectUnderSenseBreak, 0, 120.0, packet, 3);
        }
        if (sequence_index == 1 && sequence_time >= 25)
            next_sequence_block();
        return;
    case UdongeSkillDisbeliefAspect:
        if (!input_b)
            button_held = 0;
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index == 1 || sequence_index == 2) {
            if (color_alpha <= 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            color_alpha = 0;
            dispatch_character_wave_handle(9);
            attack_state.collision_result = th105::CollisionHitConfirm;
            velocity_x = -4.0f;
            velocity_y = 12.5f;
            acceleration_y = 0.45f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeObjectDisbeliefAspect, 0, 0.0, packet, 3);
        }
        return;
    case UdongeSkillDisbeliefAspect + SkillStrong:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (sequence_index == 1 || sequence_index == 2) {
            if (color_alpha <= 245)
                color_alpha += 10;
            else
                color_alpha = 255;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            dispatch_character_wave_handle(9);
            attack_state.collision_result = th105::CollisionHitConfirm;
            color_alpha = 0;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 2.0f};
            spawn_offset(UdongeObjectDisbeliefAspect, 0, 0.0, packet, 3);
        }
        return;
    case UdongeSkillDisorderEye:
        if (!input_b)
            button_held = 0;
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (!count_0) {
                distance_0 = speed_1 + distance_0;
                if (distance_0 >= 200.0) {
                    distance_0 = 200.0f;
                    count_0 = 1;
                }
            }
            if (count_0 >= 1 && count_0 < 20) {
                distance_0 += speed_1;
                speed_1 = speed_1 - 8.0;
                if (speed_1 < 1.0) {
                    speed_1 = 1.0f;
                    ++count_0;
                }
            }
            if (count_0 >= 20) {
                distance_0 = distance_0 - 40.0;
                if (distance_0 < 0.0f) {
                    distance_0 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            begin_beams_disorder_eye(false);
        return;
    case UdongeSkillDisorderEye + SkillStrong:
        if (!input_b)
            button_held = 0;
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (!count_0) {
                distance_0 = speed_1 + distance_0;
                if (distance_0 >= 200.0) {
                    distance_0 = 200.0f;
                    count_0 = 1;
                }
            }
            if (count_0 >= 1 && count_0 < 20) {
                distance_0 += speed_1;
                speed_1 = speed_1 - 8.0;
                if (speed_1 < 1.0) {
                    speed_1 = 1.0f;
                    ++count_0;
                }
            }
            if (count_0 >= 20) {
                distance_0 = distance_0 - 40.0;
                if (distance_0 < 0.0f) {
                    distance_0 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            begin_beams_disorder_eye(true);
        return;
    case UdongeSkillDisorderEye + SkillAirborne:
        if (!input_b)
            button_held = 0;
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (sequence_index < 4 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(4);
            return;
        }
        if (sequence_index == 1) {
            if (!count_0) {
                distance_0 = speed_1 + distance_0;
                if (distance_0 >= 200.0) {
                    distance_0 = 200.0f;
                    count_0 = 1;
                }
            }
            if (count_0 >= 1 && count_0 < 20) {
                distance_0 += speed_1;
                speed_1 = speed_1 - 8.0;
                if (speed_1 < 1.0) {
                    speed_1 = 1.0f;
                    ++count_0;
                }
            }
            if (count_0 >= 20) {
                distance_0 = distance_0 - 40.0;
                if (distance_0 < 0.0f) {
                    distance_0 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            begin_beams_disorder_eye(false);
        if (entry(4)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 6)
            acceleration_y = 0.5f;
        return;
    case UdongeSkillDisorderEye + SkillAirborneStrong:
        if (!input_b)
            button_held = 0;
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (sequence_index < 4 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            select_sequence(4);
            return;
        }
        if (sequence_index == 1) {
            if (!count_0) {
                distance_0 = speed_1 + distance_0;
                if (distance_0 >= 200.0) {
                    distance_0 = 200.0f;
                    count_0 = 1;
                }
            }
            if (count_0 >= 1 && count_0 < 20) {
                distance_0 += speed_1;
                speed_1 = speed_1 - 8.0;
                if (speed_1 < 1.0) {
                    speed_1 = 1.0f;
                    ++count_0;
                }
            }
            if (count_0 >= 20) {
                distance_0 = distance_0 - 40.0;
                if (distance_0 < 0.0f) {
                    distance_0 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            begin_beams_disorder_eye(true);
        if (entry(4)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 6)
            acceleration_y = 0.5f;
        return;
    case UdongeSpellCorollaVision:
        resolve_stage_surface_landing_transition();
        publish_texture_state(0, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                spell_flash(-45, 143.0, 1);
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 10.0f, 0.0f};
                spawn_offset(UdongeObjectCorollaVision, 60, 100.0, packet, 3);
                dispatch_character_wave_handle(12);
            }
        }
        return;
    case UdongeSpellMindStarmine:
        publish_texture_state(0, 2);
        if (sequence_index == 1 && sequence_time >= 30) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1)) {
            {
                float n = 0.0f;
                float packet[4];
                do {
                    packet[0] = n * 60.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    packet[3] = 5.0f;
                    orbit_mind_starmine(packet);
                    n = n + 1.0;
                } while (n < 6.0f);
            }
            {
                float n = 0.0f;
                float packet[4];
                do {
                    packet[0] = n * 60.0 + 30.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    packet[3] = 20.0f;
                    orbit_mind_starmine(packet);
                    n = n + 1.0;
                } while (n < 6.0f);
            }
            {
                float n = 0.0f;
                float packet[4];
                do {
                    packet[0] = 60.0 + n * 60.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    packet[3] = 35.0f;
                    orbit_mind_starmine(packet);
                    n = n + 1.0;
                } while (n < 6.0f);
            }
        }
        if (!sequence_index && frame_index == 7 && !frame_timer)
            spell_flash(0, 100.0, 3);
        return;
    case UdongeSpellCrownVision:
        resolve_stage_surface_landing_transition();
        publish_texture_state(0, 2);
        if (sequence_index == 1) {
            if (sequence_time % 10 == 0 && count_0 < 10) {
                float packet[3] = {0.0f, 25.0f, 0.0f};
                spawn_offset(UdongeObjectCrownVision, 60, 100.0, packet, 3);
                dispatch_character_wave_handle(12);
                ++count_0;
            }
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (entry(1))
            sequence_time = 0;
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(-45, 143.0, 3);
        return;
    case UdongeSpellLunaticRedEyes:
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7))
            publish_texture_state(0, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 120) {
                next_sequence_block();
                return;
            }
            if (sequence_time % 5 == 0) {
                if (!sequence_time)
                    dispatch_character_wave_handle(50);
                if (count_0 <= 15) {
                    float packet[3] = {0.0f, 0.0f, 0.0f};
                    if (count_0 == 15) {
                        dispatch_character_wave_handle(51);
                        packet[2] = 1.0f;
                    }
                    spawn_offset(UdongeObjectLunaticRedEyes, 0, 130.0, packet, 3);
                    ++count_0;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && frame_index == 7 && !frame_timer)
            spell_flash(0, 100.0, 5);
        return;
    case UdongeSpellDemotivation:
        resolve_stage_surface_landing_transition();
        publish_texture_state(0, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                spell_flash(-45, 143.0, 1);
            if (!frame_timer && frame_index == 5) {
                float packet[3] = {0.0f, 10.0f, 0.0f};
                spawn_offset(UdongeObjectDemotivation, 150, 110.0, packet, 3);
                int angle = 0;
                do {
                    packet[0] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) +
                        (angle + 30.0);
                    packet[1] = 10.0f;
                    packet[2] = 8.0f;
                    if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                        spawn_offset(UdongeObjectDemotivation, 150, 0.0, packet, 3, 1);
                    else
                        spawn_offset(UdongeObjectDemotivation, 150, 0.0, packet, 3, -1);
                    angle += 60;
                } while (angle < 360);
                dispatch_character_wave_handle(55);
            }
        }
        return;
    case UdongeSpellDiscarder:
        resolve_stage_surface_landing_transition();
        publish_texture_state(0, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2)
                spell_flash(-47, 122.0, 3);
            if (!frame_timer && frame_index == 4) {
                float packet[3] = {0.0f, 5.0f, 9.0f};
                spawn_offset(UdongeObjectDiscarder, 70, 96.0, packet, 3);
                packet[2] = 1.0f;
                spawn_offset(UdongeObjectDiscarder, 70, 96.0, packet, 3);
                int angle = 0;
                do {
                    packet[0] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) +
                        (angle + 30.0);
                    packet[1] = 10.0f;
                    packet[2] = 8.0f;
                    if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                        spawn_offset(UdongeObjectDemotivation, 96, 0.0, packet, 3, 1);
                    else
                        spawn_offset(UdongeObjectDemotivation, 96, 0.0, packet, 3, -1);
                    angle += 60;
                } while (angle < 360);
                dispatch_character_wave_handle(5);
            }
        }
        return;
    case UdongeSpellGasWeaveBall:
        resolve_stage_surface_landing_transition();
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7))
            publish_texture_state(0, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                spell_flash(35, 160.0, 2);
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {80.0f, 40.0f, 0.0f};
                spawn_offset(UdongeObjectGasWeaveBall, 50, 50.0, packet, 3);
            }
        }
        return;
    case UdongeSpellKokushiMusouPill:
        if (sequence_index <= 2)
            resolve_stage_surface_landing_transition();
        else {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                momentum_x_0 = (static_cast<int>(velocity_x)) * 100;
                momentum_y_1 = (static_cast<int>(velocity_y)) * 100;
                zero_velocity_acceleration();
                position_y = 0.0f;
                set_action(FighterGroundImpact);
                publish_battle_layout_scalar(5.0f);
                dispatch_indexed_event_member(SystemSoundImpact);
                return;
            }
        }
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7))
            publish_texture_state(0, 2);
        if (sequence_index == 1 && sequence_time >= 45) {
            if (flag_0 == 1) {
                self_buff_level = 0.0f;
                publish_battle_layout_scalar(10.0f);
                float packet[3] = {0.0f, 0.0f, 6.0f};
                spawn_offset(UdongeObjectKokushiMusouPill, 0, 100.0, packet, 3);
                select_sequence(3);
                dispatch_character_wave_handle(56);
                velocity_x = -30.0f;
                velocity_y = 15.0f;
                acceleration_y = 0.5f;
                return;
            }
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(35, 160.0, 3);
        if (!sequence_time) {
            if (!frame_timer && !frame_index && sequence_index == 1) {
                if (self_buff_level <= 2.0f)
                    self_buff_level = self_buff_level + 1.0;
                else
                    flag_0 = 1;
                dispatch_character_wave_handle(54);
                float packet[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(UdongeObjectKokushiMusouPill, 0, 100.0, packet, 3);
            }
            if (entry(3)) {
                set_action(FighterStand);
                return;
            }
        }
        return;
    case UdongeSpellCorollaVision + SpellAirborne:
        publish_texture_state(0, 2);
        velocity_y -= acceleration_y;
        if (sequence_index == 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4) {
                spell_flash(-10, 145.0, 1);
                zero_velocity_acceleration();
            }
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 10.0f, 0.0f};
                spawn_offset(UdongeObjectCorollaVision, 60, 135.0, packet, 3);
                dispatch_character_wave_handle(12);
                velocity_x = -7.0f;
                velocity_y = 6.0f;
                acceleration_y = 0.35f;
            }
        }
        return;
    case UdongeSpellMindStarmine + SpellAirborne:
        publish_texture_state(0, 2);
        if (sequence_index == 1 && sequence_time >= 30) {
            next_sequence_block();
            acceleration_y = 0.5f;
            return;
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (entry(1)) {
            {
                float n = 0.0f;
                float packet[4];
                do {
                    packet[0] = n * 60.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    packet[3] = 5.0f;
                    orbit_mind_starmine(packet);
                    n = n + 1.0;
                } while (n < 6.0f);
            }
            {
                float n = 0.0f;
                float packet[4];
                do {
                    packet[0] = n * 60.0 + 30.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    packet[3] = 20.0f;
                    orbit_mind_starmine(packet);
                    n = n + 1.0;
                } while (n < 6.0f);
            }
            {
                float n = 0.0f;
                float packet[4];
                do {
                    packet[0] = 60.0 + n * 60.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    packet[3] = 35.0f;
                    orbit_mind_starmine(packet);
                    n = n + 1.0;
                } while (n < 6.0f);
            }
        }
        if (!sequence_index && frame_index == 7 && !frame_timer)
            spell_flash(0, 100.0, 3);
        return;
    case UdongeSpellLunaticRedEyes + SpellAirborne:
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7))
            publish_texture_state(0, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 120) {
                next_sequence_block();
                acceleration_y = 0.5f;
                return;
            }
            if (sequence_time % 5 == 0) {
                if (!sequence_time)
                    dispatch_character_wave_handle(50);
                if (count_0 <= 15) {
                    float packet[3] = {0.0f, 0.0f, 0.0f};
                    if (count_0 == 15) {
                        dispatch_character_wave_handle(51);
                        packet[2] = 1.0f;
                    }
                    spawn_offset(UdongeObjectLunaticRedEyes, 0, 130.0, packet, 3);
                    ++count_0;
                }
            }
        }
        if (sequence_index >= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index && frame_index == 7 && !frame_timer)
            spell_flash(0, 100.0, 5);
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            dispatch_indexed_event_member(SystemSoundSpiritualStrike);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
            emit_effect(CommonEffectSpiritualStrikeAura, position_x, position_y + 100.0, facing,
                        -1);
            emit_effect(CommonEffectSpiritualStrikeBanner, position_x, position_y, facing, -1);
        }
        return;
    case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        if (!frame_timer && !frame_index) {
            if (!carry_dash_momentum)
                zero_velocity_acceleration();
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (frame_index >= 5) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                velocity_x = 15.0f;
            if (!frame_timer && frame_index == 5) {
                dispatch_character_wave_handle(1);
                velocity_x = 5.0f;
                carry_dash_momentum = 0;
            }
        }
        return;
    case UdongeObsessionerPattern:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1)
                return;
            spread_0 = 90.0f;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                count_0 = 8;
                break;
            case DifficultyHard:
                count_0 = 6;
                break;
            case DifficultyNormal:
                count_0 = 4;
                break;
            case DifficultyEasy:
                count_0 = 2;
                break;
            }
        }
        if (sequence_index != 1)
            return;
        if (sequence_time % 12 == 0 && count_0 > 0) {
            float packet[3] = {spread_0, 20.0f, 0.0f};
            orbit_story_obsessioner(packet);
            packet[0] = -spread_0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            orbit_story_obsessioner(packet);
            dispatch_character_wave_handle(5);
            --count_0;
            spread_0 = spread_0 + 10.0;
        }
        if (!count_0) {
            ++count_1;
            if (count_1 >= 90)
                next_sequence_block();
        }
        return;
    case UdongeBluffBarragePatternA:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1)
                return;
            dispatch_character_wave_handle(8);
            float packet[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                packet[0] = 3.0f;
                packet[1] = 360.0f;
                packet[2] = 0.0f;
                spawn_offset(UdongeStoryObjectBluffBarrageA, -8, 120.0, packet, 3);
                break;
            case DifficultyHard:
                packet[0] = 2.75f;
                packet[1] = 300.0f;
                packet[2] = 0.0f;
                spawn_offset(UdongeStoryObjectBluffBarrageA, -8, 120.0, packet, 3);
                break;
            case DifficultyNormal:
                packet[0] = 2.5f;
                packet[1] = 240.0f;
                packet[2] = 0.0f;
                spawn_offset(UdongeStoryObjectBluffBarrageA, -8, 120.0, packet, 3);
                break;
            case DifficultyEasy:
                packet[0] = 2.5f;
                packet[1] = 240.0f;
                packet[2] = 0.0f;
                spawn_offset(UdongeStoryObjectBluffBarrageA, -8, 120.0, packet, 3);
                break;
            }
        }
        if (sequence_index == 1 && sequence_time >= 48)
            next_sequence_block();
        return;
    case UdongeBluffBarragePatternB:
        resolve_stage_surface_landing_transition();
        expand_cone();
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) {
                float packet[3] = {0.0f, 1.0f, 4.0f};
                spawn_offset(UdongeStoryObjectBluffBarrageB, 50, 110.0, packet, 3);
                packet[1] = -1.0f;
                packet[2] = 4.0f;
                spawn_offset(UdongeStoryObjectBluffBarrageB, 50, 110.0, packet, 3);
            }
            if (peer_in_cone())
                illusion_shot_ticks = 3;
            if (sequence_time >= 180) {
                next_sequence_block();
                flag_0 = 0;
                return;
            }
        }
        if (flag_0 == 1) {
            if (count_1 % 60 == 0)
                dispatch_character_wave_handle(13);
            ++count_1;
        }
        if (entry(2)) {
            float packet[3] = {static_cast<unsigned>(selector_random_roll(360)), 0.0f, 3.0f};
            spawn_at_peer(UdongeStoryObjectBluffBarrageB, packet);
            dispatch_character_wave_handle(14);
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            flag_0 = 1;
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(UdongeStoryObjectBluffBarrageB, 50, 110.0, packet, 3);
            packet[1] = 1.0f;
            packet[2] = 0.0f;
            spawn_offset(UdongeStoryObjectBluffBarrageB, 50, 110.0, packet, 3);
            cone_half_angle = 0.0f;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                growth_0 = 1.5f;
                return;
            case DifficultyHard:
                growth_0 = 1.2f;
                return;
            case DifficultyNormal:
                growth_0 = 0.8f;
                return;
            case DifficultyEasy:
                growth_0 = 0.6f;
                return;
            }
        }
        return;
    case UdongeParallelCrossPattern:
        if (sequence_index == 1) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                limit_3 = 6;
                break;
            case DifficultyHard:
                limit_3 = 5;
                break;
            case DifficultyNormal:
                limit_3 = 4;
                break;
            case DifficultyEasy:
                limit_3 = 2;
                break;
            }
            if (entry(1))
                random_1 = selector_random_roll(limit_3);
            if (count_0 >= limit_3) {
                if (opacity < 30) {
                    next_sequence_block();
                    return;
                }
                opacity = opacity - 30;
            }
            if (sequence_time % 15 == 0 && count_0 < limit_3) {
                dispatch_character_wave_handle(19);
                float packet[4];
                packet[0] =
                    -45.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
                packet[1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) + 20.0;
                packet[2] = 1.0f;
                packet[3] = 0.0f;
                if (random_1 == count_0)
                    packet[3] = 1.0f;
                if (count_0 % 2 == 0)
                    spawn_owned_object_via_manager(UdongeStoryObjectParallelCross, position_x,
                                                   position_y, facing, 1, packet, 4);
                else
                    spawn_owned_object_via_manager(UdongeStoryObjectParallelCross, position_x,
                                                   position_y, -facing, 1, packet, 4);
                ++count_0;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterStorySpellDeclare:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 5) {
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
    case FighterStoryEntranceLeap:
        if (!sequence_index) {
            velocity_y = velocity_y - 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        velocity_x = 3.0f;
        if (opacity_0 < 252)
            opacity_0 = opacity_0 + 3;
        else
            opacity_0 = 255;
        opacity = opacity_0;
        if (position_x >= 480.0) {
            position_x = 480.0f;
            opacity = 255;
            zero_velocity_acceleration();
            set_action(FighterStand);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        velocity_x = 3.0f;
        if (opacity_0 < 252)
            opacity_0 = opacity_0 + 3;
        else
            opacity_0 = 255;
        opacity = opacity_0;
        if (position_x <= 800.0) {
            position_x = 800.0f;
            opacity = 255;
            zero_velocity_acceleration();
            set_action(FighterStoryIdle);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}
