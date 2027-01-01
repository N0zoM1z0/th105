#include "audio/SystemSounds.hpp"
#include "battle/BattleState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/effects/EffectIds.hpp"
#include "characters/CharacterObjectManager.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/ObjectScriptMacros.hpp"
#include "characters/tomori/Tomori.hpp"
#include "engine/BattleMath.hpp"

#include <math.h>

using namespace th105;

namespace {

float const StageLeft = 40.0f;
float const StageRight = 1240.0f;

float limited(float value, float lowest, float highest)
{
    return value < lowest ? lowest : value > highest ? highest : value;
}

} // namespace

#define AT_FRAME(frame) (frame_timer == 0 && frame_index == (frame))

// --- What she did, for her shadows -----------------------------------------

void Tomori::update_shared_state()
{
    // Her objects stand still while the opponent stops time, so the record does too.
    if (!attack_state.opponent->time_stop) {
        pending.frame = attack_state.collision_frame;
        pending.action = current_action;
        pending.facing = facing;
        pending.position_x = position_x;
        pending.position_y = position_y;
        pending.rotation_z = rotation_z;
        pending.center_x = center_x;
        pending.center_y = center_y;
        poses[++serial % HistorySize] = pending;
        pending.hit_reload = 0;
        pending.cast_count = 0;
    }
    CharacterEx::update_shared_state();
}

const TomoriPose &Tomori::pose(int frames_ago) const
{
    int const at = frames_ago < serial ? serial - frames_ago : 0;
    return poses[at % HistorySize];
}

void Tomori::release(const TomoriCast &cast, float x, float y, signed char direction, bool echo)
{
    float const from_x = x + cast.x * direction;
    float const from_y = y + cast.y;
    float params[4];
    params[SpawnParamHeading] = cast.heading;
    params[SpawnParamSpeed] = cast.speed;
    params[SpawnParamVariant] = cast.variant;
    params[3] = echo;
    // A shadow stands elsewhere, so it takes aim again.
    if (echo && (cast.action == TomoriObjectButterfly || cast.action == TomoriObjectFlower)) {
        Character *const other = attack_state.opponent;
        float const aim = -atan2_degrees(other->position_y + 90.0f - from_y,
                                         (other->position_x - from_x) * direction);
        params[SpawnParamHeading] = limited(aim, cast.heading - 50.0f, cast.heading + 50.0f);
    }
    spawn_owned_object_via_manager(cast.action, from_x, from_y, direction, 1, params, 4);
}

void Tomori::cast(int action, float x, float y, float heading, float speed, float variant)
{
    TomoriCast cast = {static_cast<short>(action), x, y, heading, speed, variant};
    if (pending.cast_count < TomoriPose::CastLimit)
        pending.casts[pending.cast_count++] = cast;
    release(cast, position_x, position_y, facing, false);
}

void Tomori::shoot(int count, float lowest, float highest, float spread, int action, float speed)
{
    Character *const other = attack_state.opponent;
    float const aim = limited(-atan2_degrees(other->position_y - position_y,
                                             (other->position_x - position_x) * facing),
                              lowest, highest);
    for (int i = 0; i < count; ++i)
        cast(action, 56.0f, 112.0f, aim + (i - (count - 1) * 0.5f) * spread, speed, 0.0f);
    play_character_sound(action == TomoriObjectFlower ? TomoriSoundFlower : TomoriSoundButterfly);
    charge_card_gauge(action == TomoriObjectFlower ? 25 : 14);
    attack_state.collision_result = CollisionHitConfirm;
}

// --- Lamp and shadows ------------------------------------------------------

float Tomori::shadow_reach(float x) const
{
    float const distance = static_cast<float>(fabs(x - lamp_x));
    float const reach = 125.0f + distance * 0.22f;
    return reach > 290.0f ? 290.0f : reach;
}

void Tomori::place_lamp(float x, float y)
{
    lamp_state = LampFlying;
    lamp_x = limited(x, StageLeft, StageRight);
    lamp_y = y;
    lamp_velocity_x = 0.0f;
    lamp_velocity_y = 0.0f;
    lamp_out_ticks = 0;
    play_character_sound(TomoriSoundLampLit);
    emit_effect(CommonEffectShockwave, lamp_x, lamp_y + 110.0f, facing, -1);
}

void Tomori::toss_lamp(float speed_x, float speed_y)
{
    place_lamp(position_x + 40.0f * facing, position_y + 90.0f);
    lamp_velocity_x = speed_x * facing;
    lamp_velocity_y = speed_y;
}

