#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/alice/AliceActions.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "battle/fighter/FighterGates.hpp"
#include "engine/AngleAtan2.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"

using namespace th105;

class AnimationObject;

__forceinline void Alice::idle_motion()
{
    if (!carry_dash_momentum)
        zero_velocity_acceleration();
    else {
        if (velocity_x > 0.0) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x < 0.0) {
            velocity_x += 0.5;
            if (velocity_x > 0.0) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
    }
}

__forceinline void Alice::dash_dust(bool reverse)
{
    double base = position_x + 50.0;
    emit_effect(CommonEffectDashLineAlternate, base - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
}

// 0x004E9F50: per-frame behaviour of Alice's current action.

namespace th105 {
#define CROSSED_SURFACE() static_cast<unsigned char>(has_crossed_stage_surface_while_descending())
} // namespace th105

void Alice::update_action()
{
    default_center_x = 0;
    default_center_y = 100;
    ++doll_orbit_phase;
    if (doll_orbit_phase >= 360)
        doll_orbit_phase = 0;
    if (attack_state.health <= 0)
        doll_counter_pair = 0;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        guard_barrier_spawned == 0) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 60 * facing + position_x,
                                           position_y + 110.0, facing, 1, 0, 0);
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 60 * facing + position_x,
                                           position_y + 60.0, facing, 1, 0, 0);
        if (current_action == FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 60 * facing + position_x,
                                           position_y + 100.0, facing, 1, 0, 0);
    }
    if (attack_state.hit_stop != 0 || attack_state.opponent->time_stop != 0)
        return;
    switch (current_action) {
    case FighterStand:
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0)
            carry_dash_momentum = 0;
        idle_motion();
        break;
    case FighterCrouchDown:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_animation() && !frame_index)
            set_action(FighterCrouch);
        return;
    case FighterCrouch:
        resolve_stage_surface_landing_transition();
        idle_motion();
        break;
    case FighterStandUp:
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_animation() && !frame_index)
            set_action(FighterStand);
        return;
    case FighterWalkForward:
        resolve_stage_surface_landing_transition();
        velocity_x = 6.0;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -6.0;
        break;

    case FighterNeutralJump:
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_animation();
        if (sequence_time || frame_timer || frame_index || sequence_index != 1)
            return;
        velocity_x = 0.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        return;

    case FighterForwardJump:
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_animation();
        if (sequence_time || frame_timer || frame_index || sequence_index != 1)
            return;
        velocity_x = 5.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        return;

    case FighterBackwardJump:
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_animation();
        if (sequence_time || frame_timer || frame_index || sequence_index != 1)
            return;
        velocity_x = -5.0f;
        velocity_y = 15.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        return;

    case FighterFall:
        if (!acceleration_y)
            acceleration_y = 0.6000000238418579f;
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
        if (advance_animation()) {
            if (!input_vertical)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;

    case FighterGetUpForward: {
        resolve_stage_surface_landing_transition();
        if (advance_animation()) {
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
        if (!frame_timer && frame_index == 8)
            zero_velocity_acceleration();
        if (!frame_timer && frame_index == 13) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        return;
    }

    case FighterGetUpBack: {
        resolve_stage_surface_landing_transition();
        if (advance_animation()) {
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
        if (!frame_timer && frame_index == 8)
            zero_velocity_acceleration();
        if (!frame_timer && frame_index == 13) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        return;
    }

    case FighterGetUp: {
        resolve_stage_surface_landing_transition();
        if (advance_animation()) {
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
        if (!frame_timer && frame_index == 5) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        return;
    }

    case FighterGroundDashForward: {
        int input_product;

        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 9.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 9.0f)
                velocity_x = 9.0f;
        }
        advance_animation();
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                dash_dust(false);
            }
            if (input_vertical < 0) {
                input_product = facing * input_horizontal;
                if (input_product > 0)
                    set_action(FighterDashHighJumpForward);
                else
                    set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((facing * input_horizontal <= 0 && count_0 > 5) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (!sequence_index && frame_index == 2 && !frame_timer) {
            velocity_x = 10.0f;
            emit_effect(CommonEffectDashRing, position_x + (80 * facing), position_y + 80.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    }

    case FighterGroundDashBack: {
        if (!sequence_index && static_cast<short>(frame_index) <= 1)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            resolve_stage_surface_landing_transition();
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            !(sequence_time % 5)) {
            dash_dust(true);
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_x = -10.0f;
            velocity_y = 4.5f;
            acceleration_y = 0.6000000238418579f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 80.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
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
        if ((sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5)) {
            dash_dust(false);
        }
        advance_animation();
        if (!sequence_index && !frame_timer && frame_index == 2) {
            work_short_0 = 0;
            velocity_x = 8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_effect(CommonEffectDashRing, position_x + (80 * facing), position_y + 110.0,
                        facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterAirDashBack: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            frame_timer = 0;
            set_action(FighterLand);
            return;
        }
        if (static_cast<short>(sequence_index) < 3 && !(sequence_time % 5)) {
            dash_dust(true);
        }
        advance_animation();
        if (!sequence_index && !frame_timer && frame_index == 1) {
            velocity_x = -8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 120.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 2)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_animation()) {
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
        advance_animation();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 19.0f;
            acceleration_y = 0.65f;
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
        advance_animation();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            velocity_x = 2.0f;
            velocity_y = 19.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;

    case FighterFlight: {
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0) {
            if (frame_timer == 0 && frame_index == 0 && sequence_index == 1)
                play_shared_sound(th105::SystemSoundDash);
            if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 6) {
                set_action(FighterFall);
                return;
            }
        }
        if (input_vertical > 0) {
            if (facing * input_horizontal > 0)
                heading_1 = -45;
            else if (facing * input_horizontal < 0)
                heading_1 = -135;
            else
                heading_1 = -90;
        } else if (input_vertical < 0) {
            if (facing * input_horizontal > 0)
                heading_1 = 45;
            else if (facing * input_horizontal < 0)
                heading_1 = 135;
            else
                heading_1 = 90;
        } else {
            if (facing * input_horizontal > 0)
                heading_1 = 0;
            else if (facing * input_horizontal < 0)
                heading_1 = 180;
        }
        if (sequence_index == 5 || sequence_index == 6)
            velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 5) {
            ++count_3;
            turn_2 = heading_1 - (static_cast<int>(angle_1));
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 += 1.5;
                else
                    angle_1 = angle_1 + 0.5;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 -= 1.5;
                else
                    angle_1 = angle_1 - 0.5;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0 && velocity_y > 0.0)
                velocity_y = 0.0f;
            speed_0 += 0.3f;
            if (speed_0 > 12.0f)
                speed_0 = 12.0f;
            if (weather == WEATHER_SUNNY)
                consume_spirit(5, 1);
            else
                consume_spirit(10, 1);
            rotation_z = -angle_1;
            if (velocity_x < 0.0)
                rotation_z = 180.0 - angle_1;
            if (velocity_x < 0.0 && sequence_index == 1)
                select_sequence(3);
            if (velocity_x >= 0.0 && sequence_index == 3)
                select_sequence(1);
            if (velocity_x < 0.0 && sequence_index == 2)
                select_sequence(4);
            if (velocity_x >= 0.0 && sequence_index == 4)
                select_sequence(2);
            if (sequence_time % 5 == 1) {
                emit_effect(
                    CommonEffectDashRing,
                    lookup_orientation_cosine_quantized_abs(angle_1) * 100.0 * facing + position_x,
                    lookup_orientation_sine_quantized_abs(angle_1) * 100.0 + position_y + 100.0,
                    facing, 1);
            }
            if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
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
                            } else
                                select_sequence(6);
                            return;
                        }
                        if (position_x < attack_state.opponent->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(5);
                        } else
                            select_sequence(6);
                    }
                    return;
                }
            }
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            if (sequence_index < 5) {
                reset_transform();
                set_action(FighterFlightLanding);
            } else {
                set_action(FighterLand);
                zero_velocity_acceleration();
            }
        }
        return;
    }
    case FighterFlightLanding:
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (velocity_x < 0.0f) {
            velocity_x += 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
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
        if (static_cast<short>(sequence_index) > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_animation();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            velocity_x = 0.0f;
            velocity_y = 19.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;

    case FighterHighJumpForward:
    case FighterDashHighJumpForward:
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
        advance_animation();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            velocity_x = 9.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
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
        if (static_cast<short>(sequence_index) > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0f)
                velocity_y = -20.0f;
        }
        advance_animation();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            velocity_x = -9.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.65f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;

    case FighterGroundBorderEscapeForward: {
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                dash_dust(false);
            }
            ++count_0;
            if ((facing * input_horizontal <= 0 && count_0 >= 13) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (!sequence_index && frame_index == 4 && !frame_timer) {
            velocity_x = 5.0f;
            emit_effect(CommonEffectDashRing, position_x + (80 * facing), position_y + 80.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    }

    case FighterGroundBorderEscapeBack: {
        if (!sequence_index && frame_index <= 0)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            resolve_stage_surface_landing_transition();
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            !(sequence_time % 5)) {
            dash_dust(true);
        }
        if (static_cast<short>(sequence_index) < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_x = -10.0f;
            velocity_y = 4.5f;
            acceleration_y = 0.6000000238418579f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 80.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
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
        if ((sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5)) {
            dash_dust(true);
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            velocity_x = -8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 120.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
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
        if ((sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5)) {
            dash_dust(false);
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            work_short_0 = 0;
            velocity_x = 8.5f;
            velocity_y = 5.0f;
            acceleration_y = 0.6000000238418579f;
            emit_effect(CommonEffectDashRing, position_x + (80 * facing), position_y + 110.0,
                        facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 3)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            play_shared_sound(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;

    case FighterAttackFarA: {
        float params[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectMelee, position_x + (30 * static_cast<signed char>(facing_value)),
                position_y + 100.0, facing_value, 1, params, 3);
        }
        return;
    }

    case FighterAttack6A: {
        float params[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingHeavy);
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 8.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectMelee, position_x + (110 * static_cast<signed char>(facing_value)),
                position_y + 105.0, facing_value, 1, params, 3);
        }
        return;
    }

    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum > 0 || velocity_x > 0.0f) {
            velocity_x -= 0.6000000238418579;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                carry_dash_momentum = 0;
            }
        }
        if (advance_animation())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 2)
            velocity_x = 6.0f;
        if (!frame_timer && frame_index == 3)
            play_shared_sound(SystemSoundSwingMedium);
        return;

    case FighterAttack3A: {
        float params[3];
        int spawn_index;
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (velocity_x > 0.0f) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (frame_index >= 4 && frame_index <= 6) {
            if (count_0 % 4 == 0 && count_1 <= 4) {
                spawn_index = count_1;
                params[SpawnParamHeading] = -10.0 - 13.0 * spawn_index;
                params[SpawnParamSpeed] = 30.0f;
                params[SpawnParamVariant] = 11.0f;
                facing_value = facing;
                spawn_owned_object_via_manager(AliceObjectMelee, position_x + 30.0,
                                               position_y + 100.0, facing_value, 1, params, 3);
                ++count_1;
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterCrouch);
        return;
    }

    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index > 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2)
            play_shared_sound(SystemSoundSwingHeavy);
        return;

    case FighterAirAttackA:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 4)
            play_shared_sound(SystemSoundSwingLight);
        return;

    case FighterAirAttack6A: {
        float params[3];
        int facing_value;

        if (frame_index >= 11)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            frame_index >= 11) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingHeavy);
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 16.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectMelee, position_x + (50 * static_cast<signed char>(facing_value)),
                position_y + 140.0, facing_value, 1, params, 3);
        }
        return;
    }

    case FighterAirAttack2A: {
        float params[3];

        int i;

        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1)
            play_shared_sound(SystemSoundSwingHeavy);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4) {
                for (i = 0; i < 6; ++i) {
                    params[SpawnParamHeading] = -static_cast<float>(i) * 60.0;
                    params[SpawnParamSpeed] = 13.0f;
                    params[SpawnParamVariant] = 17.0f;
                    spawn_owned_object_via_manager(AliceObjectMelee, position_x + (25 * facing),
                                                   position_y + 95.0, facing, 1, params, 3);
                    ++count_1;
                }
            }
            if (!frame_timer && frame_index == 5) {
                velocity_x = -4.0f;
                velocity_y = 8.0f;
            }
        }
        if (!frame_timer && sequence_index == 1)
            attack_state.collision_result = 0;
        return;
    }

    case FighterAirAttack8A: {
        float params[3];

        int i;

        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1)
            play_shared_sound(SystemSoundSwingHeavy);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            for (i = 0; i < 6; ++i) {
                params[SpawnParamHeading] = -static_cast<float>(i) * 60.0;
                params[SpawnParamSpeed] = 13.0f;
                params[SpawnParamVariant] = 24.0f;
                spawn_owned_object_via_manager(AliceObjectMelee, position_x + (30 * facing),
                                               position_y + 120.0, facing, 1, params, 3);
                ++count_1;
            }
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 4)
            acceleration_y = 0.5f;
        if (!frame_timer && sequence_index == 1)
            attack_state.collision_result = 0;
        return;
    }

    case FighterAirDiveAttack: {
        double next_y;

        if (attack_state.collision_result) {
            if ((++count_0) > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
        }
        if (sequence_index == 1) {
            if (!sequence_time)
                velocity_x = 15.0f;
            if (!(sequence_time % 8))
                play_shared_sound(SystemSoundSwingLight);
            if (attack_state.collision_result) {
                if ((++count_0) > 5) {
                    attack_state.collision_result = 0;
                    count_0 = 0;
                }
            }
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0f;
                velocity_x *= 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        return;
    }

    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 1) {
            velocity_x -= 2.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            play_shared_sound(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;

    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 3) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingMedium);
            velocity_x = 10.0f;
            carry_dash_momentum = 0;
        }
        return;

    case FighterAttackAAAA: {
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        velocity_x -= 1.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (!input_a)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 7) {
                if (button_held == 1) {
                    next_sequence_block();
                    facing_value = static_cast<unsigned char>(facing);
                    emit_effect(CommonEffectShockwave,
                                position_x - (33 * static_cast<signed char>(facing_value)),
                                position_y + 112.0, facing_value, -1);
                    return;
                }
                velocity_x = 15.0f;
            }
            if (!frame_timer && frame_index == 9) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 11)
                velocity_x = 19.0f;
            if (!frame_timer && frame_index == 12)
                play_shared_sound(SystemSoundSwingHeavy);
        }
        return;
    }

    case FighterShotB: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (button_held == 1) {
                select_sequence(4);
                emit_effect(CommonEffectShockwave, 25 * facing + position_x, position_y + 148.0,
                            facing, 1);
                float params[3] = {-74, 100, 0};
                spawn_owned_object_via_manager(AliceObjectShotBB, position_x - 74 * facing,
                                               position_y + 104.0, facing, 1, params, 3);
                play_character_sound(2);
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(30);
                return;
            }
            float params[3] = {-74, 100, 0};
            spawn_owned_object_via_manager(AliceObjectShotBA, position_x - 74 * facing,
                                           position_y + 104.0, facing, 1, params, 3);
            play_character_sound(2);
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 2 && sequence_time >= 20)
            next_sequence_block();
        if (sequence_index == 4 && sequence_time >= 25)
            next_sequence_block();
        if (sequence_index == 6 && sequence_time >= 40)
            next_sequence_block();
        return;
    }

    case FighterShot6B: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            params[SpawnParamHeading] = -74.0f;
            params[SpawnParamSpeed] = 100.0f;
            params[SpawnParamVariant] = 0.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectShot6B, position_x - (74 * static_cast<signed char>(facing_value)),
                position_y + 104.0, facing_value, 1, params, 3);
            play_character_sound(2);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 45);
            charge_card_gauge(30);
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 4) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 2 && sequence_time >= 30)
            next_sequence_block();
        if (sequence_index == 4 && sequence_time >= 25)
            next_sequence_block();
        if (sequence_index == 6 && sequence_time >= 45)
            next_sequence_block();
        return;
    }

    case FighterShot2B: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 4) {
            params[SpawnParamOffsetX0] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 7.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectShotBA, position_x + (20 * static_cast<signed char>(facing_value)),
                position_y + 90.0, facing_value, 1, params, 3);
            play_character_sound(2);
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
        }
        return;
    }

    case FighterAirShotB: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3 || sequence_index == 7)
            velocity_y -= acceleration_y;
        if (CROSSED_SURFACE() && sequence_index <= 7) {
            select_sequence(8);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (input_b == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (button_held == 1) {
                select_sequence(4);
                emit_effect(CommonEffectShockwave, 25 * facing + position_x, position_y + 148.0,
                            facing, 1);
                float params[3] = {-74, 100, 0};
                spawn_owned_object_via_manager(AliceObjectShotBB, position_x - 74 * facing,
                                               position_y + 104.0, facing, 1, params, 3);
                play_character_sound(2);
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(30);
                return;
            }
            float params[3] = {-74, 100, 0};
            spawn_owned_object_via_manager(AliceObjectShotBA, position_x - 74 * facing,
                                           position_y + 104.0, facing, 1, params, 3);
            play_character_sound(2);
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        if (sequence_index == 2 && sequence_time >= 20)
            next_sequence_block();
        if (sequence_index == 4 && sequence_time >= 25)
            next_sequence_block();
        if (sequence_index == 6 && sequence_time >= 40)
            next_sequence_block();
        return;
    }
    case FighterAirShot2B: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3 || sequence_index == 7)
            velocity_y -= acceleration_y;
        if (CROSSED_SURFACE() && sequence_index <= 7) {
            select_sequence(8);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (input_b == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            if (button_held == 1) {
                select_sequence(4);
                emit_effect(CommonEffectShockwave, 25 * facing + position_x, position_y + 148.0,
                            facing, 1);
                float params[3] = {-74, 100, 1};
                spawn_owned_object_via_manager(AliceObjectShotBB, position_x - 74 * facing,
                                               position_y + 104.0, facing, 1, params, 3);
                play_character_sound(2);
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(30);
                return;
            }
            float params[3] = {-74, 100, 1};
            spawn_owned_object_via_manager(AliceObjectShotBA, position_x - 74 * facing,
                                           position_y + 104.0, facing, 1, params, 3);
            play_character_sound(2);
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        if (sequence_index == 2 && sequence_time >= 20)
            next_sequence_block();
        if (sequence_index == 4 && sequence_time >= 25)
            next_sequence_block();
        if (sequence_index == 6 && sequence_time >= 40)
            next_sequence_block();
        return;
    }
    case FighterDashShotB: {
        float params[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        velocity_x -= 0.25;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 19.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectMelee, position_x + (30 * static_cast<signed char>(facing_value)),
                position_y + 100.0, facing_value, 1, params, 3);
        }
        return;
    }

    case FighterAirShot4B:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (!advance_animation())
            return;
        set_action(FighterFall);
        return;

    case FighterShotC: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            params[SpawnParamHeading] = -45.0f;
            params[SpawnParamSpeed] = 40.0f;
            params[SpawnParamVariant] = 0.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                DEPLOYABLE_DOLL, position_x + (5 * static_cast<signed char>(facing_value)),
                position_y + 108.0, facing_value, 1, params, 3);
            play_character_sound(2);
            consume_spirit(200, 60);
            charge_card_gauge(30);
            attack_state.collision_result = th105::CollisionHitConfirm;
            return;
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            if (!button_held) {
                set_action(FighterStand);
                return;
            }
            facing_value = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectShockwave,
                        position_x - (66 * static_cast<signed char>(facing_value)),
                        position_y + 148.0, facing_value, 1);
            return;
        }
        return;
    }

    case FighterShot6C: {
        float params[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 40.0f;
            params[SpawnParamVariant] = 0.0f;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                DEPLOYABLE_DOLL, position_x + (5 * static_cast<signed char>(facing_value)),
                position_y + 108.0, facing_value, 1, params, 3);
            play_character_sound(2);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(30);
            return;
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            if (!button_held) {
                set_action(FighterStand);
                return;
            }
            facing_value = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectShockwave,
                        position_x - (66 * static_cast<signed char>(facing_value)),
                        position_y + 148.0, facing_value, 1);
            return;
        }
        return;
    }

    case FighterShot2C: {
        float params[3];
        int facing_value;

        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (!sequence_index && !frame_timer && frame_index == 10)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 9) {
                params[SpawnParamHeading] = -80.0f;
                params[SpawnParamSpeed] = 40.0f;
                params[SpawnParamVariant] = 0.0f;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(
                    DEPLOYABLE_DOLL, position_x + (5 * static_cast<signed char>(facing_value)),
                    position_y + 108.0, facing_value, 1, params, 3);
                play_character_sound(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 60);
                charge_card_gauge(30);
                return;
            }
            if (!frame_timer && frame_index == 10)
                velocity_x = 34.0f;
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            if (!button_held) {
                set_action(FighterStand);
                return;
            }
            facing_value = static_cast<unsigned char>(facing);
            emit_effect(CommonEffectShockwave,
                        position_x - (66 * static_cast<signed char>(facing_value)),
                        position_y + 148.0, facing_value, 1);
            return;
        }
        return;
    }

    case FighterAirShotC: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (sequence_index == 1 && frame_index >= 12)
            velocity_y -= acceleration_y;
        if ((sequence_index == 0 || (sequence_index == 1 && frame_index >= 12)) &&
            CROSSED_SURFACE()) {
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 6) {
                float params[3] = {45, 40, 0};
                spawn_owned_object_via_manager(DEPLOYABLE_DOLL, 20 * facing + position_x,
                                               position_y + 100.0, facing, 1, params, 3);
                play_character_sound(2);
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(30);
                return;
            }
            if (frame_timer == 0 && frame_index == 11 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 47 * facing, position_y + 185.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            set_action(FighterFall);
        return;
    }
    case FighterAirShot6C: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (sequence_index == 1 && frame_index >= 12)
            velocity_y -= acceleration_y;
        if ((sequence_index == 0 || (sequence_index == 1 && frame_index >= 12)) &&
            CROSSED_SURFACE()) {
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 6) {
                float params[3] = {0, 40, 0};
                spawn_owned_object_via_manager(DEPLOYABLE_DOLL, 20 * facing + position_x,
                                               position_y + 100.0, facing, 1, params, 3);
                play_character_sound(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 60);
                charge_card_gauge(30);
                return;
            }
            if (frame_timer == 0 && frame_index == 11 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 47 * facing, position_y + 185.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            set_action(FighterFall);
        return;
    }
    case FighterAirShot2C: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (sequence_index == 1 && frame_index >= 12)
            velocity_y -= acceleration_y;
        if ((sequence_index == 0 || (sequence_index == 1 && frame_index >= 12)) &&
            CROSSED_SURFACE()) {
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 5) {
                float params[3] = {80, 40, 0};
                spawn_owned_object_via_manager(DEPLOYABLE_DOLL, 20 * facing + position_x,
                                               position_y + 100.0, facing, 1, params, 3);
                play_character_sound(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 60);
                charge_card_gauge(30);
                return;
            }
            if (frame_timer == 0 && frame_index == 8 && button_held == 1) {
                emit_effect(CommonEffectShockwave, position_x - 47 * facing, position_y + 185.0,
                            facing, 1);
                next_sequence_block();
                return;
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 2)
            set_action(FighterFall);
        return;
    }
    case FighterDashShotC:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        velocity_x -= 0.35f;
        if (velocity_x < 0.0f) {
            velocity_x = 0;
            carry_dash_momentum = 0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 2) {
            float params[3] = {0, 0, 21};
            spawn_owned_object_via_manager(AliceObjectMelee, position_x + 0.0, position_y + 50.0,
                                           facing, -1, params, 3);
            play_shared_sound(th105::SystemSoundSwingHeavy);
        }
        if (frame_timer == 0 && frame_index == 3) {
            float params[3] = {0, 0, 23};
            spawn_owned_object_via_manager(AliceObjectMelee, position_x + 0.0, position_y + 50.0,
                                           facing, 1, params, 3);
            play_shared_sound(th105::SystemSoundSwingHeavy);
        }
        if (frame_timer == 0 && frame_index == 4) {
            float params[3] = {0, 0, 21};
            spawn_owned_object_via_manager(AliceObjectMelee, position_x + 0.0, position_y + 50.0,
                                           facing, -1, params, 3);
            play_shared_sound(th105::SystemSoundSwingHeavy);
        }
        if (frame_timer == 0 && frame_index == 5) {
            float params[3] = {0, 0, 23};
            spawn_owned_object_via_manager(AliceObjectMelee, position_x + 0.0, position_y + 50.0,
                                           facing, 1, params, 3);
            play_shared_sound(th105::SystemSoundSwingHeavy);
        }
        return;
    case AliceSkillNingyouSousou: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            params[SpawnParamHeading] = 20.0f;
            params[SpawnParamSpeed] = 30.0f;
            params[SpawnParamVariant] = 0.0f;
            attack_state.collision_result = th105::CollisionHitConfirm;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouSousou, position_x + (8 * static_cast<signed char>(facing_value)),
                position_y + 100.0, facing_value, 1, params, 3);
            play_character_sound(3);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }

    case AliceSkillNingyouSousou + SkillStrong: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            params[SpawnParamHeading] = -25.0f;
            params[SpawnParamSpeed] = 30.0f;
            params[SpawnParamVariant] = 0.0f;
            attack_state.collision_result = th105::CollisionHitConfirm;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouSousou, position_x + (8 * static_cast<signed char>(facing_value)),
                position_y + 100.0, facing_value, 1, params, 3);
            play_character_sound(3);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }

    case AliceSkillNingyouKisou: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 7) {
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 25.0f;
            params[SpawnParamVariant] = 0.0f;
            attack_state.collision_result = th105::CollisionHitConfirm;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouKisou, position_x + (8 * static_cast<signed char>(facing_value)),
                position_y + 100.0, facing_value, 1, params, 3);
            play_character_sound(10);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }

    case AliceSkillNingyouKisou + SkillStrong: {
        float params[3];
        int facing_value;
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 7) {
            params[SpawnParamHeading] = -45.0f;
            params[SpawnParamSpeed] = 25.0f;
            params[SpawnParamVariant] = 0.0f;
            attack_state.collision_result = th105::CollisionHitConfirm;
            facing_value = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouKisou, position_x + (8 * static_cast<signed char>(facing_value)),
                position_y + 100.0, facing_value, 1, params, 3);
            play_character_sound(10);
            consume_spirit(200, 120);
            charge_card_gauge(30);
        }
        return;
    }

    case AliceSkillNingyouKisou + SkillAirborne: {
        float params[3];
        int facing_value;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (static_cast<short>(sequence_index) < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                velocity_x = -5.0f;
                velocity_y = 5.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 6) {
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 25.0f;
                params[SpawnParamVariant] = 0.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(AliceObjectNingyouKisou,
                                               position_x +
                                                   (17 * static_cast<signed char>(facing_value)),
                                               position_y + 104.0, facing_value, 1, params, 3);
                play_character_sound(10);
                consume_spirit(200, 120);
                charge_card_gauge(30);
            }
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 3)
            set_action(FighterFall);
        return;
    }

    case AliceSkillNingyouKisou + SkillAirborneStrong: {
        float params[3];
        int facing_value;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                velocity_x = -5.0f;
                velocity_y = 5.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 6) {
                params[SpawnParamHeading] = 45.0f;
                params[SpawnParamSpeed] = 25.0f;
                params[SpawnParamVariant] = 0.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                facing_value = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(AliceObjectNingyouKisou,
                                               position_x +
                                                   (17 * static_cast<signed char>(facing_value)),
                                               position_y + 104.0, facing_value, 1, params, 3);
                play_character_sound(10);
                consume_spirit(200, 120);
                charge_card_gauge(30);
            }
        }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 3)
            set_action(FighterFall);
        return;
    }

    case AliceSkillNingyouMusou: {
        if (sequence_index == 0 || sequence_index == 4 || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if ((sequence_index == 2 || sequence_index == 3) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 3;
                break;
            case 1:
            case 2:
                limit_1 = 4;
                break;
            case 3:
            case 4:
                limit_1 = 5;
                break;
            }
            if (sequence_time % 6 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                ++count_0;
                float params[3];
                params[SpawnParamHeading] = -25 * count_0 + 70;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if ((sequence_index == 6 || sequence_index == 7) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 5;
                break;
            case 1:
            case 2:
                limit_1 = 6;
                break;
            case 3:
            case 4:
                limit_1 = 7;
                break;
            }
            if (sequence_time % 3 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                ++count_0;
                charge_card_gauge(10);
                float params[3];
                params[SpawnParamHeading] = (5 - count_0) * 15;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3 ||
            sequence_index == 5 || sequence_index == 6 || sequence_index == 7) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(8);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3 && button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, position_x - 4 * facing, position_y + 116.0, facing,
                        -1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -7.5f;
            velocity_y = 12.5f;
            acceleration_y = 0.7f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            velocity_x = -6;
            velocity_y = 17.5f;
            acceleration_y = 0.7f;
        }
        return;
    }
    case AliceSkillNingyouMusou + SkillStrong: {
        if (sequence_index == 0 || sequence_index == 4 || sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if ((sequence_index == 2 || sequence_index == 3) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 3;
                break;
            case 1:
            case 2:
                limit_1 = 4;
                break;
            case 3:
            case 4:
                limit_1 = 5;
                break;
            }
            if (sequence_time % 6 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                ++count_0;
                float params[3];
                params[SpawnParamHeading] = -25 * count_0 + 40;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if ((sequence_index == 6 || sequence_index == 7) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 5;
                break;
            case 1:
            case 2:
                limit_1 = 6;
                break;
            case 3:
            case 4:
                limit_1 = 7;
                break;
            }
            if (sequence_time % 3 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                ++count_0;
                charge_card_gauge(10);
                float params[3];
                params[SpawnParamHeading] = (5 - count_0) * 15;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3 ||
            sequence_index == 5 || sequence_index == 6 || sequence_index == 7) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(8);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3 && button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, position_x - 4 * facing, position_y + 116.0, facing,
                        -1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -7.5f;
            velocity_y = 12.5f;
            acceleration_y = 0.7f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            velocity_x = -6;
            velocity_y = 17.5f;
            acceleration_y = 0.7f;
        }
        return;
    }
    case AliceSkillNingyouMusou + SkillAirborne: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if ((sequence_index == 2 || sequence_index == 3) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 3;
                break;
            case 1:
            case 2:
                limit_1 = 4;
                break;
            case 3:
            case 4:
                limit_1 = 5;
                break;
            }
            if (sequence_time % 6 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                ++count_0;
                float params[3];
                params[SpawnParamHeading] = -25 * count_0 + 70;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if ((sequence_index == 6 || sequence_index == 7) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 5;
                break;
            case 1:
            case 2:
                limit_1 = 6;
                break;
            case 3:
            case 4:
                limit_1 = 7;
                break;
            }
            if (sequence_time % 3 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                ++count_0;
                charge_card_gauge(10);
                float params[3];
                params[SpawnParamHeading] = (5 - count_0) * 15;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3 ||
            sequence_index == 5 || sequence_index == 6 || sequence_index == 7) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(8);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3 && button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, position_x - 4 * facing, position_y + 116.0, facing,
                        -1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -7.5f;
            velocity_y = 12.5f;
            acceleration_y = 0.7f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            velocity_x = -6;
            velocity_y = 17.5f;
            acceleration_y = 0.7f;
        }
        return;
    }
    case AliceSkillNingyouMusou + SkillAirborneStrong: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if ((sequence_index == 2 || sequence_index == 3) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 3;
                break;
            case 1:
            case 2:
                limit_1 = 4;
                break;
            case 3:
            case 4:
                limit_1 = 5;
                break;
            }
            if (sequence_time % 6 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                ++count_0;
                float params[3];
                params[SpawnParamHeading] = -25 * count_0 + 40;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if ((sequence_index == 6 || sequence_index == 7) && sequence_time >= 0) {
            switch (skill_levels[AliceLevelNingyouMusou]) {
            case 0:
                limit_1 = 5;
                break;
            case 1:
            case 2:
                limit_1 = 6;
                break;
            case 3:
            case 4:
                limit_1 = 7;
                break;
            }
            if (sequence_time % 3 == 0 && count_0 < limit_1) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                ++count_0;
                charge_card_gauge(10);
                float params[3];
                params[SpawnParamHeading] = (5 - count_0) * 15;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouMusou, 14 * facing + position_x,
                                               position_y + 111.0, facing, 1, params, 3);
                play_character_sound(5);
                if (count_0 == 1)
                    consume_spirit(200, 120);
            }
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3 ||
            sequence_index == 5 || sequence_index == 6 || sequence_index == 7) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(8);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3 && button_held == 1) {
            select_sequence(4);
            emit_effect(CommonEffectShockwave, position_x - 4 * facing, position_y + 116.0, facing,
                        -1);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -7.5f;
            velocity_y = 12.5f;
            acceleration_y = 0.7f;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 5) {
            velocity_x = -6;
            velocity_y = 17.5f;
            acceleration_y = 0.7f;
        }
        return;
    }
    case AliceSkillNingyouKasou: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if (sequence_index == 1 && sequence_time > 15) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 8 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 33 * facing, position_y + 112.0,
                            facing, -1);
                return;
            }
            if (frame_timer == 0 && frame_index == 10) {
                for (float n = 0; n < skill_levels[AliceLevelNingyouKasou] + 1; n += 1.0) {
                    float params[3];
                    params[SpawnParamVelocityX0] = 2.0 + n * 2.0;
                    params[SpawnParamVelocityY1] = n * 2.0 + 21.0;
                    params[SpawnParamVariant] = 0;
                    spawn_owned_object_via_manager(AliceObjectNingyouKasou,
                                                   124 * facing + position_x, position_y + 100.0,
                                                   facing, 1, params, 3);
                }
                play_character_sound(3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            for (float n = 0; n < skill_levels[AliceLevelNingyouKasou] + 3; n += 1.0) {
                float params[3];
                params[SpawnParamVelocityX0] = 1.0 + n * 2.0;
                params[SpawnParamVelocityY1] = n * 2.0 + 21.0;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouKasou, 124 * facing + position_x,
                                               position_y + 100.0, facing, 1, params, 3);
            }
            play_character_sound(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }
    case AliceSkillNingyouKasou + SkillStrong: {
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (sequence_index == 1 && sequence_time > 15) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 8 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 33 * facing, position_y + 112.0,
                            facing, -1);
                return;
            }
            if (frame_timer == 0 && frame_index == 10) {
                for (float n = 0; n < skill_levels[AliceLevelNingyouKasou] + 1; n += 1.0) {
                    float params[3];
                    params[SpawnParamVelocityX0] = 10.0 + n * 2.0;
                    params[SpawnParamVelocityY1] = n * 2.0 + 21.0;
                    params[SpawnParamVariant] = 0;
                    spawn_owned_object_via_manager(AliceObjectNingyouKasou,
                                                   124 * facing + position_x, position_y + 100.0,
                                                   facing, 1, params, 3);
                }
                play_character_sound(3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 2 && frame_timer == 0 && frame_index == 2) {
            for (float n = 0; n < skill_levels[AliceLevelNingyouKasou] + 3; n += 1.0) {
                float params[3];
                params[SpawnParamVelocityX0] = 2.0 + n * 2.0;
                params[SpawnParamVelocityY1] = n * 2.0 + 21.0;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceObjectNingyouKasou, 124 * facing + position_x,
                                               position_y + 100.0, facing, 1, params, 3);
            }
            play_character_sound(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }
    case AliceSkillOoedoKarakuriDoll: {
        resolve_stage_surface_landing_transition();
        if (input_b == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            float params[3] = {3, 5, 0};
            spawn_owned_object_via_manager(AliceObjectOoedoKarakuriDoll, position_x,
                                           position_y + 100.0, facing, 1, params, 3);
            play_character_sound(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }
    case AliceSkillOoedoKarakuriDoll + SkillStrong: {
        resolve_stage_surface_landing_transition();
        if (input_c == 0)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            float params[3] = {3, 5, 9};
            spawn_owned_object_via_manager(AliceObjectOoedoKarakuriDoll, position_x,
                                           position_y + 100.0, facing, 1, params, 3);
            play_character_sound(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }
    case AliceSkillNingyouOkisou: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time >= 20) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(3);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            float params[4] = {4, 15, 0, 30};
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = -4;
            params[SpawnParamVelocityY1] = 15;
            params[SpawnParamDelay3] = 15;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 8;
            params[SpawnParamVelocityY1] = 14;
            params[SpawnParamDelay3] = 45;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = -8;
            params[SpawnParamVelocityY1] = 14;
            params[SpawnParamDelay3] = 0;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        return;
    }
    case AliceSkillNingyouOkisou + SkillStrong: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time >= 10) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(3);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            float params[4] = {5, 17, 0, 0};
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 10;
            params[SpawnParamVelocityY1] = 17;
            params[SpawnParamDelay3] = 5;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 5;
            params[SpawnParamVelocityY1] = 12;
            params[SpawnParamDelay3] = 10;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 10;
            params[SpawnParamVelocityY1] = 12;
            params[SpawnParamDelay3] = 15;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        return;
    }
    case AliceSkillNingyouOkisou + SkillAirborne: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time >= 20) {
            acceleration_y = 0.5f;
            next_sequence_block();
            return;
        }
        if (sequence_index == 3 || sequence_index == 7) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                select_sequence(8);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(3);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            float params[4] = {4, 15, 0, 30};
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = -4;
            params[SpawnParamVelocityY1] = 15;
            params[SpawnParamDelay3] = 15;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 8;
            params[SpawnParamVelocityY1] = 14;
            params[SpawnParamDelay3] = 45;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = -8;
            params[SpawnParamVelocityY1] = 14;
            params[SpawnParamDelay3] = 0;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        return;
    }
    case AliceSkillNingyouOkisou + SkillAirborneStrong: {
        if (sequence_index == 8)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time >= 20) {
            acceleration_y = 0.5f;
            next_sequence_block();
            return;
        }
        if (sequence_index == 3 || sequence_index == 7) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                select_sequence(8);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(3);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            float params[4] = {5, 17, 0, 0};
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 10;
            params[SpawnParamVelocityY1] = 17;
            params[SpawnParamDelay3] = 5;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 5;
            params[SpawnParamVelocityY1] = 12;
            params[SpawnParamDelay3] = 10;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
            params[SpawnParamVelocityX0] = 10;
            params[SpawnParamVelocityY1] = 12;
            params[SpawnParamDelay3] = 15;
            spawn_owned_object_via_manager(AliceObjectNingyouOkisou, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 4);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4) {
            set_action(FighterFall);
            return;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 8)
            set_action(FighterFall);
        return;
    }
    case AliceSkillNingyouSensou: {
        resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 7 == 0 &&
            count_0 <= 6) {
            float params[3];
            params[SpawnParamHeading] = static_cast<float>(mt19937_next_u32() % 110) - 60.0;
            params[SpawnParamSpeed] = static_cast<float>(mt19937_next_u32() % 170) + 10.0;
            params[SpawnParamVariant] = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                side_1 = 1;
            else
                side_1 = -1;
            const unsigned int doll_facing = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouSensou,
                static_cast<signed char>(doll_facing) * params[SpawnParamHeading] + position_x,
                position_y + params[SpawnParamSpeed], doll_facing, side_1, params, 3);
            ++count_0;
        }
        if (sequence_index == 2 && sequence_time >= 40) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        return;
    }
    case AliceSkillNingyouSensou + SkillStrong: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (sequence_time % 7 == 0 && count_0 <= 7) {
                float params[3];
                params[SpawnParamHeading] = static_cast<float>(mt19937_next_u32() % 110) - 60.0;
                params[SpawnParamSpeed] = static_cast<float>(mt19937_next_u32() % 170) + 10.0;
                params[SpawnParamVariant] = 0;
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                    side_1 = 1;
                else
                    side_1 = -1;
                const unsigned int doll_facing = static_cast<unsigned char>(facing);
                spawn_owned_object_via_manager(
                    AliceObjectNingyouSensou,
                    static_cast<signed char>(doll_facing) * params[SpawnParamHeading] + position_x,
                    position_y + params[SpawnParamSpeed], doll_facing, side_1, params, 3);
                ++count_0;
            }
            if (sequence_index == 1 && sequence_time >= 60) {
                next_sequence_block();
                velocity_x = 0;
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 5;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }
    case AliceSkillNingyouSensou + SkillAirborne: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 7 == 0 &&
            count_0 <= 6) {
            float params[3];
            params[SpawnParamHeading] = static_cast<float>(mt19937_next_u32() % 110) - 60.0;
            params[SpawnParamSpeed] = static_cast<float>(mt19937_next_u32() % 170) + 10.0;
            params[SpawnParamVariant] = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                side_1 = 1;
            else
                side_1 = -1;
            const unsigned int doll_facing = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouSensou,
                static_cast<signed char>(doll_facing) * params[SpawnParamHeading] + position_x,
                position_y + params[SpawnParamSpeed], doll_facing, side_1, params, 3);
            ++count_0;
        }
        if (sequence_index == 2 && sequence_time >= 30) {
            next_sequence_block();
            return;
        }
        if (sequence_index <= 2)
            velocity_y -= 0.1f;
        if (sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterFall);
        return;
    }
    case AliceSkillNingyouSensou + SkillAirborneStrong: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 7 == 0 &&
            count_0 <= 10) {
            float params[3];
            params[SpawnParamHeading] = static_cast<float>(mt19937_next_u32() % 110) - 60.0;
            params[SpawnParamSpeed] = static_cast<float>(mt19937_next_u32() % 170) + 10.0;
            params[SpawnParamVariant] = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                side_1 = 1;
            else
                side_1 = -1;
            const unsigned int doll_facing = static_cast<unsigned char>(facing);
            spawn_owned_object_via_manager(
                AliceObjectNingyouSensou,
                static_cast<signed char>(doll_facing) * params[SpawnParamHeading] + position_x,
                position_y + params[SpawnParamSpeed], doll_facing, side_1, params, 3);
            ++count_0;
        }
        if (sequence_index == 2 && sequence_time >= 50) {
            next_sequence_block();
            return;
        }
        if (sequence_index <= 2)
            velocity_y -= 0.1f;
        if (sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterFall);
        return;
    }
    case COMMAND_PLACED_DOLLS:
        resolve_stage_surface_landing_transition();
        if ((sequence_index == 1 && sequence_time >= 10) ||
            (sequence_index == 2 && sequence_time >= 10)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(3);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
        }
        return;
    case COMMAND_ONE_ORBIT_DOLL:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (sequence_index == 2 && sequence_time > 18)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 6) {
            play_character_sound(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case COMMAND_ALL_ORBIT_DOLLS:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && sequence_time == 1)
            orbit_doll_command_pending = 0;
        if (sequence_index == 1 && sequence_time > 12)
            next_sequence_block();
        if (sequence_index == 2 && sequence_time > 33)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 6) {
            play_character_sound(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SUMMON_ORBIT_DOLL:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 8) {
            play_character_sound(3);
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            ++doll_counters[ORBIT_DOLL_COUNT];
            if (doll_counters[ORBIT_DOLL_COUNT] >= 3)
                doll_counters[ORBIT_DOLL_COUNT] = 3;
            float params[3];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamOrdinal2] = doll_counters[ORBIT_DOLL_COUNT];
            spawn_owned_object_via_manager(AliceObjectSummonOrbitDoll, position_x + 0.0,
                                           position_y + 120.0, facing, -1, params, 3);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        return;
    case FIRE_DOLL_CHAIN: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(13);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            float params[3];
            short const index = doll_counters[PLACED_DOLL_COUNT];
            // The count is four, but the fourth word is never stored.
            if (index > 0)
                params[SpawnParamHeading] =
                    -atan2_degrees(placed_doll_y[index - 1] - position_y - 115.0,
                                   (placed_doll_x[index - 1] - position_x - 13 * facing) * facing);
            else
                params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 30;
            if (skill_levels[AliceLevelSeekerWire] >= 4)
                params[SpawnParamVariant] = 3;
            else
                params[SpawnParamVariant] = 0;
            spawn_owned_object_via_manager(DOLL_CHAIN_PROJECTILE, 13 * facing + position_x,
                                           position_y + 115.0, facing, -1, params, 4);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            spawn_owned_object_via_manager(DOLL_CHAIN_PROJECTILE, 13 * facing + position_x,
                                           position_y + 115.0, facing, -1, params, 4);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        return;
    }
    case FIRE_DOLL_CHAIN_VARIANT: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time >= 18) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            play_character_sound(13);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            float params[3];
            short const index = doll_counters[PLACED_DOLL_COUNT];
            // As in570, the fourth transmitted word is not assigned by this arm.
            if (index > 0)
                params[SpawnParamHeading] =
                    -atan2_degrees(placed_doll_y[index - 1] - position_y - 115.0,
                                   (placed_doll_x[index - 1] - position_x - 13 * facing) * facing);
            else
                params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 30;
            if (skill_levels[AliceLevelSeekerWire] >= 4)
                params[SpawnParamVariant] = 6;
            else
                params[SpawnParamVariant] = 5;
            spawn_owned_object_via_manager(DOLL_CHAIN_PROJECTILE, 13 * facing + position_x,
                                           position_y + 115.0, facing, -1, params, 4);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            spawn_owned_object_via_manager(DOLL_CHAIN_PROJECTILE, 13 * facing + position_x,
                                           position_y + 115.0, facing, -1, params, 4);
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 4)
            set_action(FighterStand);
        return;
    }
    case AliceSpellArtfulSacrifice: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && sequence_time >= 39) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 34 * facing, position_y + 114.0, facing,
                        1);
            use_hand_card(0, 1, 60);
            advance_weather_forecast();
        }
        if (sequence_index == 2 && frame_index == 2 && frame_timer == 0) {
            play_character_sound(20);
            float params[3] = {0, 0, 0};
            spawn_owned_object_via_manager(AliceObjectArtfulSacrifice, 125 * facing + position_x,
                                           position_y + 120.0, facing, 1, params, 3);
        }
        return;
    }
    case AliceSpellLittleLegion: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && sequence_time >= 39) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 2) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 44 * facing, position_y + 100.0, facing,
                        1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        if (frame_timer == 0 && frame_index == 6) {
            play_character_sound(22);
            for (int n = 0; n < 360; n += 60) {
                float params[4];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamAngle3] = n;
                spawn_owned_object_via_manager(AliceObjectLittleLegion, 32 * facing + position_x,
                                               position_y + 104.0, facing, -1, params, 4);
            }
        }
        return;
    }
    case AliceSpellShanghaiDoll: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && sequence_time > 60)
            next_sequence_block();
        if (sequence_index == 2 && sequence_time > 18)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index != 0)
            return;
        if (frame_timer == 0 && frame_index == 3) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 60 * facing, position_y + 147.0, facing,
                        1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        if (frame_timer == 0 && frame_index == 4) {
            float params[3] = {0, 0, 0};
            spawn_owned_object_via_manager(AliceObjectShanghaiDoll, position_x - 50 * facing,
                                           position_y + 184.0, facing, -1, params, 3);
        }
        return;
    }
    case AliceSpellReturnInanimateness: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && sequence_time >= 39) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 34 * facing, position_y + 114.0, facing,
                        1);
            use_hand_card(0, 3, 60);
            advance_weather_forecast();
        }
        if (sequence_index == 2 && frame_index == 2 && frame_timer == 0) {
            play_character_sound(24);
            float params[3] = {0, 0, 0};
            spawn_owned_object_via_manager(AliceObjectReturnInanimateness,
                                           125 * facing + position_x, position_y + 120.0, facing, 1,
                                           params, 3);
        }
        return;
    }
    case AliceSpellDollsWar: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && sequence_time >= 39) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 2) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 44 * facing, position_y + 100.0, facing,
                        1);
            use_hand_card(0, 4, 60);
            advance_weather_forecast();
        }
        if (frame_timer == 0 && frame_index == 6) {
            play_character_sound(26);
            for (int n = 0; n < 720; n += 60) {
                float params[4];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamAngle3] = n;
                spawn_owned_object_via_manager(AliceObjectDollsWar, 32 * facing + position_x,
                                               position_y + 104.0, facing, -1, params, 4);
            }
        }
        return;
    }
    case AliceSpellHouraiDoll: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && sequence_time > 80)
            next_sequence_block();
        if (sequence_index == 2 && sequence_time > 18)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index != 0)
            return;
        if (frame_timer == 0 && frame_index == 3) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 60 * facing, position_y + 147.0, facing,
                        1);
            use_hand_card(0, 4, 60);
            advance_weather_forecast();
        }
        if (frame_timer == 0 && frame_index == 4) {
            for (int n = 0; n < 6; ++n) {
                float params[4];
                params[SpawnParamHeading] = 0;
                params[SpawnParamSpeed] = 0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamOrdinal3] = n;
                spawn_owned_object_via_manager(AliceObjectHouraiDoll, position_x - 50 * facing,
                                               position_y + 184.0, facing, -1, params, 4);
            }
        }
        return;
    }
    case AliceSpellSeekerDolls: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1) {
            if (sequence_time % 2 == 0 && count_0 <= 7) {
                play_character_sound(28);
                float params[4];
                params[SpawnParamHeading] = (count_0 % 4) * 6 - 60.0;
                params[SpawnParamSpeed] = count_0 * 3.0 + 20.0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamOrdinal3] = count_0;
                spawn_owned_object_via_manager(AliceObjectSeekerDolls, position_x,
                                               position_y + 110.0, facing, -1, params, 4);
                ++count_0;
            }
            if (sequence_time >= 20)
                next_sequence_block();
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            play_character_sound(28);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 60 * facing, position_y + 147.0, facing,
                        1);
            use_hand_card(0, 2, 60);
            advance_weather_forecast();
        }
        return;
    }
    case AliceSpellHollandDoll: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (frame_timer == 0 && frame_index == 4) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 63 * facing, position_y + 150.0, facing,
                        1);
            use_hand_card(0, 4, 60);
            advance_weather_forecast();
        }
        if (frame_timer == 0 && frame_index == 9) {
            play_character_sound(5);
            float params[3] = {-30, 30, 0};
            spawn_owned_object_via_manager(AliceObjectHollandDoll, 20 * facing + position_x,
                                           position_y + 110.0, facing, 1, params, 3);
        }
        return;
    }
    case AliceSpellFutureBunraku: {
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (sequence_index == 1 && (sequence_time > 480 || input_d > 0)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 3) {
            pending_time_stop = 40;
            play_shared_sound(th105::SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 60 * facing, position_y + 147.0, facing,
                        1);
            use_hand_card(0, 3, 60);
            advance_weather_forecast();
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            float params[3] = {0, 0, 1};
            spawn_owned_object_via_manager(AliceObjectFutureBunraku, 30 * facing + position_x,
                                           position_y + 130.0, facing, 1, params, 3);
        }
        return;
    }
    case SPELL_COMMAND_PLACED_DOLLS:
        resolve_stage_surface_landing_transition();
        show_spell_background(3, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0) {
            if (frame_timer == 0 && frame_index == 2) {
                pending_time_stop = 40;
                play_shared_sound(th105::SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 13 * facing + position_x, position_y + 110.0,
                            facing, 1);
                use_hand_card(0, 2, 60);
                advance_weather_forecast();
            }
            melee_invulnerable_time = 6;
            bullet_invulnerable_time = 6;
        }
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1)
            play_character_sound(35);
        show_spell_background(3, 2);
        show_spell_background(3, 2);
        if (sequence_index == 2 && sequence_time >= 24)
            next_sequence_block();
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 7) {
            play_shared_sound(th105::SystemSoundSpiritualStrike);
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
        velocity_x -= 1.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_index)
            return;
        if (!frame_timer && frame_index == 8)
            velocity_x = 15.0f;
        if (!frame_timer && frame_index == 9) {
            play_shared_sound(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        return;

    case AliceSuicideSquadPatternA: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 0 && frame_index == 3 && sequence_time % 8 == 0 && count_0 > 0) {
            float params[3];
            params[SpawnParamHeading] =
                -100.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(60)));
            params[SpawnParamSpeed] =
                static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + 15.0;
            params[SpawnParamVariant] = 0;
            spawn_owned_object_via_manager(AliceStoryObjectSuicideSquad, position_x - 20 * facing,
                                           position_y + 105.0, facing, -1, params, 3);
            play_character_sound(31);
            --count_0;
        }
        if (sequence_index == 1 && sequence_time >= 120) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                count_0 = 15;
                break;
            case DifficultyHard:
                count_0 = 13;
                break;
            case DifficultyNormal:
                count_0 = 11;
                break;
            case DifficultyEasy:
                count_0 = 9;
                break;
            }
        }
        return;
    }
    case AliceSuicideSquadPatternB: {
        if (sequence_index == 0 || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time % 8 == 0 && count_0 > 0) {
            float params[3];
            params[SpawnParamHeading] =
                -80.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(60)));
            params[SpawnParamSpeed] =
                static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + 15.0;
            params[SpawnParamVariant] = 0;
            spawn_owned_object_via_manager(AliceStoryObjectSuicideSquad, position_x - 45 * facing,
                                           position_y + 108.0, facing, -1, params, 3);
            play_character_sound(31);
            --count_0;
        }
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (count_0 > 0) {
                if (velocity_y < -1.0f)
                    velocity_y = -1;
                velocity_x += 0.2f;
                if (velocity_x > -1.0f)
                    velocity_x = -1;
            }
            if (CROSSED_SURFACE()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(3);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = -7.5f;
            velocity_y = 16.5f;
            acceleration_y = 0.5f;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                count_0 = 15;
                break;
            case DifficultyHard:
                count_0 = 13;
                break;
            case DifficultyNormal:
                count_0 = 11;
                break;
            case DifficultyEasy:
                count_0 = 9;
                break;
            }
        }
        return;
    }
    case AliceSoldierOfCrossPatternA:
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time >= 120) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time != 0 || frame_timer != 0 || frame_index != 0 || sequence_index != 1)
            return;
        roll_0 = static_cast<unsigned>(selector_random_roll(30));
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            for (float n = 0; n < 12; n += 1.0) {
                float params[4];
                params[SpawnParamHeading] = n * 30.0 + roll_0;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 105.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        case DifficultyHard:
            for (float n = 0; n < 9; n += 1.0) {
                float params[4];
                params[SpawnParamHeading] = n * 40.0 + roll_0;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 105.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        case DifficultyNormal:
            for (float n = 0; n < 6; n += 1.0) {
                float params[4];
                params[SpawnParamHeading] = n * 60.0 + roll_0;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 105.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        case DifficultyEasy:
            for (float n = 0; n < 4; n += 1.0) {
                float params[4];
                params[SpawnParamHeading] = n * 90.0 + roll_0;
                params[SpawnParamSpeed] = 15;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 105.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        default:
            return;
        }
    case AliceSoldierOfCrossPatternB:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (frame_timer != 0 || frame_index != 8)
            return;
        angle_0 = -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                 facing * (attack_state.opponent->position_x - position_x));
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            for (float n = 0; n < 4; n += 1.0) {
                double offset = n * 10.0;
                float params[4];
                params[SpawnParamHeading] = offset + (angle_0 - 15.0);
                params[SpawnParamSpeed] = n * 3.0 + 15.0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 1;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 110.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        case DifficultyHard:
            for (float n = 0; n < 3; n += 1.0) {
                double offset = n * 10.0;
                float params[4];
                params[SpawnParamHeading] = offset + (angle_0 - 10.0);
                params[SpawnParamSpeed] = n * 3.0 + 15.0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 1;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 110.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        case DifficultyNormal:
            for (float n = 0; n < 2; n += 1.0) {
                float params[4];
                params[SpawnParamHeading] = 10.0 * n + angle_0;
                params[SpawnParamSpeed] = n * 3.0 + 15.0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 1;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 110.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        case DifficultyEasy:
            for (float n = 0; n < 1; n += 1.0) {
                float params[4];
                params[SpawnParamHeading] = angle_0;
                params[SpawnParamSpeed] = n * 3.0 + 15.0;
                params[SpawnParamVariant] = 0;
                params[SpawnParamSelector3] = 1;
                spawn_owned_object_via_manager(AliceStoryObjectSoldierOfCross, position_x,
                                               position_y + 110.0, facing, -1, params, 4);
                play_character_sound(32);
            }
            return;
        default:
            return;
        }
    case AliceSoullessFolkDancePattern: {
        if (sequence_index == 0 || sequence_index == 7)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 4 && sequence_time >= 210) {
            next_sequence_block();
            acceleration_y = 0.2f;
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                select_sequence(7);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 5 || sequence_index == 6) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                select_sequence(7);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_time == 0 && frame_timer == 0 && frame_index == 0 && sequence_index == 1) {
            velocity_x = 5;
            velocity_y =
                static_cast<float>(static_cast<unsigned>(selector_random_roll(35))) * 0.1f + 11.5;
            acceleration_y = 0.3f;
        }
        if (sequence_time != 0 || frame_timer != 0 || frame_index != 0 || sequence_index != 4)
            return;
        zero_velocity_acceleration();
        float const heading = static_cast<unsigned>(selector_random_roll(360));
        play_character_sound(33);
        switch (g_battle_difficulty) {
        case DifficultyLunatic:
            for (float n = 0; n < 6; n += 1.0) {
                float params[3];
                params[SpawnParamHeading] = n * 60.0 + heading;
                params[SpawnParamSpeed] = 20;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoullessFolkDance, position_x,
                                               position_y + 110.0, 2 * (control_phase == 4) - 1, -1,
                                               params, 3);
            }
            return;
        case DifficultyHard:
            for (float n = 0; n < 5; n += 1.0) {
                float params[3];
                params[SpawnParamHeading] = n * 72.0 + heading;
                params[SpawnParamSpeed] = 20;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoullessFolkDance, position_x,
                                               position_y + 110.0, 2 * (control_phase == 4) - 1, -1,
                                               params, 3);
            }
            return;
        case DifficultyNormal:
            for (float n = 0; n < 4; n += 1.0) {
                float params[3];
                params[SpawnParamHeading] = n * 90.0 + heading;
                params[SpawnParamSpeed] = 20;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoullessFolkDance, position_x,
                                               position_y + 110.0, 2 * (control_phase == 4) - 1, -1,
                                               params, 3);
            }
            return;
        case DifficultyEasy:
            for (float n = 0; n < 3; n += 1.0) {
                float params[3];
                params[SpawnParamHeading] = n * 120.0 + heading;
                params[SpawnParamSpeed] = 20;
                params[SpawnParamVariant] = 0;
                spawn_owned_object_via_manager(AliceStoryObjectSoullessFolkDance, position_x,
                                               position_y + 110.0, 2 * (control_phase == 4) - 1, -1,
                                               params, 3);
            }
            return;
        default:
            return;
        }
    }
    case FighterStorySpellDeclare:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (sequence_index != 0 || frame_timer != 0 || frame_index != 6)
            return;
        story_spell_result_eligible = 1;
        set_story_card_banner(-1);
        show_spell_background(3, -1);
        restore_health_to_max();
        control_step = 0;
        control_phase = 1;
        cpu_input_plan = CPU_PLAN_UNSELECTED;
        control_delay = 0;
        cpu_combo_roll = 0;
        play_shared_sound(th105::SystemSoundSpellDeclare);
        return;
    case FighterStoryEntranceLeap:
        if (sequence_index == 0) {
            velocity_y -= 0.3f;
            if (CROSSED_SURFACE()) {
                play_shared_sound(th105::SystemSoundLand);
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                play_shared_sound(th105::SystemSoundLand);
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0;
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0;
                position_x = 480;
            }
            if (position_x > 480.0)
                position_x = 480;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (CROSSED_SURFACE()) {
                play_shared_sound(th105::SystemSoundLand);
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0;
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0;
                position_x = 800;
            }
            if (position_x < 800.0)
                position_x = 800;
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;
    default:
        update_common_action_state();
        return;
    }
    advance_animation();
}

namespace th105 {
#undef CROSSED_SURFACE
} // namespace th105
