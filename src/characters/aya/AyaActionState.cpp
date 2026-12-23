#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include "Aya.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/aya/AyaActions.hpp"
#include "battle/BattleState.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

#define JITTER_ANGLE(packet, opposite)                                       \
    do {                                                                     \
        if (opposite)                                                        \
            (packet)[0] = RANDOM_FLOAT(40) * 0.1f + (angle_1 + 180.0) - 2.0; \
        else                                                                 \
            (packet)[0] = RANDOM_FLOAT(40) * 0.1f + angle_1 - 2.0;           \
    } while (0)
#define WIDE_ANGLE(packet, opposite)                                   \
    do {                                                               \
        if (opposite)                                                  \
            (packet)[0] = RANDOM_FLOAT(30) + (angle_1 + 180.0) - 15.0; \
        else                                                           \
            (packet)[0] = RANDOM_FLOAT(30) + angle_1 - 15.0;           \
    } while (0)
#define ORBIT_SPAWN(packet, radius, range, offset)                                               \
    do {                                                                                         \
        spawn_owned_object_via_manager(                                                          \
            903,                                                                                 \
            (RANDOM_FLOAT(range) +                                                               \
             (lookup_orientation_cosine_quantized_abs(180.0 - (packet)[0]) * (radius) * facing + \
              position_x)) -                                                                     \
                (offset),                                                                        \
            (RANDOM_FLOAT(range) +                                                               \
             (lookup_orientation_sine_quantized_abs(180.0 - (packet)[0]) * (radius) +            \
              (position_y + 100.0))) -                                                           \
                (offset),                                                                        \
            facing, 1, packet, 3);                                                               \
    } while (0)
#define AT_SEQUENCE_FRAME(n, f) (sequence_index == (n) && frame_timer == 0 && frame_index == (f))
#define ADVANCE_TO(n)                     \
    do {                                  \
        if (advance_frame_and_dispatch()) \
            set_action(n);                \
    } while (0)
#define CHOOSE_FOLLOWUP(up)                  \
    do {                                     \
        if (facing * input_horizontal > 0) { \
            if (input_vertical < 0)          \
                state_0 = 1;                 \
            if (input_vertical > 0)          \
                state_0 = (up) ? -1 : 0;     \
            if (!input_vertical)             \
                state_0 = 0;                 \
        }                                    \
        if (!input_horizontal) {             \
            if (input_vertical < 0)          \
                state_0 = 2;                 \
            if (input_vertical > 0)          \
                state_0 = (up) ? -2 : 0;     \
            if (!input_vertical)             \
                state_0 = 0;                 \
        }                                    \
        if (facing * input_horizontal < 0) { \
            facing = -facing;                \
            if (input_vertical < 0)          \
                state_0 = 1;                 \
            if (input_vertical > 0)          \
                state_0 = (up) ? -1 : 0;     \
            if (!input_vertical)             \
                state_0 = 0;                 \
        }                                    \
    } while (0)
#define AIM_SHORT()                                                                     \
    do {                                                                                \
        const Character *const target = attack_state.opponent;                          \
        float dx = (target->position_x - position_x) * facing;                          \
        tilt_2 = -static_cast<int>(atan2_degrees(target->position_y - position_y, dx)); \
    } while (0)
#define SMOKE(dir)                                                                       \
    do {                                                                                 \
        emit_effect(CommonEffectDashLineAlternate,                                       \
                    (position_x + 50.0) - static_cast<float>(mt19937_next_u32() % 100u), \
                    (mt19937_next_u32() % 200u) + position_y, (dir), 1);                 \
    } while (0)

} // namespace th105

