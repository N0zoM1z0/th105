#include "audio/SystemSounds.hpp"
#include "battle/BattleState.hpp"
#include "battle/WeatherIds.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/effects/EffectIds.hpp"
#include "battle/spell/Spell.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/ObjectScriptMacros.hpp"
#include "characters/tomori/Tomori.hpp"
#include "engine/BattleMath.hpp"

using namespace th105;

#define FALL_LAND()                                         \
    do {                                                    \
        velocity_y -= acceleration_y;                       \
        if (has_crossed_stage_surface_while_descending()) { \
            set_action(FighterLand);                        \
            position_y = stage_surface_height_at_x(this);   \
            zero_velocity_acceleration();                   \
            return;                                         \
        }                                                   \
    } while (0)

// Standing, moving and getting up. The timings are Sakuya's, whose frames the
// common actions use.
__forceinline void Tomori::idle_motion()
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

void Tomori::update_movement()
{
    switch (current_action) {
    case FighterStand: {
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0)
            carry_dash_momentum = 0;
        idle_motion();
        break;
    }
    case FighterCrouchDown: {
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_animation() && !frame_index)
            set_action(FighterCrouch);
        return;
    }
    case FighterCrouch: {
        resolve_stage_surface_landing_transition();
        idle_motion();
        break;
    }
    case FighterStandUp: {
        resolve_stage_surface_landing_transition();
        idle_motion();
        if (advance_animation() && !frame_index)
            set_action(FighterStand);
        return;
    }
    case FighterWalkForward: {
        resolve_stage_surface_landing_transition();
        velocity_x = 6.0;
        break;
    }
    case FighterWalkBackward: {
        resolve_stage_surface_landing_transition();
        velocity_x = -6.0;
        break;
    }
    case FighterNeutralJump: {
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            FALL_LAND();
        }
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 0.0;
        velocity_y = 15.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        return;
    }
    case FighterForwardJump: {
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            FALL_LAND();
        }
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 5.0;
        velocity_y = 15.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        return;
    }
    case FighterBackwardJump: {
        if (!sequence_index) {
            resolve_stage_surface_landing_transition();
            if (!sequence_index && !carry_dash_momentum)
                zero_velocity_acceleration();
        }
        if (sequence_index > 0) {
            FALL_LAND();
        }
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = -5.0;
        velocity_y = 15.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        return;
    }
    case FighterFall: {
        if (acceleration_y == 0.0)
            acceleration_y = 0.6f;
        FALL_LAND();
        break;
    }
    case FighterLand: {
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_animation()) {
            if (input_vertical == 0)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;
    }
    case FighterGetUpForward: {
        if ((!sequence_index && frame_index <= 3) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(2);
                return;
            }
        }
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
        if (sequence_index == 2 && frame_index == 1 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0 && frame_index == 4 && frame_timer == 0) {
            velocity_y = 8.0;
            velocity_x = 12.5;
            acceleration_y = 0.7f;
        }
        return;
    }
    case FighterGetUpBack: {
        if ((!sequence_index && frame_index <= 3) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                select_sequence(2);
                return;
            }
        }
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
        if (sequence_index == 2 && frame_index == 3 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0 && frame_index == 4 && frame_timer == 0) {
            velocity_y = 8.0;
            velocity_x = -12.5;
            acceleration_y = 0.7f;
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
        if (sequence_index == 0 && frame_index == 9 && frame_timer == 0) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        return;
    }
    case FighterGroundDashForward: {
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 11.0) {
            velocity_x -= 0.75;
            if (velocity_x < 11.0)
                velocity_x = 11.0;
        }
        advance_animation();
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                EMIT_DASH_LINE(facing);
            }
            if (input_vertical < 0) {
                if (input_horizontal * facing > 0)
                    set_action(FighterDashHighJumpForward);
                else
                    set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 5) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 15.0;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 80.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    }
    case FighterGroundDashBack: {
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x += 2.0;
            if (velocity_x > 0.0)
                velocity_x = 0.0;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2)
            velocity_x = 0.0;
        if (!is_y_at_or_below_stage_surface(this)) {
            velocity_x += 10.0;
            if (velocity_x > -10.0)
                velocity_x = -10.0;
            if (!(sequence_time % 5)) {
                EMIT_DASH_LINE(-facing);
            }
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                velocity_y = 0.0;
                acceleration_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0;
            return;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2)
            velocity_x = -50.0;
        if (AT_SEQUENCE_START(1)) {
            velocity_y = 4.0;
            acceleration_y = 0.6f;
            velocity_x = -30.0;
            emit_effect(CommonEffectDashRing, position_x, position_y + 80.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    }
    case FighterAirDashForward: {
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5)) {
            EMIT_DASH_LINE(facing);
        }
        advance_animation();
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            work_short_0 = 0;
            velocity_x = 11.0;
            velocity_y = 5.0;
            acceleration_y = 0.6f;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 110.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        if (AT_SEQUENCE_START(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }
    case FighterAirDashBack: {
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && !(sequence_time % 5)) {
            EMIT_DASH_LINE(-facing);
        }
        advance_animation();
        if (!sequence_time) {
            if (AT_SEQUENCE_START(1)) {
                velocity_x = -11.0;
                velocity_y = 5.0;
                acceleration_y = 0.6f;
                emit_effect(CommonEffectDashRing, position_x, position_y + 120.0, -facing, 1);
                emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0, -facing, 1);
                play_shared_sound(SystemSoundDash);
            }
            if (AT_SEQUENCE_START(2))
                face_opponent_and_flip_horizontal_velocity();
        }
        return;
    }
    case FighterGroundDashForwardBrake: {
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0) {
            velocity_x = 0.0;
            carry_dash_momentum = 0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    }
    case FighterHighJumpNeutral: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 0.0;
        velocity_y = 20.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterHighJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 10.0;
        velocity_y = 15.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterDashHighJump: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 2.5;
        velocity_y = 20.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterDashHighJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 10.0;
        velocity_y = 15.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterFlight: {
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(1))
            play_shared_sound(SystemSoundDash);
        if (AT_SEQUENCE_START(6)) {
            set_action(FighterFall);
            return;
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
                    angle_1 += 1.0;
                else
                    angle_1 = angle_1 + 0.5;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 -= 1.0;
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
        if (has_crossed_stage_surface_while_descending()) {
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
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
    case FighterFlightLanding: {
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        if (velocity_x < 0.0) {
            velocity_x += 0.75;
            if (velocity_x > 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        return;
    }
    case FighterBorderEscapeJump: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 0.0;
            velocity_y = 20.0;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }
    case FighterBorderEscapeJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 10.0;
        velocity_y = 15.0;
        acceleration_y = 0.7f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }
    case FighterHighJumpBack:
    case FighterBorderEscapeJumpBack: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (is_y_at_or_below_stage_surface(this) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_animation();
        if (AT_SEQUENCE_START(1)) {
            velocity_x = -10.0;
            velocity_y = 15.0;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    }
    case FighterGroundBorderEscapeForward: {
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                EMIT_DASH_LINE(facing);
            }
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 13) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (sequence_index == 0 && frame_index == 3 && frame_timer == 0) {
            velocity_x = 7.5;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 80.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    }
    case FighterGroundBorderEscapeBack: {
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x += 2.0;
            if (velocity_x > 0.0)
                velocity_x = 0.0;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2)
            velocity_x = 0.0;
        if (!is_y_at_or_below_stage_surface(this)) {
            velocity_x += 10.0;
            if (velocity_x > -10.0)
                velocity_x = -10.0;
            if (!(sequence_time % 5)) {
                EMIT_DASH_LINE(-facing);
            }
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (has_crossed_stage_surface_while_descending()) {
                velocity_y = 0.0;
                acceleration_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0;
            return;
        }
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2)
            velocity_x = -50.0;
        if (AT_SEQUENCE_START(1)) {
            velocity_y = 4.0;
            acceleration_y = 0.6f;
            velocity_x = -30.0;
            emit_effect(CommonEffectDashRing, position_x, position_y + 80.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, -facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        return;
    }
    case FighterAirBorderEscapeBack: {
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && !(sequence_time % 5)) {
            EMIT_DASH_LINE(-facing);
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_time) {
            if (AT_SEQUENCE_START(1)) {
                velocity_x = -11.0;
                velocity_y = 5.0;
                acceleration_y = 0.6f;
                emit_effect(CommonEffectDashRing, position_x, position_y + 120.0, -facing, 1);
                emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0, -facing, 1);
                play_shared_sound(SystemSoundDash);
            }
            if (AT_SEQUENCE_START(2))
                face_opponent_and_flip_horizontal_velocity();
        }
        return;
    }
    case FighterAirBorderEscapeForward: {
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5)) {
            EMIT_DASH_LINE(facing);
        }
        if (advance_animation())
            set_action(FighterFall);
        if (sequence_index == 0 && frame_timer == 0 && frame_index == 2) {
            work_short_0 = 0;
            velocity_x = 11.0;
            velocity_y = 5.0;
            acceleration_y = 0.6f;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 110.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            play_shared_sound(SystemSoundDash);
        }
        if (AT_SEQUENCE_START(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD: {
        resolve_stage_surface_landing_transition();
        ADVANCE_TO(FighterStand);
        if (!(sequence_index == 0 && frame_timer == 0 && frame_index == 8))
            return;
        play_shared_sound(SystemSoundSpiritualStrike);
        emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
        emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
        emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, facing, 1);
        emit_effect(CommonEffectSpiritualStrikeAura, position_x, position_y + 100.0, facing, -1);
        emit_effect(CommonEffectSpiritualStrikeBanner, position_x, position_y, facing, -1);
        return;
    }
    case FIGHTER_USE_GUARD_REVERSAL_CARD: {
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0)
            velocity_x = 0.0;
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 3) {
            play_shared_sound(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        return;
    }
    default:
        update_common_action_state();
        return;
    }
    advance_animation();
}
