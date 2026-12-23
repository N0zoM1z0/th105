#include "battle/effects/EffectIds.hpp"
#include "audio/IndexedSoundEvents.hpp"
#include "characters/FighterCommandBits.hpp"
#include <math.h>
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"

using namespace th105;

// 0x0055D850: per-frame behaviour of Yuyuko's current action.
__forceinline void Yuyuko::idle_motion()
{
    if (!carry_dash_momentum)
        zero_velocity_acceleration();
    else {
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

__forceinline void Yuyuko::ground_face()
{
    if (position_x > peer()->position_x)
        facing = -1;
    if (position_x < peer()->position_x)
        facing = 1;
}

__forceinline void Yuyuko::dash_dust(bool reverse)
{
    double base = position_x + 50.0;
    emit_effect(CommonEffectDashLineAlternate, base - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
}

__forceinline void Yuyuko::dash_effects(bool reverse, double height, bool ahead)
{
    emit_effect(
        CommonEffectDashRing,
        ahead ? 80 * static_cast<signed char>(reverse ? static_cast<unsigned char>(-facing)
                                                      : static_cast<unsigned char>(facing)) +
                    position_x
              : position_x,
        position_y + height,
        reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing), 1);
    emit_effect(CommonEffectDashBurst, position_x, position_y + height,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    dispatch_indexed_event_member(SystemSoundDash);
}

__forceinline void Yuyuko::release_flight(int sequence)
{
    if (facing == 1) {
        if (position_x > peer()->position_x) {
            facing = -1;
            velocity_x = -velocity_x;
            select_sequence(sequence);
        } else
            select_sequence(sequence);
    } else {
        if (position_x < peer()->position_x) {
            facing = -facing;
            velocity_x = -velocity_x;
            select_sequence(sequence);
        } else
            select_sequence(sequence);
    }
}

__forceinline void Yuyuko::spawn_offset(int object, int xoff, double yoff, float *packet, int count)
{
    int direction = static_cast<unsigned char>(facing);
    float y = yoff == 0.0 ? position_y
                          : (yoff < 0.0 ? static_cast<float>(position_y - (-yoff))
                                        : static_cast<float>(position_y + yoff));
    float x =
        xoff == 0
            ? position_x
            : (xoff < 0
                   ? static_cast<float>(position_x - (-xoff * static_cast<signed char>(direction)))
                   : static_cast<float>(xoff * static_cast<signed char>(direction) +
                                        static_cast<double>(position_x)));
    spawn_owned_object_via_manager(object, x, y, direction, 1, packet, count);
}

__forceinline Character *Yuyuko::peer()
{
    return attack_state.opponent;
}

__forceinline Character *Yuyuko::owner()
{
    return attack_state.owner_fighter;
}

__forceinline int Yuyuko::signed_facing()
{
    return facing;
}

__forceinline void Yuyuko::decelerate(double amount, bool clear)
{
    velocity_x = velocity_x - amount;
    if (velocity_x < 0.0f) {
        velocity_x = 0.0f;
        if (clear)
            carry_dash_momentum = 0;
    }
}

__forceinline void Yuyuko::mode_melee(float mode, int xoff, double height)
{
    float packet[3] = {0.0f, 0.0f, mode};
    spawn_offset(YuyukoObjectMelee, xoff, height, packet, 3);
}

__forceinline void Yuyuko::charge_flash(int xoff, double height)
{
    next_sequence_block();
    int direction = static_cast<unsigned char>(facing);
    float y = position_y + height;
    float x = position_x - (-xoff * static_cast<signed char>(direction));
    emit_effect(CommonEffectShockwave, x, y, direction, 1);
}

__forceinline void Yuyuko::aim_fan()
{
    float dx = (peer()->position_x - position_x) * signed_facing();
    tilt_2 = -(static_cast<int>(atan2_degrees(peer()->position_y - position_y, dx)));
    if (tilt_2 < -20)
        tilt_2 = -20;
    if (tilt_2 > 20)
        tilt_2 = 20;
    count_0 = 1;
    consume_spirit(200, 45);
}

__forceinline void Yuyuko::fan_charge()
{
    emit_effect(CommonEffectShockwave, position_x, position_y + 150.0, facing, 1);
    next_sequence_block();
}

__forceinline void Yuyuko::circle_shot_c(float *packet)
{
    spawn_owned_object_via_manager(
        YuyukoObjectShotC,
        lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 * facing + position_x,
        lookup_orientation_sine_quantized_abs(packet[0]) * 100.0 + position_y + 100.0, facing, 1,
        packet, 3);
}

__forceinline void Yuyuko::spread_yuukochou_loop(float *packet, double base, int count)
{
    for (int n = 0; n < count; ++n) {
        packet[0] = base - n * 10;
        spawn_offset(YuyukoObjectYuukochou, 38, 177.0, packet, 3);
    }
}

__forceinline void Yuyuko::spread_yuukochou(double base)
{
    float packet[3];
    packet[1] = 6.0f;
    packet[2] = 12.0f;
    if (skill_levels[YuyukoLevelYuukochou] >= 4)
        spread_yuukochou_loop(packet, base, 6);
    else if (skill_levels[YuyukoLevelYuukochou] >= 1)
        spread_yuukochou_loop(packet, base, 5);
    else
        spread_yuukochou_loop(packet, base, 4);
    charge_card_gauge(50);
    consume_spirit(200, 120);
    dispatch_character_wave_handle(10);
}

__forceinline void Yuyuko::fire_koushi_no_rei(float angle)
{
    float packet[3];
    packet[1] = 6.0f;
    packet[2] = 12.0f;
    packet[0] = angle;
    spawn_offset(YuyukoObjectKoushiNoRei, 38, 177.0, packet, 3);
    charge_card_gauge(50);
    consume_spirit(200, 120);
    dispatch_character_wave_handle(6);
}

__forceinline void Yuyuko::arc_sphere_bloom_emit(float limit, double angle_scale,
                                                 double speed_scale)
{
    if (counter_1 < limit) {
        float packet[4];
        packet[0] = 80.0 - counter_1 * 9.0;
        packet[1] =
            lookup_orientation_sine_quantized_abs(counter_1 * angle_scale) * speed_scale + 2.0;
        packet[2] = 0.0f;
        packet[3] = counter_1;
        spawn_owned_object_via_manager(
            YuyukoObjectSphereBloom,
            (lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 +
             (counter_1 * 5.0 - 85.0)) *
                    facing +
                position_x,
            lookup_orientation_sine_quantized_abs(-packet[0]) * 40.0 + (position_y + 120.0), facing,
            1, packet, 4);
    }
    counter_1 = counter_1 + 1.0;
}

__forceinline void Yuyuko::spread_mishou_no_hikari(int step, double bias, bool ground_first)
{
    attack_state.collision_result = th105::CollisionHitConfirm;
    float packet[3] = {0.0f, 0.0f, 0.0f};
    spawn_offset(YuyukoObjectMishouNoHikari, 95, 150.0, packet, 3);
    packet[2] = 1.0f;
    for (int n = 0; n < step * 5; n += step) {
        packet[0] = n - bias;
        spawn_offset(YuyukoObjectMishouNoHikari, 95, 150.0, packet, 3);
    }
    if (ground_first) {
        charge_card_gauge(50);
        dispatch_character_wave_handle(12);
    } else {
        dispatch_character_wave_handle(12);
        charge_card_gauge(50);
    }
    consume_spirit(200, 120);
}

__forceinline void Yuyuko::ring_shikkai_houkou(float mode)
{
    charge_card_gauge(50);
    consume_spirit(200, 120);
    dispatch_character_wave_handle(13);
    attack_state.collision_result = th105::CollisionHitConfirm;
    float packet[3];
    int n = 0;
    for (int angle = 0; angle < 360; ++n, angle += 60) {
        packet[0] = angle;
        packet[1] = 300.0f;
        packet[2] = mode;
        spawn_owned_object_via_manager(
            YuyukoObjectShikkaiHoukou,
            (lookup_orientation_cosine_quantized_abs(static_cast<float>(n) * 60.0) * 300.0 + 50.0) *
                    facing +
                position_x,
            lookup_orientation_sine_quantized_abs(static_cast<float>(n) - 6.0) * 300.0 +
                (position_y + 170.0),
            facing, 1, packet, 3);
    }
}

__forceinline void Yuyuko::petal_sakasa_byoubu(int xoff, double height)
{
    float packet[3] = {static_cast<unsigned>(selector_random_roll(360)), 0.0f, 0.0f};
    spawn_offset(YuyukoObjectSakasaByoubu, xoff, height, packet, 3);
}

__forceinline void Yuyuko::spell_flash(int xoff, double height, int outcome)
{
    pending_time_stop = 40;
    dispatch_indexed_event_member(SystemSoundSpellDeclare);
    emit_effect(CommonEffectSpellCall,
                xoff == 0  ? position_x
                : xoff < 0 ? static_cast<float>(position_x - (-xoff * facing))
                           : static_cast<float>(xoff * facing + position_x),
                position_y + height, facing, 1);
    dispatch_indexed_sequence_window(0, outcome, 60);
    advance_secondary_event_effect_cycle();
}

__forceinline void Yuyuko::orbit_spell(int object, float *packet, bool reverse)
{
    if (reverse) {
        spawn_owned_object_via_manager(
            object,
            position_x - lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 * facing,
            lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 + position_y + 100.0, -facing,
            1, packet, 3);
    } else {
        spawn_owned_object_via_manager(
            object,
            lookup_orientation_cosine_quantized_abs(-packet[0]) * 100.0 * facing + position_x,
            lookup_orientation_sine_quantized_abs(-packet[0]) * 100.0 + position_y + 100.0, facing,
            1, packet, 3);
    }
}

__forceinline void Yuyuko::ring_spell(int object, bool growing)
{
    float packet[3];
    for (float n = 0.0f; n < 12.0f; n = n + 1.0) {
        double angle = n * 30.0;
        packet[0] = angle;
        packet[1] = growing ? static_cast<float>(speed_1 + 4.0) : 4.0f;
        packet[2] = 0.0f;
        orbit_spell(object, packet, false);
        packet[0] = angle;
        packet[1] = growing ? static_cast<float>(speed_1 + 4.0) : 4.0f;
        packet[2] = 0.0f;
        orbit_spell(object, packet, true);
        packet[0] = angle + 15.0;
        packet[1] = growing ? static_cast<float>(speed_1 + 7.0) : 7.0f;
        packet[2] = 2.0f;
        orbit_spell(object, packet, false);
        packet[0] = angle + 15.0;
        packet[1] = growing ? static_cast<float>(speed_1 + 7.0) : 7.0f;
        packet[2] = 2.0f;
        orbit_spell(object, packet, true);
    }
    dispatch_character_wave_handle(50);
}

__forceinline void Yuyuko::pair_ageha_shisou(bool air)
{
    float radius = static_cast<float>(static_cast<unsigned>(selector_random_roll(125))) + 50.0;
    float height = count_0 * 60.0 + 100.0;
    float packet[3] = {5.0 - static_cast<float>(static_cast<unsigned>(selector_random_roll(10))),
                       35.0f, 12.0f};
    spawn_owned_object_via_manager(YuyukoObjectAgehaShisou, signed_facing() * radius + position_x,
                                   air ? (position_y + height) : height, facing, -1, packet, 3);
    spawn_owned_object_via_manager(YuyukoObjectAgehaShisou, position_x - signed_facing() * radius,
                                   air ? static_cast<float>(position_y + height) : height, facing,
                                   1, packet, 3);
    dispatch_character_wave_handle(16);
    ++count_0;
}

__forceinline void Yuyuko::difficulty_story_meikai_mystery_spot(float *packet, bool every_wave)
{
    float phase = static_cast<unsigned>(selector_random_roll(360));
    if (!every_wave)
        dispatch_character_wave_handle(13);
    int n = 0;
    for (int angle = 0; angle < 360; ++n, angle += 40) {
        if (every_wave)
            dispatch_character_wave_handle(13);
        packet[0] = angle + phase;
        packet[1] = 700.0f;
        packet[2] = 0.0f;
        spawn_owned_object_via_manager(
            YuyukoStoryObjectMeikaiMysterySpot,
            (lookup_orientation_cosine_quantized_abs(static_cast<float>(n) * 60.0) * 300.0 + 50.0) *
                    facing +
                position_x,
            lookup_orientation_sine_quantized_abs(static_cast<float>(n) - 6.0) * 300.0 +
                (position_y + 170.0),
            facing, 1, packet, 3);
    }
}

__forceinline void Yuyuko::difficulty_story_chou_no_hane(float *packet, int period, double turn)
{
    if (!sequence_time)
        roll_1 = static_cast<unsigned>(selector_random_roll(360));
    if (sequence_time % period == 0 && counter_0 <= 100.0f) {
        dispatch_character_wave_handle(10);
        packet[0] = counter_0 * turn + roll_1;
        packet[1] = 6.0f;
        packet[2] = 0.0f;
        spawn_offset(YuyukoStoryObjectChouNoHane, 0, 120.0, packet, 3);
        packet[2] = 5.0f;
        spawn_offset(YuyukoStoryObjectChouNoHane, 0, 120.0, packet, 3);
        counter_0 = counter_0 + 1.0;
    }
}

__forceinline void Yuyuko::fade_alpha()
{
    if (sequence_index == 1) {
        if (color_alpha >= 6)
            color_alpha -= 6;
        else
            color_alpha = 0;
    }
    if (sequence_index == 3) {
        if (color_alpha <= 249)
            color_alpha += 6;
        else
            color_alpha = 255;
    }
}

__forceinline void Yuyuko::finish_story_state()
{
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

void Yuyuko::update_action()
{
    int n;
    default_center_x = 0;
    default_center_y = 90;
    if (current_action > FighterHitReactionLast && current_action < FighterAirGuard + 1 &&
        !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        if (current_action > FighterHitReactionLast && current_action < FighterCrouchingGuardFirst)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           57 * signed_facing() + position_x, position_y + 94.0,
                                           facing, 1, 0, 0);
        if (current_action > FighterCrouchingGuardFirst - 1 && current_action < FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           57 * signed_facing() + position_x, position_y + 60.0,
                                           facing, 1, 0, 0);
        if (current_action == FighterAirGuard)
            spawn_owned_object_via_manager(FighterObjectGuardBarrier,
                                           57 * signed_facing() + position_x, position_y + 100.0,
                                           facing, 1, 0, 0);
    }
    if (attack_state.hit_stop || peer()->time_stop)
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
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = 0.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.4f;
            carry_dash_momentum = 0;
        }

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
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = 4.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.4f;
            carry_dash_momentum = 0;
        }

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
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = -4.0f;
            velocity_y = 12.0f;
            acceleration_y = 0.4f;
            carry_dash_momentum = 0;
        }

        return;
    }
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
        if (advance_frame_and_dispatch()) {
            if (!input_vertical) {
                set_action(FighterStand);
                return;
            }
            set_action(FighterCrouch);
        }
        return;
    case FighterGetUpForward: {
        if (!sequence_index || sequence_index == 3)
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
            ground_face();
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_y = 8.0f;
            velocity_x = 11.5f;
            acceleration_y = 0.5f;
        }
        return;
    }
    case FighterGetUpBack: {
        if (!sequence_index || sequence_index == 3)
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
            ground_face();
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_y = 8.0f;
            velocity_x = -11.5f;
            acceleration_y = 0.5f;
        }
        return;
    }
    case FighterGetUp:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch()) {
            if (fighter_category == FighterCategoryStoryOpponent) {
                set_action(FighterStoryIdle);
                melee_invulnerable_time = 3;
                bullet_invulnerable_time = 3;
                return;
            }
            set_action(FighterCrouch);
            if (input_vertical > 0)
                set_action(FighterCrouchDown);
        }
        if (!sequence_index && frame_index == 3 && !frame_timer)
            ground_face();
        return;
    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 6.0f) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            if (input_vertical < 0) {
                if (input_horizontal * signed_facing() > 0) {
                    set_action(FighterDashHighJumpForward);
                    return;
                }
                set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((input_horizontal * signed_facing() <= 0 && count_0 > 5) || count_0 > 60) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = 15.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        if (!sequence_index || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = -10.0f;
            velocity_y = 2.0f;
            acceleration_y = 0.2f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirDashForward: {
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
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            work_short_0 = 0;
            velocity_x = 7.5f;
            velocity_y = 3.5f;
            acceleration_y = 0.45f;
            dash_effects(false, 110.0, true);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 5)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }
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
        advance_frame_and_dispatch();
        if (!sequence_index && !frame_timer && frame_index == 1) {
            velocity_x = -7.5f;
            velocity_y = 3.5f;
            acceleration_y = 0.45f;
            dash_effects(true, 120.0, false);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2)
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
    case FighterHighJumpNeutral: {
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 0.0f;
        velocity_y = 18.5f;
        acceleration_y = 0.55f;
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 10.0f;
        velocity_y = 13.5f;
        acceleration_y = 0.5f;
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = -10.0f;
        velocity_y = 13.5f;
        acceleration_y = 0.5f;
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 2.0f;
        velocity_y = 18.5f;
        acceleration_y = 0.55f;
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 10.0f;
        velocity_y = 13.5f;
        acceleration_y = 0.5f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);

        return;
    }
    case FighterFlight: {
        if (advance_frame_and_dispatch()) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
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
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 9))
            select_sequence(5);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 10)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 11)) {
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
        if (sequence_index == 9 || sequence_index == 10 || sequence_index == 11)
            velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 9) {
            ++count_3;
            turn_2 = heading_1 - static_cast<int>(angle_1);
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
                    angle_1 = angle_1 + 6.0;
                else
                    angle_1 = angle_1 + 5.0;
            }
            if (turn_2 < 0) {
                if (weather == WEATHER_SUNNY)
                    angle_1 = angle_1 - 6.0;
                else
                    angle_1 = angle_1 - 5.0;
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
                (angle_1 > 60.0f || angle_1 < -60.0f)) {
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
            if ((sequence_index == 6 || sequence_index == 7) && angle_1 < 120.0f &&
                angle_1 > -120.0f) {
                select_sequence(8);
                return;
            }
            if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                if ((input_d == 0 && count_3 > 10) || spirit <= 0) {
                    if (sequence_index == 1 || sequence_index == 2)
                        release_flight(9);
                    if (sequence_index == 3) {
                        frame_0 = frame_index;
                        if (facing == 1) {
                            if (position_x > peer()->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            } else {
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            }
                        } else {
                            if (position_x < peer()->position_x) {
                                facing = -facing;
                                velocity_x = -velocity_x;
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            } else {
                                select_sequence(9);
                                set_sequence_frame(frame_0);
                            }
                        }
                    }
                    if (sequence_index == 4 || sequence_index == 5)
                        release_flight(10);
                    if (sequence_index == 6 || sequence_index == 7)
                        release_flight(11);
                    if (sequence_index == 8) {
                        frame_0 = frame_index;
                        if (facing == 1) {
                            if (position_x > peer()->position_x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(11);
                                set_sequence_frame(frame_0);
                                return;
                            }
                            select_sequence(11);
                            set_sequence_frame(frame_0);
                            return;
                        }
                        if (position_x < peer()->position_x) {
                            facing = -facing;
                            velocity_x = -velocity_x;
                            select_sequence(11);
                            set_sequence_frame(frame_0);
                            return;
                        }
                        select_sequence(11);
                        set_sequence_frame(frame_0);
                        return;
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
    case FighterBorderEscapeJump: {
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 0.0f;
        velocity_y = 18.5f;
        acceleration_y = 0.55f;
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = 10.0f;
        velocity_y = 13.5f;
        acceleration_y = 0.5f;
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
        if (!(!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            return;
        velocity_x = -10.0f;
        velocity_y = 13.5f;
        acceleration_y = 0.5f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, facing, 1);

        return;
    }
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 6.0f) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 6.0f)
                velocity_x = 6.0f;
        }
        advance_frame_and_dispatch();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0)
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * signed_facing() <= 0 && count_0 > 15) || count_0 > 60) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = 7.5f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if (!sequence_index || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            sequence_time % 5 == 0)
            dash_dust(true);
        if (sequence_index < 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = -10.0f;
            velocity_y = 2.0f;
            acceleration_y = 0.2f;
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
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1) {
                velocity_x = -7.5f;
                velocity_y = 3.5f;
                acceleration_y = 0.45f;
                dash_effects(true, 120.0, false);
            }
            if (!sequence_index && !frame_timer && frame_index == 9)
                face_opponent_and_flip_horizontal_velocity();
        }
        return;

    case FighterAirBorderEscapeForward: {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            set_action(FighterLand);
            return;
        }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0)
            dash_dust(false);
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            work_short_0 = 0;
            velocity_x = 7.5f;
            velocity_y = 3.5f;
            acceleration_y = 0.45f;
            dash_effects(false, 110.0, true);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 5)
            face_opponent_and_flip_horizontal_velocity();
        return;
    }
    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2)
                mode_melee(1.0f);
            if (!frame_timer && frame_index == 3) {
                dispatch_indexed_event_member(SystemSoundSwingMedium);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (frame_index >= 5)
            decelerate(0.15f, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2) {
                velocity_x = 4.0f;
                carry_dash_momentum = 0;
                mode_melee(3.0f);
            }
            if (!frame_timer && frame_index == 3) {
                dispatch_character_wave_handle(0);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer) {
                if (frame_index == 4) {
                    if (button_held) {
                        charge_flash(-43, 162.0);
                        return;
                    }
                    mode_melee(4.0f);
                    velocity_x = 10.0f;
                    carry_dash_momentum = 0;
                }
                if (!frame_timer && frame_index == 5)
                    dispatch_character_wave_handle(0);
            }
            if (frame_index >= 6)
                decelerate(1.2f, false);
        }
        if (sequence_index == 1) {
            if (!frame_timer) {
                if (frame_index == 1) {
                    velocity_x = 10.0f;
                    carry_dash_momentum = 0;
                    mode_melee(4.0f);
                }
                if (!frame_timer && frame_index == 2)
                    dispatch_character_wave_handle(0);
            }
            if (frame_index >= 3)
                decelerate(1.2f, false);
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 1) {
            dispatch_indexed_event_member(SystemSoundSwingMedium);
            mode_melee(2.0f);
        }
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterCrouch);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer) {
                if (frame_index == 3)
                    mode_melee(5.0f);
                if (!frame_timer && frame_index == 3) {
                    if (button_held) {
                        charge_flash(-20, 50.0);
                        return;
                    }
                    velocity_x = 2.0f;
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                }
            }
            if (frame_index >= 5)
                decelerate(0.15f, true);
        }
        if (sequence_index == 1) {
            if (!frame_timer) {
                if (frame_index == 1) {
                    velocity_x = 2.0f;
                    dispatch_indexed_event_member(SystemSoundSwingHeavy);
                }
                if (!frame_timer && frame_index == 1)
                    mode_melee(5.0f);
            }
            if (frame_index >= 3)
                decelerate(0.15f, true);
        }
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        decelerate(0.2f, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 1)
                mode_melee(10.0f, -40, 120.0);
            if (!frame_timer && frame_index == 2)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
        }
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
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                dispatch_indexed_event_member(SystemSoundSwingMedium);
            if (!frame_timer && frame_index == 2)
                mode_melee(6.0f);
        }
        return;
    case FighterAirAttack6A:
        if (!input_a)
            button_held = 0;
        velocity_x = velocity_x - 0.5;
        if (velocity_x < 2.0f)
            velocity_x = 2.0f;

        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 1) {
                velocity_x = 12.5f;
                velocity_y = 10.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 2)
                mode_melee(7.0f);
            if (!frame_timer && frame_index == 3)
                dispatch_character_wave_handle(0);
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.6f;
        }
        return;
    case FighterAirAttack2A:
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
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4)
                mode_melee(8.0f);
            if (!frame_timer && frame_index == 5)
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            if (!frame_timer && frame_index == 6)
                attack_state.collision_result = 0;
            if (!frame_timer && frame_index == 7)
                attack_state.collision_result = 0;
            if (!frame_timer && frame_index == 8)
                attack_state.collision_result = 0;
        }
        return;
    case FighterAirAttack8A:

        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2) {
                velocity_x = velocity_x * 0.5;
                velocity_y = 5.0f;
                acceleration_y = 0.5f;
                dispatch_indexed_event_member(SystemSoundSwingHeavy);
            }
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirDiveAttack:
        if (attack_state.collision_result && ++count_0 > 5) {
            attack_state.collision_result = 0;
            count_0 = 0;
        }
        if (sequence_index == 1) {
            if (!sequence_time)
                velocity_x = 15.0f;
            if (sequence_time % 8 == 0)
                dispatch_indexed_event_member(SystemSoundSwingLight);
            if (attack_state.collision_result && ++count_0 > 5) {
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
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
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
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (frame_index >= 5)
            decelerate(0.15f, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2) {
                velocity_x = 4.0f;
                carry_dash_momentum = 0;
                mode_melee(3.0f);
            }
            if (!frame_timer && frame_index == 3) {
                dispatch_character_wave_handle(0);
                carry_dash_momentum = 0;
            }
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index > 3)
            decelerate(0.3f, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2)
                velocity_x = 4.5f;
            if (!frame_timer && frame_index == 3) {
                dispatch_character_wave_handle(0);
                carry_dash_momentum = 0;
                mode_melee(12.0f);
            }
        }
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index >= 4)
            decelerate(0.2f, false);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                velocity_x = 4.0f;
            if (!frame_timer && frame_index == 4)
                dispatch_character_wave_handle(0);
        }
        return;

    case FighterShotB: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        {
            if (count_0 > 0) {
                ++count_0;
                if (!sequence_index) {
                    if (count_0 % 10 == 1 && count_1 < 3) {
                        attack_state.collision_result = th105::CollisionHitConfirm;
                        charge_card_gauge(10);
                        float packet[3];
                        for (n = 0; n < 5; ++n) {
                            packet[0] = tilt_2 + (count_1 + 3) * n * 5 -
                                        static_cast<float>(10 * (count_1 + 3));
                            packet[1] = 1.0f;
                            packet[2] = count_1;
                            spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        }
                        packet[2] = count_1 + 16.0;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        dispatch_character_wave_handle(1);
                        ++count_1;
                    }
                } else if (count_0 % 10 == 1 && count_1 < 4) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    float packet[3];
                    for (n = 0; n < 5; ++n) {
                        packet[0] =
                            tilt_2 + (count_1 + 2) * n * 5 - static_cast<float>(10 * (count_1 + 2));
                        packet[1] = 1.0f;
                        packet[2] = count_1;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    }
                    packet[2] = count_1 + 16.0;
                    spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    dispatch_character_wave_handle(1);
                    ++count_1;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held)
                fan_charge();
            if (!frame_timer && frame_index == 6)
                aim_fan();
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2)
            aim_fan();

        return;
    }
    case FighterShot6B: {
        resolve_stage_surface_landing_transition();
        if (sequence_index < 2 && !input_b)
            button_held = 0;
        {
            if (count_0 > 0) {
                ++count_0;
                if (!sequence_index) {
                    if (count_0 % 10 == 1 && count_1 < 3) {
                        attack_state.collision_result = th105::CollisionHitConfirm;
                        charge_card_gauge(10);
                        float packet[3];
                        for (n = 0; n < 5; ++n) {
                            packet[0] = tilt_2 + (count_1 + 3) * n * 5 -
                                        static_cast<float>(10 * (count_1 + 3));
                            packet[1] = 1.0f;
                            packet[2] = count_1;
                            spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        }

                        dispatch_character_wave_handle(1);
                        ++count_1;
                    }
                } else if (count_0 % 10 == 1 && count_1 < 3) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    float packet[3];
                    for (n = 0; n < 5; ++n) {
                        packet[0] =
                            tilt_2 + (count_1 + 2) * n * 5 - static_cast<float>(10 * (count_1 + 2));
                        packet[1] = 1.0f;
                        packet[2] = count_1;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    }

                    dispatch_character_wave_handle(1);
                    ++count_1;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held)
                fan_charge();
            if (!frame_timer && frame_index == 6)
                aim_fan();
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2)
            aim_fan();

        return;
    }
    case FighterShot2B:
        if (frame_index <= 1 || frame_index >= 7)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (velocity_x < 0.0f) {
            velocity_x = velocity_x + 0.75;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (flag_0 == 1) {
            if (count_1 % 3 == 0 && count_2 < 4) {
                float packet[3];
                for (n = 0; n < 30; n += 10) {
                    packet[0] = -20 * count_2;
                    packet[1] = n + 10.0;
                    packet[2] = count_2 + 12.0;
                    spawn_owned_object_via_manager(
                        YuyukoObjectShotB, position_x,
                        lookup_orientation_sine_quantized_abs(20 * count_2) * 150.0 + position_y +
                            50.0,
                        facing, 1, packet, 3);
                }
                for (n = 4; n; --n) {
                    packet[0] = static_cast<unsigned>(selector_random_roll(360));
                    packet[1] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) * 0.1f +
                        5.0;
                    packet[2] = count_2 + 4.0;
                    spawn_owned_object_via_manager(
                        YuyukoObjectShotB, position_x,
                        lookup_orientation_sine_quantized_abs(20 * count_2) * 150.0 + position_y +
                            50.0,
                        facing, 1, packet, 3);
                }
                ++count_2;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 2)
                velocity_x = -15.0f;
            if (!frame_timer && frame_index == 3) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 45);
                charge_card_gauge(50);
                flag_0 = 1;
                dispatch_character_wave_handle(1);
            }
        }
        return;
    case FighterAirShotB: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            count_0 = 0;
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        {
            if (count_0 > 0) {
                ++count_0;
                if (!sequence_index) {
                    if (count_0 % 10 == 1 && count_1 < 3) {
                        attack_state.collision_result = th105::CollisionHitConfirm;
                        charge_card_gauge(10);
                        float packet[3];
                        for (n = 0; n < 5; ++n) {
                            packet[0] = tilt_2 + (count_1 + 3) * n * 5 -
                                        static_cast<float>(10 * (count_1 + 3));
                            packet[1] = 1.0f;
                            packet[2] = count_1;
                            spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        }
                        packet[2] = count_1 + 16.0;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        dispatch_character_wave_handle(1);
                        ++count_1;
                    }
                } else if (count_0 % 10 == 1 && count_1 < 4) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    float packet[3];
                    for (n = 0; n < 5; ++n) {
                        packet[0] =
                            tilt_2 + (count_1 + 2) * n * 5 - static_cast<float>(10 * (count_1 + 2));
                        packet[1] = 1.0f;
                        packet[2] = count_1;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    }
                    packet[2] = count_1 + 16.0;
                    spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    dispatch_character_wave_handle(1);
                    ++count_1;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held)
                fan_charge();
            if (!frame_timer && frame_index == 6)
                aim_fan();
            if (!frame_timer && frame_index == 14)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 2)
                aim_fan();
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.6f;
        }

        return;
    }
    case FighterAirShot2B: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            count_0 = 0;
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        {
            if (count_0 > 0) {
                ++count_0;
                if (!sequence_index) {
                    if (count_0 % 10 == 1 && count_1 < 3) {
                        attack_state.collision_result = th105::CollisionHitConfirm;
                        charge_card_gauge(10);
                        float packet[3];
                        for (n = 0; n < 5; ++n) {
                            packet[0] = tilt_2 + (count_1 + 3) * n * 5 -
                                        static_cast<float>(10 * (count_1 + 3));
                            packet[1] = 1.0f;
                            packet[2] = count_1;
                            spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        }
                        packet[2] = count_1 + 16.0;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                        dispatch_character_wave_handle(1);
                        ++count_1;
                    }
                } else if (count_0 % 10 == 1 && count_1 < 4) {
                    attack_state.collision_result = th105::CollisionHitConfirm;
                    charge_card_gauge(10);
                    float packet[3];
                    for (n = 0; n < 5; ++n) {
                        packet[0] =
                            tilt_2 + (count_1 + 2) * n * 5 - static_cast<float>(10 * (count_1 + 2));
                        packet[1] = 1.0f;
                        packet[2] = count_1;
                        spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    }
                    packet[2] = count_1 + 16.0;
                    spawn_offset(YuyukoObjectShotB, 60, 160.0, packet, 3);
                    dispatch_character_wave_handle(1);
                    ++count_1;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held)
                fan_charge();
            if (!frame_timer && frame_index == 6)
                aim_fan();
            if (!frame_timer && frame_index == 14)
                acceleration_y = 0.6f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 2)
                aim_fan();
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.6f;
        }

        return;
    }
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        decelerate(0.5, false);
        if (!input_a)
            button_held = 0;
        if (advance_frame_and_dispatch()) {
            set_action(FighterStand);
            carry_dash_momentum = 0;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4) {
                mode_melee(4.0f);
                carry_dash_momentum = 0;
            }
            if (!frame_timer && frame_index == 4)
                dispatch_character_wave_handle(0);
            if (frame_index >= 6)
                decelerate(1.0, false);
        }
        return;
    case FighterAirShot4B: {
        velocity_y -= acceleration_y;
        double next_y = velocity_y + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
            set_action(FighterLand);
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        return;
    }
    case FighterShotC:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (!sequence_index && flag_0 == 1) {
            if (count_1 % 5 == 0 && count_2 <= 5) {
                dispatch_character_wave_handle(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {-135 - 10 * count_2, 8.0f, 1.0f};
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (sequence_index == 1 && flag_0 == 1) {
            if (count_1 % 3 == 0 && count_2 <= 8) {
                dispatch_character_wave_handle(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {-120 - 7 * count_2, 8.0f, 1.0f};
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 155.0, facing, 1);
                next_sequence_block();
            }
            if (!frame_timer && frame_index == 7) {
                flag_0 = 1;
                consume_spirit(200, 60);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) {
            flag_0 = 1;
            consume_spirit(200, 60);
        }
        return;
    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            float packet[3] = {0.0f, 15.0f, 3.0f};
            spawn_offset(YuyukoObjectShotC, 120, 150.0, packet, 3);
            packet[0] = 0.0f;
            packet[1] = 0.0f;
            packet[2] = 0.0f;
            spawn_offset(YuyukoObjectShotC, 120, 150.0, packet, 3);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 4) {
            charge_card_gauge(50);
            dispatch_character_wave_handle(3);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            float packet[3] = {0.0f, 15.0f, 3.0f};
            spawn_offset(YuyukoObjectShotC, 120, 150.0, packet, 3);
        }
        return;
    case FighterShot2C:
        if (!sequence_index || sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index >= 1 && sequence_index <= 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(5);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_time) {
            if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
                velocity_y = 10.0f;
                acceleration_y = 0.3f;
            }
            if (!sequence_time) {
                if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
                    float packet[3];
                    for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
                        packet[0] = n * 60.0;
                        packet[1] = 6.0f;
                        packet[2] = 1.0f;
                        circle_shot_c(packet);
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        packet[2] = 0.0f;
                        circle_shot_c(packet);
                    }
                    velocity_y = velocity_y * 0.25;
                    consume_spirit(200, 60);
                    charge_card_gauge(30);
                    dispatch_character_wave_handle(3);
                    acceleration_y = 0.0f;
                    attack_state.collision_result = th105::CollisionHitConfirm;
                }
                if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 3))
                    acceleration_y = 0.3f;
            }
        }
        return;
    case FighterAirShotC: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            acceleration_y = 0.0f;
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }

        if (!input_c)
            button_held = 0;
        if (!sequence_index && flag_0 == 1) {
            if (count_1 % 5 == 0 && count_2 <= 5) {
                dispatch_character_wave_handle(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {-135 - 10 * count_2, 8.0f, 1.0f};
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (sequence_index == 1 && flag_0 == 1) {
            if (count_1 % 3 == 0 && count_2 <= 10) {
                dispatch_character_wave_handle(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {-120 - 7 * count_2, 8.0f, 1.0f};
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 155.0, facing, 1);
                next_sequence_block();
            }
            if (!frame_timer && frame_index == 7) {
                flag_0 = 1;
                consume_spirit(200, 60);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 3) {
                flag_0 = 1;
                consume_spirit(200, 60);
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.5f;
        }

        return;
    }
    case FighterAirShot6C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            acceleration_y = 0.0f;
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }

        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 6) {
                charge_card_gauge(50);
                dispatch_character_wave_handle(3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 60);
                float packet[3] = {0.0f, 15.0f, 3.0f};
                spawn_offset(YuyukoObjectShotC, 120, 150.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 120, 150.0, packet, 3);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 4) {
                charge_card_gauge(50);
                dispatch_character_wave_handle(3);
                attack_state.collision_result = th105::CollisionHitConfirm;
                consume_spirit(200, 60);
                float packet[3] = {0.0f, 15.0f, 3.0f};
                spawn_offset(YuyukoObjectShotC, 120, 150.0, packet, 3);
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot2C: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) &&
            sequence_index < 2) {
            select_sequence(2);
            acceleration_y = 0.0f;
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }

        if (!input_c)
            button_held = 0;
        if (!sequence_index && flag_0 == 1) {
            if (count_1 % 5 == 0 && count_2 <= 5) {
                dispatch_character_wave_handle(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {10 * (count_2 + 12), 8.0f, 1.0f};
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (sequence_index == 1 && flag_0 == 1) {
            if (count_1 % 3 == 0 && count_2 <= 10) {
                dispatch_character_wave_handle(2);
                attack_state.collision_result = th105::CollisionHitConfirm;
                charge_card_gauge(10);
                float packet[3] = {7 * (-30 - count_2), 8.0f, 1.0f};
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                packet[0] = 0.0f;
                packet[1] = 0.0f;
                packet[2] = 0.0f;
                spawn_offset(YuyukoObjectShotC, 57, 200.0, packet, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 5 && button_held) {
                emit_effect(CommonEffectShockwave, position_x, position_y + 155.0, facing, 1);
                next_sequence_block();
            }
            if (!frame_timer && frame_index == 7) {
                flag_0 = 1;
                consume_spirit(200, 60);
                charge_card_gauge(30);
            }
            if (!frame_timer && frame_index == 15)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 3) {
                flag_0 = 1;
                consume_spirit(200, 60);
                charge_card_gauge(30);
            }
            if (!frame_timer && frame_index == 13)
                acceleration_y = 0.5f;
        }

        return;
    }
    case FighterDashShotC:
        if (sequence_index == 1 || (!sequence_index && frame_index >= 3)) {
            velocity_y -= acceleration_y;
            decelerate(0.5, false);
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if ((!sequence_index && frame_index <= 2) || sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                velocity_x = 15.0f;
                velocity_y = 10.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 3)
                dispatch_character_wave_handle(0);
            if (!frame_timer && frame_index == 4)
                mode_melee(7.0f);
        }
        return;

    case YuyukoSkillYuukochou:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            spread_yuukochou(-20.0);
        return;
    case YuyukoSkillYuukochou + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            spread_yuukochou(-110.0);
        return;
    case YuyukoSkillYuukochou + SkillAirborne:

        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (!sequence_index) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 4)
                spread_yuukochou(-20.0);
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.4f;
        }
        return;
    case YuyukoSkillYuukochou + SkillAirborneStrong:

        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (!sequence_index) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 4)
                spread_yuukochou(-110.0);
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.4f;
        }
        return;
    case YuyukoSkillKoushiNoRei:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            fire_koushi_no_rei(-60.0f);
        return;
    case YuyukoSkillKoushiNoRei + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            fire_koushi_no_rei(-45.0f);
        return;
    case YuyukoSkillKoushiNoRei + SkillAirborne:

        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (!sequence_index) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 4)
                fire_koushi_no_rei(-60.0f);
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.4f;
        }
        return;
    case YuyukoSkillKoushiNoRei + SkillAirborneStrong:

        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 4;
        if (sequence_index < 2)
            velocity_y -= acceleration_y;
        if (!sequence_index) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (sequence_index == 1) {
            if (frame_index >= 11) {
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    select_sequence(2);
                    zero_velocity_acceleration();
                    position_y = stage_surface_height_at_x(this);
                    return;
                }
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }

        if (!sequence_index) {
            if (!frame_timer && frame_index == 4)
                fire_koushi_no_rei(-45.0f);
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.4f;
        }
        return;
    case YuyukoSkillSphereBloom: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (flag_0 == 1)
            arc_sphere_bloom_emit(16.0f, 12.0, 16.0);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(10);
            flag_0 = 1;
        }

        return;
    }
    case YuyukoSkillSphereBloom + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (flag_0 == 1)
            arc_sphere_bloom_emit(30.0f, 10.0, 20.0);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(10);
            flag_0 = 1;
        }

        return;
    }
    case YuyukoSkillSphereBloom + SkillAirborne: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (!sequence_index) {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                flag_0 = 0;
            }
        }
        attack_state.skill_index = 8;
        if (flag_0 == 1)
            arc_sphere_bloom_emit(16.0f, 12.0, 16.0);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                dispatch_character_wave_handle(10);
                flag_0 = 1;
            }
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.5f;
        }

        return;
    }
    case YuyukoSkillSphereBloom + SkillAirborneStrong: {
        if (sequence_index == 1)
            resolve_stage_surface_landing_transition();
        if (!sequence_index) {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                flag_0 = 0;
            }
        }
        attack_state.skill_index = 8;
        if (flag_0 == 1)
            arc_sphere_bloom_emit(30.0f, 10.0, 20.0);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3) {
                charge_card_gauge(50);
                consume_spirit(200, 120);
                dispatch_character_wave_handle(10);
                flag_0 = 1;
            }
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.5f;
        }

        return;
    }
    case YuyukoSkillMishouNoHikari:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6)
            spread_mishou_no_hikari(5, 10.0, true);
        return;
    case YuyukoSkillMishouNoHikari + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6)
            spread_mishou_no_hikari(8, 16.0, false);
        return;
    case YuyukoSkillMishouNoHikari + SkillAirborne: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index <= 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 6)
                spread_mishou_no_hikari(5, 10.0, false);
            if (!frame_timer && frame_index == 17)
                acceleration_y = 0.4f;
        }

        return;
    }
    case YuyukoSkillMishouNoHikari + SkillAirborneStrong: {
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 1;
        if (sequence_index <= 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 6)
                spread_mishou_no_hikari(8, 16.0, false);
            if (!frame_timer && frame_index == 17)
                acceleration_y = 0.4f;
        }

        return;
    }
    case YuyukoSkillAgehaYari:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 20.0f, 12.0f};
            spawn_offset(YuyukoObjectAgehaYari, 95, 145.0, packet, 3);
            packet[2] = 1.0f;
            dispatch_character_wave_handle(16);
            charge_card_gauge(50);
            consume_spirit(200, 120);
        }
        return;
    case YuyukoSkillAgehaYari + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 6) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 20.0f, 12.0f};
            spawn_offset(YuyukoObjectAgehaYari, 95, 145.0, packet, 3);
            packet[2] = 1.0f;
            dispatch_character_wave_handle(16);
            charge_card_gauge(50);
            consume_spirit(200, 120);
        }
        return;
    case YuyukoSkillShikkaiHoukou:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            ring_shikkai_houkou(4.0f);
        return;
    case YuyukoSkillShikkaiHoukou + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 2;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
            ring_shikkai_houkou(0.0f);
        return;
    case YuyukoSkillYuureiNoKanmitsu: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (!input_b)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(18);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {0.0f, 10.0f, 0.0f};
            spawn_offset(YuyukoObjectYuureiNoKanmitsu, 55, 180.0, packet, 3);
        }
        if (sequence_index == 1) {
            int time = sequence_time;
            if ((time >= 24 && !button_held) ||
                time >= 20 * (skill_levels[YuyukoLevelYuureiNoKanmitsu] + 3))
                next_sequence_block();
        }

        return;
    }
    case YuyukoSkillYuureiNoKanmitsu + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 6;
        if (!input_c)
            button_held = 0;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            charge_card_gauge(50);
            consume_spirit(200, 120);
            dispatch_character_wave_handle(18);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3] = {-90.0f, 10.0f, 0.0f};
            spawn_offset(YuyukoObjectYuureiNoKanmitsu, 55, 180.0, packet, 3);
        }
        if (sequence_index == 1) {
            int time = sequence_time;
            if ((time >= 24 && !button_held) ||
                time >= 20 * (skill_levels[YuyukoLevelYuureiNoKanmitsu] + 3))
                next_sequence_block();
        }

        return;
    }
    case YuyukoSkillKochouYumeNoMai: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_b)
            button_held = 0;
        if (sequence_index == 1) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 9.0f)
                velocity_x = 9.0f;
            if (sequence_time >= 25 ||
                (peer()->position_x - position_x) * signed_facing() <= 120.0) {
                next_sequence_block();
                return;
            }
            if (sequence_time % 2 == 0) {
                float packet[3] = {
                    static_cast<unsigned>(selector_random_roll(360)),
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) * 0.1f +
                        5.0,
                    1.0f};
                double base = position_x + 50.0;
                spawn_owned_object_via_manager(
                    YuyukoObjectKochouYumeNoMaiB,
                    base - static_cast<float>(static_cast<unsigned>(selector_random_roll(100))),
                    (static_cast<unsigned>(selector_random_roll(200))) + position_y, facing, 1,
                    packet, 3);
            }
        }
        if (sequence_index == 2) {
            decelerate(0.5, false);
            if (frame_index <= 4 && sequence_time % 4 == 0) {
                float packet[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(YuyukoObjectKochouYumeNoMaiB, 56, 127.0, packet, 3);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = 15.0f;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            dispatch_character_wave_handle(14);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 2)
            dispatch_character_wave_handle(11);

        return;
    }
    case YuyukoSkillKochouYumeNoMai + SkillStrong: {
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        if (!input_b)
            button_held = 0;
        if (sequence_index == 1) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 11.0f)
                velocity_x = 11.0f;
            if (sequence_time >= 40 ||
                (peer()->position_x - position_x) * signed_facing() <= 120.0) {
                next_sequence_block();
                return;
            }
            if (sequence_time % 2 == 0) {
                float packet[3] = {
                    static_cast<unsigned>(selector_random_roll(360)),
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(50))) * 0.1f +
                        5.0,
                    1.0f};
                double base = position_x + 50.0;
                spawn_owned_object_via_manager(
                    YuyukoObjectKochouYumeNoMaiB,
                    base - static_cast<float>(static_cast<unsigned>(selector_random_roll(100))),
                    (static_cast<unsigned>(selector_random_roll(200))) + position_y, facing, 1,
                    packet, 3);
            }
        }
        if (sequence_index == 2) {
            decelerate(0.5, false);
            if (frame_index <= 4 && sequence_time % 4 == 0) {
                float packet[3] = {0.0f, 0.0f, 0.0f};
                spawn_offset(YuyukoObjectKochouYumeNoMaiB, 56, 127.0, packet, 3);
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = 15.0f;
            dispatch_character_wave_handle(14);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            emit_effect(CommonEffectSmokeB, position_x, position_y, facing, -1);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 2)
            dispatch_character_wave_handle(11);

        return;
    }
    case YuyukoSkillKochouYumeNoMai + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        velocity_y -= acceleration_y;
        double next_y = velocity_y + position_y;
        if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f && sequence_index < 5) {
            select_sequence(5);
            acceleration_y = 0.0f;
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (count_0 > 0 && (sequence_index == 2 || sequence_index == 3)) {
            if (count_0 % 4 == 1) {
                charge_card_gauge(10);
                attack_state.collision_result = th105::CollisionHitConfirm;
                float dx = (peer()->position_x - position_x) * signed_facing();
                tilt_2 = -(static_cast<int>(atan2_degrees(peer()->position_y - position_y, dx)));
                if (tilt_2 < -10)
                    tilt_2 = -10;
                if (tilt_2 > 10)
                    tilt_2 = 10;
                dispatch_character_wave_handle(9);
                if (flag_4 == 1) {
                    double base = tilt_2 + 30.0;
                    float first[3];
                    first[0] = base - static_cast<float>(mt19937_next_u32() % 60u);
                    first[1] = 15.0f;
                    first[2] = static_cast<unsigned>(selector_random_roll(4));
                    spawn_offset(YuyukoObjectKochouYumeNoMaiA, 44, 85.0, first, 3);
                } else {
                    double base = tilt_2 + 30.0;
                    float second[3];
                    second[0] = base - static_cast<float>(mt19937_next_u32() % 60u);
                    second[1] = 15.0f;
                    second[2] = static_cast<unsigned>(selector_random_roll(4));
                    spawn_offset(YuyukoObjectKochouYumeNoMaiA, 44, 85.0, second, 3);
                }
            }
            ++count_0;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 5)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 4 && (!button_held || sequence_time > 25))
            next_sequence_block();
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            if (button_held == 1)
                emit_effect(CommonEffectShockwave, position_x - (23 * signed_facing()),
                            position_y + 107.0, facing, 1);
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(YuyukoObjectKochouYumeNoMaiA, -23, 107.0, packet, 3);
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
    }
    case YuyukoSkillSakasaByoubu: {
        if (frame_index >= 7)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        velocity_x = velocity_x + 0.5;
        if (velocity_x > 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 1)
                velocity_x = -20.0f;
            if (!frame_timer && frame_index == 2) {
                dispatch_character_wave_handle(17);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                petal_sakasa_byoubu(45, 26.0);
            }
            if (!frame_timer && frame_index == 3)
                petal_sakasa_byoubu(58, 217.0);
            if (!frame_timer && frame_index == 4)
                petal_sakasa_byoubu(5, 266.0);
            if (!frame_timer && frame_index == 5)
                petal_sakasa_byoubu(-64, 234.0);
            if (!frame_timer && frame_index == 6)
                petal_sakasa_byoubu(-90, 132.0);
        }

        return;
    }
    case YuyukoSkillSakasaByoubu + SkillStrong: {
        if (frame_index >= 7)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        velocity_x = velocity_x + 0.5;
        if (velocity_x > 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 1)
                velocity_x = -20.0f;
            if (!frame_timer && frame_index == 2) {
                dispatch_character_wave_handle(17);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                petal_sakasa_byoubu(45, 26.0);
            }
            if (!frame_timer && frame_index == 3)
                petal_sakasa_byoubu(58, 217.0);
            if (!frame_timer && frame_index == 4)
                petal_sakasa_byoubu(5, 266.0);
            if (!frame_timer && frame_index == 5)
                petal_sakasa_byoubu(-64, 234.0);
            if (!frame_timer && frame_index == 6)
                petal_sakasa_byoubu(-90, 132.0);
        }

        return;
    }
    case YuyukoSkillSakasaByoubu + SkillAirborne:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        else {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        attack_state.skill_index = 7;
        velocity_x = velocity_x + 0.5;
        if (velocity_x > 0.0f)
            velocity_x = 0.0f;
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2) {
                velocity_x = -20.0f;
                velocity_y = 10.0f;
                acceleration_y = 0.35f;
                dispatch_character_wave_handle(17);
                consume_spirit(200, 120);
                charge_card_gauge(50);
                petal_sakasa_byoubu(80, 40.0);
            }
            if (!frame_timer && frame_index == 3)
                petal_sakasa_byoubu(95, 230.0);
            if (!frame_timer && frame_index == 4)
                petal_sakasa_byoubu(20, 290.0);
            if (!frame_timer && frame_index == 5)
                petal_sakasa_byoubu(-80, 250.0);
            if (!frame_timer && frame_index == 6)
                petal_sakasa_byoubu(-110, 160.0);
        }
        if (sequence_index == 1 && sequence_time >= 50)
            set_action(FighterFall);
        return;
    case FighterSkillActionLast:
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35u;
            float packet[3] = {-20 - random_2, static_cast<short>(mt19937_next_u32() % 5u + 10),
                               0.0f};
            spawn_owned_object_via_manager(YuyukoObjectUnlistedSkill,
                                           20 * signed_facing() * (count_0 + 1) + position_x,
                                           position_y, facing, 1, packet, 3);
            packet[0] = mt19937_next_u32() % 360u;
            packet[1] = 0.0f;
            packet[2] = 1.0f;
            spawn_owned_object_via_manager(YuyukoObjectShotC,
                                           20 * signed_facing() * (count_0 + 1) + position_x,
                                           position_y, facing, 1, packet, 3);
            if (count_0 == 1) {
                dispatch_character_wave_handle(0);
                consume_spirit(200, 120);
            }
            ++count_0;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            count_0 = 1;
        return;

    case YuyukoSpellGhastlyDream:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 2 && sequence_time >= 48) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2))
            sequence_time = 0;
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                spell_flash(0, 125.0, 2);
            if (!frame_timer && frame_index == 4)
                ring_spell(YuyukoObjectGhastlyDream, false);
        }
        return;
    case YuyukoSpellYomotsuHirasaka:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1 && sequence_time >= 48) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(YuyukoObjectYomotsuHirasaka, 105, 146.0, packet, 3);
            dispatch_character_wave_handle(51);
        }
        if (!sequence_index && !frame_timer && frame_index == 2)
            spell_flash(-40, 150.0, 1);
        return;
    case YuyukoSpellYomotsuHirasaka + SpellAirborne:
        if (sequence_index == 4)
            resolve_stage_surface_landing_transition();
        if (sequence_index <= 2)
            publish_texture_state(2, 2);
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                select_sequence(4);
                return;
            }
        }
        if (sequence_index == 1 && sequence_time >= 48) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(YuyukoObjectYomotsuHirasaka, 105, 146.0, packet, 3);
            dispatch_character_wave_handle(51);
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2) {
                velocity_0 = velocity_x;
                velocity_1 = velocity_y;
                zero_velocity_acceleration();
                spell_flash(-40, 150.0, 1);
            }
            if (!frame_timer && frame_index == 3) {
                velocity_x = velocity_0;
                velocity_y = velocity_1;
            }
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 1)
            acceleration_y = 0.2f;
        return;
    case YuyukoSpellMujuNoYume:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 7) {
                float packet[3] = {0.0f, 25.0f, 0.0f};
                spawn_offset(YuyukoObjectMujuNoYume, 85, 140.0, packet, 3);
                dispatch_character_wave_handle(52);
            }
            if (!frame_timer && frame_index == 2)
                spell_flash(-80, 145.0, 2);
        }
        return;
    case YuyukoSpellKashoNoEimin:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 2 && count_1 >= 60) {
            next_sequence_block();
            return;
        }
        if (flag_0 == 1) {
            if (count_1 % 30 == 0 && speed_1 < 6.0f) {
                ring_spell(YuyukoObjectKashoNoEimin, true);
                speed_1 = speed_1 + 5.0;
            }
            ++count_1;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2))
            sequence_time = 0;
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                spell_flash(0, 125.0, 4);
            if (!frame_timer && frame_index == 4)
                flag_0 = 1;
        }
        return;
    case YuyukoSpellGensoukyouYomigaeri:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1 && sequence_time >= 24) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_owned_object_via_manager(YuyukoObjectGensoukyouYomigaeri, peer()->position_x,
                                           0.0f, facing, 1, packet, 3);
            dispatch_character_wave_handle(54);
        }
        if (!sequence_index && !frame_timer && frame_index == 1)
            spell_flash(10, 130.0, 5);
        return;
    case YuyukoSpellMujuPromissoryNote:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 7) {
                float packet[3] = {0.0f, 25.0f, 0.0f};
                spawn_offset(YuyukoObjectMujuPromissoryNote, 85, 140.0, packet, 3);
                dispatch_character_wave_handle(52);
            }
            if (!frame_timer && frame_index == 2)
                spell_flash(-80, 145.0, 4);
        }
        return;
    case YuyukoSpellChouNoHane:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 2 && sequence_time >= 48) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2))
            sequence_time = 0;
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2)
                spell_flash(0, 125.0, 2);
            if (!frame_timer && frame_index == 4) {
                float packet[3];
                for (float n = 0.0f; n < 12.0f; n = n + 1.0) {
                    packet[0] = n * 30.0;
                    packet[1] = 4.0f;
                    packet[2] = 12.0f;
                    orbit_spell(YuyukoObjectChouNoHane, packet, false);
                }
                dispatch_character_wave_handle(10);
            }
        }
        return;
    case YuyukoSpellAgehaShisou:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 1) {
            if (sequence_time % 15 == 0 && count_0 <= 3)
                pair_ageha_shisou(false);
            if (sequence_time >= 60) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && sequence_time >= 0) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2))
            sequence_time = 0;
        if (!sequence_index && !frame_timer && frame_index == 3) {
            spell_flash(-40, 153.0, 4);
            float packet[3] = {0.0f, 0.0f, 14.0f};
            spawn_owned_object_via_manager(YuyukoObjectAgehaShisou,
                                           position_x - 20 * signed_facing(), position_y, facing,
                                           -1, packet, 3);
        }
        return;
    case YuyukoSpellAgehaShisou + SpellAirborne:
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        if (sequence_index <= 2)
            publish_texture_state(2, 2);
        if (sequence_index == 3 || sequence_index == 4) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(5);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (sequence_index == 1) {
            if (sequence_time % 15 == 0 && count_0 <= 3)
                pair_ageha_shisou(true);
            if (sequence_time >= 60) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && sequence_time >= 0) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 2))
            sequence_time = 0;
        if (!sequence_index && !frame_timer && frame_index == 3) {
            spell_flash(-40, 153.0, 4);
            float packet[3] = {0.0f, 0.0f, 14.0f};
            spawn_owned_object_via_manager(YuyukoObjectAgehaShisou,
                                           position_x - 20 * signed_facing(), position_y, facing,
                                           -1, packet, 3);
        }
        if (sequence_index == 3 && !frame_timer && frame_index == 2)
            acceleration_y = 0.25f;
        return;

    case YuyukoSpellYuugaYuugatou:
        resolve_stage_surface_landing_transition();
        publish_texture_state(2, 2);
        if (sequence_index == 2 && sequence_time >= 32) {
            next_sequence_block();
            return;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            dispatch_character_wave_handle(13);
            attack_state.collision_result = th105::CollisionHitConfirm;
            float packet[3];
            for (int angle = 0; angle < 360; angle += 40) {
                packet[0] = angle;
                packet[1] = 600.0f;
                packet[2] = 1.0f;
                spawn_owned_object_via_manager(YuyukoObjectYuugaYuugatou, peer()->position_x,
                                               peer()->position_y + 100.0, facing, 1, packet, 3);
            }
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            spell_flash(0, 150.0, 3);
        return;
    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 6) {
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
        decelerate(0.5, true);
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer) {
                if (frame_index == 4) {
                    mode_melee(4.0f);
                    velocity_x = 10.0f;
                    carry_dash_momentum = 0;
                }
                if (!frame_timer && frame_index == 5)
                    dispatch_character_wave_handle(0);
            }
            if (frame_index >= 6)
                decelerate(1.2f, false);
        }
        return;
    case FighterStoryDashForward:
        if (velocity_x > 12.0f) {
            velocity_x = velocity_x - 0.5;
            if (velocity_x < 12.0f)
                velocity_x = 12.0f;
        }
        if (advance_frame_and_dispatch()) {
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
            velocity_x = velocity_x + 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            if (sequence_time % 5 == 0)
                dash_dust(true);
            velocity_y = velocity_y - 0.5;
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                select_sequence(2);
                return;
            }
        }
        if (advance_frame_and_dispatch()) {
            set_action(FighterStoryIdle);
            return;
        }
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            velocity_x = -14.0f;
            velocity_y = 4.0f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterStoryLand:
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                next_sequence_block();
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 1) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x <= 0.0f) {
                velocity_x = 0.0f;
                if (++count_0 >= 2) {
                    next_sequence_block();
                    velocity_x = -5.0f;
                    velocity_y = 5.0f;
                }
            }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y = velocity_y - 0.25;
            double next_y = velocity_y + position_y;
            if (stage_surface_height_at_x(this) >= next_y && velocity_y < 0.0f) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    case YuyukoMeikaiMysterySpotPattern: {
        if (sequence_index == 1) {
            float packet[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                if (!sequence_time || sequence_time == 60 || sequence_time == 120)
                    difficulty_story_meikai_mystery_spot(packet, false);
                if (sequence_time >= 180) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyHard:
                if (!sequence_time || sequence_time == 60)
                    difficulty_story_meikai_mystery_spot(packet, false);
                if (sequence_time >= 150) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyNormal:
                if (!sequence_time)
                    difficulty_story_meikai_mystery_spot(packet, true);
                if (sequence_time >= 120) {
                    next_sequence_block();
                    return;
                }
                break;
            case DifficultyEasy:
                if (!sequence_time)
                    difficulty_story_meikai_mystery_spot(packet, true);
                if (sequence_time >= 90) {
                    next_sequence_block();
                    return;
                }
                break;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1)) {
            float packet[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(YuyukoStoryObjectMeikaiMysterySpot, 50, 170.0, packet, 3);
            packet[2] = 5.0f;
            spawn_offset(YuyukoStoryObjectMeikaiMysterySpot, 50, 170.0, packet, 3);
        }
        return;
    }
    case YuyukoChouNoHanePatternA: {
        if (!sequence_index && frame_index == 2 && velocity_y > 0.0f) {
            velocity_y -= acceleration_y;
            if (velocity_y < 1.0f)
                velocity_y = 1.0f;
        }
        if (sequence_index == 1) {
            float packet[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                difficulty_story_chou_no_hane(packet, 5, 10.0);
                break;
            case DifficultyHard:
                difficulty_story_chou_no_hane(packet, 10, 12.0);
                break;
            case DifficultyNormal:
                difficulty_story_chou_no_hane(packet, 15, 15.0);
                break;
            case DifficultyEasy:
                difficulty_story_chou_no_hane(packet, 20, 20.0);
                break;
            default:
                goto difficulty_story_chou_no_hane_done;
            }
            if (sequence_time >= 210) {
                next_sequence_block();
                return;
            }
        }
    difficulty_story_chou_no_hane_done:
        if (sequence_index == 2 || sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(4);
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_time) {
            if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
                zero_velocity_acceleration();
            if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 3)) {
                double y = position_y;
                if (stage_surface_height_at_x(this) >= y)
                    set_action(FighterStoryIdle);
                else
                    acceleration_y = 0.2f;
            }
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            velocity_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(13))) + 2.0;
            acceleration_y = 0.25f;
        }
        return;
    }
    case YuyukoChouNoHanePatternB:
        fade_alpha();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_time) {
            if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
                dispatch_character_wave_handle(55);
            if (!sequence_time) {
                if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 3)) {
                    position_x =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(300))) +
                        250.0 + position_x;
                    dispatch_character_wave_handle(55);
                }
                if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 4))
                    return;
            }
        }
        // Falls through to 726 except for entry 4.
    case YuyukoChouNoHanePatternC:
        fade_alpha();
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_time) {
            if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 1))
                dispatch_character_wave_handle(55);
            if ((!sequence_time && !frame_timer && !frame_index && sequence_index == 3)) {
                double x = position_x;
                position_x =
                    x -
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(300))) + 250.0);
                dispatch_character_wave_handle(55);
            }
        }
        return;
    case ENTER_STORY_HOVER:
        if (sequence_index >= 1) {
            velocity_y -= acceleration_y;
            if (++count_0 >= 60) {
                zero_velocity_acceleration();
                set_action(STORY_HOVER);
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) {
            facing = -1;
            velocity_x = (640.0 - position_x) / 60.0 * -1.0;
            velocity_y = 18.5f;
            acceleration_y = 0.5f;
        }
        return;
    case STORY_HOVER:
        position_x = 640.0f;
        if (sequence_index == STORY_HOVER_APPEARANCE && frame_index <= 2 &&
            sequence_time % 5 == 0) {
            float payload[3] = {
                static_cast<unsigned>(selector_random_roll(360)),
                static_cast<float>(static_cast<unsigned>(selector_random_roll(250))) + 50.0, 3.0f};
            spawn_owned_object_via_manager(
                STORY_HOVER_AURA,
                lookup_orientation_cosine_quantized_abs(-payload[0]) * payload[1] * facing +
                    position_x,
                lookup_orientation_cosine_quantized_abs(-payload[0]) * payload[1] +
                    (position_y + 100.0),
                facing, -1, payload, 3);
        }
        if (sequence_index == STORY_HOVER_WINDUP && sequence_time >= 120) {
            next_sequence_block();
            return;
        }
        if (sequence_index == STORY_HOVER_BARRAGE) {
            position_y =
                lookup_orientation_sine_quantized_abs(sequence_time * 3.0) * radius_2 + saved_y_1;
            radius_2 = radius_2 + 0.1f;
            if (radius_2 >= 60.0f)
                radius_2 = 60.0f;
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_time && !frame_timer && !frame_index &&
            sequence_index == STORY_HOVER_WINDUP) {
            finish_story_state();
            float payload[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(STORY_HOVER_AURA, 0, 100.0, payload, 3);
            payload[2] = 0.0f;
            spawn_owned_object_via_manager(STORY_HOVER_AURA, position_x, position_y, facing, -1,
                                           payload, 3);
            dispatch_character_wave_handle(17);
        }
        if (sequence_index == STORY_HOVER_APPEARANCE && !frame_timer && frame_index == 2) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            spawn_owned_object_via_manager(STORY_HOVER_AURA, position_x, position_y + 100.0, facing,
                                           -1, payload, 3);
            dispatch_character_wave_handle(18);
        }
        return;
    case FighterStorySpellDeclare:
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 7)
            finish_story_state();
        return;
    case FighterStoryEntranceLeap:
        if (!sequence_index) {
            velocity_y = velocity_y - 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                dispatch_indexed_event_member(SystemSoundLand);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStoryIdle);
        return;
    case FighterStoryEntrance:
        if (sequence_index <= 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                dispatch_indexed_event_member(SystemSoundLand);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (advance_frame_and_dispatch())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if (sequence_index <= 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                dispatch_indexed_event_member(SystemSoundLand);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 2) {
            velocity_x = velocity_x - 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                position_x = 800.0f;
            }
            if (position_x < 800.0f)
                position_x = 800.0f;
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
