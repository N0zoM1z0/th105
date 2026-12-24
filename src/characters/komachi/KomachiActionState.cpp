#include "battle/effects/EffectIds.hpp"
#include "audio/SystemSounds.hpp"
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include <deque>
#include "battle/spell/Spell.hpp"
#include "battle/BattleState.hpp"
#include "engine/AbsoluteScalarFloat.hpp"
#include "engine/SqrtFloat.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/WeatherIds.hpp"
#include "engine/BattleMath.hpp"
#include "battle/BattleCamera.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/komachi/KomachiActions.hpp"

using namespace th105;

// 0x005E20E0: per-frame behaviour of Komachi's current action.
__forceinline Character *Komachi::peer()
{
    return attack_state.opponent;
}

__forceinline Character *Komachi::owner()
{
    return attack_state.owner_fighter;
}

__forceinline int Komachi::signed_facing()
{
    return facing;
}

__forceinline unsigned char Komachi::ufacing()
{
    return facing;
}

__forceinline bool Komachi::at_sequence_start(short seq)
{
    return !sequence_time && !frame_timer && !frame_index && sequence_index == seq;
}

__forceinline void Komachi::dash_dust(bool reverse)
{
    emit_effect(CommonEffectDashLineAlternate,
                position_x + 50.0 - static_cast<float>(mt19937_next_u32() % 100u),
                (mt19937_next_u32() % 200u) + position_y,
                reverse ? static_cast<unsigned char>(-facing) : ufacing(), 1);
}

__forceinline void Komachi::dash_effects(bool reverse, double height, bool ahead)
{
    emit_effect(CommonEffectDashRing,
                ahead ? static_cast<float>(80 * static_cast<signed char>(
                                                    reverse ? static_cast<unsigned char>(-facing)
                                                            : static_cast<unsigned char>(facing)) +
                                           position_x)
                      : position_x,
                position_y + height,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    emit_effect(CommonEffectDashBurst, position_x, position_y + height,
                reverse ? static_cast<unsigned char>(-facing) : static_cast<unsigned char>(facing),
                1);
    play_shared_sound(SystemSoundDash);
}

__forceinline void Komachi::idle_motion()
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

__forceinline void Komachi::normal_jump(float vx)
{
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
    if (at_sequence_start(1)) {
        velocity_x = vx;
        velocity_y = 15.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
    }
}

__forceinline void Komachi::face_peer()
{
    if (position_x > peer()->position_x)
        facing = -1;
    if (position_x < peer()->position_x)
        facing = 1;
}

__forceinline void Komachi::check_story_card_damage_expiry()
{
    story_card_damage_remaining = story_card_damage_threshold - attack_state.round_damage;
    if (story_card_damage_remaining <= 0 && current_action >= FighterStoryIdle &&
        story_card_crush_pending == 1) {
        if ((facing == 1 && position_x > peer()->position_x) ||
            (facing == -1 && position_x < peer()->position_x))
            facing = -facing;
        set_action(FighterStoryCardCrush);
        story_card_crush_pending = 0;
        unread_story_flag = 0;
        emit_effect(CommonEffectStoryCardCrushBanner, position_x, position_y + 100.0, ufacing(), 1);
    }
}

__forceinline void Komachi::recovery_jump(float vx)
{
    if (!sequence_index || sequence_index == 3)
        resolve_stage_surface_landing_transition();
    else {
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            select_sequence(3);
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
    if (sequence_index == 3 && frame_index == 1 && !frame_timer)
        face_peer();
    if (at_sequence_start(1)) {
        velocity_y = 6.0f;
        velocity_x = vx;
        acceleration_y = 0.5f;
    }
}

__forceinline void Komachi::high_jump(float vx, float vy, float gravity, bool clamp,
                                      bool floor_after)
{
    if (!sequence_index)
        resolve_stage_surface_landing_transition();

    if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
        set_action(FighterLand);
        position_y = stage_surface_height_at_x(this);
        zero_velocity_acceleration();
        return;
    }

    if (!floor_after &&
        (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f))
        graze_time = 2;
    if (sequence_index > 0) {
        velocity_y -= acceleration_y;
        if (clamp && velocity_y < -20.0f)
            velocity_y = -20.0f;
    }
    if (floor_after &&
        (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) || velocity_y > 0.0f))
        graze_time = 2;

    if (sequence_index == 1 && velocity_y < 4.0f)
        select_sequence(2);
    advance_animation();

    if (at_sequence_start(1)) {
        velocity_x = vx;
        velocity_y = vy;
        acceleration_y = gravity;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, ufacing(), 1);
    }
}

__forceinline void Komachi::decelerate(double amount, bool clear)
{
    velocity_x -= amount;
    if (velocity_x < 0.0f) {
        velocity_x = 0.0f;
        if (clear)
            carry_dash_momentum = 0;
    }
}

__forceinline void Komachi::attack_far_a()
{
    if (carry_dash_momentum)
        decelerate(0.5, true);
    if (velocity_x > 0.0f && frame_index >= 7)
        decelerate(0.5, false);
    if (advance_animation())
        set_action(FighterStand);
    if (!frame_timer) {
        if (frame_index == 4) {
            play_shared_sound(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        if (!frame_timer) {
            if (frame_index == 3)
                velocity_x = 10.0f;
            if (!frame_timer && frame_index == 7)
                velocity_x *= 0.25;
        }
    }
}

__forceinline void Komachi::charge(int xoff, double height)
{
    next_sequence_block();
    int direction = ufacing();
    float y = position_y + height;
    float x = xoff < 0
                  ? static_cast<float>(position_x - (-xoff) * static_cast<signed char>(direction))
                  : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x);
    emit_effect(CommonEffectShockwave, x, y, direction, 1);
}

__forceinline void Komachi::ring_dakkon_no_gi_a()
{
    play_shared_sound(SystemSoundSwingHeavy);
    for (int angle = 0; angle < 360; angle += 45) {
        float params[3] = {(static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                               (angle + 30.0),
                           10.0f, 2.0f};
        spawn_ring_dakkon_no_gi_a(params, 228);
    }
}

__forceinline void Komachi::spawn_offset(int object, int xoff, double height, float *params,
                                         int count)
{
    int direction = ufacing();
    float y = position_y + height;
    float x =
        xoff == 0
            ? position_x
            : (xoff < 0
                   ? static_cast<float>(position_x - (-xoff) * static_cast<signed char>(direction))
                   : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x));
    spawn_owned_object_via_manager(object, x, y, direction, 1, params, count);
}

__forceinline void Komachi::aim(float low, float high)
{
    float dx = (peer()->position_x - position_x) * facing;
    angle_2 = -atan2_degrees(peer()->position_y - position_y, dx);
    if (angle_2 < low)
        angle_2 = low;
    if (angle_2 > high)
        angle_2 = high;
}

__forceinline void Komachi::start_shot_b(float low, float high, bool early_flag)
{
    charge_card_gauge(30);
    if (early_flag)
        flag_0 = 1;
    aim(low, high);
    flag_0 = 1;
    consume_spirit(200, 45);
}

__forceinline void Komachi::stream_shot_b(int limit, double bias, int x, double y, bool reverse,
                                          bool narrow)
{
    if (count_1 % 2 == 0 && count_2 < limit) {
        play_character_sound(0);
        float params[3];
        if (narrow) {
            params[SpawnParamHeading] = angle_2 - count_2 + 6.0;
            params[SpawnParamSpeed] = count_2 * 1.5 + 9.0;
        } else if (reverse) {
            params[SpawnParamHeading] = angle_2 - count_2 * 5.0 + bias;
            params[SpawnParamSpeed] = count_2 + 10.0;
        } else {
            double step = count_2 * 5.0;
            params[SpawnParamHeading] = step + angle_2 - bias;
            params[SpawnParamSpeed] = count_2 + 10.0;
        }
        params[SpawnParamVariant] = count_2 % 3;
        spawn_offset(KomachiObjectShotB, x, y, params, 3);
        ++count_2;
    }
    ++count_1;
}

__forceinline void Komachi::ground_shot_b(bool reverse, float low, float high)
{
    resolve_stage_surface_landing_transition();
    if (!input_b)
        button_held = 0;
    if (flag_0 == 1) {
        if (!sequence_index)
            stream_shot_b(6, 15.0, 113, 128.0, reverse, false);
        if (sequence_index == 1)
            stream_shot_b(10, 25.0, 113, 128.0, reverse, false);
    }
    if (advance_animation())
        set_action(FighterStand);
    if (at_sequence_start(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 3 && button_held == 1) {
            charge(-35, 155.0);
            return;
        }
        if (!frame_timer && frame_index == 5)
            start_shot_b(low, high, false);
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 3)
        start_shot_b(low, high, false);
}

__forceinline void Komachi::emit_shot_c(float *params, double xoff, double yoff)
{
    if (xoff == 0.0) {
        spawn_owned_object_via_manager(
            KomachiObjectShotC,
            lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 150.0 * facing +
                position_x,
            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 150.0 + position_y +
                yoff,
            facing, 1, params, 3);
    } else {
        spawn_owned_object_via_manager(
            KomachiObjectShotC,
            (lookup_orientation_cosine_quantized_abs(-params[SpawnParamHeading]) * 150.0 + xoff) *
                    facing +
                position_x,
            lookup_orientation_sine_quantized_abs(-params[SpawnParamHeading]) * 150.0 + position_y +
                yoff,
            facing, 1, params, 3);
    }
}

__forceinline void Komachi::fan_shot_c(double spread, double second, float second_speed,
                                       double xoff, double yoff, bool charged, float low,
                                       float high)
{
    charge_card_gauge(50);
    play_character_sound(2);
    attack_state.collision_result = th105::CollisionHitConfirm;
    consume_spirit(200, 60);
    aim(low, high);
    float params[3] = {angle_2 + spread, 20.0f, 2.0f};
    emit_shot_c(params, xoff, yoff);
    params[SpawnParamHeading] = angle_2 - spread;
    emit_shot_c(params, xoff, yoff);
    if (charged) {
        params[SpawnParamHeading] = angle_2 + second;
        params[SpawnParamSpeed] = second_speed;
        params[SpawnParamVariant] = 2.0f;
        emit_shot_c(params, xoff, yoff);
        params[SpawnParamHeading] = angle_2 - second;
        emit_shot_c(params, xoff, yoff);
    }
}

__forceinline void Komachi::skill_cost(int wave)
{
    consume_spirit(200, 120);
    charge_card_gauge(50);
    play_character_sound(wave);
}

__forceinline void Komachi::fire_reaper_scythe(float variant, float upgraded_variant)
{
    float params[3] = {0.0f, 0.0f, variant};
    spawn_owned_object_via_manager(KomachiObjectReaperScythe, position_x, position_y, ufacing(), 1,
                                   params, 3);
    if (skill_levels[KomachiLevelReaperScythe] >= 4) {
        params[SpawnParamVariant] = upgraded_variant;
        spawn_owned_object_via_manager(KomachiObjectReaperScythe, position_x, position_y, ufacing(),
                                       1, params, 3);
    }
    skill_cost(16);
}

__forceinline void Komachi::ground_reaper_scythe(float variant, float upgraded_variant)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 4;
    if (advance_animation())
        set_action(FighterStand);
    if (at_sequence_start(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index && !frame_timer && frame_index == 10)
        fire_reaper_scythe(variant, upgraded_variant);
}

__forceinline void Komachi::stream_jibakurei(double speed)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 1;
    if (flag_0 == 1) {
        int limit = 5;
        if (skill_levels[KomachiLevelJibakurei] >= 2)
            limit = 6;
        if (skill_levels[KomachiLevelJibakurei] >= 4)
            limit = 8;
        if (count_1 < limit) {
            if (!(count_2 % 3)) {
                float params[3];
                params[SpawnParamHeading] =
                    -80.0 - (static_cast<float>(static_cast<unsigned>(selector_random_roll(20))));
                params[SpawnParamSpeed] =
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(50)))) * 0.1f +
                    speed;
                params[SpawnParamVariant] = 0.0f;
                spawn_owned_object_via_manager(KomachiObjectJibakurei,
                                               113 * signed_facing() + position_x, position_y,
                                               ufacing(), 1, params, 3);
                ++count_1;
            }
            ++count_2;
        }
    }
    if (advance_animation())
        set_action(FighterStand);
    if (!frame_timer && frame_index == 10) {
        flag_0 = 1;
        play_character_sound(12);
        consume_spirit(200, 120);
        charge_card_gauge(50);
    }
}

