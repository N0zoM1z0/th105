#include "input/InputButtonIndex.hpp"
#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"

using namespace th105;

// 0x00598990: per-frame behaviour of Suika's current action.

__forceinline bool Suika::entry(short seq)
{
    return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
}

__forceinline void Suika::dash_dust(bool reverse)
{
    emit_effect(CommonEffectDashLineAlternate,
                position_x + 50.0 - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
}

__forceinline void Suika::dash_effects(bool reverse, double height, bool ahead)
{
    emit_effect(
        CommonEffectDashRing, ahead ? static_cast<float>(80 * facing + position_x) : position_x,
        position_y + height,
        reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
    emit_effect(CommonEffectDashBurst, position_x, position_y + height,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    play_shared_sound(SystemSoundDash);
}

__forceinline void Suika::decelerate(double step, bool clear)
{
    velocity_x -= step;
    if (velocity_x < 0.0f) {
        velocity_x = 0.0f;
        if (clear)
            carry_dash_momentum = 0;
    }
}

__forceinline void Suika::spawn_offset(int object, int xoff, double height, float *params,
                                       int count, int layer)
{
    spawn_owned_object_via_manager(object,
                                   xoff == 0  ? position_x
                                   : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                                              : static_cast<float>(xoff * facing + position_x),
                                   height == 0.0  ? position_y
                                   : height < 0.0 ? static_cast<float>(position_y - (-height))
                                                  : static_cast<float>(position_y + height),
                                   facing, layer, params, count);
}

__forceinline void Suika::idle_motion()
{
    if (!carry_dash_momentum) {
        zero_velocity_acceleration();
    } else {
        if (velocity_x > 0.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
        if (velocity_x < 0.0f) {
            velocity_x += 0.5;
            if (velocity_x > 0.0f) {
                zero_velocity_acceleration();
                carry_dash_momentum = 0;
            }
        }
    }
}

__forceinline void Suika::ground_face()
{
    if (position_x > attack_state.opponent->position_x)
        facing = -1;
    if (position_x < attack_state.opponent->position_x)
        facing = 1;
}

__forceinline void Suika::aim_short(short low, short high)
{
    float dx = (attack_state.opponent->position_x - position_x) * facing;
    tilt_2 = -(static_cast<int>(atan2_degrees(attack_state.opponent->position_y - position_y, dx)));
    if (tilt_2 < low)
        tilt_2 = low;
    if (tilt_2 > high)
        tilt_2 = high;
}

__forceinline void Suika::aim_float(float minimum, float maximum)
{
    float dx = (attack_state.opponent->position_x - position_x) * facing;
    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx);
    if (angle_2 < minimum)
        angle_2 = minimum;
    if (angle_2 > maximum)
        angle_2 = maximum;
}

__forceinline void Suika::release_fragments_jirei_mitsu()
{
    flag_1 = 1;
    float params[3];
    params[SpawnParamVariant] = 1.0f;
    float n = 0.0f;
    do {
        params[SpawnParamHeading] =
            (n * 60.0 - 20.0) + static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
        params[SpawnParamSpeed] =
            static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
            side_0 = -1;
        else
            side_0 = 1;
        spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3, side_0);
        n += 1.0;
    } while (n < 6.0f);
}

__forceinline void Suika::impact_fragments_jirei_mitsu()
{
    float params[3] = {0.0f, 0.0f, 0.0f};
    spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3);
    params[SpawnParamVariant] = 2.0f;
    spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3, -1);
    params[SpawnParamVariant] = 1.0f;
    float n = 0.0f;
    do {
        params[SpawnParamHeading] =
            (n * 60.0 - 20.0) + static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
        params[SpawnParamSpeed] =
            static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
            side_0 = -1;
        else
            side_0 = 1;
        spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3, side_0);
        n += 1.0;
    } while (n < 6.0f);
}

__forceinline void Suika::mist_enmu()
{
    float params[3];
    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
    params[SpawnParamSpeed] =
        static_cast<float>(static_cast<unsigned>(selector_random_roll(5))) + 5.0;
    params[SpawnParamVariant] = 5.0f;
    spawn_owned_object_via_manager(
        SuikaObjectEnmu, (static_cast<unsigned>(selector_random_roll(60))) + position_x - 30.0,
        (static_cast<unsigned>(selector_random_roll(60))) + position_y + 30.0, facing, 1, params,
        3);
}

__forceinline void Suika::steer_cloud(double rate)
{
    velocity_x += facing * (input_horizontal * rate);
    velocity_y -= input_vertical * rate;
    if (velocity_x > 10.0f)
        velocity_x = 10.0f;
    if (velocity_x < -10.0f)
        velocity_x = -10.0f;
    if (velocity_y > 10.0f)
        velocity_y = 10.0f;
    if (velocity_y < -10.0f)
        velocity_y = -10.0f;
}

__forceinline void Suika::suiki_a_burst(bool air, bool phase)
{
    if (count_0 > 0 && (sequence_index == 2 || sequence_index == 3)) {
        if (count_0 % 4 == 1) {
            if (phase)
                charge_card_gauge(10);
            attack_state.collision_result = th105::CollisionHitConfirm;
            aim_short(-10, 10);
            play_character_sound(9);
            if (!air)
                emit_effect(CommonEffectSmokeD, position_x, position_y, facing, -1);
            if (air ? flag_4 == 1 : button_held == 1) {
                double base = tilt_2 + 30.0;
                float params[3];
                params[SpawnParamHeading] = base - static_cast<float>(mt19937_next_u32() % 60u);
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = static_cast<unsigned>(selector_random_roll(4));
                spawn_offset(SuikaObjectSuikiA, 44, 85.0, params, 3);
            } else {
                double base = tilt_2 + 30.0;
                float params[3];
                params[SpawnParamHeading] = base - static_cast<float>(mt19937_next_u32() % 60u);
                params[SpawnParamSpeed] = 15.0f;
                params[SpawnParamVariant] = static_cast<unsigned>(selector_random_roll(4));
                spawn_offset(SuikaObjectSuikiA, 44, 85.0, params, 3);
            }
        }
        ++count_0;
    }
}

__forceinline void Suika::spell_flash(int xoff, double height, int window)
{
    request_time_stop(40);
    play_shared_sound(SystemSoundSpellDeclare);
    emit_effect(CommonEffectSpellCall,
                xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                : xoff   ? static_cast<float>(xoff * facing + position_x)
                         : position_x,
                position_y + height, facing, 1);
    use_hand_card(0, window, 60);
    advance_weather_forecast();
}

__forceinline void Suika::sync_grab_peer()
{
    attack_state.opponent->position_x = facing * (velocity_x + 45.0) + position_x;
    attack_state.opponent->position_y = position_y + 120.0 + velocity_y;
}

__forceinline void Suika::pose_grab_peer(float rotation, int xoff, double height)
{
    attack_state.opponent->rotation_z = rotation;
    attack_state.opponent->position_x =
        xoff < 0 ? (position_x - (-xoff * facing)) : (xoff * facing + position_x);
    attack_state.opponent->position_y = position_y + height;
}

__forceinline void Suika::ending_smoke_story_carrier()
{
    float params[3];
    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
    params[SpawnParamSpeed] =
        static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                           0.1f) +
        6.0;
    params[SpawnParamVariant] = 1.0f;
    spawn_offset(FighterObjectStoryCarrier, 0, 100.0, params, 3);
}

__forceinline void Suika::ending_fragments_jirei_mitsu()
{
    float params[3];
    float n = 0.0f;
    do {
        params[SpawnParamHeading] =
            (n * 36.0 - 20.0) + static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
        params[SpawnParamSpeed] =
            static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
        params[SpawnParamVariant] = 1.0f;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
            side_0 = -1;
        else
            side_0 = 1;
        spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3, side_0);
        n += 1.0;
    } while (n < 10.0f);
}

__forceinline void Suika::burst_story_carrier()
{
    float n = 0.0f;
    float params[3];
    do {
        params[SpawnParamVelocityX0] =
            (n * 45.0 - 20.0) + static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
        params[SpawnParamVelocityY1] =
            static_cast<float>(static_cast<unsigned>(selector_random_roll(13))) + 12.0;
        params[SpawnParamVariant] = 0.0f;
        spawn_offset(FighterObjectStoryCarrier, 0, 100.0, params, 3);
        n += 1.0;
    } while (n < 8.0f);
}

__forceinline void Suika::orbit_particle_story_mou_mou_mei_mu()
{
    float params[3];
    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
    params[SpawnParamSpeed] = static_cast<unsigned>(selector_random_roll(120));
    params[SpawnParamVariant] = 1.0f;
    spawn_owned_object_via_manager(
        SuikaStoryObjectMouMouMeiMu,
        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) *
                params[SpawnParamSpeed] +
            position_x,
        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) *
                params[SpawnParamSpeed] +
            position_y,
        facing, 1, params, 3);
}

__forceinline void Suika::shot_particle_story_mou_mou_mei_mu()
{
    float params[3];
    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
    params[SpawnParamSpeed] = 0.0f;
    params[SpawnParamVariant] = 4.0f;
    float radius = static_cast<unsigned>(selector_random_roll(120));
    spawn_owned_object_via_manager(
        SuikaStoryObjectMouMouMeiMu,
        lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * radius + position_x,
        lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * radius + position_y,
        facing, 1, params, 3);
}

__forceinline void Suika::moving_grab_pose(float rotation, double xoff, double height)
{
    attack_state.opponent->rotation_z = rotation;
    attack_state.opponent->position_x = facing * (velocity_x + xoff) + position_x;
    if (height == 0.0)
        attack_state.opponent->position_y = velocity_y + position_y;
    else
        attack_state.opponent->position_y = (position_y + height) + velocity_y;
}

__forceinline void Suika::moving_grab_vertical()
{
    attack_state.opponent->rotation_z = 0.0f;
    double offset = velocity_x * (-30.0);
    attack_state.opponent->position_x = offset * facing + position_x;
    attack_state.opponent->position_y = position_y + 110.0 + velocity_y;
    attack_state.opponent->set_action(FighterHeldArmsOut);
}

__forceinline void Suika::grab_impact_effect(int object, int xoff)
{
    emit_effect(object, xoff * facing + position_x, position_y + 10.0, facing, 1);
}

__forceinline void Suika::giant_ring_story_missing_purple_power_a(float *params, float count,
                                                                  double spacing, float speed,
                                                                  int xoff)
{
    float n = 0.0f;
    do {
        params[SpawnParamHeading] =
            (n * spacing - 20.0) +
            static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
        params[SpawnParamSpeed] = speed;
        params[SpawnParamVariant] = 2.0f;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
            side_0 = -1;
        else
            side_0 = 1;
        spawn_offset(SuikaStoryObjectMissingPurplePowerA, xoff, 0.0, params, 3,
                     static_cast<unsigned char>(side_0));
        n += 1.0;
    } while (n < count);
}

__forceinline void Suika::giant_ring_story_missing_purple_power_b(int object, float *params,
                                                                  float count, double spacing,
                                                                  float speed, int xoff)
{
    float n = 0.0f;
    do {
        params[SpawnParamHeading] =
            (n * spacing - 20.0) +
            static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
        params[SpawnParamSpeed] = speed;
        params[SpawnParamVariant] = 2.0f;
        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
            side_0 = -1;
        else
            side_0 = 1;
        spawn_offset(object, xoff, 0.0, params, 3, static_cast<unsigned char>(side_0));
        n += 1.0;
    } while (n < count);
}

__forceinline void Suika::update_oriented_velocity()
{
    set_velocity_polar(angle_2, speed_1);
}