void Aya::update_action()
{
    default_center_x = 0;
    default_center_y = 101;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 94.0, facing, 1, 0, 0);
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 60.0, facing, 1, 0, 0);
        if (current_action == FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                           position_y + 100.0, facing, 1, 0, 0);
    }
    if (attack_state.hit_stop || attack_state.opponent->time_stop)
        return;

    switch (current_action) {
    case FighterStand: {
        resolve_stage_surface_landing_transition();
        if (velocity_x == 0.0)
            carry_dash_momentum = 0;
        if (!carry_dash_momentum) {
            zero_velocity_acceleration();
            break;
        }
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
                break;
            }
        }
        break;
    }

    case FighterCrouchDown: {
        resolve_stage_surface_landing_transition();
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
        if (advance_frame_and_dispatch() && !frame_index)
            set_action(FighterCrouch);
        return;
    }

    case FighterCrouch: {
        resolve_stage_surface_landing_transition();
        if (!carry_dash_momentum) {
            zero_velocity_acceleration();
            break;
        }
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
                break;
            }
        }
        break;
    }

    case FighterStandUp: {
        resolve_stage_surface_landing_transition();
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
        if (advance_frame_and_dispatch() && !frame_index)
            set_action(FighterStand);
        return;
    }

    case FighterWalkForward: {
        resolve_stage_surface_landing_transition();
        velocity_x = 5.5f;
        break;
    }

    case FighterWalkBackward: {
        resolve_stage_surface_landing_transition();
        velocity_x = -5.5f;
        break;
    }

    case FighterNeutralJump: {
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
        advance_frame_and_dispatch();
        if (!(!frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 0.0;
        velocity_y = 18.0;
        acceleration_y = 0.75f;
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
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (!(!frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 8.0;
        velocity_y = 18.0;
        acceleration_y = 0.75f;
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
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        advance_frame_and_dispatch();
        if (!(!frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = -8.0;
        velocity_y = 18.0;
        acceleration_y = 0.75f;
        carry_dash_momentum = 0;
        return;
    }

    case FighterFall: {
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
    }

    case FighterLand: {
        resolve_stage_surface_landing_transition();
        zero_velocity_acceleration();
        if (advance_frame_and_dispatch()) {
            if (!input_vertical)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;
    }

    case FighterGetUpForward: {
        if ((!sequence_index && frame_index <= 4) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!frame_timer && frame_index == 5)
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            position_y = stage_surface_height_at_x(this);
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
        if (sequence_index == 2 && frame_index == 2 && !frame_timer) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0 && frame_index == 5 && !frame_timer) {
            velocity_y = 4.8f;
            velocity_x = 15.0;
            acceleration_y = 0.4f;
        }
        return;
    }

    case FighterGetUpBack: {
        if ((!sequence_index && frame_index <= 4) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!frame_timer && frame_index == 5)
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            position_y = stage_surface_height_at_x(this);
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
        if (sequence_index == 2 && frame_index == 2 && !frame_timer) {
            if (position_x > attack_state.opponent->position_x)
                facing = -1;
            if (position_x < attack_state.opponent->position_x)
                facing = 1;
        }
        if (sequence_index == 0 && frame_index == 5 && !frame_timer) {
            velocity_y = 4.8f;
            velocity_x = -15.0;
            acceleration_y = 0.4f;
        }
        return;
    }

    case FighterGetUp: {
        resolve_stage_surface_landing_transition();
        if (!frame_timer && frame_index == 5)
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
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
        if (sequence_index == 0 && frame_index == 17 && !frame_timer) {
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
        if (velocity_x > 10.0) {
            velocity_x -= 0.5;
            if (velocity_x < 10.0)
                velocity_x = 10.0;
        }
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                SMOKE(facing);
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
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 18.5;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 80.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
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
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            !(sequence_time % 5)) {
            SMOKE(-facing);
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0;
            return;
        }
        if (AT_SEQUENCE_START(1) && !flag_0) {
            flag_0 = 1;
            velocity_x = -17.0;
            velocity_y = 3.5;
            acceleration_y = 0.75f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 80.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, -facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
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
        if (sequence_index == 1 && !(sequence_time % 5)) {
            SMOKE(facing);
        }
        advance_frame_and_dispatch();
        if (!sequence_index && frame_index == 2 && !frame_timer) {
            work_short_0 = 0;
            velocity_x = 12.0;
            velocity_y = 4.0;
            acceleration_y = 0.45f;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 110.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        if (AT_SEQUENCE_START(2))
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
        if (sequence_index == 1 && !(sequence_time % 5)) {
            SMOKE(-facing);
        }
        advance_frame_and_dispatch();
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            velocity_x = -12.0;
            velocity_y = 4.0;
            acceleration_y = 0.45f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 120.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0, -facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        if (AT_SEQUENCE_START(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterGroundDashForwardBrake: {
        resolve_stage_surface_landing_transition();
        velocity_x -= 1.5;
        if (velocity_x < 0.0) {
            velocity_x = 0.0;
            carry_dash_momentum = 0;
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterHighJumpNeutral: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 0.0;
        velocity_y = 22.5;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterHighJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 10.0;
        velocity_y = 18.0;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterHighJumpBack: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = -10.0;
        velocity_y = 18.0;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterDashHighJump: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 3.0;
        velocity_y = 18.0;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterDashHighJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 12.0;
        velocity_y = 18.0;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(6)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(1))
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
            turn_2 = heading_1 - static_cast<int>(angle_1);
            if (turn_2 > 180)
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            if (turn_2 > 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 += 2.0;
                else
                    angle_1 += 1.0;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 -= 2.0;
                else
                    angle_1 -= 1.0;
            }
            velocity_x = lookup_orientation_cosine_quantized_abs(angle_1) * speed_0;
            velocity_y = lookup_orientation_sine_quantized_abs(angle_1) * speed_0;
            if (position_y > 680.0 && velocity_y > 0.0)
                velocity_y = 0.0;
            speed_0 += 0.3f;
            if (speed_0 > 12.0)
                speed_0 = 12.0;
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
                        } else if (position_x < attack_state.opponent->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else
                            select_sequence(5);
                    }
                    if (sequence_index == 3 || sequence_index == 4) {
                        if (facing == 1) {
                            if (position_x > attack_state.opponent->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(5);
                            } else
                                select_sequence(6);
                        } else if (position_x < attack_state.opponent->position_x) {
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
            velocity_y = 0.0;
            acceleration_y = 0.0;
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
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 0.0;
        velocity_y = 22.5;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterBorderEscapeJumpForward: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = 10.0;
        velocity_y = 18.0;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterBorderEscapeJumpBack: {
        if (!sequence_index)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0)
            graze_time = 2;
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (velocity_y < -20.0)
                velocity_y = -20.0;
        }
        if (sequence_index == 1 && velocity_y < 4.0)
            select_sequence(2);
        advance_frame_and_dispatch();
        if (!AT_SEQUENCE_START(1))
            return;
        velocity_x = -10.0;
        velocity_y = 18.0;
        acceleration_y = 0.85f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        return;
    }

    case FighterGroundBorderEscapeForward: {
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                SMOKE(facing);
            }
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 15) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (AT_SEQUENCE_START(1)) {
            velocity_x = 7.0;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 80.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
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
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            !(sequence_time % 5)) {
            SMOKE(-facing);
        }
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0;
            return;
        }
        if (AT_SEQUENCE_START(1) && !flag_0) {
            flag_0 = 1;
            velocity_x = -17.0;
            velocity_y = 4.0;
            acceleration_y = 0.75f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 80.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 80.0, -facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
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
        if (sequence_index == 2 && !(sequence_time % 5)) {
            SMOKE(-facing);
        }
        ADVANCE_TO(FighterFall);
        if (AT_SEQUENCE_START(1)) {
            velocity_x = -12.0;
            velocity_y = 4.0;
            acceleration_y = 0.45f;
            emit_effect(CommonEffectDashRing, position_x, position_y + 120.0, -facing, 1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 120.0, -facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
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
        if (sequence_index == 1 && !(sequence_time % 5)) {
            SMOKE(facing);
        }
        ADVANCE_TO(FighterFall);
        if (AT_SEQUENCE_START(1)) {
            work_short_0 = 0;
            velocity_x = 12.0;
            velocity_y = 4.0;
            acceleration_y = 0.45f;
            emit_effect(CommonEffectDashRing, 80 * facing + position_x, position_y + 110.0, facing,
                        1);
            emit_effect(CommonEffectDashBurst, position_x, position_y + 110.0, facing, 1);
            dispatch_indexed_event_member(SystemSoundDash);
        }
        if (AT_SEQUENCE_START(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    }

    case FighterAttackA: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0) {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterAttackFarA: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0) {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 3) {
            velocity_x = 10.0;
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        if (frame_index > 3) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        return;
    }

    case FighterAttack6A: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index < 4 && !input_a)
            button_held = 0;
        if (!sequence_index) {
            if (velocity_x > 0.0)
                velocity_x -= 1.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
            if (!frame_timer) {
                if (frame_index == 4)
                    velocity_x = 15.5;
                if (!frame_timer && frame_index == 6)
                    dispatch_indexed_event_member(SystemSoundSwingLight);
            }
        }
        if (sequence_index == 1) {
            if (velocity_x > 0.0)
                velocity_x -= 1.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
            if (!frame_timer) {
                if (frame_index == 1)
                    velocity_x = 25.0;
                if (!frame_timer && frame_index == 3)
                    dispatch_indexed_event_member(SystemSoundSwingLight);
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1))
            set_action(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 4) && button_held == 1) {
            emit_effect(CommonEffectShockwave, 7 * facing + position_x, position_y + 180.0, facing,
                        1);
            next_sequence_block();
        }
        return;
    }

    case FighterAttack2A: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum > 0) {
            velocity_x -= 0.6f;
            if (velocity_x < 0.0) {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        ADVANCE_TO(FighterCrouch);
        if (!frame_timer && frame_index == 2)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    }

    case FighterAttack3A: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index < 4 && !input_a)
            button_held = 0;
        if (advance_frame_and_dispatch() || AT_SEQUENCE_START(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                if (button_held == 1) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, 64 * facing + position_x, position_y + 108.0,
                                facing, 1);
                    return;
                }
                velocity_x = 10.0;
                dispatch_indexed_event_member(SystemSoundSwingMedium);
            }
            if (!frame_timer && frame_index == 5)
                velocity_x = 5.0;
            if (frame_index >= 5) {
                velocity_x -= 0.75;
                if (velocity_x < 0.0)
                    velocity_x = 0.0;
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer) {
                if (frame_index == 1) {
                    velocity_x = 20.0;
                    dispatch_indexed_event_member(SystemSoundSwingMedium);
                }
                if (!frame_timer && frame_index == 3)
                    velocity_x = 10.0;
            }
            if (frame_index >= 3) {
                velocity_x -= 0.75;
                if (velocity_x < 0.0)
                    velocity_x = 0.0;
            }
        }
        return;
    }

    case FighterDashAttackA: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        velocity_x -= 0.75;
        if (velocity_x < 0.0)
            velocity_x = 0.0;
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 3)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    }

    case FighterAirAttackA: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterFall);
        if (!frame_timer && frame_index == 2)
            dispatch_indexed_event_member(SystemSoundSwingLight);
        return;
    }

    case FighterAirAttack6A: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterFall);
        if (frame_index > 2 && frame_index < 8) {
            set_velocity_polar(-20.0f, speed_0);
            speed_0 -= 1.5;
            if (speed_0 < 6.0)
                unread_float_4 = 6.0;
        }
        if (!frame_timer) {
            if (frame_index == 3)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.6f;
        }
        return;
    }

    case FighterAirAttack2A: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(14);
            velocity_x = 6.0;
            velocity_y = -18.0;
        }
        return;
    }

    case FighterAirAttack8A: {
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1))
            set_action(FighterFall);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
                velocity_y = 7.5;
                acceleration_y = 0.75f;
            }
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.5f;
        }
        return;
    }

    case FighterAirDiveAttack: {
        if (attack_state.collision_result && ++count_0 > 5) {
            attack_state.collision_result = 0;
            count_0 = 0;
        }
        if (sequence_index == 1) {
            if (!sequence_time)
                velocity_x = 15.0;
            if (!(sequence_time % 8))
                dispatch_indexed_event_member(SystemSoundSwingLight);
            if (attack_state.collision_result && ++count_0 > 5) {
                attack_state.collision_result = 0;
                count_0 = 0;
            }
            if (sequence_time > 30) {
                next_sequence_block();
                velocity_y = 6.0;
                velocity_x *= 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (velocity_y + position_y <= stage_surface_height_at_x(this) && velocity_y < 0.0) {
                velocity_y = 0.0;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        ADVANCE_TO(FighterFall);
        return;
    }

    case FighterAttackAA: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0) {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 2) {
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    }

    case FighterAttackAAA: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0) {
                velocity_x = 0.0;
                carry_dash_momentum = 0;
            }
        }
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 3) {
            velocity_x = 10.0;
            dispatch_indexed_event_member(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        if (frame_index > 3) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        return;
    }

    case FighterAttackAAAA: {
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!sequence_index) {
            if (velocity_x > 0.0)
                velocity_x -= 1.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
            if (!frame_timer) {
                if (frame_index == 4)
                    velocity_x = 15.5;
                if (!frame_timer && frame_index == 6)
                    dispatch_indexed_event_member(SystemSoundSwingLight);
            }
        }
        ADVANCE_TO(FighterStand);
        return;
    }

    case FighterShotB: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x + 0.0, position_y + 216.0, facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 4) {
                charge_card_gauge(10);
                AIM_SHORT();
                if (tilt_2 < -10)
                    tilt_2 = -10;
                if (tilt_2 > 10)
                    tilt_2 = 10;
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                float packet[3] = {tilt_2, 20.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                               position_y + 126.0, facing, 1, packet, 3);
                dispatch_character_wave_handle(0);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 2)) {
            charge_card_gauge(30);
            AIM_SHORT();
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {tilt_2, 20.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 + 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 - 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            dispatch_character_wave_handle(0);
        }
        return;
    }

    case FighterShot6B: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x + 0.0, position_y + 216.0, facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 4) {
                AIM_SHORT();
                if (tilt_2 < -60)
                    tilt_2 = -60;
                if (tilt_2 > -30)
                    tilt_2 = -30;
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {tilt_2, 20.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                               position_y + 126.0, facing, 1, packet, 3);
                dispatch_character_wave_handle(0);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 2)) {
            AIM_SHORT();
            if (tilt_2 > -30)
                tilt_2 = -30;
            if (tilt_2 < -60)
                tilt_2 = -60;
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
            float packet[3] = {tilt_2, 20.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 + 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 - 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 83 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            dispatch_character_wave_handle(0);
        }
        return;
    }

    case FighterShot2B: {
        resolve_stage_surface_landing_transition();
        ADVANCE_TO(FighterCrouch);
        if (!frame_timer && frame_index == 4) {
            dispatch_character_wave_handle(1);
            charge_card_gauge(30);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 45);
            float packet[3] = {0.0f, 20.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShot2B, 100 * facing + position_x,
                                           position_y + 70.0, facing, 1, packet, 3);
        }
        return;
    }

    case FighterAirShotB: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        if ((!sequence_index && frame_index > 6) || (sequence_index == 1 && frame_index > 4))
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1) || AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 14 * facing, position_y + 226.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 4) {
                AIM_SHORT();
                if (tilt_2 < -10)
                    tilt_2 = -10;
                if (tilt_2 > 10)
                    tilt_2 = 10;
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {tilt_2, 20.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                               position_y + 126.0, facing, 1, packet, 3);
                dispatch_character_wave_handle(0);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 2)) {
            AIM_SHORT();
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
            float packet[3] = {tilt_2, 20.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 + 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 - 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            dispatch_character_wave_handle(0);
        }
        return;
    }

    case FighterAirShot2B: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        if ((!sequence_index && frame_index > 6) || (sequence_index == 1 && frame_index > 4))
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1) || AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 14 * facing, position_y + 226.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 4) {
                AIM_SHORT();
                if (tilt_2 < 20)
                    tilt_2 = 20;
                if (tilt_2 > 40)
                    tilt_2 = 40;
                consume_spirit(200, 45);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {tilt_2, 20.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                               position_y + 126.0, facing, 1, packet, 3);
                dispatch_character_wave_handle(0);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 2)) {
            AIM_SHORT();
            if (tilt_2 < 20)
                tilt_2 = 20;
            if (tilt_2 > 40)
                tilt_2 = 40;
            consume_spirit(200, 45);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(30);
            float packet[3] = {tilt_2, 20.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 + 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            packet[0] = tilt_2 - 15.0;
            packet[1] = 20.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotB, 70 * facing + position_x,
                                           position_y + 126.0, facing, 1, packet, 3);
            dispatch_character_wave_handle(0);
        }
        return;
    }

    case FighterDashShotB: {
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0)
            velocity_x = 0.0;
        ADVANCE_TO(FighterStand);
        if (!frame_timer && frame_index == 6)
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        return;
    }

    case FighterAirShot4B: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        ADVANCE_TO(FighterFall);
        return;
    }

    case FighterShotC: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }

        if (!sequence_index && !frame_timer) {
            if (frame_index == 4 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 7 * facing + position_x, position_y + 180.0,
                            facing, 1);
            }
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
                dispatch_character_wave_handle(2);
                float packet[3] = {-40.0f, 4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotC, 110 * facing + position_x,
                                               position_y + 100.0, facing, 1, packet, 3);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 3)) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            AIM_SHORT();
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            dispatch_character_wave_handle(2);
            float packet[3] = {50.0f, -4.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
            packet[0] = -50.0f;
            packet[1] = 4.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
        }
        return;
    }

    case FighterShot6C: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 6)) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            float packet[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShot6C, 110 * facing + position_x, position_y,
                                           facing, 1, packet, 3);
        }
        if (AT_SEQUENCE_FRAME(1, 3)) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            float packet[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShot6C, 110 * facing + position_x, position_y,
                                           facing, 1, packet, 3);
        }
        return;
    }

    case FighterShot2C: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }

        if (!sequence_index && !frame_timer) {
            if (frame_index == 4 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 7 * facing + position_x, position_y + 180.0,
                            facing, 1);
            }
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
                dispatch_character_wave_handle(2);
                float packet[3] = {40.0f, -4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotC, 110 * facing + position_x,
                                               position_y + 50.0, facing, 1, packet, 3);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 3)) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            AIM_SHORT();
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            dispatch_character_wave_handle(2);
            float packet[3] = {50.0f, -4.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
            packet[0] = -50.0f;
            packet[1] = 4.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
        }
        return;
    }

    case FighterAirShotC: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            if ((!sequence_index && frame_index > 8) || (sequence_index == 1 && frame_index > 5))
                velocity_y -= acceleration_y;
            if (!input_c)
                button_held = 0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index && !frame_timer) {
            if (frame_index == 4 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 7 * facing + position_x, position_y + 187.0,
                            facing, 1);
            }
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
                dispatch_character_wave_handle(2);
                float packet[3] = {-50.0f, 4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotC, 110 * facing + position_x,
                                               position_y + 156.0, facing, 1, packet, 3);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 3)) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            AIM_SHORT();
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            dispatch_character_wave_handle(2);
            float packet[3] = {50.0f, -4.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
            packet[0] = -50.0f;
            packet[1] = 4.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
        }
        return;
    }

    case FighterAirShot6C: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            if ((!sequence_index && frame_index > 8) || (sequence_index == 1 && frame_index > 5))
                velocity_y -= acceleration_y;
            if (!input_c)
                button_held = 0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1) || AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }
        if (!frame_timer && frame_index == 6) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            float packet[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShot6C, 110 * facing + position_x, position_y,
                                           facing, 1, packet, 3);
        }
        return;
    }

    case FighterAirShot2C: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2) {
            if ((!sequence_index && frame_index > 8) || (sequence_index == 1 && frame_index > 5))
                velocity_y -= acceleration_y;
            if (!input_c)
                button_held = 0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index && !frame_timer) {
            if (frame_index == 4 && button_held == 1) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 7 * facing + position_x, position_y + 187.0,
                            facing, 1);
            }
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 60);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
                dispatch_character_wave_handle(2);
                float packet[3] = {50.0f, -4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectShotC, 110 * facing + position_x,
                                               position_y + 50.0, facing, 1, packet, 3);
            }
        }
        if (AT_SEQUENCE_FRAME(1, 3)) {
            consume_spirit(200, 60);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            AIM_SHORT();
            if (tilt_2 < -10)
                tilt_2 = -10;
            if (tilt_2 > 10)
                tilt_2 = 10;
            dispatch_character_wave_handle(2);
            float packet[3] = {50.0f, -4.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
            packet[0] = -50.0f;
            packet[1] = 4.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShotC, 116 * facing + position_x,
                                           position_y + 105.0, facing, 1, packet, 3);
        }
        return;
    }

    case FighterDashShotC: {
        if ((!sequence_index && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        ADVANCE_TO(FighterStand);
        if (sequence_index < 2) {
            if (!sequence_index) {
                if (frame_index < 3) {
                    velocity_x -= 1.0;
                    if (velocity_x < 0.0)
                        velocity_x = 0.0;
                }
                if (frame_index > 2 && frame_index < 9) {
                    set_velocity_polar(-20.0f, speed_0);
                    speed_0 -= 1.5;
                    if (speed_0 < 6.0)
                        unread_float_4 = 6.0;
                }
                if (!frame_timer) {
                    if (frame_index == 4)
                        dispatch_indexed_event_member(SystemSoundSwingMedium);
                    if (!frame_timer && frame_index == 9)
                        acceleration_y = 0.5f;
                }
            }
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0;
            }
        }
        if (sequence_index == 2) {
            velocity_x -= 2.0;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        return;
    }

    case AyaSkillShippuusen: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(4);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 25.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShippuusen, 60 * facing + position_x,
                                           position_y, facing, 1, packet, 3);
        }
        return;
    }

    case AyaSkillShippuusen + SkillAirborne: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(4);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            velocity_x = -4.0;
            velocity_y = 6.0;
            acceleration_y = 0.5f;
            float packet[3] = {60.0f, 20.0f, 1.0f};
            spawn_owned_object_via_manager(AyaObjectShippuusen, 53 * facing + position_x,
                                           position_y + 76.0, facing, 1, packet, 3);
        }
        return;
    }

    case AyaSkillReppuusen: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(14);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            int count;
            if (skill_levels[AyaLevelReppuusen] >= 4)
                count = 4;
            if (skill_levels[AyaLevelReppuusen] <= 3)
                count = 3;
            if (skill_levels[AyaLevelReppuusen] <= 1)
                count = 2;
            float packet[3];
            for (int i = 0; i < count; ++i) {
                packet[0] = i * -20 + 20.0;
                packet[1] = 25.0f;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(
                    AyaObjectReppuusen,
                    (lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 + 100.0) * facing +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 +
                        (position_y + 100.0),
                    facing, 1, packet, 3);
            }
        }
        return;
    }

    case AyaSkillReppuusen + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(14);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            int count;
            if (skill_levels[AyaLevelReppuusen] >= 4)
                count = 4;
            if (skill_levels[AyaLevelReppuusen] <= 3)
                count = 3;
            if (skill_levels[AyaLevelReppuusen] <= 1)
                count = 2;
            float packet[3];
            for (int i = 0; i < count; ++i) {
                packet[0] = i * -20 - 30.0;
                packet[1] = 25.0f;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(
                    AyaObjectReppuusen,
                    (lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 + 100.0) * facing +
                        position_x,
                    lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 +
                        (position_y + 100.0),
                    facing, 1, packet, 3);
            }
        }
        return;
    }

    case AyaSkillReppuusen + SkillAirborne: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!sequence_index) {
            if (frame_index >= 8)
                velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1) || AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4) {
                dispatch_character_wave_handle(14);
                consume_spirit(200, 120);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
                int count;
                if (skill_levels[AyaLevelReppuusen] >= 4)
                    count = 4;
                if (skill_levels[AyaLevelReppuusen] <= 3)
                    count = 3;
                if (skill_levels[AyaLevelReppuusen] <= 1)
                    count = 2;
                float packet[3];
                for (int i = 0; i < count; ++i) {
                    packet[0] = i * -20 + 20.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(
                        AyaObjectReppuusen,
                        (lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 + 47.0) *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 +
                            (position_y + 121.0),
                        facing, 1, packet, 3);
                }
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    }

    case AyaSkillReppuusen + SkillAirborneStrong: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!sequence_index) {
            if (frame_index >= 8)
                velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1) || AT_SEQUENCE_START(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4) {
                dispatch_character_wave_handle(14);
                consume_spirit(200, 120);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(50);
                int count;
                if (skill_levels[AyaLevelReppuusen] >= 4)
                    count = 4;
                if (skill_levels[AyaLevelReppuusen] <= 3)
                    count = 3;
                if (skill_levels[AyaLevelReppuusen] <= 1)
                    count = 2;
                float packet[3];
                for (int i = 0; i < count; ++i) {
                    packet[0] = i * 20 + 30.0;
                    packet[1] = 25.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(
                        AyaObjectReppuusen,
                        (lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 + 47.0) *
                                facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 +
                            (position_y + 121.0),
                        facing, 1, packet, 3);
                }
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    }

    case FighterSkillActionFirst + 10: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(16);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            float packet[3] = {0.0f, 0.0f, 1.0f};
            spawn_owned_object_via_manager(AyaObjectUnlistedSkill, 175 * facing + position_x,
                                           position_y + 130.0, facing, 1, packet, 3);
            packet[1] = 150.0f;
            packet[2] = 0.0f;
            float n = 0.0f;
            do {
                packet[0] = n * 45.0;
                spawn_owned_object_via_manager(AyaObjectUnlistedSkill, 175 * facing + position_x,
                                               position_y + 130.0, facing, 1, packet, 3);
                n += 1.0;
            } while (n < 8.0);
            n = 0.0f;
            do {
                packet[0] = n * 60.0 + 30.0;
                packet[1] = 15.0f;
                packet[2] = 2.0f;
                if (packet[0] >= 0.0 && packet[0] <= 180.0)
                    spawn_owned_object_via_manager(AyaObjectUnlistedSkill,
                                                   175 * facing + position_x, position_y, facing, 1,
                                                   packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectUnlistedSkill,
                                                   175 * facing + position_x, position_y, facing,
                                                   -1, packet, 3);
                n += 1.0;
            } while (n < 6.0);
        }
        return;
    }

    case AyaSkillShissoufuubi: {
        if (!sequence_index || sequence_index == 4 || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 1 &&
            (attack_state.collision_result == th105::CollisionGuardContact ||
             attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
            next_sequence_block();
            velocity_x = -8.0;
            velocity_y = 12.5;
            return;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_x += 0.15f;
            if (velocity_x > 0.0)
                velocity_x = 0.0;
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 4) {
            velocity_x -= 1.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShissoufuubi, position_x, position_y + 45.0,
                                           facing, 1, &packet, 1);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(0.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && sequence_time > 20)
            select_sequence(4);
        if (AT_SEQUENCE_START(5))
            set_action(FighterStand);
        return;
    }

    case AyaSkillShissoufuubi + SkillStrong: {
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 1 &&
            (attack_state.collision_result == th105::CollisionGuardContact ||
             attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
            next_sequence_block();
            velocity_x = -8.0;
            velocity_y = 12.5;
            return;
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4 ||
            sequence_index == 5) {
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x += 0.15f;
                if (velocity_x > 0.0)
                    velocity_x = 0.0;
            }
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(6);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet = -45.0f;
            spawn_owned_object_via_manager(AyaObjectShissoufuubi, position_x, position_y + 45.0,
                                           facing, 1, &packet, 1);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(-45.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && sequence_time > 20) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            select_sequence(4);
            acceleration_y = 0.6f;
            velocity_y *= 0.5;
            velocity_x *= 0.25;
        }
        return;
    }

    case AyaSkillShissoufuubi + SkillAirborne: {
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 1 &&
            (attack_state.collision_result == th105::CollisionGuardContact ||
             attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
            next_sequence_block();
            velocity_x = -8.0;
            velocity_y = 12.5;
            return;
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4 ||
            sequence_index == 5) {
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x += 0.15f;
                if (velocity_x > 0.0)
                    velocity_x = 0.0;
            }
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(6);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet = 0.0f;
            spawn_owned_object_via_manager(AyaObjectShissoufuubi, position_x, position_y + 45.0,
                                           facing, 1, &packet, 1);
            set_velocity_polar(0.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && sequence_time > 20) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            select_sequence(4);
            velocity_x *= 0.5;
        }
        return;
    }

    case AyaSkillShissoufuubi + SkillAirborneStrong: {
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index == 1 &&
            (attack_state.collision_result == th105::CollisionGuardContact ||
             attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
            next_sequence_block();
            velocity_x = -8.0;
            velocity_y = 12.5;
            return;
        }
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 3 ||
            sequence_index == 4 || sequence_index == 5) {
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x += 0.15f;
                if (velocity_x > 0.0)
                    velocity_x = 0.0;
            }
            if (sequence_index > 1)
                velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0;
                if (sequence_index > 1)
                    zero_velocity_acceleration();
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 6) {
            velocity_x -= 1.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet = 45.0f;
            spawn_owned_object_via_manager(AyaObjectShissoufuubi, position_x, position_y + 45.0,
                                           facing, 1, &packet, 1);
            set_velocity_polar(45.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && sequence_time > 20) {
            select_sequence(4);
            acceleration_y = 0.6f;
            velocity_y *= 0.5;
            velocity_x *= 0.25;
        }
        return;
    }

    case AyaSkillShissouYuubi: {
        if (!sequence_index || sequence_index == 3 || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                next_sequence_block();
                return;
            }
            if (sequence_time >= 30) {
                select_sequence(3);
                velocity_x *= 0.5;
                return;
            }
            if (sequence_time >= 20 && (input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(0);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 2) {
            if (sequence_time >= 20) {
                next_sequence_block();
                return;
            }
            if ((input_a > 0 || input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(0);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_x -= 0.35f;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShissouYuubi, position_x, position_y + 45.0,
                                           facing, 1, packet, 3);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(0.0f, 20.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        return;
    }

    case AyaSkillShissouYuubi + SkillStrong: {
        if (!sequence_index || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                next_sequence_block();
                return;
            }
            if (sequence_time >= 30) {
                select_sequence(3);
                velocity_x *= 0.5;
                velocity_y *= 0.5;
                return;
            }
            if (sequence_time >= 20 && (input_a > 0 || input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 2) {
            if (sequence_time >= 20) {
                next_sequence_block();
                velocity_x *= 0.5;
                velocity_y *= 0.5;
                return;
            }
            if ((input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet[3] = {-45.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShissouYuubi, position_x, position_y + 45.0,
                                           facing, 1, packet, 3);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(-45.0f, 20.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        return;
    }

    case AyaSkillShissouYuubi + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                next_sequence_block();
                return;
            }
            if (sequence_time >= 30) {
                select_sequence(3);
                velocity_x *= 0.5;
                velocity_y *= 0.5;
                return;
            }
            if (sequence_time >= 20 && (input_a > 0 || input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 2) {
            if (sequence_time >= 20) {
                next_sequence_block();
                velocity_x *= 0.5;
                velocity_y *= 0.5;
                return;
            }
            if ((input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShissouYuubi, position_x, position_y + 45.0,
                                           facing, 1, packet, 3);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(0.0f, 20.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        return;
    }

    case AyaSkillShissouYuubi + SkillAirborneStrong: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            if (attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                next_sequence_block();
                return;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                return;
            }
            if (sequence_time >= 30) {
                select_sequence(3);
                velocity_x *= 0.5;
                velocity_y *= 0.5;
                return;
            }
            if (sequence_time >= 20 && (input_a > 0 || input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 2) {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                return;
            }
            if (sequence_time >= 20) {
                next_sequence_block();
                velocity_x *= 0.5;
                velocity_y *= 0.5;
                return;
            }
            if ((input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 5 && velocity_x > 0.0) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            float packet[3] = {45.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectShissouYuubi, position_x, position_y + 45.0,
                                           facing, 1, packet, 3);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(45.0f, 20.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(5);
        }
        return;
    }

    case AyaSkillShissouYuubi + 4: {
        if (sequence_index == 16 || sequence_index == 19)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 || sequence_index == 5 || sequence_index == 8 ||
            sequence_index == 11 || sequence_index == 14) {
            if (sequence_time >= 20) {
                next_sequence_block();
                return;
            }
            if (((!count_4 && skill_levels[AyaLevelShissouYuubi] >= 2) ||
                 (count_4 == 1 && skill_levels[AyaLevelShissouYuubi] >= 4)) &&
                (input_a > 0 || input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                ++count_4;
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index == 3 || sequence_index == 6 || sequence_index == 9 ||
            sequence_index == 12 || sequence_index == 15) {
            if (sequence_time >= 5) {
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)))
                    select_sequence(16);
                else
                    select_sequence(17);
                velocity_x *= 0.5;
                if (velocity_y > 0.0)
                    velocity_y *= 0.5;
                return;
            }
            if (!count_4 && skill_levels[AyaLevelShissouYuubi] >= 4 &&
                (input_a > 0 || input_b > 0 || input_c > 0)) {
                CHOOSE_FOLLOWUP(1);
                count_4 = 1;
                set_action(AyaSkillShissouYuubi + 4);
                return;
            }
        }
        if (sequence_index <= 15 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(19);
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0;
            return;
        }
        if (sequence_index == 16) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        if (sequence_index == 17 || sequence_index == 18) {
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(19);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0;
                return;
            }
        }
        if (sequence_index == 19) {
            velocity_x -= 1.0;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        if (!sequence_time) {
            if (!frame_timer && !frame_index && sequence_index == 1) {
                float packet[3];
                if (state_0 == 0) {
                    packet[0] = 0.0f;
                    packet[1] = 80.0f;
                    packet[2] = 0.0f;
                    select_sequence(1);
                    set_velocity_polar(0.0f, 20.0f);
                }
                if (state_0 == 1) {
                    packet[0] = -45.0f;
                    packet[1] = 100.0f;
                    packet[2] = 0.0f;
                    select_sequence(4);
                    set_velocity_polar(-45.0f, 20.0f);
                }
                if (state_0 == 2) {
                    packet[0] = -90.0f;
                    packet[1] = 120.0f;
                    packet[2] = 0.0f;
                    select_sequence(10);
                    set_velocity_polar(-90.0f, 20.0f);
                }
                if (state_0 == -1) {
                    packet[0] = 45.0f;
                    packet[1] = 100.0f;
                    packet[2] = 0.0f;
                    select_sequence(7);
                    set_velocity_polar(45.0f, 20.0f);
                }
                if (state_0 == -2) {
                    packet[0] = 90.0f;
                    packet[1] = 100.0f;
                    packet[2] = 0.0f;
                    select_sequence(13);
                    set_velocity_polar(90.0f, 20.0f);
                }
                spawn_owned_object_via_manager(AyaObjectShissouYuubi, position_x,
                                               packet[2] + position_y, facing, 1, packet, 3);
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)))
                    emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                dispatch_character_wave_handle(5);
            }
            if (AT_SEQUENCE_START(17)) {
                set_action(FighterStand);
                zero_velocity_acceleration();
            }
        }
        return;
    }

    case AyaSkillTenguNameshi: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_x -= 3.0;
            if (velocity_x < 3.0)
                velocity_x = 3.0;
            velocity_y -= acceleration_y;
            if (sequence_index == 2 && frame_index <= 11 && velocity_y <= -1.0)
                velocity_y = -1.0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(2))
            acceleration_y = 0.5f;
        if (AT_SEQUENCE_FRAME(0, 5)) {
            velocity_x = 40.0;
            velocity_y = 10.0;
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        }
        if (AT_SEQUENCE_FRAME(2, 5)) {
            float packet[2] = {15.0f, 30.0f};
            spawn_owned_object_via_manager(AyaObjectTenguNameshi, position_x - (130 * facing),
                                           position_y + 50.0, -facing, 1, packet, 3);
            set_velocity_polar(0.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(19);
            return;
        }
        return;
    }

    case AyaSkillTenguNameshi + SkillAirborne: {
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_x -= 3.0;
            if (velocity_x < 3.0)
                velocity_x = 3.0;
            velocity_y -= acceleration_y;
            if (sequence_index == 2 && frame_index <= 11 && velocity_y <= -1.0)
                velocity_y = -1.0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(2))
            acceleration_y = 0.5f;
        if (AT_SEQUENCE_FRAME(0, 5)) {
            velocity_x = 40.0;
            velocity_y = 10.0;
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        }
        if (AT_SEQUENCE_FRAME(2, 5)) {
            float packet[2] = {15.0f, 30.0f};
            spawn_owned_object_via_manager(AyaObjectTenguNameshi, position_x - (130 * facing),
                                           position_y + 50.0, -facing, 1, packet, 3);
            set_velocity_polar(0.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(19);
            return;
        }
        return;
    }

    case AyaSkillTenguTachiTsumuji: {
        attack_state.skill_index = 2;
        if (AT_SEQUENCE_FRAME(0, 5)) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            dispatch_character_wave_handle(6);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            charge_card_gauge(50);
            spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x, position_y,
                                           facing, 1, packet, 3);
        }
        if (sequence_index == 1) {
            if (sequence_time > 60) {
                select_sequence(5);
                acceleration_y = 0.5f;
                return;
            }
            if (input_vertical < 0) {
                if (input_horizontal * facing > 0) {
                    select_sequence(2);
                    dispatch_character_wave_handle(7);
                    velocity_x = 8.0;
                    velocity_y = 12.0;
                    acceleration_y = 0.5f;
                    float packet[3] = {135.0f, 20.0f, 4.0f};
                    spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                   position_y, facing, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                   position_y, facing, 1, packet, 3);
                    if (skill_levels[AyaLevelTenguTachiTsumuji] >= 4) {
                        packet[2] = 6.0f;
                        packet[0] = 150.0f;
                        spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                       position_y, facing, 1, packet, 3);
                        packet[0] = 120.0f;
                        spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                       position_y, facing, 1, packet, 3);
                    }
                    return;
                }
                if (input_horizontal * facing < 0) {
                    dispatch_character_wave_handle(7);
                    select_sequence(4);
                    velocity_x = -8.0;
                    velocity_y = 12.0;
                    acceleration_y = 0.5f;
                    float packet[3] = {45.0f, 20.0f, 4.0f};
                    spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                   position_y, facing, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                   position_y, facing, 1, packet, 3);
                    if (skill_levels[AyaLevelTenguTachiTsumuji] >= 4) {
                        packet[2] = 6.0f;
                        packet[0] = 30.0f;
                        spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                       position_y, facing, 1, packet, 3);
                        packet[0] = 60.0f;
                        spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                       position_y, facing, 1, packet, 3);
                    }
                    return;
                }
                dispatch_character_wave_handle(7);
                select_sequence(3);
                velocity_x = 0.0;
                velocity_y = 12.0;
                acceleration_y = 0.5f;
                float packet[3] = {90.0f, 20.0f, 4.0f};
                spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x, position_y,
                                               facing, 1, packet, 3);
                packet[2] = 5.0f;
                spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x, position_y,
                                               facing, 1, packet, 3);
                if (skill_levels[AyaLevelTenguTachiTsumuji] >= 4) {
                    packet[2] = 6.0f;
                    packet[0] = 105.0f;
                    spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                   position_y, facing, 1, packet, 3);
                    packet[0] = 75.0f;
                    spawn_owned_object_via_manager(AyaObjectTenguTachiTsumuji, position_x,
                                                   position_y, facing, 1, packet, 3);
                }
                return;
            }
        }
        if (sequence_index > 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterFall);
        if (AT_SEQUENCE_START(3) || AT_SEQUENCE_START(4)) {
            set_action(FighterFall);
            return;
        }
        if (AT_SEQUENCE_START(5))
            set_action(FighterFall);
        return;
    }

    case AyaSkillTenguDownburst: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            dispatch_character_wave_handle(23);
            publish_battle_layout_scalar(5.0f);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           1, packet, 3);
            for (int angle = 0; angle < 360; angle += 60) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 4)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(15);
            set_velocity_polar(70.0f, 25.0f);
            float packet[3] = {70.0f, 0.0f, 2.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, 20 * facing + position_x,
                                           position_y, facing, 1, packet, 3);
        }
        return;
    }

    case AyaSkillTenguDownburst + SkillStrong: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            dispatch_character_wave_handle(23);
            publish_battle_layout_scalar(5.0f);
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           -1, packet, 3);
            packet[2] = 6.0f;
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           -1, packet, 3);
            for (int angle = 0; angle < 360; angle += 60) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            packet[0] = 0.0f;
            packet[1] = 17.5f;
            packet[2] = 3.0f;
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, 0.0f, facing, 1,
                                           packet, 3);
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, 0.0f, -facing, 1,
                                           packet, 3);
            if (skill_levels[AyaLevelTenguDownburst] >= 4) {
                packet[1] = 30.0f;
                spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, 0.0f, facing, 1,
                                               packet, 3);
                spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, 0.0f, -facing,
                                               1, packet, 3);
            }
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            attack_state.collision_result = th105::CollisionHitConfirm;
            return;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 4)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(15);
            set_velocity_polar(70.0f, 25.0f);
            float packet[3] = {70.0f, 0.0f, 2.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, 20 * facing + position_x,
                                           position_y, facing, 1, packet, 3);
        }
        return;
    }

    case AyaSkillTenguDrum: {
        attack_state.skill_index = 10;
        if (!sequence_index || sequence_index == 7)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && attack_state.collision_result) {
            next_sequence_block();
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index > 0 && sequence_index < 7)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 7) {
            select_sequence(7);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 1 || sequence_index == 2) {
            if (absolute_scalar_float(position_x - attack_state.opponent->position_x) <= 100.0)
                flag_0 = 1;
            if (flag_0 == 1)
                velocity_x *= 0.92f;
            if (facing * input_horizontal > 0)
                velocity_x += (skill_levels[AyaLevelTenguDrum] * 0.1f + 0.25);
            if (facing * input_horizontal < 0)
                velocity_x -= (skill_levels[AyaLevelTenguDrum] * 0.1f + 0.25);
            if (velocity_x > 10.0)
                velocity_x = 10.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
        }
        if (sequence_index == 5 || sequence_index == 6) {
            if (facing * input_horizontal > 0)
                velocity_x += 0.25;
            if (facing * input_horizontal < 0)
                velocity_x -= 0.25;
            if (velocity_x > 12.0)
                velocity_x = 12.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
            if (sequence_index == 6 || (sequence_index == 5 && frame_index >= 3)) {
                if (input_c > 0) {
                    set_action(AyaSkillTenguDrum + 4);
                    select_sequence(6);
                    return;
                }
                if (input_b > 0) {
                    set_action(AyaSkillTenguDrum + 4);
                    return;
                }
                if (input_a > 0) {
                    set_action(AyaSkillTenguDrum + 4);
                    select_sequence(3);
                    return;
                }
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(15);
            velocity_x = 10.0;
            velocity_y = 25.0;
            acceleration_y = 1.25f;
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
            emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y, facing, -1);
        }
        if (AT_SEQUENCE_START(5)) {
            velocity_x = -6.0;
            velocity_y = 12.0;
            acceleration_y = 0.5f;
        }
        return;
    }

    case AyaSkillTenguDrum + SkillStrong: {
        attack_state.skill_index = 10;
        if (!sequence_index || sequence_index == 7)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && attack_state.collision_result) {
            next_sequence_block();
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index > 0 && sequence_index < 7)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 7) {
            select_sequence(7);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 1 || sequence_index == 2) {
            if (absolute_scalar_float(position_x - attack_state.opponent->position_x) <= 300.0)
                flag_0 = 1;
            if (flag_0 == 1)
                velocity_x *= 0.92f;
            if (facing * input_horizontal > 0)
                velocity_x += (skill_levels[AyaLevelTenguDrum] * 0.1f + 0.25);
            if (facing * input_horizontal < 0)
                velocity_x -= (skill_levels[AyaLevelTenguDrum] * 0.1f + 0.25);
            if (velocity_x > 25.0)
                velocity_x = 25.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
        }
        if (sequence_index == 5 || sequence_index == 6) {
            if (facing * input_horizontal > 0)
                velocity_x += 0.25;
            if (facing * input_horizontal < 0)
                velocity_x -= 0.25;
            if (velocity_x > 12.0)
                velocity_x = 12.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
            if (sequence_index == 6 || (sequence_index == 5 && frame_index >= 3)) {
                if (input_c > 0) {
                    set_action(AyaSkillTenguDrum + 4);
                    select_sequence(6);
                    return;
                }
                if (input_b > 0) {
                    set_action(AyaSkillTenguDrum + 4);
                    return;
                }
                if (input_a > 0) {
                    set_action(AyaSkillTenguDrum + 4);
                    select_sequence(3);
                    return;
                }
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(15);
            velocity_x = 25.0;
            velocity_y = 25.0;
            acceleration_y = 1.0f;
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
            emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y, facing, -1);
        }
        if (AT_SEQUENCE_START(5)) {
            velocity_x = -6.0;
            velocity_y = 12.0;
            acceleration_y = 0.5f;
        }
        return;
    }

    case AyaSkillTenguDrum + SkillAirborne: {
        attack_state.skill_index = 10;
        if (sequence_index == 7)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && attack_state.collision_result) {
            next_sequence_block();
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index > 0 && sequence_index < 7)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 7) {
            select_sequence(7);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 1 || sequence_index == 2) {
            if (absolute_scalar_float(position_x - attack_state.opponent->position_x) <= 100.0)
                flag_0 = 1;
            if (flag_0 == 1)
                velocity_x *= 0.92f;
            if (facing * input_horizontal > 0)
                velocity_x += 0.25;
            if (facing * input_horizontal < 0)
                velocity_x -= 0.25;
            if (velocity_x > 25.0)
                velocity_x = 25.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
        }
        if (sequence_index == 5 || sequence_index == 6) {
            if (facing * input_horizontal > 0)
                velocity_x += 0.25;
            if (facing * input_horizontal < 0)
                velocity_x -= 0.25;
            if (velocity_x > 12.0)
                velocity_x = 12.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
            if (sequence_index == 6 && input_c > 0) {
                set_action(AyaSkillTenguDrum + 4);
                select_sequence(6);
                return;
            }
            if (sequence_index == 6 && input_b > 0) {
                set_action(AyaSkillTenguDrum + 4);
                return;
            }
            if (sequence_index == 6 && input_a > 0) {
                set_action(AyaSkillTenguDrum + 4);
                select_sequence(3);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(15);
            velocity_x = 10.0;
            velocity_y = 25.0;
            acceleration_y = 1.25f;
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
        }
        if (AT_SEQUENCE_START(5)) {
            velocity_x = -6.0;
            velocity_y = 12.0;
            acceleration_y = 0.5f;
        }
        return;
    }

    case AyaSkillTenguDrum + SkillAirborneStrong: {
        attack_state.skill_index = 10;
        if (sequence_index == 7)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && attack_state.collision_result) {
            next_sequence_block();
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index > 0 && sequence_index < 7)
            velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 7) {
            select_sequence(7);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 1 || sequence_index == 2) {
            if (absolute_scalar_float(position_x - attack_state.opponent->position_x) <= 300.0)
                flag_0 = 1;
            if (flag_0 == 1)
                velocity_x *= 0.92f;
            if (facing * input_horizontal > 0)
                velocity_x += 0.25;
            if (facing * input_horizontal < 0)
                velocity_x -= 0.25;
            if (velocity_x > 25.0)
                velocity_x = 25.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
        }
        if (sequence_index == 5 || sequence_index == 6) {
            if (facing * input_horizontal > 0)
                velocity_x += 0.25;
            if (facing * input_horizontal < 0)
                velocity_x -= 0.25;
            if (velocity_x > 12.0)
                velocity_x = 12.0;
            if (velocity_x < -12.0)
                velocity_x = -12.0;
            if (sequence_index == 6 && input_c > 0) {
                set_action(AyaSkillTenguDrum + 4);
                select_sequence(6);
                return;
            }
            if (sequence_index == 6 && input_b > 0) {
                set_action(AyaSkillTenguDrum + 4);
                return;
            }
            if (sequence_index == 6 && input_a > 0) {
                set_action(AyaSkillTenguDrum + 4);
                select_sequence(3);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(15);
            velocity_x = 25.0;
            velocity_y = 25.0;
            acceleration_y = 1.0f;
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
        }
        if (AT_SEQUENCE_START(5)) {
            velocity_x = -6.0;
            velocity_y = 12.0;
            acceleration_y = 0.5f;
        }
        return;
    }

    case AyaSkillTenguDrum + 4: {
        if (sequence_index == 2 || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (AT_SEQUENCE_START(0)) {
            zero_velocity_acceleration();
            carry_dash_momentum = 0;
            work_short_0 = 0;
        }
        if (AT_SEQUENCE_START(3)) {
            carry_dash_momentum = 0;
            work_short_0 = 0;
        }
        if (AT_SEQUENCE_START(6)) {
            velocity_x *= 0.25;
            velocity_y *= 0.25;
            acceleration_y = 0.0;
        }
        attack_state.skill_index = 10;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            publish_battle_layout_scalar(5.0f);
            float packet[3];
            for (int angle = 0; angle < 360; angle += 60) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 6) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            select_sequence(4);
            return;
        }
        if (AT_SEQUENCE_START(3) || AT_SEQUENCE_START(6)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 4)) {
            dispatch_character_wave_handle(15);
            set_velocity_polar(70.0f, 25.0f);
            charge_card_gauge(25);
        }
        if (AT_SEQUENCE_FRAME(3, 4)) {
            dispatch_character_wave_handle(15);
            charge_card_gauge(25);
        }
        if (AT_SEQUENCE_FRAME(6, 3)) {
            angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y,
                                     (attack_state.opponent->position_x - position_x) * facing);
            if (angle_2 > 75.0)
                angle_2 = 75.0;
            if (angle_2 < -30.0)
                angle_2 = -30.0;
            float packet[3] = {angle_2, 15.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDrum, 47 * facing + position_x,
                                           position_y + 106.0, facing, 1, packet, 3);
            set_velocity_polar(0.0f, 25.0f);
            consume_spirit(200, 120);
            charge_card_gauge(25);
            dispatch_character_wave_handle(19);
            attack_state.collision_result = th105::CollisionHitConfirm;
            velocity_y = 7.5;
            velocity_x = -7.5;
            acceleration_y = 0.5f;
        }
        return;
    }

    case AyaSkillAnyaNoTsubute: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (flag_0 == 1) {
            if (!(count_1 % 4) && count_1 * 0.25 <= skill_levels[AyaLevelAnyaNoTsubute] + 5) {
                float packet[3];
                packet[0] =
                    ((static_cast<unsigned>(selector_random_roll(400))) + position_x) - 200.0;
                packet[1] = (position_y + 175.0) + 175.0;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(
                    AyaObjectAnyaNoTsubute, 1380.0 - 1480 * (facing == 1),
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(300))) +
                        (position_y + 300.0),
                    facing, 1, packet, 3);
            }
            ++count_1;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 1)) {
            dispatch_character_wave_handle(17);
            flag_0 = 1;
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }

    case AyaSkillAnyaNoTsubute + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (flag_0 == 1) {
            if (!(count_1 % 4) && count_1 * 0.25 <= skill_levels[AyaLevelAnyaNoTsubute] + 5) {
                float packet[3];
                packet[0] = ((static_cast<unsigned>(selector_random_roll(400))) +
                             attack_state.opponent->position_x) -
                            200.0;
                packet[1] = (attack_state.opponent->position_y + 175.0) + 175.0;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(
                    AyaObjectAnyaNoTsubute, 1380.0 - 1480 * (facing == 1),
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(300))) +
                        (position_y + 300.0),
                    facing, 1, packet, 3);
            }
            ++count_1;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 1)) {
            dispatch_character_wave_handle(17);
            flag_0 = 1;
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }

    case AyaSkillKamaitachiVeiling: {
        resolve_stage_surface_landing_transition();
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 8)) {
            float packet[3];
            packet[0] = (position_y <= stage_surface_height_at_x(this)) ? 0.0f : 1.0f;
            packet[1] = 0.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectKamaitachiVeiling, position_x + 0.0,
                                           position_y + 100.0, facing, 1, packet, 3);
            dispatch_character_wave_handle(13);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }

    case AyaSkillKamaitachiVeiling + SkillAirborne: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            acceleration_y = 0.6f;
        }
        if (AT_SEQUENCE_FRAME(0, 8)) {
            float packet[3];
            packet[0] = (position_y <= stage_surface_height_at_x(this)) ? 0.0f : 1.0f;
            packet[1] = 0.0f;
            packet[2] = 0.0f;
            spawn_owned_object_via_manager(AyaObjectKamaitachiVeiling, position_x + 0.0,
                                           position_y + 100.0, facing, 1, packet, 3);
            dispatch_character_wave_handle(13);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    }

    case AyaSpellMomijiSenpuu: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1 && sequence_time > 60) {
            next_sequence_block();
            return;
        }
        ADVANCE_TO(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 44 * facing + position_x, position_y + 138.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 3, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 6) {
                spawn_owned_object_via_manager(AyaObjectMomijiSenpuu, 80 * facing + position_x,
                                               position_y, facing, 1, 0, 0);
                dispatch_character_wave_handle(9);
            }
        }
        return;
    }

    case AyaSpellTensonKourin: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            publish_battle_layout_scalar(5.0f);
            if (sequence_time > 90) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && sequence_time > 60) {
            next_sequence_block();
            return;
        }
        ADVANCE_TO(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 44 * facing + position_x, position_y + 138.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 5, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 6) {
                spawn_owned_object_via_manager(AyaObjectTensonKourin, position_x, position_y,
                                               facing, 1, 0, 0);
                dispatch_character_wave_handle(10);
            }
        }
        return;
    }

    case AyaSpellNingenKinsei: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            publish_battle_layout_scalar(2.0f);
            if (sequence_time > 30) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(2, 240);
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 44 * facing + position_x, position_y + 138.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 4, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectNingenKinsei, position_x, position_y,
                                               facing, 1, packet, 3);
                dispatch_character_wave_handle(11);
            }
        }
        return;
    }

    case AyaSpellTenguMacroburst: {
        publish_texture_state(2, 2);
        if (sequence_index == 1 && sequence_time >= 40) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 1 && sequence_time >= 40) {
            next_sequence_block();
            return;
        }
        if (sequence_index > 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterFall);
        if (AT_SEQUENCE_START(1)) {
            pending_time_stop = 40;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x, position_y + 120.0, facing, 1);
            dispatch_indexed_sequence_window(0, 3, 60);
            advance_secondary_event_effect_cycle();
        }
        if (AT_SEQUENCE_START(3)) {
            dispatch_character_wave_handle(24);
            float packet[3] = {0.0f, 0.0f, 8.0f};
            spawn_owned_object_via_manager(AyaObjectTenguMacroburst, position_x, position_y, facing,
                                           1, packet, 3);
            for (int n = 0; n < 4; ++n) {
                packet[0] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) + 60.0;
                packet[1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) + 15.0;
                packet[2] = 4.0f;
                spawn_owned_object_via_manager(AyaObjectTenguMacroburst, position_x, position_y,
                                               facing, 1, packet, 3);
            }
            for (int n = 0; n < 8; ++n) {
                packet[0] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(100))) + 40.0;
                packet[1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(15))) + 5.0;
                packet[2] = 6.0f;
                spawn_owned_object_via_manager(AyaObjectTenguMacroburst, position_x, position_y,
                                               facing, 1, packet, 3);
            }
            velocity_x = 0.0;
            velocity_y = 17.5;
            acceleration_y = 0.5f;
        }
        if (AT_SEQUENCE_FRAME(0, 5)) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            dispatch_character_wave_handle(6);
            spawn_owned_object_via_manager(AyaObjectTenguMacroburst, position_x, position_y, facing,
                                           1, packet, 3);
        }
        return;
    }

    case FighterSpellActionFirst + 4: {
        resolve_stage_surface_landing_transition();
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            set_action(FighterStand);
            return;
        }
        if (count_0 > 0) {
            if (count_0 == 1) {
                dispatch_character_wave_handle(2);
                float packet[3] = {30.0f, -4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectUnlistedSpell204, 116 * facing + position_x,
                                               position_y + 105.0, facing, 1, packet, 3);
                packet[0] = -30.0f;
                packet[1] = 4.0f;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(AyaObjectUnlistedSpell204, 116 * facing + position_x,
                                               position_y + 105.0, facing, 1, packet, 3);
            }
            if (count_0 == 6) {
                dispatch_character_wave_handle(2);
                float packet[3] = {45.0f, -4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectUnlistedSpell204, 116 * facing + position_x,
                                               position_y + 105.0, facing, 1, packet, 3);
                packet[0] = -45.0f;
                packet[1] = 4.0f;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(AyaObjectUnlistedSpell204, 116 * facing + position_x,
                                               position_y + 105.0, facing, 1, packet, 3);
            }
            if (count_0 == 11) {
                dispatch_character_wave_handle(2);
                float packet[3] = {60.0f, -4.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectUnlistedSpell204, 116 * facing + position_x,
                                               position_y + 105.0, facing, 1, packet, 3);
                packet[0] = -60.0f;
                packet[1] = 4.0f;
                packet[2] = 0.0f;
                spawn_owned_object_via_manager(AyaObjectUnlistedSpell204, 116 * facing + position_x,
                                               position_y + 105.0, facing, 1, packet, 3);
            }
            ++count_0;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 8 * facing + position_x, position_y + 176.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 2, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 5)
                count_0 = 1;
        }
        return;
    }

    case AyaSpellTenguDouKaifuu: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(2, 60);
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 44 * facing + position_x, position_y + 138.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 2, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 6) {
                spawn_owned_object_via_manager(AyaObjectTenguDouKaifuu, position_x + 0.0,
                                               position_y + 100.0, facing, 1, 0, 0);
                dispatch_character_wave_handle(12);
            }
        }
        return;
    }

    case AyaSpellGensouFuubi: {
        if (!sequence_index || sequence_index == 4 || sequence_index == 9)
            resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1 && attack_state.collision_result == th105::CollisionHitConfirm) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectGensouFuubi, position_x, position_y, facing, 1,
                                           packet, 3);
            select_sequence(5);
            zero_velocity_acceleration();
            force_camera_center_x(1, attack_state.opponent->position_x);
            force_camera_center_y(1, position_y);
            position_x = attack_state.opponent->position_x;
            position_y = attack_state.opponent->position_y;
            return;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_x -= 0.5;
            if (velocity_x < 5.0)
                velocity_x = 5.0;
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                dispatch_indexed_event_member(SystemSoundLand);
                return;
            }
        }
        if (sequence_index == 5) {
            force_camera_center_x(1, attack_state.opponent->position_x);
            force_camera_center_y(1, position_y);
            position_x = attack_state.opponent->position_x;
            position_y = attack_state.opponent->position_y;
            if (sequence_time >= 60) {
                position_y = attack_state.opponent->position_y;
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 6) {
            if (steer_0 == 0.0 && input_horizontal) {
                steer_0 = input_horizontal;
                velocity_y += 1.0;
            }
            if (steer_0 > 0.0 && input_horizontal < 0) {
                steer_0 = input_horizontal;
                velocity_y += 1.0;
            }
            if (steer_0 < 0.0 && input_horizontal > 0) {
                steer_0 = input_horizontal;
                velocity_y += 1.0;
            }
            if (velocity_y > 15.0)
                velocity_y = 15.0;
            velocity_y -= 0.1f;
            if (velocity_x < -6.0)
                velocity_x = -6.0;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()))
                velocity_y = 0.0;
            force_camera_center_x(1, attack_state.opponent->position_x);
            force_camera_center_y(1, position_y);
            position_x = attack_state.opponent->position_x;
            float packet[3];
            if (--delay_0 <= 0) {
                if (!count_1 && attack_state.opponent->position_x < 640.0)
                    count_1 = 1;
                if (position_y < 960.0) {
                    dispatch_character_wave_handle(22);
                    if (!(count_1 % 2)) {
                        packet[0] = 0.0f;
                        packet[1] = 120.0f;
                        packet[2] = 1.0f;
                        spawn_owned_object_via_manager(AyaObjectGensouFuubi, 1380.0f,
                                                       (position_y + 300.0) -
                                                           static_cast<float>(static_cast<unsigned>(
                                                               selector_random_roll(400))),
                                                       -1, 1, packet, 3);
                        ++count_1;
                        delay_0 = 30 - count_1;
                        if (delay_0 < 15)
                            delay_0 = 15;
                    } else {
                        packet[0] = 0.0f;
                        packet[1] = 120.0f;
                        packet[2] = 1.0f;
                        spawn_owned_object_via_manager(AyaObjectGensouFuubi, -100.0f,
                                                       (position_y + 300.0) -
                                                           static_cast<float>(static_cast<unsigned>(
                                                               selector_random_roll(400))),
                                                       1, 1, packet, 3);
                        ++count_1;
                        delay_0 = 30 - count_1;
                        if (delay_0 < 10)
                            delay_0 = 10;
                    }
                }
            }
            if (sequence_time >= 20 && --delay_2 <= 0 && position_y < 960.0) {
                if (!(count_3 % 2)) {
                    packet[0] =
                        4.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));
                    packet[1] = count_3 + 120.0;
                    packet[2] = 3.0f;
                    spawn_owned_object_via_manager(
                        AyaObjectGensouFuubi, 1380.0f,
                        (static_cast<unsigned>(selector_random_roll(200))) + position_y, -1, 1,
                        packet, 3);
                } else {
                    packet[0] =
                        4.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));
                    packet[1] = count_3 + 120.0;
                    packet[2] = 3.0f;
                    spawn_owned_object_via_manager(
                        AyaObjectGensouFuubi, -100.0f,
                        (static_cast<unsigned>(selector_random_roll(200))) + position_y, 1, 1,
                        packet, 3);
                }
                ++count_3;
                delay_2 = 25 - count_3;
                if (delay_2 < 10)
                    delay_2 = 10;
            }
            if (sequence_time >= 100 && !(sequence_time % 14) && position_y < 960.0) {
                if (!(count_4 % 2)) {
                    packet[0] =
                        4.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));
                    packet[1] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) + 150.0;
                    packet[2] = 2.0f;
                    spawn_owned_object_via_manager(
                        AyaObjectGensouFuubi, 1380.0f,
                        (static_cast<unsigned>(selector_random_roll(200))) + position_y, -1, 1,
                        packet, 3);
                } else {
                    packet[0] =
                        4.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(8)));
                    packet[1] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) + 150.0;
                    packet[2] = 2.0f;
                    spawn_owned_object_via_manager(
                        AyaObjectGensouFuubi, -100.0f,
                        (static_cast<unsigned>(selector_random_roll(200))) + position_y, 1, 1,
                        packet, 3);
                }
                ++count_4;
            }
            if (sequence_time >= 300) {
                packet[0] = 90.0f;
                packet[1] = 30.0f;
                packet[2] = 5.0f;
                spawn_owned_object_via_manager(AyaObjectGensouFuubi, 640.0f, position_y + 100.0, 1,
                                               1, packet, 3);
                packet[0] = -90.0f;
                spawn_owned_object_via_manager(AyaObjectGensouFuubi, 640.0f, position_y + 100.0, 1,
                                               1, packet, 3);
                packet[2] = 4.0f;
                spawn_owned_object_via_manager(AyaObjectGensouFuubi,
                                               attack_state.opponent->position_x,
                                               position_y + 100.0, 1, 1, packet, 3);
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 7) {
            position_x = attack_state.opponent->position_x;
            velocity_y = 40.0;
            if (position_y > 1280.0)
                position_y = 1280.0;
            if (sequence_time >= 40) {
                velocity_y = -30.0;
                acceleration_y = 0.5f;
                next_sequence_block();
                force_camera_center_x(0, attack_state.opponent->position_x);
                force_camera_center_y(0, position_y);
                return;
            }
        }
        if (sequence_index == 8) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(2, 60);
        }
        if (AT_SEQUENCE_START(1)) {
            dispatch_character_wave_handle(21);
            velocity_x = 60.0;
            velocity_y = 16.0;
            acceleration_y = 0.15f;
            float packet[3];
            for (int angle = 0; angle < 360; angle += 36) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
        }
        if (AT_SEQUENCE_START(2)) {
            velocity_x *= 0.25;
            velocity_y = 2.0;
        }
        if (AT_SEQUENCE_START(5)) {
            set_action(FighterStand);
            return;
        }
        if (AT_SEQUENCE_FRAME(0, 3)) {
            pending_time_stop = 40;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 80 * facing, position_y + 130.0, facing,
                        1);
            dispatch_indexed_sequence_window(0, 5, 60);
            advance_secondary_event_effect_cycle();
        }
        return;
    }

    case AyaSpellKamaitachiBailing: {
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            publish_texture_state(2, 60);
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 32 * facing + position_x, position_y + 144.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 1, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 8) {
                float packet[3] = {position_y == 0.0 ? 0.0f : 1.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectKamaitachiBailing, position_x + 0.0,
                                               position_y + 100.0, facing, 1, packet, 3);
                dispatch_character_wave_handle(13);
            }
        }
        return;
    }

    case AyaSpellSarutahikoGuidance: {
        if (!sequence_index || sequence_index == 4 || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2)
            publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (!(sequence_time % 5))
                emit_effect(CommonEffectSmokeB, position_x, 0.0f, facing, -1);
            if (attack_state.collision_result == th105::CollisionGuardContact ||
                attack_state.collision_result == th105::CollisionHitBelowReactionThreshold ||
                classify_fighter_x_boundary()) {
                next_sequence_block();
                velocity_x = -10.0;
                velocity_y = 14.0;
                return;
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_x += 0.15f;
            if (velocity_x > 0.0)
                velocity_x = 0.0;
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 4) {
            velocity_x -= 2.5;
            if (velocity_x < 0.0)
                velocity_x = 0.0;
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 3)) {
            pending_time_stop = 40;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 77 * facing, position_y + 144.0, facing,
                        1);
            dispatch_indexed_sequence_window(0, 3, 60);
            advance_secondary_event_effect_cycle();
        }
        if (AT_SEQUENCE_START(1)) {
            float packet[2] = {0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectSarutahikoGuidance, position_x,
                                           position_y + 45.0, facing, 1, packet, 1);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            set_velocity_polar(0.0f, 40.0f);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && sequence_time > 20)
            select_sequence(4);
        if (AT_SEQUENCE_START(5))
            set_action(FighterStand);
        return;
    }

    case AyaSpellKamaitachiBailing + SpellAirborne: {
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            publish_texture_state(2, 60);
            acceleration_y = 0.6f;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2) {
                pending_time_stop = 40;
                dispatch_indexed_event_member(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 32 * facing + position_x, position_y + 144.0,
                            facing, 1);
                dispatch_indexed_sequence_window(0, 1, 60);
                advance_secondary_event_effect_cycle();
            }
            if (!frame_timer && frame_index == 8) {
                float packet[3] = {position_y == 0.0 ? 0.0f : 1.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(AyaObjectKamaitachiBailing, position_x + 0.0,
                                               position_y + 100.0, facing, 1, packet, 3);
                dispatch_character_wave_handle(13);
            }
        }
        return;
    }

    case AyaSpellSarutahikoGuidance + SpellAirborne: {
        if (sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2)
            publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (!(sequence_time % 5))
                emit_effect(CommonEffectSmokeB, position_x, 0.0f, facing, -1);
            if (attack_state.collision_result == th105::CollisionGuardContact ||
                attack_state.collision_result == th105::CollisionHitBelowReactionThreshold ||
                classify_fighter_x_boundary()) {
                next_sequence_block();
                velocity_x = -10.0;
                velocity_y = 14.0;
                return;
            }
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4 ||
            sequence_index == 5) {
            if (sequence_index == 2 || sequence_index == 3) {
                velocity_x += 0.15f;
                if (velocity_x > 0.0)
                    velocity_x = 0.0;
            }
            velocity_y -= 0.5;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(6);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 3)) {
            pending_time_stop = 40;
            dispatch_indexed_event_member(SystemSoundSpellDeclare);
            emit_effect(CommonEffectSpellCall, position_x - 77 * facing, position_y + 144.0, facing,
                        1);
            dispatch_indexed_sequence_window(0, 3, 60);
            advance_secondary_event_effect_cycle();
        }
        if (AT_SEQUENCE_START(1)) {
            float packet[2] = {0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectSarutahikoGuidance, position_x,
                                           position_y + 45.0, facing, 1, packet, 2);
            if (position_y - stage_surface_height_at_x(this) <= 150.0)
                emit_effect(CommonEffectSmokeB, position_x, stage_surface_height_at_x(this), facing,
                            -1);
            set_velocity_polar(0.0f, 40.0f);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && sequence_time > 20) {
            select_sequence(4);
            velocity_x *= 0.5;
        }
        return;
    }

    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD: {
        resolve_stage_surface_landing_transition();
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 7)) {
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
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_FRAME(0, 3))
            dispatch_indexed_event_member(SystemSoundSwingHeavy);
        return;
    }

    case AyaSarutahikoGuidancePattern: {
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2) {
            if (state_0 == 1) {
                if (count_2 <= 60)
                    ++count_2;
                else {
                    position_y = attack_state.opponent->position_y;
                    facing = -facing;
                    float packet[3] = {0.0f, 35.0f, 0.0f};
                    spawn_owned_object_via_manager(AyaStoryObjectSarutahikoGuidance,
                                                   -960 * facing + 640, position_y, facing, 1,
                                                   packet, 3);
                    dispatch_character_wave_handle(5);
                    state_0 = 2;
                }
            }
            if (state_0 == 3) {
                velocity_x = -60.0;
                if (classify_fighter_x_boundary() == facing) {
                    float packet[3] = {0.0f, 0.0f, 5.0f};
                    spawn_owned_object_via_manager(AyaStoryObjectSarutahikoGuidance,
                                                   position_x - 300 * facing, position_y + 150.0,
                                                   facing, 1, packet, 3);
                    state_0 = 0;
                    select_sequence(3);
                    return;
                }
            }
        }
        if (sequence_index == 3 && state_0 == 1) {
            velocity_x = 10.0;
            velocity_y = -2.0;
            acceleration_y = 0.45f;
            select_sequence(4);
            return;
        }
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (AT_SEQUENCE_START(1)) {
            dispatch_character_wave_handle(5);
            float packet[3] = {0.0f, 35.0f, 0.0f};
            spawn_owned_object_via_manager(AyaStoryObjectSarutahikoGuidance, position_x, position_y,
                                           facing, 1, packet, 3);
        }
        if (AT_SEQUENCE_FRAME(0, 2)) {
            float packet[3] = {0.0f, 0.0f, 5.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           -1, packet, 3);
            packet[2] = 6.0f;
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           -1, packet, 3);
            for (int angle = 0; angle < 480; angle += 60) {
                packet[0] = angle + 45.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
        }
        return;
    }

    case AyaHyouyouSenPatternA: {
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (!frame_timer && frame_index == 8) {
            float packet[3];
            float base;
            switch (g_battle_difficulty) {
            case DifficultyLunatic: {
                base = static_cast<unsigned>(selector_random_roll(360));
                for (float shot = 0.0f; shot < 6.0; shot += 1.0) {
                    packet[0] = shot * 60.0 + base;
                    packet[1] = 10.0f;
                    packet[2] = 3.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, facing, 1, packet, 3);
                }
                for (float shot = 0.0f; shot < 6.0; shot += 1.0) {
                    packet[0] = shot * 60.0 + base;
                    packet[1] = 10.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, facing, 1, packet, 3);
                }
                for (float shot = 0.0f; shot < 6.0; shot += 1.0) {
                    packet[0] = shot * 60.0 + 30.0 + base;
                    packet[1] = 6.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, -facing, 1, packet, 3);
                }
                break;
            }
            case DifficultyHard: {
                base = static_cast<unsigned>(selector_random_roll(360));
                for (float shot = 0.0f; shot < 5.0; shot += 1.0) {
                    packet[0] = shot * 72.0 + base;
                    packet[1] = 10.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, facing, 1, packet, 3);
                }
                for (float shot = 0.0f; shot < 5.0; shot += 1.0) {
                    packet[0] = shot * 72.0 + 36.0 + base;
                    packet[1] = 6.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, -facing, 1, packet, 3);
                }
                break;
            }
            case DifficultyNormal: {
                base = static_cast<unsigned>(selector_random_roll(360));
                for (float shot = 0.0f; shot < 4.0; shot += 1.0) {
                    packet[0] = shot * 90.0 + base;
                    packet[1] = 10.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, facing, 1, packet, 3);
                }
                for (float shot = 0.0f; shot < 4.0; shot += 1.0) {
                    packet[0] = shot * 90.0 + 45.0 + base;
                    packet[1] = 6.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, -facing, 1, packet, 3);
                }
                break;
            }
            case DifficultyEasy: {
                base = static_cast<unsigned>(selector_random_roll(360));
                for (float shot = 0.0f; shot < 3.0; shot += 1.0) {
                    packet[0] = shot * 120.0 + base;
                    packet[1] = 10.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, facing, 1, packet, 3);
                }
                for (float shot = 0.0f; shot < 3.0; shot += 1.0) {
                    packet[0] = shot * 120.0 + 60.0 + base;
                    packet[1] = 6.0f;
                    packet[2] = 0.0f;
                    spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                   position_y + 100.0, -facing, 1, packet, 3);
                }
                break;
            }
            }
            dispatch_character_wave_handle(20);
        }
        return;
    }

    case AyaHyouyouSenPatternB: {
        if (!sequence_index || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            velocity_x *= 0.98f;
            if (velocity_y < 0.0)
                velocity_y = 0.0;
        }
        if (sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (AT_SEQUENCE_START(1)) {
            velocity_y = 17.5;
            velocity_x = static_cast<float>(static_cast<unsigned>(selector_random_roll(10))) - 5.0;
            acceleration_y = 0.5f;
        }
        if (AT_SEQUENCE_START(3))
            zero_velocity_acceleration();
        if (sequence_index == 3 && !frame_timer) {
            if (frame_index == 8) {
                float packet[3];
                float base;
                switch (g_battle_difficulty) {
                case DifficultyLunatic: {
                    base = static_cast<unsigned>(selector_random_roll(360));
                    for (float shot = 0.0f; shot < 6.0; shot += 1.0) {
                        packet[0] = shot * 60.0 + base;
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, facing, 1, packet, 3);
                    }
                    for (float shot = 0.0f; shot < 6.0; shot += 1.0) {
                        packet[0] = shot * 60.0 + base;
                        packet[1] = 10.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, facing, 1, packet, 3);
                    }
                    for (float shot = 0.0f; shot < 6.0; shot += 1.0) {
                        packet[0] = shot * 60.0 + 30.0 + base;
                        packet[1] = 6.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, -facing, 1, packet, 3);
                    }
                    break;
                }
                case DifficultyHard: {
                    base = static_cast<unsigned>(selector_random_roll(360));
                    for (float shot = 0.0f; shot < 5.0; shot += 1.0) {
                        packet[0] = shot * 72.0 + base;
                        packet[1] = 10.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, facing, 1, packet, 3);
                    }
                    for (float shot = 0.0f; shot < 5.0; shot += 1.0) {
                        packet[0] = shot * 72.0 + 36.0 + base;
                        packet[1] = 6.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, -facing, 1, packet, 3);
                    }
                    break;
                }
                case DifficultyNormal: {
                    base = static_cast<unsigned>(selector_random_roll(360));
                    for (float shot = 0.0f; shot < 4.0; shot += 1.0) {
                        packet[0] = shot * 90.0 + base;
                        packet[1] = 10.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, facing, 1, packet, 3);
                    }
                    for (float shot = 0.0f; shot < 4.0; shot += 1.0) {
                        packet[0] = shot * 90.0 + 45.0 + base;
                        packet[1] = 6.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, -facing, 1, packet, 3);
                    }
                    break;
                }
                case DifficultyEasy: {
                    base = static_cast<unsigned>(selector_random_roll(360));
                    for (float shot = 0.0f; shot < 3.0; shot += 1.0) {
                        packet[0] = shot * 120.0 + base;
                        packet[1] = 10.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, facing, 1, packet, 3);
                    }
                    for (float shot = 0.0f; shot < 3.0; shot += 1.0) {
                        packet[0] = shot * 120.0 + 60.0 + base;
                        packet[1] = 6.0f;
                        packet[2] = 0.0f;
                        spawn_owned_object_via_manager(AyaStoryObjectHyouyouSen, position_x,
                                                       position_y + 100.0, -facing, 1, packet, 3);
                    }
                    break;
                }
                }
                dispatch_character_wave_handle(20);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }
        return;
    }

    case AyaToriiTsumujiPattern: {
        resolve_stage_surface_landing_transition();
        if (sequence_index == 1 && sequence_time > 60) {
            next_sequence_block();
            return;
        }
        ADVANCE_TO(FighterStoryIdle);
        if (!sequence_index) {
            if (frame_index <= 4 && !(sequence_time % 3)) {
                angle_0 -= 16.0;
                if (angle_0 <= -180.0)
                    angle_0 += 360.0;
                float packet[3] = {angle_0, 15.0f, 1.0f};
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            if (!frame_timer && frame_index == 6) {
                float packet[3] = {0.0f, 15.0f, 0.0f};
                spawn_owned_object_via_manager(AyaStoryObjectToriiTsumuji, 80 * facing + position_x,
                                               position_y, facing, 1, packet, 3);
                dispatch_character_wave_handle(10);
            }
        }
        return;
    }

    case AyaGensouFuubiPattern: {
        if (!sequence_index || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 1) {
            ++count_1;
            --delay_2;
            if (delay_2 <= 0) {
                interval_4 -= 5;
                if (interval_4 < 10)
                    interval_4 = 10;
                delay_2 = interval_4;
                float packet[3];
                packet[1] = RANDOM_FLOAT(30) + 60.0;
                if (packet[1] >= 90.0)
                    packet[1] = 90.0f;
                packet[2] = 1.0f;
                dispatch_character_wave_handle(22);
                ++count_3;
                if (!(count_3 % 2)) {
                    JITTER_ANGLE(packet, 0);
                    ORBIT_SPAWN(packet, 1680.0, 100, 50.0);
                } else {
                    JITTER_ANGLE(packet, 1);
                    ORBIT_SPAWN(packet, 1680.0, 100, 50.0);
                }
                if (!(count_3 % 3)) {
                    packet[1] = interval_4 + static_cast<double>(interval_4) + 100.0;
                    if (packet[1] >= 100.0)
                        packet[1] = 100.0f;
                    packet[2] = 2.0f;
                    if (static_cast<unsigned>(selector_random_roll(100)) < 50) {
                        JITTER_ANGLE(packet, 0);
                        ORBIT_SPAWN(packet, 1680.0, 300, 150.0);
                    } else {
                        JITTER_ANGLE(packet, 1);
                        ORBIT_SPAWN(packet, 1680.0, 300, 150.0);
                    }
                }
            }
            if (!flag_0) {
                velocity_x = (640.0 - position_x) * 0.2f * facing;
                velocity_y = (250.0 - position_y) * 0.2f;
            }
            if (interval_4 == 10) {
                next_sequence_block();
                count_3 = 0;
                interval_4 = 60;
                return;
            }
        }
        if (sequence_index == 2) {
            if (!(count_1 % 60))
                attack_state.owner_fighter->dispatch_character_wave_handle(10);
            ++count_1;
            --delay_2;
            --delay_3;
            angle_0 = -atan2_degrees(attack_state.opponent->position_y - position_y,
                                     (attack_state.opponent->position_x - position_x) * facing);
            angle_1 += 1.0;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                set_velocity_polar(angle_0, 1.5f);
                break;
            case DifficultyHard:
                set_velocity_polar(angle_0, 1.0f);
                break;
            case DifficultyNormal:
            case DifficultyEasy:
                set_velocity_polar(angle_0, 0.75f);
                break;
            }
            if (!(count_1 % 20)) {
                float packet[3];
                JITTER_ANGLE(packet, 0);
                packet[1] = RANDOM_FLOAT(30) + 60.0;
                packet[2] = 6.0f;
                ORBIT_SPAWN(packet, 1680.0, 100, 50.0);
            }
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                if (!(count_1 % 180)) {
                    dispatch_character_wave_handle(0);
                    float packet[3];
                    WIDE_ANGLE(packet, 0);
                    packet[1] = 30.0f;
                    packet[2] = 9.0f;
                    ORBIT_SPAWN(packet, 600.0, 100, 50.0);
                }
                if (count_1 % 180 == 90) {
                    dispatch_character_wave_handle(0);
                    float packet[3];
                    WIDE_ANGLE(packet, 1);
                    packet[1] = 30.0f;
                    packet[2] = 9.0f;
                    ORBIT_SPAWN(packet, 600.0, 100, 50.0);
                }
                break;
            case DifficultyHard:
                if (!(count_1 % 360)) {
                    dispatch_character_wave_handle(0);
                    float packet[3];
                    WIDE_ANGLE(packet, 0);
                    packet[1] = 30.0f;
                    packet[2] = 9.0f;
                    ORBIT_SPAWN(packet, 600.0, 100, 50.0);
                }
                if (count_1 % 360 == 180) {
                    dispatch_character_wave_handle(0);
                    float packet[3];
                    WIDE_ANGLE(packet, 1);
                    packet[1] = 30.0f;
                    packet[2] = 9.0f;
                    ORBIT_SPAWN(packet, 600.0, 100, 50.0);
                }
                break;
            }
            if (delay_2 <= 0) {
                delay_2 = 10;
                dispatch_character_wave_handle(22);
                float packet[3];
                packet[1] = RANDOM_FLOAT(30) + 120.0;
                packet[2] = 3.0f;
                if (static_cast<unsigned>(selector_random_roll(100)) < 50) {
                    JITTER_ANGLE(packet, 0);
                    ORBIT_SPAWN(packet, 1680.0, 300, 150.0);
                } else {
                    JITTER_ANGLE(packet, 1);
                    ORBIT_SPAWN(packet, 1680.0, 300, 150.0);
                }
            }
            if (!delay_3) {
                interval_4 -= 10;
                if (interval_4 < 5)
                    interval_4 = 5;
                delay_3 = interval_4;
                float packet[3];
                packet[1] = interval_4 + static_cast<double>(interval_4) + 100.0;
                if (packet[1] >= 180.0)
                    packet[1] = 180.0f;
                packet[2] = 2.0f;
                if (static_cast<unsigned>(selector_random_roll(100)) < 50) {
                    JITTER_ANGLE(packet, 0);
                    ORBIT_SPAWN(packet, 1680.0, 300, 150.0);
                } else {
                    JITTER_ANGLE(packet, 1);
                    ORBIT_SPAWN(packet, 1680.0, 300, 150.0);
                }
            }
        }
        ADVANCE_TO(FighterStand);
        if (AT_SEQUENCE_START(1)) {
            delay_2 = 60;
            delay_3 = 60;
            interval_4 = 60;
            angle_1 = 0.0;
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaStoryObjectGensouFuubi, position_x, position_y,
                                           facing, 1, packet, 3);
            packet[2] = 4.0f;
            spawn_owned_object_via_manager(AyaStoryObjectGensouFuubi, position_x,
                                           position_y + 100.0, facing, 1, packet, 3);
            packet[2] = 5.0f;
            spawn_owned_object_via_manager(AyaStoryObjectGensouFuubi, position_x,
                                           position_y + 100.0, facing, 1, packet, 3);
            facing = -1;
            dispatch_character_wave_handle(21);
        }
        return;
    }

    case FighterStorySpellDeclare: {
        ADVANCE_TO(FighterStoryIdle);
        if (AT_SEQUENCE_FRAME(0, 7)) {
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

    case AyaStoryDownburst: {
        advance_frame_and_dispatch();
        if (AT_SEQUENCE_FRAME(0, 5))
            spawn_owned_object_via_manager(AyaObjectTenguDrumEffect, position_x, position_y, facing,
                                           1, 0, 0);
        if (AT_SEQUENCE_START(1))
            facing = attack_state.opponent->facing;
        if (AT_SEQUENCE_START(2)) {
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaStoryObjectDownburst, position_x, position_y, facing,
                                           1, packet, 3);
            for (int angle = 0; angle < 360; angle += 60) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            dispatch_character_wave_handle(5);
        }
        return;
    }

    case FighterStoryEntranceLeap: {
        if (!sequence_index) {
            velocity_y -= 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                dispatch_indexed_event_member(SystemSoundLand);
                select_sequence(1);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        ADVANCE_TO(FighterStoryIdle);
        return;
    }

    case FighterStoryEntrance: {
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            position_x = 480.0;
            publish_battle_layout_scalar(5.0f);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           1, packet, 3);
            dispatch_character_wave_handle(15);
            for (int angle = 0; angle < 360; angle += 60) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterStand);
        return;
    }

    case FighterStoryAltEntrance: {
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            position_x = 800.0;
            publish_battle_layout_scalar(5.0f);
            float packet[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y, facing,
                                           1, packet, 3);
            dispatch_character_wave_handle(15);
            for (int angle = 0; angle < 360; angle += 60) {
                packet[0] = angle + 30.0;
                packet[1] = 15.0f;
                packet[2] = 1.0f;
                if (packet[0] >= 0.0f && packet[0] <= 180.0f)
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, 1, packet, 3);
                else
                    spawn_owned_object_via_manager(AyaObjectTenguDownburst, position_x, position_y,
                                                   facing, -1, packet, 3);
            }
            select_sequence(2);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        ADVANCE_TO(FighterStoryIdle);
        return;
    }

    default:
        update_common_action_state();
        return;
    }
    advance_frame_and_dispatch();
}