__forceinline bool Komachi::sweep_dakkon_no_gi_a(float heading, double speed, int timeout)
{
    if (attack_state.remaining_hits > 0 && attack_state.collision_result && ++count_0 >= 5) {
        attack_state.collision_result = 0;
        count_0 = 0;
    }
    if (!(sequence_time % 5)) {
        play_character_sound(29);
        float params[3] = {
            heading, (static_cast<float>(static_cast<unsigned>(selector_random_roll(5)))) + speed,
            0.0f};
        spawn_offset(KomachiObjectDakkonNoGiA, 120, 140.0, params, 3);
    }
    if (!(sequence_time % 15)) {
        for (int angle = 0; angle < 360; angle += 60) {
            float params[3] = {
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(30)))) +
                    (angle + 30.0),
                10.0f, 2.0f};
            spawn_ring_dakkon_no_gi_a(params, 120);
        }
    }
    if (sequence_time >= timeout) {
        next_sequence_block();
        return true;
    }
    return false;
}

__forceinline void Komachi::sweep_entry()
{
    emit_effect(CommonEffectSmokeB, position_x, position_y, ufacing(), -1);
    play_character_sound(18);
    consume_spirit(200, 120);
    charge_card_gauge(50);
}

__forceinline void Komachi::pair_mugen_no_michi(float heading)
{
    float params[3] = {heading, 10.0f, 0.0f};
    spawn_owned_object_via_manager(KomachiObjectMugenNoMichi, 200 * signed_facing() + position_x,
                                   position_y, ufacing(), 1, params, 3);
    params[SpawnParamVariant] = 4.0f;
    spawn_owned_object_via_manager(KomachiObjectMugenNoMichi, 200 * signed_facing() + position_x,
                                   position_y, ufacing(), -1, params, 3);
    skill_cost(19);
}

__forceinline void Komachi::ground_mugen_no_michi(unsigned &control)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 6;
    if (!control)
        button_held = 0;
    if (advance_animation())
        set_action(FighterStand);
    if (at_sequence_start(1))
        set_action(FighterStand);
    if (!sequence_index) {
        if (!frame_timer && frame_index == 7 && button_held) {
            charge(-100, 164.0);
            return;
        }
        if (!frame_timer && frame_index == 10)
            pair_mugen_no_michi(1.0f);
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 4)
        pair_mugen_no_michi(2.0f);
}

__forceinline void Komachi::accelerate_trial_welcome()
{
    push_0 += 0.2f;
    double limit = skill_levels[KomachiLevelTrialWelcome] * 1.5 + 4.0;
    if (limit < push_0)
        push_0 = limit;
}

__forceinline void Komachi::push_peer_away()
{
    Character *other = peer();
    outgoing_push_x = push_0;
    if ((other->position_x > position_x && other->facing == 1) ||
        (other->position_x < position_x && other->facing == -1))
        outgoing_push_x = -push_0;
}

__forceinline void Komachi::movement_trial_welcome(unsigned &control, unsigned &alternate,
                                                   bool clear_first)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 10;
    if (!control)
        button_held = 0;
    if (!sequence_index && frame_index >= 4) {
        accelerate_trial_welcome();
        push_peer_away();
    }
    if (sequence_index == 1) {
        accelerate_trial_welcome();
        if (!(sequence_time % 3)) {
            float params[3] = {
                static_cast<unsigned>(selector_random_roll(360)),
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(150)))) + 250.0,
                0.0f};
            spawn_owned_object_via_manager(KomachiObjectTrialWelcome, position_x, position_y,
                                           facing, 1, params, 3);
        }
        push_peer_away();
        if (sequence_time >= 10) {
            if (!button_held || sequence_time >= 90) {
                if (clear_first) {
                    attack_state.collision_result = 0;
                    next_sequence_block();
                } else {
                    next_sequence_block();
                    attack_state.collision_result = 0;
                }
                return;
            }
            if (alternate > 0) {
                select_sequence(3);
                attack_state.collision_result = 0;
                return;
            }
        }
    }
    if (sequence_index == 2) {
        push_0 -= 0.4f;
        if (push_0 < 0.0f)
            push_0 = 0.0f;
        outgoing_push_x = push_0;
        if (facing == peer()->facing)
            outgoing_push_x = -push_0;
    }
    if (advance_animation())
        set_action(FighterStand);
    if (at_sequence_start(1)) {
        play_character_sound(20);
        attack_state.collision_result = th105::CollisionHitConfirm;
    }
    if (at_sequence_start(3))
        set_action(FighterStand);
    if (!sequence_index && !frame_timer && frame_index == 5) {
        consume_spirit(200, 120);
        charge_card_gauge(50);
    }
    if (sequence_index == 2 && !frame_timer && frame_index == 3) {
        play_character_sound(16);
        for (int angle = 0; angle < 360; angle += 60) {
            float params[3] = {
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(30)))) +
                    (angle + 30.0),
                10.0f, 2.0f};
            spawn_ring_dakkon_no_gi_a(params, 120);
        }
    }
}

__forceinline void Komachi::primary_lazy_fuyuurei_b()
{
    play_character_sound(14);
    float params[3] = {angle_2 - count_2 * 25.0 + 25.0, 7.0f, 0.0f};
    spawn_offset(KomachiObjectLazyFuyuureiB, 90, 180.0, params, 3);
    ++count_2;
}

__forceinline void Komachi::ground_lazy_fuyuurei_b(unsigned &control)
{
    resolve_stage_surface_landing_transition();
    attack_state.skill_index = 3;
    if (sequence_index < 2 && !control)
        button_held = 0;
    if (flag_0 == 1) {
        if (!sequence_index) {
            if (!(count_1 % 6)) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                if (shots_2 < (skill_levels[KomachiLevelLazyFuyuurei] >= 4) + 3)
                    primary_lazy_fuyuurei_b();
            }
        } else if (!(count_1 % 6)) {
            attack_state.collision_result = th105::CollisionHitConfirm;
            int high = skill_levels[KomachiLevelLazyFuyuurei] >= 4;
            if (shots_2 < high + 3)
                primary_lazy_fuyuurei_b();
            else if (count_3 < high + 2) {
                play_character_sound(14);
                float params[3] = {angle_2 - count_3 * 25.0 + 12.5, 7.0f, 0.0f};
                spawn_offset(KomachiObjectLazyFuyuureiB, 90, 180.0, params, 3);
                ++count_3;
            }
        }
        ++count_1;
    }
    if (advance_animation())
        set_action(FighterStand);
    if (at_sequence_start(1)) {
        set_action(FighterStand);
        return;
    }
    if (!sequence_index) {
        if (!frame_timer && frame_index == 3 && button_held) {
            charge(10, 135.0);
            return;
        }
        if (!frame_timer && frame_index == 5) {
            flag_0 = 1;
            consume_spirit(200, 120);
            charge_card_gauge(50);
            aim(-20.0f, 10.0f);
        }
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 2) {
        flag_0 = 1;
        consume_spirit(200, 120);
        charge_card_gauge(50);
        aim(-20.0f, 10.0f);
    }
}

__forceinline void Komachi::aim_short()
{
    float dx = (peer()->position_x - position_x) * facing;
    tilt_2 = -(static_cast<int>(atan2_degrees(peer()->position_y - position_y, dx)));
    if (tilt_2 < -10)
        tilt_2 = -10;
    if (tilt_2 > 10)
        tilt_2 = 10;
}