void Suika::update_action()
{
    default_center_x = 0;
    default_center_y = 80;
    if (spirit_drain_ticks > 0) {
        --spirit_drain_ticks;
        if (attack_state.opponent->attack_state.health <= 0 || attack_state.health <= 0)
            spirit_drain_ticks = 0;
        attack_state.opponent->consume_spirit(2, 30);
    }
    if (giant_form_ticks > 0) {
        --giant_form_ticks;
        if (attack_state.opponent->attack_state.health <= 0 || attack_state.health <= 0)
            giant_form_ticks = 0;
        damage_taken_multiplier *= 0.5;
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
        velocity_x = 5.5f;
        break;
    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -5.5f;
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
        advance_animation();
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.75f;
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
        advance_animation();
        if (entry(1)) {
            velocity_x = 8.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.75f;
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
        advance_animation();
        if (entry(1)) {
            velocity_x = -8.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
        }
        return;
    case FighterFall:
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
        if (advance_animation()) {
            if (!input_vertical)
                set_action(FighterStand);
            else
                set_action(FighterCrouch);
        }
        return;
    case FighterGetUpForward:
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
        if (entry(1))
            velocity_x = 11.0f;
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 2)
                return;
            zero_velocity_acceleration();
        }
        if (sequence_index == 2 && frame_index == 5 && !frame_timer)
            ground_face();
        return;
    case FighterGetUpBack:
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
        if (entry(1))
            velocity_x = -11.0f;
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 2)
                return;
            zero_velocity_acceleration();
        }
        if (sequence_index == 2 && frame_index == 5 && !frame_timer)
            ground_face();
        return;
    case FighterGetUp:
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
        if (!frame_timer && frame_index == 11)
            ground_face();
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            if (input_vertical < 0) {
                if (input_horizontal * facing > 0)
                    set_action(FighterDashHighJumpForward);
                else
                    set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if (input_horizontal * facing <= 0 || count_0 > 60) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            velocity_x = 10.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(true);
            ++count_0;
            if ((input_horizontal * facing >= 0 && count_0 >= 10) || count_0 > 60) {
                set_action(SuikaDashSlide);
                return;
            }
        }
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            velocity_x = -10.0f;
            dash_effects(true, 80.0, true);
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
        if (sequence_index == 1 && sequence_time >= 16) {
            next_sequence_block();
            face_opponent_and_flip_horizontal_velocity();
            return;
        }
        advance_animation();
        if (!sequence_index && !frame_timer && frame_index == 2) {
            work_short_0 = 0;
            velocity_x = 11.0f;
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
        if (sequence_index < 2 && sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index == 1 && sequence_time >= 16) {
            next_sequence_block();
            face_opponent_and_flip_horizontal_velocity();
            return;
        }
        advance_animation();
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_x = -11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        if (entry(3))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        decelerate(0.5, true);
        if (advance_animation()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        return;
    case SuikaDashSlide:
        resolve_stage_surface_landing_transition();
        velocity_x += 0.5;
        if (velocity_x > 0.0f) {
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 21.0f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterHighJumpForward:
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = 10.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterHighJumpBack:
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = -10.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.7f;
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = 3.0f;
            velocity_y = 19.0f;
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = 10.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterFlight: {
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (entry(1))
            play_shared_sound(SystemSoundDash);
        if (entry(6)) {
            set_action(FighterFall);
            return;
        }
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
                turn_2 -= 360;
            if (turn_2 < -180)
                turn_2 += 360;
            // The flight speeds are 1.5 and 0.5, with separate branches.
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
            if (position_y > 680.0f && velocity_y > 0.0f)
                velocity_y = 0.0f;
            speed_0 += 0.3f;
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
            // The gate is tested twice with no write or call between.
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
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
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
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 21.0f;
            acceleration_y = 0.75f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = 10.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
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
        }
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (entry(1)) {
            velocity_x = -10.0f;
            velocity_y = 16.0f;
            acceleration_y = 0.7f;
            carry_dash_momentum = 0;
            emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);
        }
        return;
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * facing <= 0 && count_0 > 9) || count_0 > 60) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            velocity_x = 5.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundBorderEscapeBack:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(true);
            ++count_0;
            if ((input_horizontal * facing >= 0 && count_0 >= 10) || count_0 > 60) {
                set_action(SuikaDashSlide);
                return;
            }
        }
        if (!sequence_index && frame_index == 3 && !frame_timer) {
            velocity_x = -10.0f;
            dash_effects(true, 80.0, true);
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
        if (sequence_index < 2 && sequence_time % 5 == 0)
            dash_dust(true);
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_x = -11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        if (entry(3))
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
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            work_short_0 = 0;
            velocity_x = 11.0f;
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
        decelerate(0.5, true);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3)
            velocity_x = 4.0f;
        if (!frame_timer && frame_index == 4) {
            play_shared_sound(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (!input_a)
            button_held = 0;
        decelerate(0.5, true);
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 43 * facing, position_y + 150.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 6) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 2)
                velocity_x = 10.0f;
            if (!frame_timer && frame_index == 4) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!input_a)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 16 * facing, position_y + 135.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 6) {
                play_character_sound(0);
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(SuikaObjectMelee, 0, 0.0, params, 3);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 4) {
            play_character_sound(0);
            float params[3] = {0.0f, 0.0f, 3.0f};
            spawn_offset(SuikaObjectMelee, 0, 0.0, params, 3);
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (!input_a)
            button_held = 0;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_animation())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                play_shared_sound(SystemSoundSwingMedium);
                velocity_x = 8.0f;
                carry_dash_momentum = 0;
            }
            if (frame_index >= 3)
                decelerate(0.8f, false);
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 2) {
                play_character_sound(1);
                shake_camera(5.0f);
                float params[3] = {0.0f, 0.0f, 4.0f};
                spawn_offset(SuikaObjectMelee, 175, 85.0, params, 3);
                params[SpawnParamHeading] = -10.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(SuikaObjectMelee, 175, 85.0, params, 3);
                velocity_x = 9.5f;
                carry_dash_momentum = 0;
            }
            if (frame_index >= 2)
                decelerate(0.5, false);
        }
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!input_a)
            button_held = 0;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_animation())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (frame_index >= 6)
                decelerate(0.5, false);
            if (!frame_timer && frame_index == 4) {
                if (button_held) {
                    next_sequence_block();
                    emit_effect(CommonEffectShockwave, 34 * facing + position_x, position_y + 40.0,
                                facing, 1);
                    return;
                }
                velocity_x = 15.0f;
                carry_dash_momentum = 0;
                play_shared_sound(SystemSoundSwingHeavy);
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 3)
                decelerate(0.5, false);
            if (!frame_timer && frame_index == 1) {
                velocity_x = 22.5f;
                carry_dash_momentum = 0;
                play_shared_sound(SystemSoundSwingHeavy);
            }
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 16)
            decelerate(0.6f, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            play_shared_sound(SystemSoundSwingMedium);
        if (!frame_timer && frame_index == 16) {
            play_shared_sound(SystemSoundSwingHeavy);
            attack_state.collision_result = 0;
        }
        return;
    case FighterAirAttackA:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 5)
            play_shared_sound(SystemSoundSwingMedium);
        return;
    case FighterAirAttack6A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            return;
        }
        if (frame_index >= 3) {
            velocity_x += 0.2f;
            if (velocity_x > -2.0f)
                velocity_x = -2.0f;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            play_character_sound(1);
            shake_camera(5.0f);
            float params[3] = {0.0f, 0.0f, 1.0f};
            spawn_offset(SuikaObjectMelee, 154, 62.0, params, 3);
            params[SpawnParamHeading] = 10.0f;
            params[SpawnParamVariant] = 2.0f;
            spawn_offset(SuikaObjectMelee, 154, 62.0, params, 3);
            velocity_x = -12.5f;
            velocity_y = 6.0f;
            acceleration_y = 0.5f;
        }
        return;
    case FighterAirAttack2A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            velocity_y = 0.0f;
            acceleration_y = 0.0f;
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_time) {
            if (frame_timer)
                return;
            if (!frame_index && sequence_index == 1) {
                set_action(FighterFall);
                return;
            }
        }
        if (!frame_timer && frame_index == 6) {
            velocity_x = -4.0f;
            velocity_y = 7.0f;
            acceleration_y = 0.5f;
            play_shared_sound(SystemSoundSwingHeavy);
        }
        return;
    case FighterAirAttack8A:
        if (!input_a)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5) {
                if (velocity_y < 0.0f)
                    velocity_y = 0.0f;
                acceleration_y = -0.2f;
            }
            if (!sequence_index) {
                if (frame_timer)
                    return;
                if (frame_index == 5 || frame_index == 7 || frame_index == 9 || frame_index == 11) {
                    play_shared_sound(SystemSoundSwingLight);
                    attack_state.collision_result = 0;
                    attack_state.remaining_hits = 1;
                }
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirDiveAttack:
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
                play_shared_sound(SystemSoundSwingLight);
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
                velocity_x *= 0.5;
            }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                set_action(FighterFall);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterFall);
        return;
    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index > 1)
            decelerate(2.0, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5) {
            play_shared_sound(SystemSoundSwingMedium);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index > 3)
            decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 3) {
            carry_dash_momentum = 0;
            velocity_x = 16.5f;
        }
        if (!frame_timer && frame_index == 6)
            velocity_x = 0.0f;
        if (!frame_timer && frame_index == 6)
            play_shared_sound(SystemSoundSwingHeavy);
        return;
    case FighterAttackAAAA:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(3);
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
            }
        }
        if (sequence_index == 3)
            decelerate(0.8f, true);
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            play_shared_sound(SystemSoundSwingHeavy);
            velocity_x = 15.0f;
            velocity_y = 6.0f;
            acceleration_y = 0.9f;
        }
        return;
    case SuikaLeapAttack:
        if (frame_index >= 7)
            velocity_y -= acceleration_y;
        else
            velocity_y = velocity_y - 0.5;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!frame_timer && frame_index == 4)
            play_shared_sound(SystemSoundSwingMedium);
        return;
    case SuikaRollAttack:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            acceleration_y = 0.0f;
            velocity_y = 0.0f;
            return;
        }
        switch (sequence_index) {
        case 1: {
            if (attack_state.collision_result && attack_state.remaining_hits > 0) {
                ++count_0;
                if (count_0 > 5) {
                    count_0 = 0;
                    attack_state.collision_result = 0;
                }
            }
            if (sequence_time % 6 == 0)
                play_shared_sound(SystemSoundSwingMedium);
            if (sequence_time >= 25) {
                next_sequence_block();
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                velocity_y = 10.0f;
                velocity_x = 7.0f;
                acceleration_y = 0.75f;
                return;
            }
        } break;
        case 2: {
            if (!frame_timer && frame_index == 2)
                play_shared_sound(SystemSoundSwingHeavy);
        } break;
        case 3:
            if (sequence_time == 45) {
                set_action(FighterFall);
                return;
            }
            break;
        }
        if (advance_animation())
            set_action(FighterFall);
        if (entry(4))
            acceleration_y = 0.5f;
        return;
    case FighterShotB:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 40 * facing, position_y + 70.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 6) {
                float params[3] = {15.0f, 10.0f, 0.0f};
                spawn_offset(SuikaObjectShotB, 85, 100.0, params, 3);
                consume_spirit(200, 45);
                charge_card_gauge(30);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
        }
        if (sequence_index == 1 && !frame_timer &&
            (frame_index == 3 || frame_index == 8 || frame_index == 13)) {
            if (frame_index == 3) {
                consume_spirit(200, 45);
                charge_card_gauge(30);
            }
            float params[3] = {15.0f, 10.0f, 0.0f};
            spawn_offset(SuikaObjectShotB, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(2);
        }
        return;
    case FighterShot6B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            consume_spirit(200, 45);
            charge_card_gauge(30);
            aim_float(-20.0f, 20.0f);
            float params[3] = {angle_2, 30.0f, 3.0f};
            spawn_offset(SuikaObjectShotB, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(3);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            consume_spirit(200, 45);
            charge_card_gauge(30);
            aim_float(-20.0f, 20.0f);
            float params[3] = {angle_2, 30.0f, 3.0f};
            spawn_offset(SuikaObjectShotB, 85, 100.0, params, 3);
            params[SpawnParamHeading] = angle_2 + 10.0;
            spawn_offset(SuikaObjectShotB, 85, 100.0, params, 3);
            params[SpawnParamHeading] = angle_2 - 10.0;
            spawn_offset(SuikaObjectShotB, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(3);
        }
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_animation())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, 28 * facing + position_x, position_y + 57.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 3) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 4) {
                consume_spirit(200, 45);
                charge_card_gauge(30);
                play_character_sound(1);
                emit_effect(CommonEffectGroundBound, 198 * facing + position_x, 0.0f, facing, -1);
                shake_camera(4.0f);
            }
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 1)
                velocity_x = 10.0f;
            if (!frame_timer && frame_index == 2) {
                play_shared_sound(SystemSoundSwingHeavy);
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 3) {
                velocity_x = 0.0f;
                play_character_sound(1);
                consume_spirit(200, 45);
                charge_card_gauge(30);
                emit_effect(CommonEffectGroundBound, 198 * facing + position_x, 0.0f, facing, -1);
                shake_camera(7.0f);
                float params[3] = {0.0f, 0.0f, 7.0f};
                spawn_offset(SuikaObjectShotB, 210, 0.0, params, 3);
                float n = 0.0f;
                do {
                    params[SpawnParamHeading] =
                        (n * 60.0 - 20.0) +
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
                    params[SpawnParamVariant] = 1.0f;
                    if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                        side_0 = -1;
                    else
                        side_0 = 1;
                    spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3, side_0);
                    n += 1.0;
                } while (n < 6.0f);
            }
            decelerate(0.7f, false);
        }
        return;
    case FighterAirShotB:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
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
                emit_effect(CommonEffectShockwave, position_x - 35 * facing, position_y + 80.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 45);
                charge_card_gauge(30);
                float params[3] = {15.0f, 10.0f, 0.0f};
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3 || frame_index == 8 || frame_index == 13) {
                if (frame_index == 3) {
                    consume_spirit(200, 45);
                    charge_card_gauge(30);
                }
                float params[3] = {15.0f, 10.0f, 0.0f};
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 16)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot6B:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 45);
                charge_card_gauge(30);
                aim_float(-20.0f, 20.0f);
                float params[3] = {angle_2, 30.0f, 3.0f};
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(3);
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3) {
                consume_spirit(200, 45);
                charge_card_gauge(30);
                aim_float(-20.0f, 20.0f);
                float params[3] = {angle_2, 30.0f, 3.0f};
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                params[SpawnParamHeading] = angle_2 + 10.0;
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                params[SpawnParamHeading] = angle_2 - 10.0;
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(3);
            }
            if (!frame_timer && frame_index == 6)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot2B:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held) {
                next_sequence_block();
                emit_effect(CommonEffectShockwave, position_x - 40 * facing, position_y + 70.0,
                            facing, 1);
                return;
            }
            if (!frame_timer && frame_index == 6) {
                consume_spirit(200, 45);
                charge_card_gauge(30);
                float params[3] = {15.0f, 10.0f, 0.0f};
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3 || frame_index == 8 || frame_index == 13) {
                if (frame_index == 3) {
                    consume_spirit(200, 45);
                    charge_card_gauge(30);
                }
                float params[3] = {15.0f, 10.0f, 0.0f};
                spawn_offset(SuikaObjectShotB, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 16)
                acceleration_y = 0.5f;
        }
        return;
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        if (frame_index >= 9)
            velocity_x -= 0.7f;
        else {
            velocity_x -= 0.5;
            if (velocity_x < 10.0f)
                velocity_x = 10.0f;
        }
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 4)
                velocity_x = 15.0f;
            if (!frame_timer) {
                if (frame_index == 6)
                    play_shared_sound(SystemSoundSwingHeavy);
                if (!frame_timer && (frame_index == 7 || frame_index == 8 || frame_index == 9))
                    attack_state.collision_result = 0;
            }
        }
        return;
    case FighterAirShot4B:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (advance_animation())
            set_action(FighterFall);
        return;
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float params[3] = {10.0f, 8.0f, 0.0f};
            spawn_offset(SuikaObjectShotC, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(2);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float params[3] = {10.0f, 8.0f, 0.0f};
            spawn_offset(SuikaObjectShotC, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(2);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float params[3] = {30.0f, 8.0f, 0.0f};
            spawn_offset(SuikaObjectShotC, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(2);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float params[3] = {30.0f, 8.0f, 0.0f};
            spawn_offset(SuikaObjectShotC, 85, 100.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(2);
        }
        return;
    case FighterShot2C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterCrouch);
        if (entry(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float params[3] = {10.0f, 17.5f, 0.0f};
            spawn_offset(SuikaObjectShotC, 18, 88.0, params, 3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(2);
        }
        return;
    case FighterAirShotC:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 6) {
                consume_spirit(200, 60);
                charge_card_gauge(50);
                float params[3] = {10.0f, 8.0f, 0.0f};
                spawn_offset(SuikaObjectShotC, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3) {
                consume_spirit(200, 60);
                charge_card_gauge(50);
                float params[3] = {10.0f, 8.0f, 0.0f};
                spawn_offset(SuikaObjectShotC, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot6C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 6) {
                consume_spirit(200, 60);
                charge_card_gauge(50);
                float params[3] = {30.0f, 8.0f, 0.0f};
                spawn_offset(SuikaObjectShotC, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3) {
                consume_spirit(200, 60);
                charge_card_gauge(50);
                float params[3] = {30.0f, 8.0f, 0.0f};
                spawn_offset(SuikaObjectShotC, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot2C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1) || entry(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 6) {
                consume_spirit(200, 60);
                charge_card_gauge(50);
                float params[3] = {10.0f, 0.0f, 0.0f};
                spawn_offset(SuikaObjectShotC, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3) {
                consume_spirit(200, 60);
                charge_card_gauge(50);
                float params[3] = {10.0f, 0.0f, 0.0f};
                spawn_offset(SuikaObjectShotC, 50, 100.0, params, 3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(2);
            }
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.5f;
        }
        return;
    case FighterDashShotC:
        if (!sequence_index || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 2 && sequence_time % 15 == 0)
            play_shared_sound(SystemSoundSwingMedium);
        if (sequence_index < 5) {
            velocity_y -= acceleration_y;
            if ((sequence_index == 1 || sequence_index == 2) &&
                attack_state.collision_result != 0 &&
                attack_state.collision_result != th105::CollisionReversalContact) {
                select_sequence(3);
                velocity_x = -3.0f;
                velocity_y = 13.0f;
                acceleration_y = 0.75f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                return;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (sequence_index == 5) {
            if (velocity_x > 0.0f) {
                velocity_x -= 1.0;
                if (velocity_x < 0.0f)
                    velocity_x = 0.0f;
            }
            if (velocity_x < 0.0f) {
                velocity_x += 1.0;
                if (velocity_x > 0.0f)
                    velocity_x = 0.0f;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            velocity_x = 12.0f;
            velocity_y = 9.0f;
            acceleration_y = 0.5f;
        }
        return;
    case SuikaSkillYoukiMitsu:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(3) || entry(4)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 1) {
            if (count_0 >= 14 && (!button_held || count_0 >= 120)) {
                if (skill_levels[SuikaLevelYoukiMitsu] <= 1) {
                    next_sequence_block();
                    return;
                }
                if (skill_levels[SuikaLevelYoukiMitsu] == 2 ||
                    skill_levels[SuikaLevelYoukiMitsu] == 3) {
                    select_sequence(3);
                    return;
                }
                if (skill_levels[SuikaLevelYoukiMitsu] >= 4) {
                    select_sequence(4);
                    return;
                }
            }
            if (count_0 == 30) {
                emit_effect(CommonEffectShockwave, position_x - 5 * facing, position_y + 90.0,
                            facing, 1);
                flag_1 = 1;
            }
            ++count_0;
        }
        if ((sequence_index == 2 || sequence_index == 3 || sequence_index == 4) && !frame_timer &&
            frame_index == 2) {
            if (flag_1 == 1) {
                float params[4] = {0.0f, 25.0f, 0.0f, 120.0f};
                spawn_offset(SuikaObjectYoukiMitsu, 140, 70.0, params, 4);
                emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y, facing, -1);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                play_character_sound(10);
                shake_camera(12.0f);
            } else {
                float params[4] = {0.0f, 8.0f, 0.0f,
                                   skill_levels[SuikaLevelYoukiMitsu] * 5.0 + 15.0};
                spawn_offset(SuikaObjectYoukiMitsu, 140, 70.0, params, 4);
                emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y, facing, -1);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                play_character_sound(10);
                shake_camera(8.0f);
            }
        }
        return;
    case SuikaSkillYoukiMitsu + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(3)) {
            set_action(FighterStand);
            return;
        }
        if (entry(4)) {
            set_action(FighterStand);
            return;
        }
        if (sequence_index == 1) {
            if (count_0 >= 14 && (!button_held || count_0 >= 120)) {
                if (skill_levels[SuikaLevelYoukiMitsu] <= 1) {
                    next_sequence_block();
                    return;
                }
                if (skill_levels[SuikaLevelYoukiMitsu] == 2 ||
                    skill_levels[SuikaLevelYoukiMitsu] == 3) {
                    select_sequence(3);
                    return;
                }
                if (skill_levels[SuikaLevelYoukiMitsu] >= 4) {
                    select_sequence(4);
                    return;
                }
            }
            if (count_0 == 30) {
                emit_effect(CommonEffectShockwave, 13 * facing + position_x, position_y + 142.0,
                            facing, 1);
                flag_1 = 1;
            }
            ++count_0;
        }
        if ((sequence_index == 2 || sequence_index == 3 || sequence_index == 4) && !frame_timer &&
            frame_index == 4) {
            if (flag_1 == 1) {
                float params[4] = {-60.0f, 25.0f, 4.0f, 120.0f};
                spawn_offset(SuikaObjectYoukiMitsu, 80, 166.0, params, 4);
                emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y, facing, -1);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                play_character_sound(10);
                shake_camera(12.0f);
            } else {
                float params[4] = {-60.0f, 8.0f, 4.0f,
                                   skill_levels[SuikaLevelYoukiMitsu] * 5.0 + 15.0};
                spawn_offset(SuikaObjectYoukiMitsu, 80, 166.0, params, 4);
                emit_effect(CommonEffectSmokeA, 200 * facing + position_x, position_y, facing, -1);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                play_character_sound(10);
                shake_camera(8.0f);
            }
        }
        return;
    case SuikaSkillGanKiDama:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 7.0f};
            spawn_offset(SuikaObjectGanKiDama, -10, 250.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 1) {
            if (count_0 >= 0 && (!button_held || count_0 >= 180)) {
                next_sequence_block();
                return;
            }
            ++count_0;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 2)
            release_fragments_jirei_mitsu();
        return;
    case SuikaSkillGanKiDama + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 7.0f};
            spawn_offset(SuikaObjectGanKiDama, -10, 250.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 1) {
            if (count_0 >= 0 && (!button_held || count_0 >= 180)) {
                next_sequence_block();
                return;
            }
            ++count_0;
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 2)
            release_fragments_jirei_mitsu();
        return;
    case SuikaSkillGanKiDama + SkillAirborne:
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!input_b)
            button_held = 0;
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            return;
        }
        if (entry(3)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 7.0f};
            spawn_offset(SuikaObjectGanKiDama, -10, 250.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 1) {
            if (count_0 >= 0 && (!button_held || count_0 >= 180)) {
                next_sequence_block();
                return;
            }
            ++count_0;
        }
        if (sequence_index == 2) {
            if (!frame_timer && frame_index == 2) {
                release_fragments_jirei_mitsu();
                acceleration_y = 0.5f;
                velocity_x = -6.0f;
                velocity_y = 7.5f;
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    case SuikaSkillGanKiDama + SkillAirborneStrong:
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (!input_c)
            button_held = 0;
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(3);
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            return;
        }
        if (entry(3)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 7.0f};
            spawn_offset(SuikaObjectGanKiDama, -10, 250.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        if (sequence_index == 1) {
            if (count_0 >= 0 && (!button_held || count_0 >= 180)) {
                next_sequence_block();
                return;
            }
            ++count_0;
        }
        if (sequence_index == 2) {
            if (!frame_timer && frame_index == 2) {
                release_fragments_jirei_mitsu();
                acceleration_y = 0.5f;
                velocity_x = -6.0f;
                velocity_y = 7.5f;
            }
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    case SuikaSkillJireiMitsu:
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        velocity_y -= acceleration_y;
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x += 0.5;
            if (velocity_x > -5.0f)
                velocity_x = -5.0f;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 3) {
                play_character_sound(12);
                shake_camera(6.0f);
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                velocity_x = -12.5f;
                velocity_y = 5.5f;
                acceleration_y = 0.35f;
                impact_fragments_jirei_mitsu();
                return;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            velocity_x = 3.0f;
            velocity_y = 12.5f;
            acceleration_y = 0.25f;
        }
        if (entry(3)) {
            velocity_x = 18.0f;
            velocity_y = -18.0f;
            play_character_sound(11);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillJireiMitsu + SkillStrong:
        if (!sequence_index || sequence_index == 6)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        velocity_y -= acceleration_y;
        if (sequence_index == 4 || sequence_index == 5) {
            velocity_x += 0.5;
            if (velocity_x > -5.0f)
                velocity_x = -5.0f;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 3) {
                play_character_sound(12);
                shake_camera(6.0f);
                select_sequence(4);
                position_y = stage_surface_height_at_x(this);
                velocity_x = -12.5f;
                velocity_y = 5.5f;
                acceleration_y = 0.35f;
                impact_fragments_jirei_mitsu();
                return;
            }
            if (sequence_index == 4 || sequence_index == 5) {
                select_sequence(6);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            velocity_x = 8.0f;
            velocity_y = 12.5f;
            acceleration_y = 0.25f;
        }
        if (entry(3)) {
            velocity_x = 18.0f;
            velocity_y = -18.0f;
            play_character_sound(11);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillJireiMitsu + SkillAirborne:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        velocity_y -= acceleration_y;
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_x += 0.5;
            if (velocity_x > -5.0f)
                velocity_x = -5.0f;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 2) {
                play_character_sound(12);
                shake_camera(6.0f);
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                velocity_x = -12.5f;
                velocity_y = 5.5f;
                acceleration_y = 0.35f;
                impact_fragments_jirei_mitsu();
                return;
            }
            if (sequence_index == 3 || sequence_index == 4) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(2)) {
            velocity_x = 18.0f;
            velocity_y = -18.0f;
            play_character_sound(11);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillJireiMitsu + SkillAirborneStrong:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        velocity_y -= acceleration_y;
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_x += 0.5;
            if (velocity_x > -5.0f)
                velocity_x = -5.0f;
        }
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            if (sequence_index == 2) {
                play_character_sound(12);
                shake_camera(6.0f);
                select_sequence(3);
                position_y = stage_surface_height_at_x(this);
                velocity_x = -12.5f;
                velocity_y = 5.5f;
                acceleration_y = 0.35f;
                impact_fragments_jirei_mitsu();
                return;
            }
            if (sequence_index == 3 || sequence_index == 4) {
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(2)) {
            velocity_x = 18.0f;
            velocity_y = -18.0f;
            play_character_sound(11);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillJireiSo:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 6) {
            shake_camera(8.0f);
            float params[3];
            params[SpawnParamVariant] = 2.0f;
            float n = 0.0f;
            do {
                params[SpawnParamHeading] =
                    (n * 60.0 - 20.0) +
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
                params[SpawnParamSpeed] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
                if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                    side_0 = -1;
                else
                    side_0 = 1;
                spawn_offset(SuikaObjectJireiSo, 103, 0.0, params, 3, side_0);
                n += 1.0;
            } while (n < 6.0f);
            params[SpawnParamVariant] = 3.0f;
            spawn_offset(SuikaObjectJireiSo, 103, 0.0, params, 3, -1);
            params[SpawnParamVariant] = 0.0f;
            float limit = skill_levels[SuikaLevelJireiSo] + 5.0;
            float fired = 0.0f;
            double count = limit;
            if (0.0 < limit) {
                do {
                    params[SpawnParamHeading] =
                        -static_cast<float>(static_cast<unsigned>(selector_random_roll(80))) - 20.0;
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(18))) + 7.0;
                    if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                        side_0 = -1;
                    else
                        side_0 = 1;
                    spawn_offset(SuikaObjectJireiSo, 103, 0.0, params, 3);
                    fired += 1.0;
                } while (fired < count);
            }
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            play_character_sound(18);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillJireiSo + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 6) {
            shake_camera(8.0f);
            float params[3];
            params[SpawnParamVariant] = 2.0f;
            float n = 0.0f;
            do {
                params[SpawnParamHeading] =
                    (n * 60.0 - 20.0) +
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
                params[SpawnParamSpeed] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
                if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                    side_0 = -1;
                else
                    side_0 = 1;
                spawn_offset(SuikaObjectJireiSo, 103, 0.0, params, 3, side_0);
                n += 1.0;
            } while (n < 6.0f);
            params[SpawnParamVariant] = 3.0f;
            spawn_offset(SuikaObjectJireiSo, 103, 0.0, params, 3, -1);
            params[SpawnParamVariant] = 0.0f;
            float limit = skill_levels[SuikaLevelJireiSo] + 7.0;
            float fired = 0.0f;
            double count = limit;
            if (0.0 < limit) {
                do {
                    params[SpawnParamHeading] =
                        -static_cast<float>(static_cast<unsigned>(selector_random_roll(80))) - 20.0;
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(20))) + 10.0;
                    if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                        side_0 = -1;
                    else
                        side_0 = 1;
                    spawn_offset(SuikaObjectJireiSo, 103, 0.0, params, 3);
                    fired += 1.0;
                } while (fired < count);
            }
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            play_character_sound(18);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillHiOni:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 7) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            shake_camera(8.0f);
            float params[3] = {-80.0f, 25.0f, 0.0f};
            spawn_offset(SuikaObjectHiOni, 100, 0.0, params, 3);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            play_character_sound(23);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillHiOni + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 9;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 7) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            shake_camera(8.0f);
            float params[3] = {-70.0f, 35.0f, 0.0f};
            spawn_offset(SuikaObjectHiOni, 100, 0.0, params, 3);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
            play_character_sound(23);
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
        return;
    case SuikaSkillYoukiSo:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float params[3];
            params[SpawnParamVariant] = 0.0f;
            for (int n = 0; n < skill_levels[SuikaLevelYoukiSo] + 6; ++n) {
                params[SpawnParamVelocityX0] =
                    static_cast<float>(
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) *
                        0.1f) +
                    5.0;
                params[SpawnParamVelocityY1] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(14))) - 7.0;
                spawn_offset(SuikaObjectYoukiSo, 43, 116.0, params, 3);
            }
            play_character_sound(13);
        }
        return;
    case SuikaSkillYoukiSo + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float params[3];
            params[SpawnParamVariant] = 2.0f;
            for (int n = 0; n < skill_levels[SuikaLevelYoukiSo] + 6; ++n) {
                params[SpawnParamHeading] =
                    -static_cast<float>(static_cast<unsigned>(selector_random_roll(45))) - 10.0;
                params[SpawnParamSpeed] = selector_random_roll(6) + 6u;
                spawn_offset(SuikaObjectYoukiSo, 43, 116.0, params, 3);
            }
            play_character_sound(13);
        }
        return;
    case SuikaSkillEnmu:
        attack_state.skill_index = 6;
        if (!input_b)
            button_held = 0;
        if (sequence_index >= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                roll_2 = static_cast<unsigned>(selector_random_roll(45));
                distance_0 = 10.0f;
                speed_1 = 15.0f;
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(19);
            }
            if (frame_index >= 2) {
                if (sequence_time % 2 == 0)
                    mist_enmu();
                if (frame_index == 3) {
                    if (color_alpha >= 15)
                        color_alpha -= 15;
                    else
                        color_alpha = 0;
                }
            }
        }
        if (sequence_index == 1) {
            if (sequence_time % 2 == 0)
                mist_enmu();
            if (!flag_0) {
                distance_0 += speed_1;
                speed_1 -= 0.75;
                if (speed_1 <= 0.0f) {
                    speed_1 = 0.0f;
                    flag_0 = 1;
                }
            }
            if (flag_0 == 1) {
                speed_1 += 0.15f;
                distance_0 -= speed_1;
                if (distance_0 <= 0.0f) {
                    color_alpha = 255;
                    play_character_sound(20);
                    distance_0 = 0.0f;
                    next_sequence_block();
                    velocity_x *= 0.3f;
                    velocity_y = 12.0f;
                    acceleration_y = 0.5f;
                    if (skill_levels[SuikaLevelEnmu] >= 4) {
                        float params[3];
                        float n = 0.0f;
                        do {
                            params[SpawnParamHeading] = n * 60.0;
                            params[SpawnParamSpeed] = 15.0f;
                            params[SpawnParamVariant] = 3.0f;
                            spawn_offset(SuikaObjectEnmu, 0, 100.0, params, 3);
                            n += 1.0;
                        } while (n < 6.0f);
                        n = 0.0f;
                        do {
                            params[SpawnParamHeading] = n * 60.0 + 30.0;
                            params[SpawnParamSpeed] = 17.5f;
                            params[SpawnParamVariant] = 3.0f;
                            spawn_offset(SuikaObjectEnmu, 0, 100.0, params, 3);
                            n += 1.0;
                        } while (n < 6.0f);
                        return;
                    }
                    if (skill_levels[SuikaLevelEnmu] < 2)
                        return;
                    float params[3];
                    float n = 0.0f;
                    do {
                        params[SpawnParamHeading] = n * 60.0;
                        params[SpawnParamSpeed] = 15.0f;
                        params[SpawnParamVariant] = 3.0f;
                        spawn_offset(SuikaObjectEnmu, 0, 100.0, params, 3);
                        n += 1.0;
                    } while (n < 6.0f);
                    return;
                }
            }
            steer_cloud(0.05f);
        }
        return;
    case SuikaSkillEnmu + SkillStrong:
        attack_state.skill_index = 6;
        if (!input_b)
            button_held = 0;
        if (sequence_index >= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterFall);
        if (!sequence_index && !frame_timer && frame_index == 3) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            roll_2 = static_cast<unsigned>(selector_random_roll(45));
            distance_0 = 10.0f;
            speed_1 = 15.0f;
            attack_state.collision_result = th105::CollisionHitConfirm;
            play_character_sound(19);
            float n = 0.0f;
            do {
                float params[3] = {n * 45.0 + roll_2, 0.0f, 0.0f};
                spawn_offset(SuikaObjectEnmu, 0, 100.0, params, 3);
                n += 1.0;
            } while (n < 8.0f);
        }
        if (sequence_index == 1) {
            if (!flag_0) {
                distance_0 += speed_1;
                speed_1 -= 0.75;
                if (speed_1 <= 0.0f) {
                    speed_1 = 0.0f;
                    flag_0 = 1;
                }
            }
            if (flag_0 == 1) {
                speed_1 += 0.1f;
                distance_0 -= speed_1;
                if (distance_0 <= 0.0f) {
                    play_character_sound(20);
                    distance_0 = 0.0f;
                    next_sequence_block();
                    zero_velocity_acceleration();
                    float n = 0.0f;
                    do {
                        float params[3] = {n * 45.0, 15.0f, 3.0f};
                        spawn_offset(SuikaObjectEnmu, 0, 100.0, params, 3);
                        n += 1.0;
                    } while (n < 8.0f);
                    return;
                }
            }
            steer_cloud(0.1f);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 6)
            acceleration_y = 0.5f;
        return;
    case SuikaSkillEnmu + SkillAirborne:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (sequence_index < 2) {
            velocity_y -= acceleration_y;
            double predicted = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= predicted && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index <= 1 && !input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterFall);
        if (entry(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 8 && button_held == 1) {
                next_sequence_block();
                return;
            }
            if (!frame_timer && frame_index == 6) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                play_character_sound(7);
                velocity_x = -4.0f;
                velocity_y = 8.0f;
                acceleration_y = 0.5f;
                spawn_offset(SuikaObjectJireiSo, 30, 62.0, 0, 0);
                consume_spirit(200, 120);
                charge_card_gauge(50);
            }
        }
        return;
    case SuikaSkillSuiki:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            float params[3] = {7.0f, 6.0f, 0.0f};
            spawn_offset(SuikaObjectSuikiB, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            float params[3] = {7.0f, 6.0f, 3.0f};
            spawn_offset(SuikaObjectSuikiB, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        return;
    case SuikaSkillSuiki + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            float params[3] = {15.0f, 6.0f, 0.0f};
            spawn_offset(SuikaObjectSuikiB, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            float params[3] = {15.0f, 6.0f, 3.0f};
            spawn_offset(SuikaObjectSuikiB, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        return;
    case SuikaSkillSuiki + SkillAirborne:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        velocity_y -= acceleration_y;
        {
            double predicted = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= predicted && velocity_y < 0.0f &&
                sequence_index < 5) {
                select_sequence(5);
                acceleration_y = 0.0f;
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        suiki_a_burst(true, true);
        if (advance_animation())
            set_action(FighterStand);
        if (entry(5)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 4 && (!button_held || sequence_time > 25))
            next_sequence_block();
        if (entry(1)) {
            if (button_held == 1)
                emit_effect(CommonEffectShockwave, position_x - 23 * facing, position_y + 107.0,
                            facing, 1);
            float params[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(SuikaObjectSuikiA, -23, 107.0, params, 3);
        }
        if (sequence_index == 2 && frame_index == 2 && !frame_timer) {
            count_0 = 1;
            consume_spirit(200, 120);
        }
        if (sequence_index == 3 && ((sequence_time > 10 && !button_held) || sequence_time > 25))
            next_sequence_block();
        if (sequence_index == 4 && !frame_timer && frame_index == 5)
            acceleration_y = 0.6f;
        return;
    case SuikaSkillSoki:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if (!input_b)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            float params[3] = {7.0f, 10.0f, 0.0f};
            spawn_offset(SuikaObjectSoki, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            float params[3] = {7.0f, 10.0f, 3.0f};
            spawn_offset(SuikaObjectSoki, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        return;
    case SuikaSkillSoki + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            float params[3] = {15.0f, 10.0f, 0.0f};
            spawn_offset(SuikaObjectSoki, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            float params[3] = {15.0f, 10.0f, 3.0f};
            spawn_offset(SuikaObjectSoki, 100, 85.0, params, 3);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            play_character_sound(14);
        }
        return;
    case FighterSkillActionLast:
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35u;
            float params[3];
            params[SpawnParamHeading] = -20 - random_2;
            params[SpawnParamSpeed] = static_cast<short>((mt19937_next_u32() % 5u) + 10);
            params[SpawnParamVariant] = 0.0f;
            spawn_owned_object_via_manager(SuikaObjectUnlistedSkill,
                                           (count_0 + 1) * facing * 20 + position_x, position_y,
                                           facing, 1, params, 3);
            params[SpawnParamHeading] = mt19937_next_u32() % 360u;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            spawn_owned_object_via_manager(SuikaObjectShotC,
                                           (count_0 + 1) * facing * 20 + position_x, position_y,
                                           facing, 1, params, 3);
            if (count_0 == 1) {
                play_character_sound(0);
                consume_spirit(200, 120);
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            count_0 = 1;
        return;
    case SuikaSpellTogakushiyamaNage:
        if (!sequence_index || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 2) {
            velocity_y -= 0.4f;
            if (velocity_y < 1.0f)
                velocity_y = 1.0f;
            ++count_0;
            if (count_0 >= 70) {
                next_sequence_block();
                return;
            }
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
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            spell_flash(0, 100.0, 2);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(SuikaObjectTogakushiyamaNage, 0, 100.0, params, 3);
            play_character_sound(50);
            velocity_y = 10.0f;
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 2) {
            velocity_y = 6.0f;
            velocity_x = -8.0f;
            acceleration_y = 0.5f;
        }
        return;
    case SuikaSpellKibakuNoJutsu:
        if (sequence_index <= 2)
            resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 2) {
            if (attack_state.collision_result == th105::CollisionHitConfirm) {
                if (position_x > 750.0f && facing == 1)
                    position_x = 750.0f;
                if (position_x < 550.0f && facing == -1)
                    position_x = 550.0f;
                next_sequence_block();
                attack_state.opponent->set_action(FighterHeldDoubledOver);
                attack_state.opponent->position_x = 510 * facing + position_x;
                attack_state.opponent->position_y = position_y;
                attack_state.opponent->zero_velocity_acceleration();
                return;
            }
            if (resolve_stage_surface_landing_transition()) {
                attack_state.opponent->attack_state.hit_velocity_x = 0.0f;
                attack_state.opponent->attack_state.hit_velocity_y = 0.0f;
                attack_state.opponent->set_action(FighterStandingHitFirst + 3);
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(3))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4)
            spell_flash(50, 160.0, 2);
        if (sequence_index == 3 && !frame_timer) {
            if (frame_index == 2) {
                shake_camera(5.0f);
                attack_state.opponent->position_x = 470 * facing + position_x;
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(SuikaObjectKibakuNoJutsu, 0, 0.0, params, 3);
                play_character_sound(55);
            }
            if (!frame_timer && frame_index == 3)
                attack_state.opponent->position_x = 450 * facing + position_x;
            if (!frame_timer && frame_index == 4)
                attack_state.opponent->position_x = 400 * facing + position_x;
            if (!frame_timer && frame_index == 5)
                attack_state.opponent->position_x = 330 * facing + position_x;
            if (!frame_timer && frame_index == 6) {
                attack_state.opponent->crush_spirit_orbs(1);
                if (attack_state.opponent->attack_state.health > 0) {
                    attack_state.opponent->set_action(FighterStandingHitFirst + 3);
                    attack_state.opponent->facing = facing;
                } else {
                    attack_state.opponent->attack_state.hit_velocity_x = -5.0f;
                    attack_state.opponent->attack_state.hit_velocity_y = 12.0f;
                    attack_state.opponent->set_action(FighterAirHitSpinning);
                    attack_state.opponent->facing = -facing;
                }
            }
        }
        return;
    case SuikaSpellMissingPower:
        if (frame_index == 19)
            resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (entry(0))
            spell_flash(20, 50.0, 2);
        if (frame_index >= 6 && frame_index <= 17) {
            center_x = 0.0f;
            center_y = 0.0f;
            scale_x = 2.0 - ease_0;
            scale_y = scale_x;
            ease_0 *= 0.75;
        }
        if (frame_index == 18) {
            scale_x -= 0.1f;
            if (scale_x < 1.0f)
                scale_x = 1.0f;
            scale_y = scale_x;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 6) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(SuikaObjectMissingPower, 0, 0.0, params, 3, -1);
            float n = 0.0f;
            do {
                params[SpawnParamHeading] =
                    (n * 45.0 - 20.0) +
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
                params[SpawnParamSpeed] = 30.0f;
                params[SpawnParamVariant] = 1.0f;
                if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                    side_0 = -1;
                else
                    side_0 = 1;
                spawn_offset(SuikaObjectJireiMitsu, 40, 0.0, params, 3, side_0);
                n += 1.0;
            } while (n < 8.0f);
            play_character_sound(53);
        }
        if (!frame_timer && frame_index == 18)
            play_character_sound(54);
        if (!frame_timer && frame_index == 19) {
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        return;
    case SuikaSpellTajikaraNage:
        if (!sequence_index || sequence_index == 7)
            resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 1 || sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(7);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                return;
            }
            if (sequence_index == 2 &&
                (attack_state.collision_result == th105::CollisionHitConfirm ||
                 attack_state.collision_result == th105::CollisionHitBelowReactionThreshold)) {
                zero_velocity_acceleration();
                next_sequence_block();
                attack_state.opponent->zero_velocity_acceleration();
                attack_state.opponent->set_action(FighterHeldArmsOut);
                sync_grab_peer();
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (velocity_y < 1.0f)
                velocity_y = 1.0f;
            force_camera_center_x(1, position_x);
            force_camera_center_y(1, position_y);
            sync_grab_peer();
        }
        if (sequence_index == 4) {
            force_camera_center_x(1, position_x);
            force_camera_center_y(1, position_y);
            if (count_0 >= 120) {
                next_sequence_block();
                return;
            }
            ++count_0;
            attack_state.opponent->facing = facing;
        }
        if (sequence_index == 5 && frame_index >= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(7);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 6) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                set_action(FighterLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (sequence_index == 7)
            decelerate(0.75, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 3)
            spell_flash(0, 100.0, 5);
        if (sequence_index == 3 && !frame_timer && frame_index == 2) {
            velocity_y = 12.5f;
            acceleration_y = 0.5f;
        }
        if (sequence_index == 4) {
            switch (frame_index) {
            case 0:
                pose_grab_peer(-135.0f, 44, 128.0);
                break;
            case 1:
                pose_grab_peer(-60.0f, 50, 85.0);
                break;
            case 2:
                pose_grab_peer(-10.0f, 20, 60.0);
                break;
            case 3:
                pose_grab_peer(45.0f, -28, 50.0);
                break;
            case 4:
                pose_grab_peer(90.0f, -55, 100.0);
                break;
            case 5:
                pose_grab_peer(135.0f, -50, 140.0);
                break;
            case 6:
                pose_grab_peer(180.0f, -5, 150.0);
                break;
            }
        }
        if (sequence_index == 5) {
            if (!frame_timer) {
                if (frame_index == 2) {
                    force_camera_center_x(0, position_x);
                    force_camera_center_y(0, position_y);
                    attack_state.opponent->facing = -facing;
                    attack_state.opponent->attack_state.hit_velocity_x = 36.0f;
                    attack_state.opponent->attack_state.hit_velocity_y = -18.0f;
                    attack_state.opponent->set_action(FighterAirHitBlownBackGroundBounce);
                    velocity_y = 6.0f;
                    velocity_x = -6.0f;
                    acceleration_y = 0.75f;
                    play_character_sound(51);
                }
                if (!frame_timer && frame_index == 4)
                    acceleration_y = 0.5f;
            }
            switch (frame_index) {
            case 0:
                pose_grab_peer(180.0f, 21, 140.0);
                break;
            case 1:
                pose_grab_peer(120.0f, 85, 85.0);
                attack_state.opponent->facing = -facing;
                break;
            }
        }
        if (entry(1)) {
            velocity_x = 10.0f;
            velocity_y = 10.0f;
            acceleration_y = 0.6f;
        }
        if (entry(4)) {
            play_character_sound(50);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(SuikaObjectTajikaraNage, 20, 50.0, params, 3);
        }
        return;
    case SPIRIT_DRAIN_GRAB:
        if (sequence_index <= 2)
            resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index == 2) {
            if (attack_state.collision_result == th105::CollisionHitConfirm) {
                if (position_x > 750.0f && facing == 1)
                    position_x = 750.0f;
                if (position_x < 550.0f && facing == -1)
                    position_x = 550.0f;
                next_sequence_block();
                attack_state.opponent->position_x = 510 * facing + position_x;
                attack_state.opponent->position_y = position_y;
                attack_state.opponent->zero_velocity_acceleration();
                attack_state.opponent->set_action(FighterHeldDoubledOver);
                return;
            }
            if (resolve_stage_surface_landing_transition()) {
                attack_state.opponent->attack_state.hit_velocity_x = 0.0f;
                attack_state.opponent->attack_state.hit_velocity_y = 0.0f;
                attack_state.opponent->set_action(FighterStandingHitFirst + 3);
            }
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(3))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4)
            spell_flash(50, 160.0, 4);
        if (sequence_index == 3) {
            if (!frame_timer && frame_index == 2) {
                shake_camera(5.0f);
                attack_state.opponent->position_x = 470 * facing + position_x;
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(SuikaObjectSpiritDrainGrab, 0, 0.0, params, 3);
                play_character_sound(55);
            }
            if (frame_index == 2 && sequence_time % 4 == 0) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_owned_object_via_manager(
                    SuikaObjectSpiritDrainGrab, attack_state.opponent->position_x,
                    attack_state.opponent->position_y + 100.0, facing, 1, params, 3);
            }
            if (!frame_timer && frame_index == 3)
                attack_state.opponent->position_x = 450 * facing + position_x;
            if (!frame_timer && frame_index == 4)
                attack_state.opponent->position_x = 400 * facing + position_x;
            if (!frame_timer && frame_index == 5)
                attack_state.opponent->position_x = 330 * facing + position_x;
            if (!frame_timer && frame_index == 6) {
                spirit_drain_ticks = 600;
                if (attack_state.opponent->attack_state.health > 0) {
                    attack_state.opponent->set_action(FighterStandingHitFirst + 3);
                    attack_state.opponent->facing = facing;
                } else {
                    attack_state.opponent->attack_state.hit_velocity_x = -5.0f;
                    attack_state.opponent->attack_state.hit_velocity_y = 12.0f;
                    attack_state.opponent->set_action(FighterAirHitSpinning);
                    attack_state.opponent->facing = -facing;
                }
            }
        }
        return;
    case GIANT_FORM:
        show_spell_background(5, 2);
        switch (sequence_index) {
        case 0:
            if (entry(0)) {
                request_time_stop(40);
                play_shared_sound(SystemSoundSpellDeclare);
                emit_effect(CommonEffectSpellCall, 20 * facing + position_x, position_y + 50.0,
                            facing, 1);
                advance_weather_forecast();
                use_hand_card(0, 4, 60);
            }
            if (frame_index >= 6 && frame_index <= 15) {
                center_x = 0.0f;
                center_y = 0.0f;
                scale_x = 3.0 - ease_0;
                scale_y = scale_x;
                ease_0 *= 0.75;
            }
            if (frame_index == 3 && !frame_timer) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            break;
        case 1:
            velocity_x = 0.0f;
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            position_y = stage_surface_height_at_x(this);
            if (!giant_form_ticks) {
                select_sequence(GIANT_FORM_SHRINK);
                play_character_sound(54);
                return;
            }
            if (input_vertical > 0) {
                if (((released_a > 0 && released_a < 3) || input_a == 2 ||
                     previous_input.buttons[th105::InputButtonA] > 0) ||
                    ((released_b > 0 && released_b < 3) || input_b == 2 ||
                     previous_input.buttons[th105::InputButtonB] > 0) ||
                    ((released_c > 0 && released_c < 3) || input_c == 2 ||
                     previous_input.buttons[th105::InputButtonC] > 0)) {
                    select_sequence(15);
                    return;
                }
            } else {
                if ((released_a > 0 && released_a < 3) || input_a == 2 ||
                    previous_input.buttons[th105::InputButtonA] > 0) {
                    select_sequence(7);
                    return;
                } else if ((released_b > 0 && released_b < 3) || input_b == 2 ||
                           previous_input.buttons[th105::InputButtonB] > 0) {
                    select_sequence(8);
                    return;
                } else if ((released_c > 0 && released_c < 3) || input_c == 2 ||
                           previous_input.buttons[th105::InputButtonC] > 0) {
                    select_sequence(9);
                    return;
                }
            }
            if (input_horizontal > 0) {
                facing = 1;
                velocity_x = 4.0f;
                select_sequence(2);
                return;
            }
            if (input_horizontal < 0) {
                facing = -1;
                velocity_x = 4.0f;
                select_sequence(2);
                return;
            }
            if (input_vertical < 0) {
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                velocity_0 = 0.0f;
                if (input_horizontal * facing > 0)
                    velocity_0 = 1.0f;
                if (input_horizontal * facing < 0)
                    velocity_0 = -1.0f;
                select_sequence(3);
                return;
            }
            break;
        case 2:
            velocity_x = 0.0f;
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                velocity_y = 0.0f;
                select_sequence(5);
                return;
            }
            position_y = stage_surface_height_at_x(this);
            if (!giant_form_ticks) {
                select_sequence(GIANT_FORM_SHRINK);
                play_character_sound(54);
                return;
            }
            if (!frame_timer && frame_index == 6) {
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            if ((released_a > 0 && released_a < 3) || input_a == 2 ||
                previous_input.buttons[th105::InputButtonA] > 0) {
                select_sequence(7);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                return;
            } else if ((released_b > 0 && released_b < 3) || input_b == 2 ||
                       previous_input.buttons[th105::InputButtonB] > 0) {
                select_sequence(8);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                return;
            } else if ((released_c > 0 && released_c < 3) || input_c == 2 ||
                       previous_input.buttons[th105::InputButtonC] > 0) {
                select_sequence(9);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                return;
            } else {
                if (!input_horizontal) {
                    velocity_x = 0.0f;
                    select_sequence(1);
                    return;
                }
                if (input_horizontal > 0) {
                    facing = 1;
                    velocity_x = 4.0f;
                }
                if (input_horizontal < 0) {
                    facing = -1;
                    velocity_x = 4.0f;
                }
                if (input_vertical < 0) {
                    velocity_0 = 0.0f;
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    if (input_horizontal)
                        velocity_0 = 1.0f;
                    if (input_horizontal > 0)
                        facing = 1;
                    if (input_horizontal < 0)
                        facing = -1;
                    select_sequence(3);
                    return;
                }
            }
            break;
        case 4:
        case 5:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(6);
                play_character_sound(56);
                shake_camera(4.0f);
                float params[3];
                giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 0);
                return;
            }
            if ((released_a > 0 && released_a < 3) || input_a == 2 ||
                previous_input.buttons[th105::InputButtonA] > 0) {
                select_sequence(10);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                return;
            } else if ((released_b > 0 && released_b < 3) || input_b == 2 ||
                       previous_input.buttons[th105::InputButtonB] > 0) {
                select_sequence(12);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                velocity_y = 5.0f;
                acceleration_y = 0.45f;
                return;
            } else if ((released_c > 0 && released_c < 3) || input_c == 2 ||
                       previous_input.buttons[th105::InputButtonC] > 0) {
                select_sequence(16);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                return;
            }
            break;
        case 6:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 7:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 8:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 9:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 10:
        case 16:
        case 17:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(11);
                return;
            }
            break;
        case 11:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 12:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(58);
                shake_camera(10.0f);
                select_sequence(13);
                float params[3];
                giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 0);
            }
            break;
        case 13:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case GIANT_FORM_SHRINK:
            if (!frame_index) {
                scale_x -= 0.03f;
                if (scale_x < 0.333f) {
                    scale_x = 0.333f;
                    scale_y = 0.333f;
                    next_sequence_frame();
                    return;
                }
                scale_y = scale_x;
            }
            break;
        }
        if (advance_animation()) {
            select_sequence(1);
            return;
        }
        if (entry(1)) {
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        if (entry(4)) {
            velocity_y = 10.0f;
            acceleration_y = 0.3f;
            velocity_x = velocity_0 * 5.0;
            float params[3];
            giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 0);
        }
        if (entry(7)) {
            select_sequence(1);
            return;
        }
        if (entry(8)) {
            select_sequence(1);
            return;
        }
        if (entry(9)) {
            select_sequence(1);
            return;
        }
        if (entry(10)) {
            select_sequence(1);
            return;
        }
        if (entry(12)) {
            select_sequence(1);
            return;
        }
        if (entry(GIANT_FORM_SHRINK)) {
            select_sequence(1);
            return;
        }
        if (entry(15)) {
            set_action(FighterStand);
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        if (entry(16)) {
            select_sequence(1);
            return;
        }
        switch (sequence_index) {
        case 0:
            if (frame_index >= 6)
                giant_form_ticks = 600;
            if (!frame_timer && frame_index == 6) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(SuikaStoryObjectMissingPurplePowerA, 0, 0.0, params, 3, -1);
                giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 40);
                play_character_sound(53);
            }
            if (!frame_timer && frame_index == 16) {
                scale_x = 1.0f;
                scale_y = 1.0f;
                return;
            }
            break;
        case 1:
            if (!frame_timer && frame_index == 3) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            break;
        case 2:
            if (!frame_timer && frame_index == 3) {
                play_character_sound(56);
                shake_camera(2.0f);
                float params[3];
                giant_ring_story_missing_purple_power_a(params, 6.0f, 60.0, 20.0f, 70);
            }
            if (!frame_timer && frame_index == 7) {
                play_character_sound(56);
                shake_camera(2.0f);
                float params[3];
                giant_ring_story_missing_purple_power_a(params, 6.0f, 60.0, 20.0f, 70);
                return;
            }
            break;
        case 3:
            if (!frame_timer && frame_index == 4) {
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            break;
        case 7:
            if (!frame_timer && frame_index == 10) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(57);
                shake_camera(10.0f);
                float params[3];
                giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 420);
            }
            break;
        case 8:
            if (!frame_timer && frame_index == 6) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(58);
                shake_camera(10.0f);
                float params[3];
                giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 310);
            }
            break;
        case 9:
            if (!frame_timer && frame_index == 7) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(57);
                shake_camera(10.0f);
                float params[4];
                giant_ring_story_missing_purple_power_a(params, 8.0f, 45.0, 30.0f, 240);
                params[SpawnParamHeading] = -65.0f;
                params[SpawnParamSpeed] = 20.0f;
                params[SpawnParamVariant] = 5.0f;
                params[SpawnParamDuration3] = 180.0f;
                spawn_offset(SuikaStoryObjectMissingPurplePowerA, 250, 460.0, params, 4);
            }
            break;
        case 10:
            if (!frame_timer && frame_index == 4) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(57);
            }
            break;
        case 15:
            if (!frame_timer && frame_index == 7) {
                play_character_sound(58);
                shake_camera(10.0f);
                float params[3] = {0.0f, 7.0f, 3.0f};
                spawn_offset(SuikaStoryObjectMissingPurplePowerA, 210, 0.0, params, 3);
            }
            break;
        case 16:
            if (!frame_timer && frame_index == 3) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                velocity_y = 12.0f;
                acceleration_y = 0.3f;
                velocity_x += 4.0;
                if (velocity_x > 5.0f)
                    velocity_x = 5.0f;
                play_character_sound(57);
            }
            break;
        }
        return;
    case SuikaSpellUnshuuMusan:
        show_spell_background(5, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(-20, 135.0, 1);
            if (!frame_timer && frame_index == 7) {
                float params[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(SuikaObjectUnshuuMusan, 140, 70.0, params, 3);
                play_character_sound(19);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 2.0f;
                params[SpawnParamVariant] = 1.0f;
                spawn_offset(SuikaObjectUnshuuMusan, 140, 70.0, params, 3);
                params[SpawnParamVariant] = 3.0f;
                float n = 0.0f;
                do {
                    params[SpawnParamHeading] = n * 45.0 - 20.0;
                    params[SpawnParamSpeed] = 30.0f;
                    if (params[SpawnParamHeading] < 90.0f || params[SpawnParamHeading] > 270.0f)
                        side_0 = -1;
                    else
                        side_0 = 1;
                    spawn_offset(SuikaObjectUnshuuMusan, 140, 70.0, params, 3, side_0);
                    n += 1.0;
                } while (n < 8.0f);
            }
        }
        return;
    case SuikaSpellRinkaJutsu:
        resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3)
                spell_flash(-50, 130.0, 4);
            if (!frame_timer && frame_index == 7) {
                shake_camera(8.0f);
                float params[3] = {-82.0f, 30.0f, 0.0f};
                spawn_offset(SuikaObjectRinkaJutsu, 100, 0.0, params, 3);
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                play_character_sound(59);
                params[SpawnParamVariant] = 1.0f;
                float n = 0.0f;
                do {
                    params[SpawnParamHeading] =
                        n * 36.0 +
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(20)));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 30.0;
                    if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                        side_0 = -1;
                    else
                        side_0 = 1;
                    spawn_offset(SuikaObjectJireiMitsu, 100, 0.0, params, 3, side_0);
                    n += 1.0;
                } while (n < 10.0f);
            }
        }
        return;
    case SuikaSpellOoeyamaMinagoroshi:
        if (!sequence_index || sequence_index == 1)
            resolve_stage_surface_landing_transition();
        show_spell_background(5, 2);
        if (sequence_index >= 3 && sequence_index <= 11) {
            force_camera_center_x(1, position_x);
            force_camera_center_y(1, position_y);
        }
        switch (sequence_index) {
        case 0:
            if (attack_state.collision_result == th105::CollisionHitConfirm) {
                zero_velocity_acceleration();
                select_sequence(2);
                attack_state.opponent->zero_velocity_acceleration();
                moving_grab_pose(0.0f, 70.0, 0.0);
                attack_state.opponent->set_action(FighterHeldDazed);
                return;
            }
            break;
        case 3:
        case 4:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                attack_state.opponent->facing = -facing;
                zero_velocity_acceleration();
                select_sequence(5);
                shake_camera(10.0f);
                position_y = stage_surface_height_at_x(this);
                moving_grab_pose(0.0f, 10.0, 120.0);
                attack_state.opponent->set_action(FighterHeldLaidBack);
                return;
            }
            break;
        case 6:
        case 7:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                attack_state.opponent->facing = -facing;
                zero_velocity_acceleration();
                select_sequence(8);
                shake_camera(10.0f);
                position_y = stage_surface_height_at_x(this);
                moving_grab_pose(0.0f, 10.0, 120.0);
                attack_state.opponent->set_action(FighterHeldLaidBack);
                return;
            }
            break;
        case 9:
        case 10:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(11);
                position_y = stage_surface_height_at_x(this);
                attack_state.opponent->set_action(FighterHeldArmsOut);
                moving_grab_pose(180.0f, 21.0, 140.0);
                return;
            }
            break;
        case 12:
        case 13:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                position_y = stage_surface_height_at_x(this);
                set_action(FighterLand);
                zero_velocity_acceleration();
                return;
            }
            break;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (entry(2)) {
            set_action(FighterStand);
            return;
        }
        if (entry(12)) {
            velocity_x = -10.0f;
            velocity_y = 12.5f;
            acceleration_y = 0.5f;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3)
                spell_flash(0, 100.0, 5);
            if (!frame_timer && frame_index == 7) {
                double y = attack_state.opponent->position_y;
                if (stage_surface_height_at_x(attack_state.opponent) == y)
                    attack_state.remaining_hits = 1;
                else
                    attack_state.remaining_hits = 0;
            }
        }
        if (sequence_index == 2) {
            switch (frame_index) {
            case 0:
                moving_grab_pose(0.0f, 70.0, 0.0);
                attack_state.opponent->set_action(FighterHeldDazed);
                break;
            case 1:
                moving_grab_pose(0.0f, 48.0, 120.0);
                attack_state.opponent->set_action(FighterHeldArmsOut);
                break;
            }
        }
        if (sequence_index == 3) {
            switch (frame_index) {
            case 0:
                attack_state.opponent->rotation_z = 0.0f;
                attack_state.opponent->position_x = facing * (velocity_x - 25.0) + position_x;
                attack_state.opponent->position_y = position_y + 143.0 + velocity_y;
                attack_state.opponent->set_action(FighterHeldArmsOut);
                break;
            case 1:
                attack_state.opponent->rotation_z = 0.0f;
                attack_state.opponent->position_x = facing * (velocity_x - 35.0) + position_x;
                attack_state.opponent->position_y = position_y + 140.0 + velocity_y;
                attack_state.opponent->set_action(FighterHeldArmsOut);
                break;
            }
        }
        if (sequence_index == 4 && !frame_index)
            moving_grab_vertical();
        if (sequence_index == 5) {
            switch (frame_index) {
            case 0:
                moving_grab_pose(0.0f, 10.0, 120.0);
                attack_state.opponent->set_action(FighterHeldLaidBack);
                break;
            case 1:
                moving_grab_pose(-45.0f, 55.0, 117.0);
                attack_state.opponent->set_action(FighterHeldLaidBack);
                break;
            case 2:
                moving_grab_pose(0.0f, 83.0, 0.0);
                attack_state.opponent->attack_state.hit_stop = 20;
                attack_state.opponent->set_action(FighterGroundImpact);
                attack_state.opponent->select_sequence(3);
                attack_state.opponent->zero_velocity_acceleration();
                if (!frame_timer) {
                    if (!weather_seal_time && weather == WEATHER_DRIZZLE)
                        deal_direct_damage(625, 980, 1, 1);
                    else
                        deal_direct_damage(500, 980, 1, 1);
                    grab_impact_effect(CommonEffectHitA + 2, 95);
                    play_character_sound(5);
                }
                break;
            case 4:
                moving_grab_pose(0.0f, 60.0, 55.0);
                attack_state.opponent->set_action(FighterHeldDoubledOverAlternate);
                break;
            case 5:
                moving_grab_pose(0.0f, 48.0, 120.0);
                attack_state.opponent->set_action(FighterHeldDoubledOverAlternate);
                break;
            }
        }
        if (sequence_index == 6) {
            switch (frame_index) {
            case 0:
                attack_state.opponent->rotation_z = 0.0f;
                attack_state.opponent->position_x = facing * (velocity_x - 25.0) + position_x;
                attack_state.opponent->position_y = position_y + 143.0 + velocity_y;
                attack_state.opponent->set_action(FighterHeldArmsOut);
                break;
            case 1:
                attack_state.opponent->rotation_z = 0.0f;
                attack_state.opponent->position_x = facing * (velocity_x - 35.0) + position_x;
                attack_state.opponent->position_y = position_y + 140.0 + velocity_y;
                attack_state.opponent->set_action(FighterHeldArmsOut);
                break;
            }
        }
        if (sequence_index == 7 && !frame_index)
            moving_grab_vertical();
        if (sequence_index == 8) {
            switch (frame_index) {
            case 0:
                moving_grab_pose(0.0f, 10.0, 120.0);
                attack_state.opponent->set_action(FighterHeldLaidBack);
                break;
            case 1:
                moving_grab_pose(-45.0f, 55.0, 117.0);
                attack_state.opponent->set_action(FighterHeldLaidBack);
                break;
            case 2:
                moving_grab_pose(0.0f, 83.0, 0.0);
                attack_state.opponent->attack_state.hit_stop = 20;
                attack_state.opponent->set_action(FighterGroundImpact);
                attack_state.opponent->select_sequence(3);
                attack_state.opponent->zero_velocity_acceleration();
                if (!frame_timer) {
                    if (!weather_seal_time && weather == WEATHER_DRIZZLE)
                        deal_direct_damage(1250, 980, 1, 1);
                    else
                        deal_direct_damage(1000, 980, 1, 1);
                    grab_impact_effect(CommonEffectHitA + 2, 95);
                    play_character_sound(5);
                    float params[3];
                    params[SpawnParamVariant] = 1.0f;
                    float n = 0.0f;
                    do {
                        params[SpawnParamHeading] =
                            n * 36.0 +
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(20)));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) +
                            30.0;
                        if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                            side_0 = -1;
                        else
                            side_0 = 1;
                        spawn_offset(SuikaObjectJireiMitsu, 95, 0.0, params, 3, side_0);
                        n += 1.0;
                    } while (n < 10.0f);
                }
                break;
            case 4:
                moving_grab_pose(0.0f, 60.0, 55.0);
                attack_state.opponent->set_action(FighterHeldDoubledOverAlternate);
                break;
            case 5:
                moving_grab_pose(0.0f, 48.0, 120.0);
                attack_state.opponent->set_action(FighterHeldDoubledOverAlternate);
                break;
            }
        }
        if (sequence_index == 9) {
            attack_state.opponent->facing = facing;
            force_camera_center_x(1, position_x);
            force_camera_center_y(1, position_y);
            attack_state.opponent->position_x = facing * (velocity_x + 45.0) + position_x;
            attack_state.opponent->position_y = position_y + 120.0 + velocity_y;
            attack_state.opponent->set_action(FighterHeldArmsOut);
        }
        if (sequence_index == 10) {
            switch (frame_index) {
            case 0:
                moving_grab_pose(-135.0f, 44.0, 128.0);
                break;
            case 1:
                moving_grab_pose(-60.0f, 50.0, 85.0);
                break;
            case 2:
                moving_grab_pose(-10.0f, 20.0, 60.0);
                break;
            case 3:
                moving_grab_pose(45.0f, -28.0, 50.0);
                break;
            case 4:
                moving_grab_pose(90.0f, -55.0, 100.0);
                break;
            case 5:
                moving_grab_pose(135.0f, -50.0, 140.0);
                break;
            case 6:
                moving_grab_pose(180.0f, -5.0, 150.0);
                break;
            }
        }
        if (sequence_index == 11) {
            if (!frame_timer && frame_index == 2) {
                attack_state.opponent->facing = -facing;
                attack_state.opponent->velocity_x = 0.0f;
                attack_state.opponent->velocity_y = 0.0f;
                attack_state.opponent->set_action(FighterGroundBounce);
                play_character_sound(51);
                shake_camera(20.0f);
                play_character_sound(12);
                attack_state.opponent->position_x = 60 * facing + position_x;
                attack_state.opponent->position_y =
                    stage_surface_height_at_x(attack_state.opponent);
                if (!weather_seal_time && weather == WEATHER_DRIZZLE)
                    deal_direct_damage(6875, 980, 1, 1);
                else
                    deal_direct_damage(5500, 980, 1, 1);
                grab_impact_effect(CommonEffectHitA + 3, 37);
                attack_state.opponent->rotation_z = 0.0f;
                attack_state.opponent->attack_state.hit_stop = 44;
                float params[3];
                params[SpawnParamVariant] = 0.0f;
                float n = 0.0f;
                do {
                    params[SpawnParamHeading] =
                        n * 36.0 +
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(20)));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(8))) + 45.0;
                    if (params[SpawnParamHeading] < 0.0f || params[SpawnParamHeading] > 180.0f)
                        side_0 = -1;
                    else
                        side_0 = 1;
                    spawn_offset(SuikaObjectOoeyamaMinagoroshi, 37, 0.0, params, 3, side_0);
                    n += 1.0;
                } while (n < 10.0f);
                params[SpawnParamVariant] = 3.0f;
                n = 0.0f;
                do {
                    params[SpawnParamHeading] =
                        n * (-36.0) -
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(20)));
                    params[SpawnParamSpeed] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(25))) + 60.0;
                    spawn_offset(SuikaObjectOoeyamaMinagoroshi, 37, 0.0, params, 3);
                    n += 1.0;
                } while (n < 5.0f);
                params[SpawnParamVariant] = 1.0f;
                spawn_offset(SuikaObjectOoeyamaMinagoroshi, 37, 0.0, params, 3);
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(SuikaObjectOoeyamaMinagoroshi, 37, 0.0, params, 3, -1);
            }
            switch (frame_index) {
            case 0:
                attack_state.opponent->set_action(FighterHeldArmsOut);
                moving_grab_pose(180.0f, 21.0, 140.0);
                break;
            case 1:
                attack_state.opponent->set_action(FighterHeldArmsOut);
                moving_grab_pose(120.0f, 85.0, 85.0);
                attack_state.opponent->facing = -facing;
                break;
            }
        }
        if (entry(3)) {
            velocity_x = 2.0f;
            velocity_y = 11.0f;
            acceleration_y = 0.75f;
        }
        if (entry(6)) {
            velocity_x = 2.0f;
            velocity_y = 25.0f;
            acceleration_y = 1.25f;
        }
        if (entry(9)) {
            velocity_x = 2.0f;
            velocity_y = 60.0f;
            acceleration_y = 1.75f;
        }
        if (entry(12)) {
            force_camera_center_x(0, position_x);
            force_camera_center_y(0, position_y);
            attack_state.opponent->attack_state.hit_stop = 0;
            return;
        }
        return;
    case SuikaSpellTogakushiyamaNage + SpellAirborne:
        show_spell_background(5, 2);
        if (advance_animation())
            set_action(FighterStand);
        if (entry(1)) {
            set_action(SuikaSpellTogakushiyamaNage);
            select_sequence(1);
            spell_flash(0, 100.0, 2);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(SuikaObjectTogakushiyamaNage, 0, 100.0, params, 3);
            play_character_sound(50);
            velocity_y = 10.0f;
        }
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            play_shared_sound(SystemSoundSpiritualStrike);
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
        decelerate(0.5, true);
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
            play_shared_sound(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        return;
    case FighterStoryDashForward:
        if (velocity_x > 12.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 12.0f)
                velocity_x = 12.0f;
        }
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            velocity_x = 15.0f;
            dash_effects(false, 80.0, true);
        }
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            if (sequence_time > 30) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2)
            decelerate(0.5, false);
        return;
    case FighterStoryDashBack:
        if (sequence_index == 2) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            if (sequence_time % 5 == 0)
                dash_dust(true);
            velocity_y -= 0.5;
            double predicted = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= predicted && velocity_y < 0.0f) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (entry(1)) {
            velocity_x = -14.0f;
            velocity_y = 4.0f;
            dash_effects(true, 80.0, false);
        }
        return;
    case SuikaOniDeepBreathPatternA:
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time % 10 == 0)
                shake_camera(4.0f);
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
            case DifficultyHard:
                if (sequence_time >= 240) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyNormal:
                if (sequence_time >= 180) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyEasy:
                if (sequence_time >= 120) {
                    next_sequence_block();
                    return;
                }
                break;
            }
        }
        if (entry(1)) {
            play_character_sound(15);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(SuikaStoryObjectOniDeepBreathA, 0, 100.0, params, 3, -1);
        }
        return;
    case SuikaOniDeepBreathPatternB:
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            return;
        }
        if (sequence_index == 1) {
            if (sequence_time % 10 == 0)
                shake_camera(4.0f);
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
            case DifficultyHard:
                if (sequence_time >= 240) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyNormal:
                if (sequence_time >= 180) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyEasy:
                if (sequence_time >= 120) {
                    next_sequence_block();
                    return;
                }
                break;
            }
        }
        if (entry(1)) {
            play_character_sound(25);
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_offset(SuikaStoryObjectOniDeepBreathB, 0, 100.0, params, 3, -1);
        }
        return;
    case SuikaActiveJireiPattern:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 7) {
            shake_camera(10.0f);
            float params[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                params[SpawnParamHeading] = 200.0f;
                params[SpawnParamSpeed] = 8.0f;
                params[SpawnParamVariant] = 9.0f;
                spawn_offset(SuikaStoryObjectActiveJirei, 100, 0.0, params, 3);
                spawn_owned_object_via_manager(SuikaStoryObjectActiveJirei,
                                               100 * facing + position_x, position_y, -facing, 1,
                                               params, 3);
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                break;
            case DifficultyHard:
                params[SpawnParamHeading] = 121.0f;
                params[SpawnParamSpeed] = 8.0f;
                params[SpawnParamVariant] = 9.0f;
                spawn_offset(SuikaStoryObjectActiveJirei, 100, 0.0, params, 3);
                spawn_owned_object_via_manager(SuikaStoryObjectActiveJirei,
                                               100 * facing + position_x, position_y, -facing, 1,
                                               params, 3);
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                break;
            case DifficultyNormal:
                params[SpawnParamHeading] = 81.0f;
                params[SpawnParamSpeed] = 8.0f;
                params[SpawnParamVariant] = 9.0f;
                spawn_offset(SuikaStoryObjectActiveJirei, 100, 0.0, params, 3);
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                break;
            case DifficultyEasy:
                params[SpawnParamHeading] = 41.0f;
                params[SpawnParamSpeed] = 8.0f;
                params[SpawnParamVariant] = 9.0f;
                spawn_offset(SuikaStoryObjectActiveJirei, 100, 0.0, params, 3);
                emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
                break;
            }
            play_character_sound(59);
        }
        return;
    case SuikaMissingPurplePowerPattern:
        switch (sequence_index) {
        case 0:
            if (frame_index >= 6 && frame_index <= 15) {
                center_x = 0.0f;
                center_y = 0.0f;
                scale_x = 3.0 - ease_0;
                scale_y = scale_x;
                ease_0 *= 0.75;
            }
            break;
        case 1:
            velocity_x = 0.0f;
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            position_y = stage_surface_height_at_x(this);
            if ((released_a > 0 && released_a < 3) || input_a == 2 ||
                previous_input.buttons[th105::InputButtonA] > 0) {
                select_sequence(7);
                return;
            } else if ((released_b > 0 && released_b < 3) || input_b == 2 ||
                       previous_input.buttons[th105::InputButtonB] > 0) {
                select_sequence(8);
                return;
            } else if ((released_c > 0 && released_c < 3) || input_c == 2 ||
                       previous_input.buttons[th105::InputButtonC] > 0) {
                select_sequence(9);
                return;
            } else {
                if (control_step == 3) {
                    face_opponent_and_flip_horizontal_velocity();
                    velocity_x = 4.0f;
                    select_sequence(2);
                    return;
                }
                if (input_vertical < 0) {
                    velocity_x = 0.0f;
                    velocity_y = 0.0f;
                    ease_0 = 0.0f;
                    if (input_horizontal * facing > 0)
                        ease_0 = 1.0f;
                    if (input_horizontal * facing < 0)
                        ease_0 = -1.0f;
                    select_sequence(3);
                    return;
                }
            }
            break;
        case 2:
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                velocity_x = 5.0f;
                break;
            case DifficultyHard:
                velocity_x = 4.5f;
                break;
            case DifficultyNormal:
                velocity_x = 4.0f;
                break;
            case DifficultyEasy:
                velocity_x = 3.0f;
                break;
            }
            if (classify_fighter_x_boundary() == 1 && facing == -1)
                facing = 1;
            if (classify_fighter_x_boundary() == -1 && facing == 1)
                facing = -1;
            break;
        case 4:
        case 5:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(6);
                play_character_sound(58);
                shake_camera(10.0f);
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
                float params[3];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB, params,
                                                        8.0f, 45.0, 30.0f, 0);
                return;
            }
            break;
        case 6:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 7:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 8:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 9:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 10:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(11);
                return;
            }
            break;
        case 11:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 12:
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(58);
                shake_camera(10.0f);
                select_sequence(13);
                float params[3];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB, params,
                                                        8.0f, 45.0, 30.0f, 0);
            }
            break;
        case 13:
            if (position_y >= stage_surface_height_at_x(this) + 10.0) {
                zero_velocity_acceleration();
                select_sequence(5);
                return;
            }
            break;
        case 14:
            if (!frame_index) {
                scale_x -= 0.03f;
                if (scale_x < 0.333f) {
                    scale_x = 0.333f;
                    scale_y = 0.333f;
                    next_sequence_frame();
                    return;
                }
                scale_y = scale_x;
            }
            break;
        }
        if (advance_animation()) {
            set_action(FighterStoryIdle);
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        if (entry(1)) {
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        if (entry(4)) {
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
            velocity_x = facing * (attack_state.opponent->position_x - position_x) / 60.0;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                if (velocity_x >= 12.0f)
                    velocity_x = 12.0f;
                break;
            case DifficultyHard:
                if (velocity_x >= 10.0f)
                    velocity_x = 10.0f;
                break;
            case DifficultyNormal:
                if (velocity_x >= 8.0f)
                    velocity_x = 8.0f;
                break;
            case DifficultyEasy:
                if (velocity_x >= 6.0f)
                    velocity_x = 6.0f;
                break;
            }
            float params[3];
            giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB, params,
                                                    8.0f, 45.0, 30.0f, 0);
        }
        if (entry(7)) {
            select_sequence(1);
            return;
        }
        if (entry(8)) {
            select_sequence(1);
            return;
        }
        if (entry(9)) {
            select_sequence(1);
            return;
        }
        if (entry(10)) {
            select_sequence(1);
            return;
        }
        if (entry(12)) {
            select_sequence(1);
            return;
        }
        if (entry(14)) {
            select_sequence(1);
            return;
        }
        switch (sequence_index) {
        case 0:
            if (!frame_timer) {
                if (frame_index == 6) {
                    float params[3] = {0.0f, 0.0f, 0.0f};
                    spawn_offset(SuikaStoryObjectMissingPurplePowerB, 0, 0.0, params, 3, -1);
                    giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB,
                                                            params, 8.0f, 45.0, 30.0f, 40);
                    play_character_sound(53);
                }
                if (!frame_timer && frame_index == 16) {
                    scale_x = 1.0f;
                    scale_y = 1.0f;
                    return;
                }
            }
            break;
        case 2:
            if (!frame_timer && frame_index == 2) {
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            if (!frame_timer && frame_index == 3) {
                play_character_sound(56);
                shake_camera(2.0f);
                float params[3];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB, params,
                                                        6.0f, 60.0, 20.0f, 70);
            }
            if (!frame_timer && frame_index == 6) {
                attack_state.collision_result = 0;
                attack_state.remaining_hits = 1;
            }
            if (!frame_timer && frame_index == 7) {
                play_character_sound(56);
                shake_camera(2.0f);
                float params[3];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB, params,
                                                        6.0f, 60.0, 20.0f, 70);
                return;
            }
            break;
        case 7:
            if (!frame_timer && frame_index == 10) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(57);
                shake_camera(10.0f);
                float params[4];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerB, params,
                                                        8.0f, 45.0, 30.0f, 420);
                switch (g_battle_difficulty) {
                case DifficultyNormal: {
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 20.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamDuration3] = 180.0f;
                    spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                    return;
                }
                case DifficultyHard: {
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 20.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamDuration3] = 180.0f;
                    spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                    int n = 10;
                    do {
                        params[SpawnParamHeading] =
                            15.0 -
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(30)));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) *
                                0.1f +
                            6.0;
                        params[SpawnParamVariant] = 4.0f;
                        params[SpawnParamDuration3] = 0.0f;
                        spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                        --n;
                    } while (n);
                    return;
                }
                case DifficultyLunatic: {
                    params[SpawnParamHeading] = 0.0f;
                    params[SpawnParamSpeed] = 20.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamDuration3] = 180.0f;
                    spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                    int n = 20;
                    do {
                        params[SpawnParamHeading] =
                            35.0 -
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(70)));
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) *
                                0.1f +
                            6.0;
                        params[SpawnParamVariant] = 4.0f;
                        params[SpawnParamDuration3] = 0.0f;
                        spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                        --n;
                    } while (n);
                    return;
                }
                }
            }
            break;
        case 8:
            if (!frame_timer && frame_index == 6) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(58);
                shake_camera(10.0f);
                float params[3];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerA, params,
                                                        8.0f, 45.0, 30.0f, 310);
                return;
            }
            break;
        case 9:
            if (!frame_timer && frame_index == 7) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(57);
                shake_camera(10.0f);
                float params[4];
                giant_ring_story_missing_purple_power_b(SuikaStoryObjectMissingPurplePowerA, params,
                                                        8.0f, 45.0, 30.0f, 240);
                switch (g_battle_difficulty) {
                case DifficultyNormal: {
                    params[SpawnParamHeading] = -65.0f;
                    params[SpawnParamSpeed] = 20.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamDuration3] = 180.0f;
                    spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                    return;
                }
                case DifficultyHard: {
                    params[SpawnParamHeading] = -65.0f;
                    params[SpawnParamSpeed] = 20.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamDuration3] = 180.0f;
                    spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                    int n = 10;
                    do {
                        params[SpawnParamHeading] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) -
                            80.0;
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) *
                                0.1f +
                            6.0;
                        params[SpawnParamVariant] = 4.0f;
                        params[SpawnParamDuration3] = 0.0f;
                        spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                        --n;
                    } while (n);
                    return;
                }
                case DifficultyLunatic: {
                    params[SpawnParamHeading] = -65.0f;
                    params[SpawnParamSpeed] = 20.0f;
                    params[SpawnParamVariant] = 0.0f;
                    params[SpawnParamDuration3] = 180.0f;
                    spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                    int n = 20;
                    do {
                        params[SpawnParamHeading] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(70))) -
                            100.0;
                        params[SpawnParamSpeed] =
                            static_cast<float>(static_cast<unsigned>(selector_random_roll(60))) *
                                0.1f +
                            6.0;
                        params[SpawnParamVariant] = 4.0f;
                        params[SpawnParamDuration3] = 0.0f;
                        spawn_offset(SuikaStoryObjectMissingPurplePowerC, 420, 200.0, params, 4);
                        --n;
                    } while (n);
                    return;
                }
                }
            }
            break;
        case 10:
            if (!frame_timer && frame_index == 4) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                play_character_sound(57);
                return;
            }
            break;
        }
        return;
    case SuikaMouMouMeiMuPattern:
        if (sequence_index >= 2 && sequence_index <= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 1) {
            damage_taken_multiplier = 0.2f;
            if (sequence_time % 6 == 0)
                orbit_particle_story_mou_mou_mei_mu();
            if (velocity_0 > 0.0f) {
                velocity_y = velocity_0;
                velocity_0 *= 0.95f;
                if (velocity_0 <= 0.1f) {
                    velocity_0 = 0.0f;
                    velocity_y = 0.0f;
                }
            }
            if (velocity_0 == 0.0f) {
                ++count_0;
                if (count_0 >= 10) {
                    velocity_0 = -1.0f;
                    attack_state.remaining_hits = 1;
                    float dx = (attack_state.opponent->position_x - position_x) * facing;
                    angle_2 = -atan2_degrees(attack_state.opponent->position_y - position_y, dx);
                    count_0 = 0;
                }
            }
            if (velocity_0 == -1.0f) {
                ++count_0;
                if (count_0 <= 600) {
                    if (attack_state.collision_result == th105::CollisionGrazed) {
                        attack_state.remaining_hits = 1;
                        attack_state.collision_result = 0;
                    }
                    if (attack_state.collision_result) {
                        ++count_2;
                        if (count_2 >= 5) {
                            count_2 = 0;
                            attack_state.remaining_hits = 1;
                            attack_state.collision_result = 0;
                        }
                    }
                    float dx = (attack_state.opponent->position_x - position_x) * facing;
                    float desired =
                        -atan2_degrees(attack_state.opponent->position_y - position_y, dx);
                    float delta = desired - angle_2;
                    if (lookup_orientation_cosine_quantized_abs(delta) <= 0.0) {
                        speed_1 -= 0.05f;
                        if (speed_1 < 0.0f)
                            speed_1 = 0.0f;
                    } else
                        speed_1 = speed_1 + 0.25;
                    // Difficulties outside 0 to 3 have no fallback.
                    float turn;
                    int period;
                    switch (g_battle_difficulty) {
                    case DifficultyLunatic:
                        turn = 1.5f;
                        period = 4;
                        if (speed_1 >= 10.0f)
                            speed_1 = 10.0f;
                        break;
                    case DifficultyHard:
                        turn = 1.25f;
                        period = 5;
                        if (speed_1 >= 8.0f)
                            speed_1 = 8.0f;
                        break;
                    case DifficultyNormal:
                        turn = 1.0f;
                        period = 7;
                        if (speed_1 >= 7.0)
                            speed_1 = 7.0f;
                        break;
                    case DifficultyEasy:
                        turn = 0.8f;
                        period = 10;
                        if (speed_1 >= 6.0f)
                            speed_1 = 6.0f;
                        break;
                    }
                    float wrapped = static_cast<int>(delta) % 360;
                    if (wrapped > 180.0f)
                        wrapped -= 360.0;
                    if (wrapped < -180.0f)
                        wrapped += 360.0;
                    if (absolute_scalar_float(wrapped) <= turn)
                        angle_2 = desired;
                    else {
                        if (wrapped < 0.0f)
                            angle_2 -= turn;
                        else if (wrapped > 0.0f)
                            angle_2 += turn;
                    }
                    if (sequence_time % period == 0) {
                        play_character_sound(60);
                        shot_particle_story_mou_mou_mei_mu();
                    }
                } else {
                    attack_state.remaining_hits = 0;
                    speed_1 -= 0.2f;
                    accel_3 += 0.05f;
                    if (speed_1 < 0.0f)
                        speed_1 = 0.0f;
                    if (count_0 >= 690) {
                        burst_story_carrier();
                        color_alpha = 255;
                        velocity_y = 15.0f;
                        acceleration_y = 0.2f;
                        next_sequence_block();
                        return;
                    }
                }
                update_oriented_velocity();
                velocity_y += accel_3;
            }
        }
        // Both gravity and crossing passes run, in different call orders.
        if (sequence_index >= 2 && sequence_index <= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                select_sequence(5);
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1))
            velocity_0 = 25.0f;
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                burst_story_carrier();
                play_character_sound(19);
            }
            if (frame_index >= 2) {
                if (sequence_time % 2 == 0)
                    mist_enmu();
                if (frame_index == 3) {
                    if (color_alpha >= 15)
                        color_alpha -= 15;
                    else
                        color_alpha = 0;
                }
            }
        }
        return;
    case SuikaMillionOniPattern:
        if (sequence_index == 1) {
            velocity_y -= acceleration_y;
            if (velocity_y <= 0.0f) {
                velocity_y = 0.0f;
                acceleration_y = 0.0f;
                set_action(SuikaMillionOniFollowUp);
                return;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (entry(1)) {
            velocity_x = 0.0f;
            velocity_y = 15.0f;
            acceleration_y = 0.5f;
        }
        return;
    case SuikaMillionOniFollowUp:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 9.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 18.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3, -1);
                break;
            case DifficultyHard:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 8.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 18.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3, -1);
                break;
            case DifficultyNormal:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 7.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 18.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3, -1);
                break;
            case DifficultyEasy:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 7.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 3.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3);
                params[SpawnParamVariant] = 18.0f;
                spawn_offset(SuikaStoryObjectMillionOni, -10, 250.0, params, 3, -1);
                break;
            }
        }
        if (sequence_index == 1) {
            shake_camera(2.0f);
            ramp_0 += 0.1f;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                if (ramp_0 >= 6.0f)
                    ramp_0 = 6.0f;
                break;
            case DifficultyHard:
                if (ramp_0 >= 5.0f)
                    ramp_0 = 5.0f;
                break;
            case DifficultyNormal:
                if (ramp_0 >= 4.0f)
                    ramp_0 = 4.0f;
                break;
            case DifficultyEasy:
                if (ramp_0 >= 3.0f)
                    ramp_0 = 3.0f;
                break;
            }
            outgoing_push_x = ramp_0;
            if ((attack_state.opponent->position_x > position_x &&
                 attack_state.opponent->facing == 1) ||
                (attack_state.opponent->position_x < position_x &&
                 attack_state.opponent->facing == -1))
                outgoing_push_x = -ramp_0;
            if (sequence_time >= 300) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && !frame_timer) {
            if (frame_index == 2) {
                face_opponent_and_flip_horizontal_velocity();
                release_fragments_jirei_mitsu();
            }
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.2f;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        return;
    case FighterStorySpellDeclare:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            story_spell_result_eligible = 1;
            set_story_card_banner(-1);
            show_spell_background(2, -1);
            restore_health_to_max();
            control_step = 0;
            control_phase = 1;
            cpu_input_plan = CPU_PLAN_UNSELECTED;
            control_delay = 0;
            cpu_combo_roll = 0;
            play_shared_sound(SystemSoundSpellDeclare);
        }
        return;
    case FighterStoryEntranceLeap:
        if (!sequence_index) {
            if (sequence_time % 4 == 0)
                ending_smoke_story_carrier();
            velocity_y = -position_y * 0.1f;
            if (velocity_y < -12.0f)
                velocity_y = -12.0f;
            if (velocity_y > -2.0f)
                velocity_y = -2.0f;
            velocity_y = -4.0f;
            position_x = lookup_orientation_sine(sequence_time * 3) * amplitude_0 + anchor_x_1;
            amplitude_0 *= 0.9f;
            double y = position_y;
            if (stage_surface_height_at_x(this) >= y) {
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                velocity_y = 0.0f;
                position_x = anchor_x_1;
                float n = 0.0f;
                float params[3];
                do {
                    params[SpawnParamVelocityX0] =
                        (n * 45.0 - 20.0) +
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(40)));
                    params[SpawnParamVelocityY1] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(13))) + 12.0;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_offset(FighterObjectStoryCarrier, 0, 100.0, params, 3);
                    n += 1.0;
                } while (n < 8.0f);
            }
        }
        if ((sequence_index == 1 && sequence_time >= 120) || (sequence_index == 2 && flag_2 == 1)) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        if (!sequence_index && sequence_time >= 0) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                ending_fragments_jirei_mitsu();
                return;
            }
        }
        if ((!sequence_index || sequence_index == 1) && sequence_time % 5 == 0)
            ending_smoke_story_carrier();
        if (sequence_index == 3 && flag_2 == 1) {
            next_sequence_block();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if (!sequence_index && sequence_time >= 0) {
            next_sequence_block();
            return;
        }
        if (sequence_index == 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                play_shared_sound(SystemSoundLand);
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                ending_fragments_jirei_mitsu();
                return;
            }
        }
        if ((!sequence_index || sequence_index == 1) && sequence_time % 4 == 0)
            ending_smoke_story_carrier();
        if (sequence_index == 3 && flag_2 == 1) {
            next_sequence_block();
            return;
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