void Tomori::put_lamp_out()
{
    if (lamp_state == LampOut)
        return;
    lamp_state = LampOut;
    lamp_out_ticks = LampRelightTicks;
    lamp_velocity_x = 0.0f;
    lamp_velocity_y = 0.0f;
    play_character_sound(TomoriSoundLampOut);
    emit_effect(CommonEffectShockwaveAlternate, lamp_x, lamp_y + 110.0f, facing, 1);
    for (int i = 0; i < 6; ++i) {
        float params[4] = {-150.0f + i * 24.0f, 5.0f + RANDOM_FLOAT(4), i % 3 + 6.0f, 0.0f};
        spawn_owned_object_via_manager(TomoriObjectScrap, lamp_x, lamp_y + 110.0f, facing, 1,
                                       params, 4);
    }
}

void Tomori::root_opponent(int ticks)
{
    Character *const other = attack_state.opponent;
    if (other->attack_state.health <= 0)
        return;
    if (root_ticks <= 0) {
        root_x = other->position_x;
        spawn_owned_object_via_manager(TomoriObjectPin, root_x, 0.0f, facing, -1, 0, 0);
    }
    if (root_ticks < ticks)
        root_ticks = ticks;
    play_character_sound(TomoriSoundPinned);
}

void Tomori::swap_with_shadow(bool explode)
{
    float const left_x = position_x;
    float params[4] = {0.0f, 0.0f, explode ? 1.0f : 0.0f, 0.0f};
    spawn_owned_object_via_manager(TomoriObjectBurst, left_x, position_y + 95.0f, facing, 1, params,
                                   4);
    play_character_sound(explode ? TomoriSoundBurst : TomoriSoundSwap);
    if (!shadow_present)
        return;
    position_x = limited(shadow_x, StageLeft, StageRight);
    if (in_darkness()) // it leaves the ground while it hunts
        position_y = shadow_y > stage_surface_height_at_x(this) ? shadow_y
                                                                : stage_surface_height_at_x(this);
    shadow_x = left_x;
    facing = attack_state.opponent->position_x < position_x ? -1 : 1;
    params[SpawnParamVariant] = 0.0f;
    spawn_owned_object_via_manager(TomoriObjectBurst, position_x, position_y + 95.0f, facing, 1,
                                   params, 4);
}

// Runs every frame her side moves, also while a hit holds her still.
void Tomori::update_stage_tricks()
{
    Character *const other = attack_state.opponent;
    if (!props_spawned) {
        props_spawned = 1;
        // Behind her, which throws the shadow forward.
        lamp_x = limited(position_x - 90.0f * facing, StageLeft, StageRight);
        spawn_owned_object_via_manager(TomoriObjectGlow, lamp_x, lamp_y, 1, -2, 0, 0);
        spawn_owned_object_via_manager(TomoriObjectOpponentShadow, lamp_x, lamp_y, 1, -1, 0, 0);
        spawn_owned_object_via_manager(TomoriObjectLamp, lamp_x, lamp_y, 1, -1, 0, 0);
        spawn_owned_object_via_manager(TomoriObjectShadow, lamp_x, lamp_y, 1, -1, 0, 0);
    }
    bool const over = other->attack_state.health <= 0 || attack_state.health <= 0;

    if (lamp_state == LampFlying) {
        lamp_velocity_y -= 0.65f;
        lamp_x += lamp_velocity_x;
        lamp_y += lamp_velocity_y;
        if (lamp_x < StageLeft || lamp_x > StageRight) {
            lamp_x = limited(lamp_x, StageLeft, StageRight);
            lamp_velocity_x = 0.0f;
        }
        if (lamp_y <= 0.0f) {
            lamp_y = 0.0f;
            lamp_state = LampStanding;
            play_character_sound(TomoriSoundLampSet);
        }
    } else if (lamp_state == LampOut) {
        if (lamp_y > 0.0f) {
            lamp_velocity_y -= 0.65f;
            lamp_y += lamp_velocity_y;
            if (lamp_y < 0.0f)
                lamp_y = 0.0f;
        }
        if (--lamp_out_ticks <= 0 && !over)
            place_lamp(lamp_x, lamp_y);
    } else if (!over && other->attack_state.collision_frame->local_attack_boxes.size() &&
               other->attack_state.remaining_hits > 0) {
        // Only what the opponent does in person reaches the lamp, not the shots.
        for (int i = 0; i < other->attack_state.attack_box_count; ++i) {
            LocalAabb const &box = other->attack_state.attack_boxes[i];
            if (box.left < lamp_x + 20.0f && box.right > lamp_x - 20.0f &&
                box.top < -lamp_y - 60.0f && box.bottom > -lamp_y - 175.0f) {
                put_lamp_out();
                break;
            }
        }
    }

    if (blackout_ticks > 0) {
        --blackout_ticks;
        if (over)
            blackout_ticks = 0;
    }
    if (yesterday_ticks > 0)
        --yesterday_ticks;

    if (root_ticks > 0) {
        --root_ticks;
        bool const thrown =
            other->current_action >= FighterAirHit && other->current_action < 150;
        if (over || thrown)
            root_ticks = 0;
        else {
            other->horizontal_movement_scale = 0.0f;
            other->position_x = root_x;
            if (other->position_y > stage_surface_height_at_x(other) + 2.0f)
                other->velocity_y -= 0.9f;
        }
    }
}