__forceinline void Komachi::burst_lazy_fuyuurei_a()
{
    float params[3];
    params[SpawnParamHeading] = tilt_2 + 30.0 - (static_cast<float>(mt19937_next_u32() % 60u));
    params[SpawnParamSpeed] = 15.0f;
    params[SpawnParamVariant] = static_cast<unsigned>(selector_random_roll(4));
    spawn_offset(KomachiObjectLazyFuyuureiA, 44, 85.0, params, 3);
}

__forceinline void Komachi::ground_lonely_jibakurei_b(unsigned &control)
{
    resolve_stage_surface_landing_transition();
    if (!control)
        button_held = 0;
    if (flag_0 == 1) {
        if (!sequence_index) {
            if (!(count_1 % 5) && count_2 < 1) {
                play_character_sound(14);
                float params[3] = {count_2 * -60.0, 7.0f, 0.0f};
                spawn_offset(KomachiObjectLonelyJibakureiB, 90, 180.0, params, 3);
                ++count_2;
            }
            ++count_1;
        }
        if (sequence_index == 1) {
            if (!(count_1 % 5) && count_2 < 2) {
                play_character_sound(14);
                float params[3] = {45.0 - count_2 * 90.0, 7.0f, 0.0f};
                spawn_offset(KomachiObjectLonelyJibakureiB, 90, 180.0, params, 3);
                ++count_2;
            }
            ++count_1;
        }
    }
    if (advance_animation())
        set_action(FighterStand);
    if (at_sequence_start(1))
        set_action(FighterStand);
    if (!sequence_index) {
        if (!frame_timer && frame_index == 3 && button_held) {
            charge(10, 135.0);
            return;
        }
        if (!frame_timer && frame_index == 4) {
            flag_0 = 1;
            consume_spirit(200, 120);
            charge_card_gauge(50);
        }
    }
    if (sequence_index == 1 && !frame_timer && frame_index == 2) {
        flag_0 = 1;
        consume_spirit(200, 120);
        charge_card_gauge(50);
    }
}

__forceinline void Komachi::spell_flash(int xoff, double height, int outcome)
{
    pending_time_stop = 40;
    play_shared_sound(SystemSoundSpellDeclare);
    int direction = ufacing();
    float y = position_y + height;
    float x =
        xoff == 0
            ? position_x
            : (xoff < 0
                   ? static_cast<float>(position_x - (-xoff) * static_cast<signed char>(direction))
                   : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x));
    emit_effect(CommonEffectSpellCall, x, y, direction, 1);
    use_hand_card(0, outcome, 60);
    advance_weather_forecast();
}

__forceinline void Komachi::ring_dakkon_no_gi_a_at(float *params, int xoff)
{
    for (int angle = 0; angle < 360; angle += 45) {
        params[SpawnParamHeading] =
            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) + (angle + 30.0);
        params[SpawnParamSpeed] = 13.0f;
        params[SpawnParamVariant] = 2.0f;
        spawn_ring_dakkon_no_gi_a(params, xoff);
    }
}

__forceinline void Komachi::spell_ground_particles(int object, int random_range, double bias,
                                                   double speed, float variant)
{
    float params[3];
    params[SpawnParamHeading] =
        bias - (static_cast<float>(static_cast<unsigned>(selector_random_roll(random_range))));
    params[SpawnParamSpeed] =
        (static_cast<float>(static_cast<unsigned>(selector_random_roll(5)))) + speed;
    params[SpawnParamVariant] = variant;
    spawn_owned_object_via_manager(object, 80 * signed_facing() + position_x, position_y, ufacing(),
                                   1, params, 3);
}

__forceinline void Komachi::grab_peer()
{
    peer()->set_action(FighterHeldDoubledOver);
    peer()->zero_velocity_acceleration();
    next_sequence_block();
}

__forceinline void Komachi::spawn_ring_dakkon_no_gi_a(float *params, int xoff)
{
    if (params[SpawnParamHeading] >= 0.0f && params[SpawnParamHeading] <= 180.0f) {
        int direction = ufacing();
        float y = position_y;
        float x = xoff == 0
                      ? position_x
                      : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x);
        spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, x, y, direction, 1, params, 3);
    } else {
        int direction = ufacing();
        float y = position_y;
        float x = xoff == 0
                      ? position_x
                      : static_cast<float>(xoff * static_cast<signed char>(direction) + position_x);
        spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, x, y, direction, -1, params, 3);
    }
}

void Komachi::update_action()
{
    default_center_x = 0;
    default_center_y = 106;

    if (fighter_category == FighterCategoryStoryOpponent && hand_count > 0) {
        const short record_id = hand[0].record_id;
        switch (record_id) {
        case KomachiStoryAwakenedJibakurei + DifficultyEasy:
        case KomachiStoryAwakenedJibakurei + DifficultyNormal:
        case KomachiStoryAwakenedJibakurei + DifficultyHard:
        case KomachiStoryAwakenedJibakurei + DifficultyLunatic:
        case KomachiStorySenbetsuScythe + DifficultyEasy:
            check_story_card_damage_expiry();
            break;
        case KomachiStorySenbetsuScythe + DifficultyNormal:
        case KomachiStorySenbetsuScythe + DifficultyHard:
        case KomachiStorySenbetsuScythe + DifficultyLunatic:
        case KomachiStorySoulGame + DifficultyEasy:
            check_story_card_damage_expiry();
            break;
        }
    }
    if (orb_burst_ticks > 0)
        --orb_burst_ticks;
    else
        orb_burst_ticks = 0;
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
        velocity_x = 4.5f;
        break;

    case FighterWalkBackward:
        resolve_stage_surface_landing_transition();
        velocity_x = -4.5f;
        break;

    case FighterNeutralJump:
        normal_jump(0.0f);
        return;

    case FighterForwardJump:
        normal_jump(4.5f);
        return;

    case FighterBackwardJump:
        normal_jump(-4.5f);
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
        recovery_jump(14.5f);
        return;
    case FighterGetUpBack:
        recovery_jump(-14.5f);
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
        if (!sequence_index && frame_index == 12 && !frame_timer)
            face_peer();
        return;

    case FighterGroundDashForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        if (velocity_x > 10.0f) {
            velocity_x -= 0.5;
            if (velocity_x < 10.0f)
                velocity_x = 10.0f;
        }
        advance_animation();
        if (sequence_index == 1) {
            if (!(sequence_time % 5))
                dash_dust(false);
            if (input_vertical < 0) {
                if (input_horizontal * signed_facing() > 0)
                    set_action(FighterDashHighJumpForward);
                else
                    set_action(FighterDashHighJump);
                return;
            }
            ++count_0;
            if ((input_horizontal * signed_facing() <= 0 && count_0 > 5) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (at_sequence_start(1)) {
            velocity_x = 10.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundDashBack:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            !(sequence_time % 5))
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
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (at_sequence_start(1)) {
            velocity_x = -12.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.4f;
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
        if ((sequence_index == 1 || sequence_index == 2) && !(sequence_time % 5))
            dash_dust(false);
        advance_animation();
        if (at_sequence_start(1)) {
            velocity_x = 11.0f;
            velocity_y = -1.0f;
            acceleration_y = 0.5f;
            dash_effects(false, 110.0, true);
        }
        if (at_sequence_start(2))
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterAirDashBack:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            zero_velocity_acceleration();
            position_y = stage_surface_height_at_x(this);
            frame_timer = 0;
            set_action(FighterLand);
            return;
        }
        if (sequence_index < 3 && !(sequence_time % 5))
            dash_dust(true);
        advance_animation();
        if (at_sequence_start(1)) {
            velocity_x = -11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 3)
            face_opponent_and_flip_horizontal_velocity();
        return;
    case FighterGroundDashForwardBrake:
        resolve_stage_surface_landing_transition();
        velocity_x -= 0.5;
        if (velocity_x < 0.0f) {
            velocity_x = 0.0f;
            carry_dash_momentum = 0;
        }
        if (advance_animation()) {
            set_action(FighterStand);
            zero_velocity_acceleration();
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
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 0.0f;
        velocity_y = 20.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, ufacing(), 1);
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
        if (sequence_index > 0)
            velocity_y -= acceleration_y;
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 8.0f;
        velocity_y = 16.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, ufacing(), 1);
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
        if (sequence_index > 0)
            velocity_y -= acceleration_y;
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = -8.0f;
        velocity_y = 16.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, ufacing(), 1);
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
        if (sequence_index > 0)
            velocity_y -= acceleration_y;
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 2.0f;
        velocity_y = 20.0f;
        acceleration_y = 0.65f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, ufacing(), 1);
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
        if (sequence_index > 0)
            velocity_y -= acceleration_y;
        if (sequence_index == 1 && velocity_y < 4.0f)
            select_sequence(2);
        advance_animation();
        if (!at_sequence_start(1))
            return;
        velocity_x = 8.0f;
        velocity_y = 16.0f;
        acceleration_y = 0.6f;
        carry_dash_momentum = 0;
        emit_effect(CommonEffectSuperJump, position_x, position_y, ufacing(), 1);
        return;
    }

    case FighterFlight:
        if (advance_animation()) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(1))
            play_shared_sound(SystemSoundDash);
        if (at_sequence_start(6)) {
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
            turn_2 = heading_1 - static_cast<int>(angle_1);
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
            if ((!input_d && count_3 > 10) || spirit <= 0) {
                if ((!input_d && count_3 > 10) || spirit <= 0) {
                    reset_transform();
                    if (sequence_index == 1 || sequence_index == 2) {
                        unsigned char direction = ufacing();
                        double x = position_x;
                        if (direction == 1) {
                            if (peer()->position_x < x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(6);
                            } else
                                select_sequence(5);
                        } else if (peer()->position_x > x) {
                            facing = -direction;
                            velocity_x = -velocity_x;
                            select_sequence(6);
                        } else
                            select_sequence(5);
                    }
                    if (sequence_index == 3 || sequence_index == 4) {
                        unsigned char direction = ufacing();
                        double x = position_x;
                        if (direction == 1) {
                            if (peer()->position_x < x) {
                                facing = -1;
                                velocity_x = -velocity_x;
                                select_sequence(5);
                            } else
                                select_sequence(6);
                        } else if (peer()->position_x > x) {
                            facing = -direction;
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
        high_jump(0.0f, 20.0f, 0.65f, true, true);
        return;
    case FighterBorderEscapeJumpForward:
        high_jump(8.0f, 16.0f, 0.6f, true, true);
        return;
    case FighterBorderEscapeJumpBack:
        high_jump(-8.0f, 16.0f, 0.6f, true, true);
        return;
    case FighterGroundBorderEscapeForward:
        resolve_stage_surface_landing_transition();
        carry_dash_momentum = 1;
        advance_animation();
        if (sequence_index == 1) {
            if (!(sequence_time % 5))
                dash_dust(false);
            ++count_0;
            if ((input_horizontal * signed_facing() <= 0 && count_0 > 15) || count_0 > 45) {
                set_action(FighterGroundDashForwardBrake);
                return;
            }
        }
        if (at_sequence_start(1)) {
            velocity_x = 5.0f;
            dash_effects(false, 80.0, true);
        }
        return;
    case FighterGroundBorderEscapeBack:
        if (!sequence_index || sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (sequence_index == 3) {
            velocity_x += 2.0;
            if (velocity_x > 0.0f)
                velocity_x = 0.0f;
        }
        if (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)) &&
            !(sequence_time % 5))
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
        if (advance_animation()) {
            set_action(FighterStand);
            velocity_x = 0.0f;
            return;
        }
        if (at_sequence_start(1) && !flag_0) {
            flag_0 = 1;
            velocity_x = -10.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.4f;
            dash_effects(true, 80.0, false);
        }
        return;
    case FighterAirBorderEscapeBack:
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                set_action(FighterLand);
                return;
            }
        }
        if (sequence_index >= 2 && !(sequence_time % 5))
            dash_dust(true);
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(1)) {
            velocity_x = -11.0f;
            velocity_y = 4.0f;
            acceleration_y = 0.5f;
            dash_effects(true, 120.0, false);
        }
        if (at_sequence_start(3))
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
        if (sequence_index == 1 && !(sequence_time % 5))
            dash_dust(false);
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(1)) {
            velocity_x = 11.0f;
            velocity_y = -1.0f;
            acceleration_y = 0.5f;
            dash_effects(false, 110.0, true);
        }
        if (at_sequence_start(3))
            face_opponent_and_flip_horizontal_velocity();
        return;

    case FighterAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (velocity_x > 0.0f)
            decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2) {
            play_shared_sound(SystemSoundSwingLight);
            carry_dash_momentum = 0;
        }
        return;
    case FighterAttackFarA:
        resolve_stage_surface_landing_transition();
        if (!try_directional_high_jump(0))
            attack_far_a();
        return;
    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!input_a)
            button_held = 0;
        if (advance_animation()) {
            set_action(FighterStand);
            return;
        }
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held) {
                charge(246, 90.0);
                return;
            }
            if (!frame_timer && frame_index == 1) {
                play_shared_sound(SystemSoundSwingHeavy);
                velocity_x = 20.0f;
            }
            if (frame_index >= 2)
                decelerate(5.0, false);
        }
        if (sequence_index == 1) {
            if (!frame_timer && frame_index == 1)
                ring_dakkon_no_gi_a();
            decelerate(5.0, false);
        }
        return;
    case FighterAttack2A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (carry_dash_momentum > 0)
            decelerate(0.6f, true);
        if (advance_animation())
            set_action(FighterCrouch);
        if (!frame_timer && frame_index == 2)
            play_shared_sound(SystemSoundSwingLight);
        return;
    case FighterAttack3A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (!input_a)
            button_held = 0;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 3) {
            if (button_held) {
                charge(-45, 40.0);
                return;
            }
            play_shared_sound(SystemSoundSwingHeavy);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 1)
            ring_dakkon_no_gi_a();
        return;
    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (frame_index >= 2)
            decelerate(0.75, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 2)
            play_shared_sound(SystemSoundSwingMedium);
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
        if (!sequence_index && !frame_timer && frame_index == 4)
            play_shared_sound(SystemSoundSwingMedium);
        return;
    case FighterAirAttack6A:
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
        if (!sequence_index && !frame_timer && frame_index == 4)
            play_shared_sound(SystemSoundSwingHeavy);
        return;
    case FighterAirAttack2A:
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
        if (!sequence_index && !frame_timer && frame_index == 5)
            play_shared_sound(SystemSoundSwingHeavy);
        return;
    case FighterAirAttack8A:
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
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5) {
                if (velocity_y < 8.0f)
                    velocity_y = 8.0f;
                acceleration_y = 0.5f;
            }
            if (!frame_timer && frame_index == 6)
                play_shared_sound(SystemSoundSwingHeavy);
        }
        return;
    case FighterAirDiveAttack:
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                velocity_y = 0.0f;
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 1) {
            resolve_stage_surface_landing_transition();
            decelerate(0.5, false);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            play_shared_sound(SystemSoundSwingHeavy);
        return;
    case FighterAttackAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(0))
            return;
        if (frame_index >= 7)
            velocity_x -= 0.5;
        if (velocity_x < 0.0f)
            velocity_x = 0.0f;
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer) {
            if (frame_index == 3)
                velocity_x = 10.0f;
            if (!frame_timer) {
                if (frame_index == 5) {
                    play_shared_sound(SystemSoundSwingMedium);
                    carry_dash_momentum = 0;
                }
                if (!frame_timer && frame_index == 7)
                    velocity_x *= 0.25;
            }
        }
        return;
    case FighterAttackAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            play_shared_sound(SystemSoundSwingHeavy);
        return;
    case FighterAttackAAAA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(1))
            return;
        if (carry_dash_momentum)
            decelerate(0.5, true);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 8) {
                play_shared_sound(SystemSoundSwingHeavy);
                velocity_x = 15.0f;
            }
            if (!frame_timer && frame_index == 10)
                velocity_x = 0.0f;
        }
        return;

    case FighterShotB:
        ground_shot_b(false, -20.0f, 10.0f);
        return;
    case FighterShot6B:
        ground_shot_b(true, -40.0f, -20.0f);
        return;
    case FighterShot2B:
        resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        if (flag_0 == 1 && !sequence_index)
            stream_shot_b(8, 20.0, -5, 160.0, false, false);
        if (advance_animation())
            set_action(FighterCrouch);
        if (at_sequence_start(1)) {
            set_action(FighterCrouch);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 4)
            start_shot_b(-80.0f, -45.0f, false);
        return;
    case FighterAirShotB:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (flag_0 == 1) {
            if (!sequence_index)
                stream_shot_b(6, 15.0, 105, 162.0, false, false);
            if (sequence_index == 1)
                stream_shot_b(10, 25.0, 105, 162.0, false, false);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                charge(-20, 145.0);
                return;
            }
            if (!frame_timer && frame_index == 8)
                start_shot_b(-30.0f, 10.0f, false);
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 6)
                start_shot_b(-30.0f, 10.0f, false);
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot6B:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2) {
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                air_action_count = 0;
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        if (flag_0 == 1 && !sequence_index)
            stream_shot_b(10, 0.0, 100, 160.0, false, true);
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 6) {
                charge_card_gauge(30);
                work_float_2 = 0.0f;
                flag_0 = 1;
                consume_spirit(200, 45);
            }
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot2B:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (!input_b)
            button_held = 0;
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            acceleration_y = 0.0f;
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (flag_0 == 1) {
            if (!sequence_index)
                stream_shot_b(6, 15.0, 75, 110.0, false, false);
            if (sequence_index == 1)
                stream_shot_b(10, 25.0, 75, 110.0, false, false);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && button_held == 1) {
                charge(-20, 190.0);
                return;
            }
            if (!frame_timer && frame_index == 6)
                start_shot_b(20.0f, 50.0f, true);
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3)
                start_shot_b(20.0f, 40.0f, true);
            if (!frame_timer && frame_index == 7)
                acceleration_y = 0.5f;
        }
        return;
    case FighterDashShotB:
        resolve_stage_surface_landing_transition();
        decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 5)
            play_shared_sound(SystemSoundSwingHeavy);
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
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            charge_card_gauge(50);
            consume_spirit(200, 60);
            play_character_sound(1);
            aim(-40.0f, 40.0f);
            float params[3] = {angle_2, 3.0f, 0.0f};
            spawn_offset(KomachiObjectShotC, 87, 184.0, params, 3);
        }
        return;

    case FighterShot6C:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 7 && button_held) {
                charge(-100, 164.0);
                return;
            }
            if (!frame_timer && frame_index == 10)
                fan_shot_c(10.0, 7.0, 24.0f, 35.0, 120.0, false, -10.0f, 10.0f);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 4)
            fan_shot_c(10.0, 7.0, 24.0f, 35.0, 120.0, true, -10.0f, 10.0f);
        return;
    case REQUEST_ORB_BURSTS:
        resolve_stage_surface_landing_transition();
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 13) {
            charge_card_gauge(50);
            orb_burst_ticks = 10;
            consume_spirit(200, 60);
            play_character_sound(15);
            float params[3] = {0.0f, 85.0f, 4.0f};
            spawn_owned_object_via_manager(KomachiObjectShotC, 84 * signed_facing() + position_x,
                                           position_y, ufacing(), 1, params, 3);
            params[SpawnParamHeading] =
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(80)))) - 40.0;
            params[SpawnParamTilt1] =
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(80)))) - 40.0;
            spawn_owned_object_via_manager(KomachiObjectShotC, 84 * signed_facing() + position_x,
                                           position_y, ufacing(), 1, params, 3);
            params[SpawnParamHeading] =
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(80)))) - 40.0;
            params[SpawnParamTilt1] =
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(80)))) - 40.0;
            spawn_owned_object_via_manager(KomachiObjectShotC, 84 * signed_facing() + position_x,
                                           position_y, ufacing(), 1, params, 3);
        }
        return;
    case FighterAirShotC:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            set_action(FighterFall);
            return;
        }
        if (at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5) {
                charge_card_gauge(50);
                consume_spirit(200, 60);
                play_character_sound(1);
                aim(-40.0f, 40.0f);
                float params[3] = {angle_2, 3.0f, 0.0f};
                spawn_offset(KomachiObjectShotC, 65, 175.0, params, 3);
            }
            if (!frame_timer && frame_index == 10)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot6C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterFall);
        if (at_sequence_start(2))
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 2 && button_held) {
                charge(-70, 170.0);
                return;
            }
            if (!frame_timer && frame_index == 4)
                fan_shot_c(15.0, 10.0, 24.0f, 0.0, 140.0, false, -10.0f, 10.0f);
            if (!frame_timer && frame_index == 9)
                acceleration_y = 0.5f;
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3)
                fan_shot_c(15.0, 10.0, 24.0f, 0.0, 140.0, true, -10.0f, 10.0f);
            if (!frame_timer && frame_index == 8)
                acceleration_y = 0.5f;
        }
        return;
    case FighterAirShot2C:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        velocity_y -= acceleration_y;
        if (sequence_index < 2 &&
            static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
            select_sequence(2);
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (!input_c)
            button_held = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterFall);
        if (at_sequence_start(2))
            set_action(FighterFall);
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && button_held) {
                charge(-104, 224.0);
                return;
            }
            if (!frame_timer && frame_index == 7) {
                velocity_x = -5.0f;
                velocity_y = 7.5f;
                acceleration_y = 0.5f;
                fan_shot_c(10.0, 5.0, 16.0f, 0.0, 100.0, false, 40.0f, 70.0f);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 4) {
            velocity_x = -5.0f;
            velocity_y = 7.5f;
            acceleration_y = 0.5f;
            fan_shot_c(10.0, 5.0, 16.0f, 0.0, 100.0, true, 40.0f, 70.0f);
        }
        return;
    case FighterDashShotC:
        resolve_stage_surface_landing_transition();
        decelerate(0.5, false);
        if (advance_animation())
            set_action(FighterStand);
        if (!frame_timer && frame_index == 8) {
            play_shared_sound(SystemSoundSwingHeavy);
            carry_dash_momentum = 0;
        }
        return;

    case KomachiSkillMayowazuIkitaHitodama:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 10) {
            float params[3] = {0.0f, 10.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiObjectMayowazuIkitaHitodama,
                                           200 * signed_facing() + position_x, position_y,
                                           ufacing(), 1, params, 3);
            skill_cost(10);
        }
        return;
    case KomachiSkillMayowazuIkitaHitodama + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 0;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 10) {
            float params[3] = {0.0f, 20.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiObjectMayowazuIkitaHitodama,
                                           200 * signed_facing() + position_x, position_y,
                                           ufacing(), 1, params, 3);
            skill_cost(10);
        }
        return;
    case KomachiSkillReaperScythe:
        ground_reaper_scythe(0.0f, 3.0f);
        return;
    case KomachiSkillReaperScythe + SkillStrong:
        ground_reaper_scythe(2.0f, 5.0f);
        return;
    case KomachiSkillReaperScythe + SkillAirborne:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index <= 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        attack_state.skill_index = 4;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1) || at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 7)
                fire_reaper_scythe(0.0f, 3.0f);
            if (!frame_timer && frame_index == 12)
                acceleration_y = 0.25f;
        }
        return;
    case KomachiSkillReaperScythe + SkillAirborneStrong:
        if (sequence_index == 2)
            resolve_stage_surface_landing_transition();
        if (sequence_index <= 1) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                return;
            }
        }
        attack_state.skill_index = 4;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1) || at_sequence_start(2)) {
            set_action(FighterFall);
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 6)
                fire_reaper_scythe(1.0f, 4.0f);
            if (!frame_timer && frame_index == 11)
                acceleration_y = 0.25f;
        }
        return;
    case KomachiSkillPassingHitodama:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 10) {
            float params[3] = {0.0f, 10.0f, 0.0f};
            if (skill_levels[KomachiLevelPassingHitodama] >= 4)
                params[SpawnParamVariant] = 2.0f;
            if (facing == 1)
                spawn_owned_object_via_manager(KomachiObjectPassingHitodama,
                                               g_battle_camera.viewport_right + 100.0, position_y,
                                               -1, 1, params, 3);
            else
                spawn_owned_object_via_manager(KomachiObjectPassingHitodama,
                                               g_battle_camera.viewport_left - 100.0, position_y,
                                               -facing, 1, params, 3);
            skill_cost(10);
        }
        return;
    case KomachiSkillPassingHitodama + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 8;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 10) {
            float params[3] = {0.0f, 10.0f, 0.0f};
            if (skill_levels[KomachiLevelPassingHitodama] >= 4)
                params[SpawnParamVariant] = 2.0f;
            if (facing == -1)
                spawn_owned_object_via_manager(KomachiObjectPassingHitodama,
                                               g_battle_camera.viewport_right + 100.0, position_y,
                                               -1, 1, params, 3);
            else
                spawn_owned_object_via_manager(KomachiObjectPassingHitodama,
                                               g_battle_camera.viewport_left - 100.0, position_y,
                                               facing, 1, params, 3);
            skill_cost(10);
        }
        return;
    case KomachiSkillJibakurei:
        stream_jibakurei(20.0);
        return;
    case KomachiSkillJibakurei + SkillStrong:
        stream_jibakurei(25.0);
        return;
    case KomachiSkillShideNoKaze:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        if (sequence_index == 1 && sweep_dakkon_no_gi_a(1.0f, 10.0, 40))
            return;
        if (sequence_index == 3 && sweep_dakkon_no_gi_a(1.5f, 20.0, 40))
            return;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(3)) {
            set_action(FighterStand);
            return;
        }
        if (at_sequence_start(1)) {
            sweep_entry();
            if (skill_levels[KomachiLevelShideNoKaze] >= 4)
                select_sequence(3);
        }
        return;
    case KomachiSkillShideNoKaze + SkillStrong:
        resolve_stage_surface_landing_transition();
        attack_state.skill_index = 5;
        decelerate(0.25, false);
        if (sequence_index == 1 && sweep_dakkon_no_gi_a(1.0f, 10.0, 65))
            return;
        if (sequence_index == 3 && sweep_dakkon_no_gi_a(1.5f, 20.0, 65))
            return;
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(3)) {
            set_action(FighterStand);
            return;
        }
        if (at_sequence_start(1)) {
            sweep_entry();
            if (skill_levels[KomachiLevelShideNoKaze] >= 4) {
                select_sequence(3);
                return;
            }
        }
        if (!sequence_index && !frame_timer && frame_index == 5)
            velocity_x = 10.0f;
        return;
    case KomachiSkillDakkonNoGi: {
        attack_state.skill_index = 2;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(2)) {
            if (peer()->current_action <= FighterSkillActionLast) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                if (skill_levels[KomachiLevelDakkonNoGi] != 4) {
                    peer()->melee_invulnerable_time = 15;
                    peer()->bullet_invulnerable_time = 15;
                }
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (params[SpawnParamHeading] >= 0.0f &&
                            params[SpawnParamHeading] <= 180.0f)
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, 1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, -1, params, 3);
                    }
                }
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(peer()))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (!(params[SpawnParamHeading] >= 0.0f &&
                              params[SpawnParamHeading] <= 180.0f))
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, -1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, 1, params, 3);
                    }
                }
                saved_x_0 = position_x;
                saved_y_1 = position_y;
                position_x = peer()->position_x;
                position_y = peer()->position_y;
                peer()->position_x = saved_x_0;
                peer()->position_y = saved_y_1;
            }
            play_character_sound(13);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            flag_4 = 1;
        }
        if (at_sequence_start(3) &&
            !static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            select_sequence(4);
            return;
        }
        if (at_sequence_start(4)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
            params[SpawnParamSpeed] = 1.0f;
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 1)
            acceleration_y = 0.5f;
        return;
    }
    case KomachiSkillDakkonNoGi + SkillStrong: {
        attack_state.skill_index = 2;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(2)) {
            if (peer()->current_action <= FighterSkillActionLast) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (params[SpawnParamHeading] >= 0.0f &&
                            params[SpawnParamHeading] <= 180.0f)
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, 1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, -1, params, 3);
                    }
                }
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(peer()))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (!(params[SpawnParamHeading] >= 0.0f &&
                              params[SpawnParamHeading] <= 180.0f))
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, -1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, 1, params, 3);
                    }
                }
                if (skill_levels[KomachiLevelDakkonNoGi] == 4) {
                    float ring[3] = {0.0f, 0.0f, 4.0f};
                    for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
                        float angle = -n * 60.0;
                        spawn_owned_object_via_manager(
                            KomachiObjectDakkonNoGiB,
                            lookup_orientation_cosine_quantized_abs(angle) * 200.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(angle) * 200.0 +
                                (position_y + 100.0),
                            facing, 1, ring, 3);
                    }
                } else {
                    peer()->melee_invulnerable_time = 15;
                    peer()->bullet_invulnerable_time = 15;
                }
                saved_x_0 = position_x;
                saved_y_1 = position_y;
                position_x = peer()->position_x;
                position_y = peer()->position_y;
                peer()->position_x = saved_x_0;
                peer()->position_y = saved_y_1;
            }
            play_character_sound(13);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            flag_4 = 1;
        }
        if (at_sequence_start(3) &&
            !static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            select_sequence(4);
            return;
        }
        if (at_sequence_start(4)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
            params[SpawnParamSpeed] = 1.0f;
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 1)
            acceleration_y = 0.5f;
        return;
    }
    case KomachiSkillDakkonNoGi + SkillAirborne: {
        attack_state.skill_index = 2;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(2)) {
            if (peer()->current_action <= FighterSkillActionLast) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (params[SpawnParamHeading] >= 0.0f &&
                            params[SpawnParamHeading] <= 180.0f)
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, 1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, -1, params, 3);
                    }
                }
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(peer()))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (!(params[SpawnParamHeading] >= 0.0f &&
                              params[SpawnParamHeading] <= 180.0f))
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, -1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, 1, params, 3);
                    }
                }
                if (skill_levels[KomachiLevelMugenNoMichi] != 4) {
                    peer()->melee_invulnerable_time = 15;
                    peer()->bullet_invulnerable_time = 15;
                }
                saved_x_0 = position_x;
                saved_y_1 = position_y;
                position_x = peer()->position_x;
                position_y = peer()->position_y;
                peer()->position_x = saved_x_0;
                peer()->position_y = saved_y_1;
            }
            play_character_sound(13);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            flag_4 = 1;
        }
        if (at_sequence_start(3) &&
            !static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            select_sequence(4);
            return;
        }
        if (at_sequence_start(4)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
            params[SpawnParamSpeed] = 1.0f;
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 1)
            acceleration_y = 0.5f;
        return;
    }
    case KomachiSkillDakkonNoGi + SkillAirborneStrong: {
        attack_state.skill_index = 2;
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterFall);
        if (at_sequence_start(2)) {
            if (peer()->current_action <= FighterSkillActionLast) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(KomachiObjectDakkonNoGiB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (params[SpawnParamHeading] >= 0.0f &&
                            params[SpawnParamHeading] <= 180.0f)
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, 1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, -1, params, 3);
                    }
                }
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(peer()))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (!(params[SpawnParamHeading] >= 0.0f &&
                              params[SpawnParamHeading] <= 180.0f))
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, -1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           facing, 1, params, 3);
                    }
                }
                if (skill_levels[KomachiLevelDakkonNoGi] == 4) {
                    float ring[3] = {0.0f, 0.0f, 4.0f};
                    for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
                        float angle = -n * 60.0;
                        spawn_owned_object_via_manager(
                            KomachiObjectDakkonNoGiB,
                            lookup_orientation_cosine_quantized_abs(angle) * 200.0 * facing +
                                position_x,
                            lookup_orientation_sine_quantized_abs(angle) * 200.0 +
                                (position_y + 100.0),
                            facing, 1, ring, 3);
                    }
                } else {
                    peer()->melee_invulnerable_time = 15;
                    peer()->bullet_invulnerable_time = 15;
                }
                saved_x_0 = position_x;
                saved_y_1 = position_y;
                position_x = peer()->position_x;
                position_y = peer()->position_y;
                peer()->position_x = saved_x_0;
                peer()->position_y = saved_y_1;
            }
            play_character_sound(13);
            consume_spirit(200, 120);
            charge_card_gauge(50);
            flag_4 = 1;
        }
        if (at_sequence_start(3) &&
            !static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
            select_sequence(4);
            return;
        }
        if (at_sequence_start(4)) {
            set_action(FighterStand);
            return;
        }
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
            params[SpawnParamSpeed] = 1.0f;
            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiB, position_x, position_y + 100.0,
                                           ufacing(), -1, params, 3);
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 1)
            acceleration_y = 0.5f;
        return;
    }
    case KomachiSkillMugenNoMichi:
        ground_mugen_no_michi(input_b);
        return;
    case KomachiSkillMugenNoMichi + SkillStrong:
        ground_mugen_no_michi(input_c);
        return;
    case KomachiSkillTrialWelcome:
        movement_trial_welcome(input_b, input_c, false);
        return;
    case KomachiSkillTrialWelcome + SkillStrong:
        movement_trial_welcome(input_c, input_b, true);
        return;

    case KomachiSkillLazyFuyuurei:
        ground_lazy_fuyuurei_b(input_b);
        return;
    case KomachiSkillLazyFuyuurei + SkillStrong:
        ground_lazy_fuyuurei_b(input_c);
        return;
    case KomachiSkillLazyFuyuurei + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 3;
        velocity_y -= acceleration_y;
        double y = velocity_y + position_y;
        if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f && sequence_index < 5) {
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
                aim_short();
                play_character_sound(9);
                if (flag_4 == 1)
                    burst_lazy_fuyuurei_a();
                else
                    burst_lazy_fuyuurei_a();
            }
            ++count_0;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(5)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 4 && (!button_held || sequence_time > 25))
            next_sequence_block();
        if (at_sequence_start(1)) {
            if (button_held == 1) {
                int direction = ufacing();
                emit_effect(CommonEffectShockwave,
                            position_x - 23 * static_cast<signed char>(direction),
                            position_y + 107.0, direction, 1);
            }
            float params[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(KomachiObjectLazyFuyuureiA, -23, 107.0, params, 3);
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
    case KomachiSkillLonelyJibakurei:
        ground_lonely_jibakurei_b(input_b);
        return;
    case KomachiSkillLonelyJibakurei + SkillStrong:
        ground_lonely_jibakurei_b(input_c);
        return;
    case KomachiSkillLonelyJibakurei + SkillAirborne: {
        if (sequence_index == 5)
            resolve_stage_surface_landing_transition();
        attack_state.skill_index = 7;
        velocity_y -= acceleration_y;
        double y = velocity_y + position_y;
        if (stage_surface_height_at_x(this) >= y && velocity_y < 0.0f && sequence_index < 5) {
            select_sequence(5);
            acceleration_y = 0.0f;
            air_action_count = 0;
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return;
        }
        if (sequence_index < 2 && !input_c)
            button_held = 0;
        if (sequence_index == 2 && frame_index == 2 && !frame_timer) {
            aim_short();
            play_character_sound(29);
            attack_state.collision_result = th105::CollisionHitConfirm;
            consume_spirit(200, 60);
            charge_card_gauge(50);
            float params[3] = {0.0f, 0.0f, 0.0f};
            if (flag_4 == 1)
                spawn_offset(KomachiObjectLonelyJibakureiA, 48, 104.0, params, 3);
            else
                spawn_offset(KomachiObjectLonelyJibakureiA, 48, 104.0, params, 3);
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1)) {
            float params[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(KomachiObjectLonelyJibakureiA, -48, 104.0, params, 3);
        }
        if (at_sequence_start(5)) {
            set_action(FighterFall);
            return;
        }
        if (sequence_index == 1 && sequence_time > 10 && (!button_held || sequence_time > 25))
            next_sequence_block();
        if (sequence_index == 3 && sequence_time > 40)
            next_sequence_block();
        if (sequence_index == 4 && !frame_timer && frame_index == 5)
            acceleration_y = 0.6f;
        return;
    }

    case FighterSkillActionLast:
        if (count_0 > 0 && frame_index < 7 && count_0 < 12) {
            random_2 = mt19937_next_u32() % 35u;
            float params[3] = {-20 - random_2, static_cast<short>(mt19937_next_u32() % 5u + 10),
                               0.0f};
            spawn_owned_object_via_manager(KomachiObjectUnlistedSkill,
                                           20 * signed_facing() * (count_0 + 1) + position_x,
                                           position_y, ufacing(), 1, params, 3);
            params[SpawnParamHeading] = mt19937_next_u32() % 360u;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            spawn_owned_object_via_manager(KomachiObjectShotC,
                                           20 * signed_facing() * (count_0 + 1) + position_x,
                                           position_y, ufacing(), 1, params, 3);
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

    case KomachiSpellRiverFlow:
        if ((!sequence_index && frame_index >= 10) || sequence_index == 1 || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        show_spell_background(4, 2);
        if (sequence_index == 1) {
            velocity_x = acceleration_x + velocity_x;
            if (velocity_x > 25.0f)
                velocity_x = 17.5f;
            if (attack_state.collision_result && ++count_0 >= 10) {
                count_0 = 0;
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            if (!(sequence_time % 2))
                spell_ground_particles(KomachiObjectRiverFlow, 90, -45.0, 5.0, 1.0f);
            if (sequence_time >= 50) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && frame_index <= 1) {
            decelerate(1.0, false);
            spell_ground_particles(KomachiObjectRiverFlow, 60, -10.0, 10.0, 1.0f);
        }
        if (sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            zero_velocity_acceleration();
            return;
        }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(0, 100.0, 1);
            if (!frame_timer && frame_index == 11) {
                velocity_x = 5.0f;
                acceleration_x = 1.0f;
                play_character_sound(50);
            }
        }
        if (at_sequence_start(3)) {
            velocity_x = -10.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.75f;
        }
        return;
    case KomachiSpellShortLife:
        show_spell_background(4, 2);
        resolve_stage_surface_landing_transition();
        if (!sequence_index && attack_state.collision_result == th105::CollisionHitConfirm) {
            grab_peer();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(-117, 114.0, 5);
            if (!frame_timer && frame_index == 7) {
                float params[3];
                ring_dakkon_no_gi_a_at(params, 120);
            }
        }
        if (sequence_index == 1 && !frame_timer) {
            if (frame_index == 3)
                play_character_sound(51);
            if (!frame_timer && frame_index == 14) {
                damage_0 = peer()->attack_state.health * 0.5;
                if (damage_0 <= 1.0f)
                    damage_0 = 0.0f;
                deal_direct_damage(damage_0, 850, 1, 0);
                peer()->attack_state.hit_velocity_x = 24.0f;
                peer()->attack_state.hit_velocity_y = 15.0f;
                peer()->set_action(FighterAirHitLaunchedWallBounce);
                play_character_sound(52);
                shake_camera(10.0f);
                float params[3];
                ring_dakkon_no_gi_a_at(params, 120);
            }
        }
        return;
    case KomachiSpellWanderingFuyuurei:
        show_spell_background(4, 2);
        resolve_stage_surface_landing_transition();
        if (flag_0 == 1 && !sequence_index) {
            if (!(count_1 % 5)) {
                attack_state.collision_result = th105::CollisionHitConfirm;
                aim(-10.0f, 10.0f);
                play_character_sound(14);
                if (count_2 < 5) {
                    float params[3] = {angle_2 - count_2 * 18.0 + 25.0, 7.0f, 0.0f};
                    spawn_offset(KomachiObjectWanderingFuyuurei, 90, 180.0, params, 3);
                    ++count_2;
                }
            }
            ++count_1;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(0, 140.0, 1);
            if (!frame_timer && frame_index == 4)
                flag_0 = 1;
        }
        return;
    case KomachiSpellYaegiriFerry:
        if ((!sequence_index && frame_index >= 10) || sequence_index == 1 || sequence_index == 4)
            resolve_stage_surface_landing_transition();
        show_spell_background(4, 2);
        if (sequence_index == 1) {
            velocity_x += 0.1f;
            if (velocity_x > 4.0f)
                velocity_x = 3.0f;
            if (!(sequence_time % 2))
                spell_ground_particles(KomachiObjectYaegiriFerry, 90, -45.0, 5.0, 3.0f);
            if (!(sequence_time % 4) && sequence_time <= 120) {
                float params[3] = {
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(12)))) + 6.0,
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(8)))) + 2.0,
                    0.0f};
                if (facing == 1)
                    spawn_owned_object_via_manager(
                        KomachiObjectYaegiriFerry, g_battle_camera.viewport_left - 50.0,
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(300)))) +
                            (position_y + 20.0),
                        1, 1, params, 3);
                else
                    spawn_owned_object_via_manager(
                        KomachiObjectYaegiriFerry, g_battle_camera.viewport_right + 50.0,
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(300)))) +
                            (position_y + 20.0),
                        facing, 1, params, 3);
            }
            if (sequence_time >= 150) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2 && frame_index <= 1) {
            decelerate(0.1f, false);
            spell_ground_particles(KomachiObjectYaegiriFerry, 60, -10.0, 10.0, 3.0f);
        }
        if (sequence_index == 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                zero_velocity_acceleration();
                position_y = stage_surface_height_at_x(this);
                next_sequence_block();
                return;
            }
        }
        if (advance_animation()) {
            set_action(FighterStand);
            zero_velocity_acceleration();
        }
        if (!sequence_index && !frame_timer && frame_index == 2)
            spell_flash(0, 100.0, 3);
        if (at_sequence_start(3)) {
            velocity_x = -3.0f;
            velocity_y = 8.0f;
            acceleration_y = 0.75f;
        }
        return;
    case KomachiSpellFushakuShinmyou:
        show_spell_background(4, 2);
        resolve_stage_surface_landing_transition();
        if (!sequence_index && attack_state.collision_result == th105::CollisionHitConfirm) {
            grab_peer();
            return;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(-117, 114.0, 5);
            if (!frame_timer && frame_index == 6) {
                float params[3];
                ring_dakkon_no_gi_a_at(params, 120);
            }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3)
            play_character_sound(51);
        if (sequence_index == 2) {
            if (!sequence_time && !frame_timer && !frame_index) {
                float params[3];
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    params[SpawnParamHeading] = n * 45.0;
                    params[SpawnParamRadius1] = 0.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_offset(KomachiObjectFushakuShinmyou, 0, 100.0, params, 3);
                }
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    params[SpawnParamHeading] = n * 45.0;
                    params[SpawnParamRadius1] = 0.0f;
                    params[SpawnParamVariant] = 1.0f;
                    spawn_owned_object_via_manager(KomachiObjectFushakuShinmyou, peer()->position_x,
                                                   peer()->position_y + 100.0, ufacing(), 1, params,
                                                   3);
                }
                play_character_sound(55);
            }
            if (state_0 == 1) {
                Character *other = peer();
                saved_health_0 = other->attack_state.health;
                saved_health_1 = attack_state.health;
                other->attack_state.health = saved_health_1;
                attack_state.health = saved_health_0;
                shake_camera(3.0f);
                float params[3];
                ring_dakkon_no_gi_a_at(params, 120);
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 5.0f;
                spawn_owned_object_via_manager(KomachiObjectFushakuShinmyou, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                for (int n = 6; n; --n) {
                    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
                    params[SpawnParamSpeed] =
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(75)))) *
                            0.1f +
                        10.0;
                    params[SpawnParamVariant] = 4.0f;
                    spawn_owned_object_via_manager(KomachiObjectFushakuShinmyou, peer()->position_x,
                                                   peer()->position_y + 100.0, ufacing(), 1, params,
                                                   3);
                }
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 5.0f;
                spawn_offset(KomachiObjectFushakuShinmyou, 0, 100.0, params, 3);
                for (int n = 6; n; --n) {
                    params[SpawnParamHeading] = static_cast<unsigned>(selector_random_roll(360));
                    params[SpawnParamSpeed] =
                        (static_cast<float>(static_cast<unsigned>(selector_random_roll(75)))) *
                            0.1f +
                        10.0;
                    params[SpawnParamVariant] = 4.0f;
                    spawn_owned_object_via_manager(KomachiObjectFushakuShinmyou, position_x,
                                                   position_y, ufacing(), 1, params, 3);
                }
                play_character_sound(56);
                state_0 = 2;
                count_1 = 0;
            }
            if (state_0 == 2 && ++count_1 >= 30) {
                peer()->attack_state.hit_velocity_x = 5.0f;
                peer()->attack_state.hit_velocity_y = 10.0f;
                peer()->set_action(FighterAirHitLaunched);
                next_sequence_block();
            }
        }
        return;
    case KomachiSpellGrudgeJibakurei:
        show_spell_background(4, 2);
        resolve_stage_surface_landing_transition();
        if (flag_0 == 1 && !sequence_index) {
            if (!(count_1 % 5)) {
                play_character_sound(14);
                if (count_2 < 6) {
                    float params[3] = {15.0 - count_2 * 60.0, 7.0f, 0.0f};
                    spawn_offset(KomachiObjectGrudgeJibakurei, 90, 180.0, params, 3);
                    ++count_2;
                }
            }
            ++count_1;
        }
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 2)
                spell_flash(0, 140.0, 3);
            if (!frame_timer && frame_index == 4)
                flag_0 = 1;
        }
        return;
    case KomachiSpellSenbetsuScythe:
        show_spell_background(4, 2);
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 7)
                spell_flash(-102, 164.0, 4);
            if (!frame_timer && frame_index == 10) {
                float params[3] = {0.0f, -80.0f, 0.0f};
                spawn_owned_object_via_manager(KomachiObjectSenbetsuScythe, peer()->position_x,
                                               1000.0f, ufacing(), 1, params, 3);
                play_character_sound(53);
            }
        }
        return;
    case KomachiSpellMugenNoHazama:
        show_spell_background(4, 2);
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (at_sequence_start(1))
            set_action(FighterStand);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5)
                spell_flash(-97, 122.0, 3);
            if (!frame_timer && frame_index == 10) {
                float params[3] = {0.0f, 10.0f, 0.0f};
                spawn_owned_object_via_manager(KomachiObjectMugenNoHazama,
                                               200 * signed_facing() + position_x, position_y,
                                               ufacing(), 1, params, 3);
                params[SpawnParamVariant] = 4.0f;
                spawn_owned_object_via_manager(KomachiObjectMugenNoHazama,
                                               200 * signed_facing() + position_x, position_y,
                                               ufacing(), -1, params, 3);
                play_character_sound(10);
            }
        }
        return;

    case FIGHTER_USE_SPIRITUAL_STRIKE_CARD:
        resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStand);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            play_shared_sound(SystemSoundSpiritualStrike);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, ufacing(),
                        1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, ufacing(),
                        1);
            emit_effect(CommonEffectSpiritualStrikeRing, position_x, position_y + 100.0, ufacing(),
                        1);
            emit_effect(CommonEffectSpiritualStrikeAura, position_x, position_y + 100.0, ufacing(),
                        -1);
            emit_effect(CommonEffectSpiritualStrikeBanner, position_x, position_y, ufacing(), -1);
        }
        return;
    case FIGHTER_USE_GUARD_REVERSAL_CARD:
        resolve_stage_surface_landing_transition();
        attack_far_a();
        return;
    case KomachiAwakenedJibakureiPatternA:
        if (sequence_index == 1) {
            if (sequence_time >= 120)
                next_sequence_block();
            if (!(sequence_time % interval_3)) {
                play_character_sound(1);
                float params[3] = {0.0f, static_cast<double>(count_0) + count_0, 0.0f};
                radius_2 =
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(150)))) + 50.0;
                double x_offset = lookup_orientation_cosine_quantized_abs(
                                      static_cast<unsigned>(selector_random_roll(360))) *
                                  radius_2;
                target_x_0 = x_offset + peer()->position_x;
                if (target_x_0 < -50.0f)
                    target_x_0 = -50.0f;
                if (target_y_1 < -150.0f)
                    target_y_1 = -150.0f;
                double y_offset = lookup_orientation_sine_quantized_abs(
                                      static_cast<unsigned>(selector_random_roll(360))) *
                                  radius_2;
                target_y_1 = y_offset + peer()->position_y;
                spawn_owned_object_via_manager(KomachiStoryObjectAwakenedJibakurei, target_x_0,
                                               target_y_1, ufacing(), 1, params, 3);
                ++count_0;
            }
        }
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (at_sequence_start(1)) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
            case DifficultyHard:
                interval_3 = 10;
                break;
            case DifficultyNormal:
                interval_3 = 15;
                break;
            case DifficultyEasy:
                interval_3 = 20;
                break;
            }
        }
        return;
    case KomachiAwakenedJibakureiPatternB:
        if (flag_0 > 0)
            ++count_1;
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (!frame_timer && frame_index == 10) {
            play_character_sound(18);
            flag_0 = 1;
            float params[3];
            ring_dakkon_no_gi_a_at(params, 112);
            params[SpawnParamVariant] = 6.0f;
            spawn_owned_object_via_manager(KomachiStoryObjectAwakenedJibakurei,
                                           112 * signed_facing() + position_x, position_y,
                                           ufacing(), 1, params, 3);
        }
        return;
    case KomachiSenbetsuScythePattern:
        if (sequence_index == 1 && sequence_time >= 120)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (at_sequence_start(1)) {
            play_character_sound(19);
            float params[3];
            for (int angle = 0; angle < 360; angle += 45) {
                params[SpawnParamHeading] =
                    (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                    (angle + 30.0);
                params[SpawnParamSpeed] = 13.0f;
                params[SpawnParamVariant] = 2.0f;
                if (!(params[SpawnParamHeading] >= 0.0f && params[SpawnParamHeading] <= 180.0f))
                    spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x, position_y,
                                                   ufacing(), -1, params, 3);
                else
                    spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x, position_y,
                                                   ufacing(), 1, params, 3);
            }
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 10.0f;
            params[SpawnParamVariant] = 0.0f;
            spawn_owned_object_via_manager(KomachiStoryObjectSenbetsuScythe, peer()->position_x,
                                           position_y, ufacing(), 1, params, 3);
            params[SpawnParamVariant] = 4.0f;
            spawn_owned_object_via_manager(KomachiStoryObjectSenbetsuScythe, peer()->position_x,
                                           position_y, ufacing(), -1, params, 3);
        }
        if (sequence_index == 2 && !frame_timer && frame_index == 3) {
            float params[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamVelocityY1] = -80.0f;
                params[SpawnParamVariant] = 13.0f;
                spawn_owned_object_via_manager(KomachiStoryObjectSenbetsuScythe, peer()->position_x,
                                               1000.0f, facing, 1, params, 3);
                break;
            case DifficultyHard:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamVelocityY1] = -70.0f;
                params[SpawnParamVariant] = 12.0f;
                spawn_owned_object_via_manager(KomachiStoryObjectSenbetsuScythe, peer()->position_x,
                                               1000.0f, facing, 1, params, 3);
                break;
            case DifficultyNormal:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamVelocityY1] = -60.0f;
                params[SpawnParamVariant] = 11.0f;
                spawn_owned_object_via_manager(KomachiStoryObjectSenbetsuScythe, peer()->position_x,
                                               1000.0f, facing, 1, params, 3);
                break;
            case DifficultyEasy:
                params[SpawnParamHeading] = 0.0f;
                params[SpawnParamVelocityY1] = -50.0f;
                params[SpawnParamVariant] = 10.0f;
                spawn_owned_object_via_manager(KomachiStoryObjectSenbetsuScythe, peer()->position_x,
                                               1000.0f, facing, 1, params, 3);
                break;
            }
            play_character_sound(53);
        }
        return;
    case KomachiSoulGamePatternA:
        if (sequence_index == 1 && sequence_time >= 120)
            next_sequence_block();
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (at_sequence_start(1)) {
            play_character_sound(12);
            float base_angle = static_cast<unsigned>(selector_random_roll(360));
            float jitter =
                (static_cast<float>(static_cast<unsigned>(selector_random_roll(20)))) - 10.0;
            float coord;
            float params[3];
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    coord = n * 45.0 + base_angle;
                    params[SpawnParamHeading] = n * 45.0 + base_angle + jitter + 180.0;
                    params[SpawnParamSpeed] = 6.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        KomachiStoryObjectSoulGameA,
                        lookup_orientation_cosine_quantized_abs(-coord) * 500.0 * facing +
                            attack_state.opponent->position_x,
                        lookup_orientation_sine_quantized_abs(-coord) * 500.0 +
                            attack_state.opponent->position_y + 100.0,
                        facing, 1, params, 3);
                }
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    double angle = n * 45.0 + base_angle + 22.5;
                    coord = angle + 180.0;
                    params[SpawnParamHeading] = angle + jitter;
                    params[SpawnParamSpeed] = 4.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        KomachiStoryObjectSoulGameA,
                        lookup_orientation_cosine_quantized_abs(-coord) * 500.0 * facing +
                            attack_state.opponent->position_x,
                        lookup_orientation_sine_quantized_abs(-coord) * 500.0 +
                            attack_state.opponent->position_y + 100.0,
                        facing, 1, params, 3);
                }
                break;
            case DifficultyHard:
                for (float n = 0.0f; n < 12.0f; n = n + 1.0) {
                    double angle = n * 30.0 + base_angle;
                    coord = angle + 180.0;
                    params[SpawnParamHeading] = angle + jitter;
                    params[SpawnParamSpeed] = 5.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        KomachiStoryObjectSoulGameA,
                        lookup_orientation_cosine_quantized_abs(-coord) * 500.0 * facing +
                            attack_state.opponent->position_x,
                        lookup_orientation_sine_quantized_abs(-coord) * 500.0 +
                            attack_state.opponent->position_y + 100.0,
                        facing, 1, params, 3);
                }
                break;
            case DifficultyNormal:
                for (float n = 0.0f; n < 8.0f; n = n + 1.0) {
                    double angle = n * 45.0 + base_angle;
                    coord = angle + 180.0;
                    params[SpawnParamHeading] = angle + jitter;
                    params[SpawnParamSpeed] = 5.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        KomachiStoryObjectSoulGameA,
                        lookup_orientation_cosine_quantized_abs(-coord) * 500.0 * facing +
                            attack_state.opponent->position_x,
                        lookup_orientation_sine_quantized_abs(-coord) * 500.0 +
                            attack_state.opponent->position_y + 100.0,
                        facing, 1, params, 3);
                }
                break;
            case DifficultyEasy:
                for (float n = 0.0f; n < 6.0f; n = n + 1.0) {
                    double angle = n * 60.0 + base_angle;
                    coord = angle + 180.0;
                    params[SpawnParamHeading] = angle + jitter;
                    params[SpawnParamSpeed] = 5.0f;
                    params[SpawnParamVariant] = 0.0f;
                    spawn_owned_object_via_manager(
                        KomachiStoryObjectSoulGameA,
                        lookup_orientation_cosine_quantized_abs(-coord) * 500.0 * facing +
                            attack_state.opponent->position_x,
                        lookup_orientation_sine_quantized_abs(-coord) * 500.0 +
                            attack_state.opponent->position_y + 100.0,
                        facing, 1, params, 3);
                }
                break;
            }
        }
        return;
    case KomachiSoulGamePatternB:
        if (sequence_index == 3)
            resolve_stage_surface_landing_transition();
        if (advance_animation())
            set_action(FighterStoryFall);
        if (!sequence_index && !frame_timer && frame_index == 2) {
            float params[3] = {0.0f, 0.0f, 0.0f};
            spawn_owned_object_via_manager(KomachiStoryObjectSoulGameB, position_x,
                                           position_y + 100.0, ufacing(), -1, params, 3);
            params[SpawnParamSpeed] = 1.0f;
            spawn_owned_object_via_manager(KomachiStoryObjectSoulGameB, position_x,
                                           position_y + 100.0, ufacing(), -1, params, 3);
        }
        if (at_sequence_start(2)) {
            if (peer()->current_action <= FighterSkillActionLast) {
                float params[3] = {0.0f, 0.0f, 1.0f};
                spawn_offset(KomachiStoryObjectSoulGameB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiStoryObjectSoulGameB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_offset(KomachiStoryObjectSoulGameB, 0, 100.0, params, 3);
                params[SpawnParamSpeed] = 1.0f;
                spawn_owned_object_via_manager(KomachiStoryObjectSoulGameB, peer()->position_x,
                                               peer()->position_y + 100.0, ufacing(), 1, params, 3);
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (params[SpawnParamHeading] >= 0.0f &&
                            params[SpawnParamHeading] <= 180.0f)
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, 1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA, position_x,
                                                           position_y, facing, -1, params, 3);
                    }
                }
                if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(peer()))) {
                    for (int angle = 0; angle < 360; angle += 45) {
                        params[SpawnParamHeading] =
                            (static_cast<float>(static_cast<unsigned>(selector_random_roll(40)))) +
                            (angle + 30.0);
                        params[SpawnParamSpeed] = 13.0f;
                        params[SpawnParamVariant] = 2.0f;
                        if (!(params[SpawnParamHeading] >= 0.0f &&
                              params[SpawnParamHeading] <= 180.0f))
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           ufacing(), -1, params, 3);
                        else
                            spawn_owned_object_via_manager(KomachiObjectDakkonNoGiA,
                                                           peer()->position_x, peer()->position_y,
                                                           ufacing(), 1, params, 3);
                    }
                }
                saved_x_0 = position_x;
                saved_y_1 = position_y;
                position_x = peer()->position_x;
                position_y = peer()->position_y;
                peer()->position_x = saved_x_0;
                peer()->position_y = saved_y_1;
            }
            play_character_sound(13);
            flag_4 = 1;
        }
        if (at_sequence_start(3)) {
            if (static_cast<unsigned char>(is_y_at_or_below_stage_surface(this)))
                set_action(FighterStoryIdle);
            else
                set_action(FighterStoryFall);
        }
        if (at_sequence_start(4)) {
            set_action(FighterStoryIdle);
            return;
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 1)
            acceleration_y = 0.5f;
        return;
    case FighterStorySpellDeclare:
        if (advance_animation())
            set_action(FighterStoryIdle);
        if (!sequence_index && !frame_timer && frame_index == 8) {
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
            velocity_y -= 0.3f;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(1);
                play_shared_sound(SystemSoundLand);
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
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(3);
                play_shared_sound(SystemSoundLand);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                position_x = 480.0f;
            }
            if (position_x > 480.0f)
                position_x = 480.0f;
        }
        if (advance_animation())
            set_action(FighterStand);
        return;
    case FighterStoryAltEntrance:
        if (sequence_index <= 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(3);
                play_shared_sound(SystemSoundLand);
                position_y = stage_surface_height_at_x(this);
                velocity_y = 0.0f;
                return;
            }
        }
        if (sequence_index == 3) {
            velocity_x -= 0.75;
            if (velocity_x < 0.0f) {
                velocity_x = 0.0f;
                position_x = 800.0f;
            }
            if (position_x < 800.0f)
                position_x = 800.0f;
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