// --- Steps the actions share -----------------------------------------------

bool Tomori::melee_step(int first_active, unsigned sound)
{
    resolve_stage_surface_landing_transition();
    if (try_directional_high_jump(HighJumpBeforeContact))
        return false;
    if (AT_FRAME(first_active)) {
        play_shared_sound(sound);
        carry_dash_momentum = 0;
    }
    return true;
}

// The body's part of a shot or skill. False when the action has changed.
bool Tomori::cast_step(bool airborne)
{
    if (airborne) {
        if (frame_index >= 5)
            acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (has_crossed_stage_surface_while_descending()) {
            set_action(FighterLand);
            position_y = stage_surface_height_at_x(this);
            zero_velocity_acceleration();
            return false;
        }
    } else {
        resolve_stage_surface_landing_transition();
        if (velocity_x > 0.0f) {
            velocity_x -= 0.45f;
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
    }
    if (advance_animation()) {
        set_action(airborne ? FighterFall : FighterStand);
        return false;
    }
    return true;
}

void Tomori::spell_flash(int cost)
{
    pending_time_stop = 40;
    play_shared_sound(SystemSoundSpellDeclare);
    play_character_sound(TomoriSoundCard);
    emit_effect(CommonEffectSpellCall, position_x + 10 * facing, position_y + 140.0f, facing, 1);
    use_hand_card(0, cost, 60);
    advance_weather_forecast();
}

// --- Actions ---------------------------------------------------------------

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

// Slow down, but not below `floor`.
#define BRAKE(amount, floor)     \
    do {                         \
        velocity_x -= (amount);  \
        if (velocity_x < (floor)) \
            velocity_x = (floor); \
    } while (0)

void Tomori::update_action()
{
    default_center_x = 0;
    default_center_y = 94;
    if (current_action > FighterHitReactionLast &&
        current_action < FighterStandingWrongStanceGuardFirst && !guard_barrier_spawned) {
        guard_barrier_spawned = 1;
        float const height = current_action <= FighterStandingGuardLast ? 94.0f
                             : current_action < FighterAirGuard        ? 60.0f
                                                                       : 100.0f;
        spawn_owned_object_via_manager(FighterObjectGuardBarrier, 57 * facing + position_x,
                                       position_y + height, facing, 1, 0, 0);
    }
    if (!attack_state.opponent->time_stop)
        update_stage_tricks();
    if (attack_state.hit_stop || attack_state.opponent->time_stop)
        return;

    switch (current_action) {
    case FighterAttackA:
    case FighterAttackAA:
        if (!melee_step(2, SystemSoundSwingLight))
            return;
        BRAKE(0.8f, 0.0f);
        ADVANCE_TO(FighterStand);
        return;

    case FighterAttackFarA:
    case FighterAttackAAA:
        if (!melee_step(4, SystemSoundSwingMedium))
            return;
        if (frame_index >= 4)
            BRAKE(1.5f, 0.0f);
        ADVANCE_TO(FighterStand);
        if (current_action == FighterStand)
            return;
        if (AT_FRAME(3)) {
            velocity_x = 20.0f;
            carry_dash_momentum = 0;
        }
        if (AT_FRAME(4))
            velocity_x = 6.0f;
        return;

    case FighterAttackAAAA:
        if (!melee_step(3, SystemSoundSwingHeavy))
            return;
        BRAKE(0.6f, 0.0f);
        if (AT_FRAME(2))
            velocity_x = 9.0f;
        ADVANCE_TO(FighterStand);
        return;

    case FighterAttack2A:
        if (!melee_step(3, SystemSoundSwingMedium))
            return;
        BRAKE(0.6f, 0.0f);
        ADVANCE_TO(FighterCrouch);
        return;

    case FighterAttack6A:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        BRAKE(1.2f, 0.0f);
        if (AT_FRAME(4))
            velocity_x = 13.0f;
        if (AT_FRAME(5))
            play_shared_sound(SystemSoundSwingHeavy);
        if (AT_FRAME(6)) {
            shake_camera(2.0f);
            emit_effect(CommonEffectGroundBound, position_x + 110 * facing, position_y, facing, -1);
        }
        ADVANCE_TO(FighterStand);
        return;

    case FighterAttack3A: // rises with two hits
        if (frame_index < 3) {
            resolve_stage_surface_landing_transition();
            if (try_directional_high_jump(HighJumpAfterHit))
                return;
        } else {
            velocity_y -= acceleration_y;
            BRAKE(0.5f, 3.0f);
            if (has_crossed_stage_surface_while_descending()) {
                position_y = stage_surface_height_at_x(this);
                zero_velocity_acceleration();
                set_action(FighterLand);
                return;
            }
        }
        if (AT_FRAME(3)) {
            velocity_x = 12.0f;
            velocity_y = 14.0f;
            acceleration_y = 0.8f;
            play_shared_sound(SystemSoundSwingMedium);
        }
        if (AT_FRAME(4)) {
            play_shared_sound(SystemSoundSwingHeavy);
            arm_attack(1);
        }
        ADVANCE_TO(FighterFall);
        return;

    case FighterDashAttackA:
        resolve_stage_surface_landing_transition();
        if (try_directional_high_jump(HighJumpAfterHit))
            return;
        if (frame_index > 4)
            BRAKE(1.1f, 0.0f);
        if (AT_FRAME(3))
            play_shared_sound(SystemSoundSwingMedium);
        ADVANCE_TO(FighterStand);
        return;

    case FighterAirAttackA:
        FALL_LAND();
        if (AT_FRAME(1))
            play_shared_sound(SystemSoundSwingMedium);
        ADVANCE_TO(FighterFall);
        return;

    case FighterAirAttack6A:
        FALL_LAND();
        if (AT_FRAME(3)) {
            play_shared_sound(SystemSoundSwingHeavy);
            if (velocity_x < 11.0f)
                velocity_x = 11.0f;
        }
        ADVANCE_TO(FighterFall);
        return;

    case FighterAirAttack2A:
        FALL_LAND();
        if (AT_FRAME(3)) {
            play_shared_sound(SystemSoundSwingHeavy);
            velocity_x = 7.0f;
            velocity_y = -15.0f;
            acceleration_y = 0.6f;
        }
        ADVANCE_TO(FighterFall);
        return;

    case FighterAirAttack8A:
        FALL_LAND();
        if (AT_FRAME(2)) {
            velocity_y = 10.0f;
            acceleration_y = 0.7f;
        }
        if (AT_FRAME(3))
            play_shared_sound(SystemSoundSwingHeavy);
        ADVANCE_TO(FighterFall);
        return;

    case FighterAirDiveAttack: // only scripts start it
        if (attack_state.collision_result && ++count_0 > 5) {
            attack_state.collision_result = 0;
            count_0 = 0;
        }
        if (sequence_index == 1) {
            velocity_x = 6.0f;
            velocity_y = -12.0f;
            if (sequence_time > 30)
                next_sequence_block();
        }
        FALL_LAND();
        ADVANCE_TO(FighterFall);
        return;

    case FighterShotB:
    case FighterShot6B:
    case FighterShot2B:
    case FighterDashShotB:
    case FighterAirShotB:
    case FighterAirShot6B:
    case FighterAirShot2B: {
        short const shot = current_action;
        if (!input_b)
            button_held = 0;
        if (AT_FRAME(2))
            consume_spirit(200, 45);
        // Two volleys, and up to two more while the button is held.
        if (frame_timer == 0 && frame_index >= 3 && frame_index <= 6 &&
            (frame_index < 5 || button_held)) {
            switch (shot) {
            case FighterShotB:
                shoot(1, -12.0f, 12.0f, 0.0f, TomoriObjectButterfly, 11.0f);
                break;
            case FighterShot6B:
                shoot(1, -6.0f, 6.0f, 0.0f, TomoriObjectButterfly, 17.0f);
                break;
            case FighterShot2B:
                shoot(2, -70.0f, -28.0f, 14.0f, TomoriObjectButterfly, 11.0f);
                break;
            case FighterDashShotB:
                shoot(2, -10.0f, 10.0f, 18.0f, TomoriObjectButterfly, 14.0f);
                break;
            case FighterAirShotB:
                shoot(1, -25.0f, 40.0f, 0.0f, TomoriObjectButterfly, 12.0f);
                break;
            case FighterAirShot6B:
                shoot(1, -6.0f, 20.0f, 0.0f, TomoriObjectButterfly, 17.0f);
                break;
            case FighterAirShot2B:
                shoot(2, 35.0f, 65.0f, 16.0f, TomoriObjectButterfly, 12.0f);
                break;
            }
        }
        cast_step(shot >= FighterAirShotB && shot <= FighterAirShot2B);
        return;
    }

    case FighterShotC:
    case FighterShot6C:
    case FighterShot2C:
    case FighterDashShotC:
    case FighterAirShotC:
    case FighterAirShot6C:
    case FighterAirShot2C: {
        short const shot = current_action;
        if (AT_FRAME(2))
            consume_spirit(200, 60);
        if (AT_FRAME(3)) {
            switch (shot) {
            case FighterShotC:
                shoot(1, -15.0f, 15.0f, 0.0f, TomoriObjectFlower, 7.5f);
                break;
            case FighterShot6C:
                shoot(1, -5.0f, 5.0f, 0.0f, TomoriObjectFlower, 15.0f);
                break;
            case FighterShot2C:
                shoot(2, -75.0f, -35.0f, 30.0f, TomoriObjectFlower, 9.5f);
                break;
            case FighterDashShotC:
                shoot(1, -10.0f, 10.0f, 0.0f, TomoriObjectFlower, 12.0f);
                break;
            case FighterAirShotC:
                shoot(1, -30.0f, 50.0f, 0.0f, TomoriObjectFlower, 8.5f);
                break;
            case FighterAirShot6C:
                shoot(1, -5.0f, 20.0f, 0.0f, TomoriObjectFlower, 15.0f);
                break;
            case FighterAirShot2C:
                shoot(2, 40.0f, 65.0f, 34.0f, TomoriObjectFlower, 9.5f);
                break;
            }
        }
        cast_step(shot >= FighterAirShotC && shot <= FighterAirShot2C);
        return;
    }

    case TomoriFox:
    case TomoriFox + 1: {
        int const strong = current_action - TomoriFox;
        if (AT_FRAME(2))
            consume_spirit(200, 60);
        if (AT_FRAME(3)) {
            cast(TomoriObjectFox, 60.0f, 0.0f, 0.0f, strong ? 15.0f : 13.0f, strong * 2.0f);
            charge_card_gauge(30);
        }
        cast_step(false);
        return;
    }

    case TomoriBird:
    case TomoriBird + 1:
    case TomoriAirBird:
    case TomoriAirBird + 1: {
        bool const airborne = current_action >= TomoriAirBird;
        int const strong = (current_action - TomoriBird) % 2;
        if (AT_FRAME(2))
            consume_spirit(200, 60);
        if (AT_FRAME(3)) {
            cast(TomoriObjectBird, 30.0f, 140.0f, airborne ? -35.0f : -58.0f,
                 strong ? 13.0f : 15.0f, strong);
            play_character_sound(TomoriSoundWings);
            charge_card_gauge(30);
        }
        cast_step(airborne);
        return;
    }

    case TomoriSetLamp:
    case TomoriAirSetLamp:
        if (AT_FRAME(3))
            place_lamp(position_x + 46.0f * facing, position_y + 30.0f);
        cast_step(current_action == TomoriAirSetLamp);
        return;

    case TomoriTossLamp:
    case TomoriAirTossLamp:
        if (AT_FRAME(3))
            toss_lamp(15.0f, current_action == TomoriTossLamp ? 11.0f : 3.0f);
        cast_step(current_action == TomoriAirTossLamp);
        return;

    case TomoriSwap:
    case TomoriSwap + 1:
    case TomoriAirSwap:
    case TomoriAirSwap + 1:
        if (AT_FRAME(2))
            consume_spirit(200, 60);
        if (AT_FRAME(3))
            swap_with_shadow((current_action - TomoriSwap) % 2 != 0);
        cast_step(current_action >= TomoriAirSwap);
        return;

    case TomoriNeedle:
    case TomoriNeedle + 1:
    case TomoriAirNeedle:
    case TomoriAirNeedle + 1: {
        bool const airborne = current_action >= TomoriAirNeedle;
        int const strong = (current_action - TomoriNeedle) % 2;
        if (AT_FRAME(2))
            consume_spirit(200, 60);
        if (AT_FRAME(3)) {
            float const heading = airborne ? 38.0f : 4.0f;
            cast(TomoriObjectNeedle, 50.0f, airborne ? 80.0f : 58.0f, heading, 27.0f, strong);
            if (strong) {
                cast(TomoriObjectNeedle, 50.0f, airborne ? 80.0f : 62.0f, heading + 9.0f, 25.0f, 1);
                cast(TomoriObjectNeedle, 50.0f, airborne ? 80.0f : 66.0f, heading - 9.0f, 26.0f, 1);
            }
            play_character_sound(TomoriSoundNeedle);
            charge_card_gauge(25);
        }
        cast_step(airborne);
        return;
    }

    case TomoriBlackout:
    case TomoriBlackout + 1:
        if (AT_FRAME(3)) {
            int const strong = current_action - TomoriBlackout;
            consume_spirit(strong ? 400 : 200, 90);
            blackout_ticks = strong ? 480 : 270;
            float params[4] = {0.0f, 0.0f, 1.0f, 0.0f};
            spawn_owned_object_via_manager(TomoriObjectDarkness, 640.0f, 480.0f, 1, -2, params, 4);
            play_character_sound(TomoriSoundBlackout);
            charge_card_gauge(30);
        }
        cast_step(false);
        return;

    case TomoriSpellCarousel:
    case TomoriSpellParade:
    case TomoriSpellYesterday:
    case TomoriSpellCurtain: {
        static signed char const costs[] = {2, 3, 3, 5};
        int const kind = current_action - TomoriSpellCarousel;
        resolve_stage_surface_landing_transition();
        show_spell_background(kind, 2);
        if (AT_SEQUENCE_FRAME(0, 3))
            spell_flash(costs[kind]);
        if (AT_SEQUENCE_FRAME(1, 2)) {
            switch (kind) {
            case 0:
                for (int i = 0; i < 6; ++i) {
                    float params[4] = {i * 60.0f, 0.0f, 0.0f, 0.0f};
                    spawn_owned_object_via_manager(TomoriObjectRider, position_x, position_y,
                                                   facing, 1, params, 4);
                }
                play_character_sound(TomoriSoundParade);
                break;
            case 1:
                for (int i = 0; i < 6; ++i) {
                    bool const skull = i == 5;
                    float params[4] = {1.0f + i * 19.0f + skull * 12, skull ? 8.0f : 10.0f,
                                       static_cast<float>(i), 0.0f};
                    spawn_owned_object_via_manager(TomoriObjectYoukai, position_x - 170 * facing,
                                                   0.0f, facing, 1, params, 4);
                }
                break;
            case 2: {
                float params[4] = {0.0f, 0.0f, 0.0f, 0.0f};
                spawn_owned_object_via_manager(TomoriObjectYesterday, position_x, position_y,
                                               facing, -1, params, 4);
                yesterday_ticks = YesterdayFrames;
                play_character_sound(TomoriSoundSwap);
                break;
            }
            case 3:
                for (int side = 0; side < 2; ++side) {
                    float params[4] = {0.0f, 0.0f, static_cast<float>(side), 0.0f};
                    spawn_owned_object_via_manager(TomoriObjectCurtain, 320.0f, 478.0f, 1, 2, params,
                                                   4);
                }
                break;
            }
        }
        ADVANCE_TO(FighterStand);
        return;
    }

    default:
        update_movement();
        return;
    }
}

void Tomori::initialize_battle_state()
{
    CharacterEx::initialize_battle_state();
    stage_projection_y_offset = -6.0f;
    serial = -1;
    memset(&poses[0], 0, sizeof(poses[0]));
    memset(&pending, 0, sizeof(pending));
    lamp_state = LampStanding;
    lamp_out_ticks = 0;
    lamp_x = position_x;
    lamp_y = 0.0f;
    lamp_velocity_x = 0.0f;
    lamp_velocity_y = 0.0f;
    shadow_present = 0;
    shadow_x = position_x;
    shadow_y = 0.0f;
    opponent_shadow_left = 0.0f;
    opponent_shadow_right = 0.0f;
    root_ticks = 0;
    root_x = 0.0f;
    blackout_ticks = 0;
    yesterday_ticks = 0;
    requested_action = 0;
    props_spawned = 0;
}
