#include "audio/SystemSounds.hpp"
#include "battle/animation/AnimationSpriteState.hpp"
#include "battle/collision/CollisionResults.hpp"
#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/ObjectScriptMacros.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"
#include "engine/BattleMath.hpp"

#include <math.h>

using namespace th105;

namespace {

unsigned const ShadowTone = 0x00382848;
unsigned const OpponentShadowTone = 0x00181020;
unsigned const YesterdayTone = 0x009078FF;

float limited(float value, float lowest, float highest)
{
    return value < lowest ? lowest : value > highest ? highest : value;
}

int approach(int value, int target, int step)
{
    if (value < target)
        return value + step > target ? target : value + step;
    return value - step < target ? target : value - step;
}

bool is_attack(short action)
{
    return action >= FighterAttackA && action < TomoriSpellCurtain + 1;
}

} // namespace

// --- Shared ------------------------------------------------------------------

TomoriEcho &TomoriObject::echo() const
{
    return owner_character->echoes[current_action == TomoriObjectYesterday];
}

void TomoriObject::face_opponent()
{
    facing = attack_state.opponent->position_x < position_x ? -1 : 1;
}

bool TomoriObject::out_of_stage() const
{
    return position_x < -160.0f || position_x > 1440.0f || position_y > 1300.0f ||
           position_y < -120.0f;
}

void TomoriObject::burst_into_scraps(int count, float speed)
{
    float params[4];
    for (int i = 0; i < count; ++i) {
        params[SpawnParamHeading] = RANDOM_FLOAT(360);
        params[SpawnParamSpeed] = speed * (0.5f + RANDOM_FLOAT(60) * 0.01f);
        params[SpawnParamVariant] = static_cast<float>(selector_random_roll(9));
        params[3] = 0.0f;
        SPAWN_UNPARENTED(TomoriObjectScrap, 1, 4);
    }
}

bool TomoriObject::keep_hitting(int pause, int graze_limit)
{
    if (count_projectile_graze(graze_limit))
        return false;
    if (attack_state.collision_result == CollisionNone)
        return attack_state.remaining_hits > 0;
    if (attack_state.remaining_hits <= 0)
        return false;
    if (++count_4 >= pause) {
        count_4 = 0;
        attack_state.collision_result = CollisionNone;
    }
    return true;
}

// Show a recorded frame and take its hit boxes along.
void TomoriObject::copy_frame(CharacterFrameData *frame)
{
    if (frame && frame != attack_state.collision_frame) {
        render_frame = attack_state.collision_frame = frame;
        apply_current_frame();
    }
}

// An object's scale leaves its hit boxes alone; a large shadow reaches further.
void TomoriObject::scale_attack(float factor)
{
    CharacterFrameData const *const frame = attack_state.collision_frame;
    if (factor > 1.03f && frame->local_attack_boxes.size() && attack_state.remaining_hits > 0) {
        LocalAabb const &box = frame->local_attack_boxes[0];
        set_attack_bounds(static_cast<int>(box.left * factor), static_cast<int>(box.top * factor),
                          static_cast<int>(box.right * factor),
                          static_cast<int>(box.bottom * factor), 0, 0, 0);
    } else if (attack_state.bounds) {
        delete attack_state.bounds;
        attack_state.bounds = 0;
    }
}

// Repeat what Tomori did `delay` frames ago, and everything since the last call.
void TomoriObject::follow_record(int delay, bool repeat_casts)
{
    Tomori *const tomori = owner_character;
    int const newest = tomori->serial - delay;
    if (newest < 0)
        return;
    if (newest - echo().echo_serial > 60)
        echo().echo_serial = newest - 1;
    while (echo().echo_serial < newest) {
        ++echo().echo_serial;
        TomoriPose const &pose = tomori->pose(tomori->serial - echo().echo_serial);
        if (pose.hit_reload) {
            attack_state.remaining_hits = pose.hit_reload;
            attack_state.collision_result = CollisionNone;
        }
        if (repeat_casts) {
            for (int i = 0; i < pose.cast_count; ++i)
                tomori->release(pose.casts[i], position_x, position_y, facing, true);
        }
    }
    TomoriPose const &pose = tomori->pose(delay);
    copy_frame(pose.frame);
    center_x = pose.center_x;
    center_y = pose.center_y;
    rotation_z = pose.rotation_z;
}

// --- Her shadow --------------------------------------------------------------

void TomoriObject::update_shadow()
{
    Tomori *const tomori = owner_character;
    if (tomori->in_darkness()) {
        hunt();
        return;
    }
    if (echo().hunt_action || echo().hunt_pause) { // the light is back
        echo().hunt_action = 0;
        echo().hunt_pause = 0;
        attack_state.remaining_hits = 0;
    }

    TomoriPose const &pose = tomori->pose(Tomori::ShadowDelay);
    bool const cast_by_lamp = tomori->lamp_lit();

    // The side away from the lamp; near it the last side stays.
    float const from_lamp = pose.position_x - tomori->lamp_x;
    if (!side_0)
        side_0 = tomori->facing;
    if (from_lamp > 14.0f)
        side_0 = 1;
    else if (from_lamp < -14.0f)
        side_0 = -1;

    // distance_0 is how far from her it stands. After she changes places with
    // it, or the lamp moves, it slides over instead of jumping.
    if (tomori->shadow_x != position_x)
        distance_0 += tomori->shadow_x - position_x;
    float const jump = pose.position_x - echo().record_x;
    if (fabs(jump) > 60.0f)
        distance_0 -= jump;
    echo().record_x = pose.position_x;
    // With a wall close behind, the shadow falls back to her other side.
    float const room = side_0 > 0 ? 1240.0f - pose.position_x : pose.position_x - 40.0f;
    if (room < 80.0f)
        flag_1 = 1;
    else if (room > 125.0f)
        flag_1 = 0;
    float const reach = (flag_1 ? -side_0 : side_0) * tomori->shadow_reach(pose.position_x);
    distance_0 += (reach - distance_0) * 0.16f;
    position_x = limited(pose.position_x + distance_0, 40.0f, 1240.0f);

    float const far_off = static_cast<float>(fabs(from_lamp));
    float const size = limited(1.55f - far_off * 0.0009f, 1.0f, 1.55f);
    if (!is_attack(pose.action)) // an attack keeps its direction
        face_opponent();

    int const shade = cast_by_lamp ? 225 - static_cast<int>(far_off * 0.07f) : 0;
    follow_record(Tomori::ShadowDelay, cast_by_lamp);
    position_y = pose.position_y + center_y * (size - 1.0f);
    color_alpha = approach(color_alpha, shade < 150 && cast_by_lamp ? 150 : shade, 12);
    if (!cast_by_lamp || tomori->attack_state.health <= 0)
        attack_state.remaining_hits = 0;
    color = (color & 0xFF000000) | ShadowTone;
    SET_SCALE(size);
    scale_attack(size);

    // What the shadow hits, she may follow up.
    if (attack_state.collision_result == CollisionHitConfirm ||
        attack_state.collision_result == CollisionGuardContact) {
        if (tomori->current_action == pose.action &&
            tomori->attack_state.collision_result == CollisionNone)
            tomori->attack_state.collision_result = attack_state.collision_result;
    }

    tomori->shadow_present = cast_by_lamp;
    tomori->shadow_x = position_x;
    tomori->shadow_y = pose.position_y;
}

// While the lantern is blown out the shadow is on its own and goes for the opponent.
void TomoriObject::hunt()
{
    Tomori *const tomori = owner_character;
    Character *const other = attack_state.opponent;
    std::map<int, PatGroup *> &actions = *attack_state.action_tree;

    if (tomori->shadow_x != position_x)
        position_x = tomori->shadow_x;
    float const gap_x = other->position_x - position_x;
    float const gap_y = other->position_y - position_y;
    bool const fallen = other->attack_state.health <= 0;
    float const near_by = static_cast<float>(fabs(gap_x));

    short shown = FighterStand;
    int shown_frame = 0;
    if (!echo().hunt_action) {
        face_opponent();
        if (echo().hunt_pause > 0)
            --echo().hunt_pause;
        float step = near_by - 78.0f;
        if (step > 11.5f)
            step = 11.5f;
        if (!fallen && step > 0.0f)
            position_x += facing * step;
        if (!fallen)
            position_y += limited(gap_y, -11.0f, 10.0f);
        float const floor = stage_surface_height_at_x(this);
        if (position_y < floor)
            position_y = floor;
        if (step > 2.0f && !fallen)
            shown = position_y > floor + 4.0f ? FighterAirDashForward : FighterGroundDashForward;
        shown_frame = sequence_time / 4;
        attack_state.remaining_hits = 0;
        if (!fallen && echo().hunt_pause == 0 && near_by < 112.0f && fabs(gap_y) < 60.0f) {
            echo().hunt_action = position_y > 60.0f ? FighterAirAttackA : FighterAttackA;
            echo().hunt_frame = 0;
            echo().hunt_ticks = 0;
            attack_state.collision_result = CollisionNone;
            attack_state.remaining_hits = 1;
        }
    }
    if (echo().hunt_action) {
        PatGroup const *const block = actions.find(echo().hunt_action)->second;
        shown = echo().hunt_action;
        shown_frame = echo().hunt_frame;
        bool const landed = attack_state.collision_result == CollisionHitConfirm ||
                            attack_state.collision_result == CollisionGuardContact;
        if (++echo().hunt_ticks >= block->records[echo().hunt_frame].duration_bits) {
            echo().hunt_ticks = 0;
            ++echo().hunt_frame;
        }
        bool const over = echo().hunt_frame >= static_cast<int>(block->records.size());
        bool const active = block->records[shown_frame].local_attack_boxes.size() > 0;
        if (over || (landed && !active)) {
            short next = 0;
            if (landed) {
                switch (echo().hunt_action) {
                case FighterAttackA:
                    next = FighterAttackAA;
                    break;
                case FighterAttackAA:
                    next = FighterAttackAAA;
                    break;
                case FighterAttackAAA:
                    next = FighterAttackAAAA;
                    break;
                }
            }
            echo().hunt_action = next;
            echo().hunt_frame = 0;
            echo().hunt_ticks = 0;
            echo().hunt_pause = next ? 0 : 14;
            attack_state.collision_result = CollisionNone;
            attack_state.remaining_hits = next ? 1 : 0;
        } else if (echo().hunt_action == FighterAttackAAA && shown_frame >= 3) {
            position_x += facing * 8.0f;
        }
    }

    PatGroup const *const block = actions.find(shown)->second;
    copy_frame(const_cast<CharacterFrameData *>(
        &block->records[shown_frame % block->records.size()]));
    echo().echo_serial = tomori->serial;
    position_x = limited(position_x, 40.0f, 1240.0f);
    ++sequence_time;
    center_x = 0.0f;
    center_y = 0.0f;
    rotation_z = 0.0f;
    SET_SCALE(1.25f);
    scale_attack(1.25f);
    color_alpha = approach(color_alpha, 250, 12);
    color = (color & 0xFF000000) | 0x00C02038; // red, or it would be lost in the dark
    echo().record_x = tomori->pose(Tomori::ShadowDelay).position_x;
    distance_0 = position_x - echo().record_x;
    tomori->shadow_present = 1;
    tomori->shadow_x = position_x;
    tomori->shadow_y = position_y;
}

// --- The opponent's shadow, flat on the ground ---------------------------------

void TomoriObject::update_opponent_shadow()
{
    Tomori *const tomori = owner_character;
    Character *const other = attack_state.opponent;
    bool const visible = tomori->lamp_lit() && !tomori->in_darkness();
    color_alpha = approach(color_alpha, visible ? 150 : 0, 10);
    texture_handles = other->texture_handles;
    render_frame = other->render_frame; // only the picture: it cannot hit or be hit
    apply_current_frame();

    float const from_lamp = other->position_x - tomori->lamp_x;
    int const side = from_lamp < 0.0f ? -1 : 1;
    float const length = limited(0.75f + static_cast<float>(fabs(from_lamp)) * 0.0008f, 0.75f, 1.4f);
    facing = other->facing;
    position_x = other->position_x + side * other->position_y * 0.35f;
    position_y = stage_surface_height_at_x(this) + 4.0f;
    center_x = 0.0f;
    center_y = 0.0f;
    rotation_z = 84.0f * side * facing;
    scale_x = 0.38f;
    scale_y = length;
    color = (color & 0xFF000000) | OpponentShadowTone;

    float const tip = position_x + side * length * 185.0f;
    tomori->opponent_shadow_left = side > 0 ? position_x - 20.0f : tip;
    tomori->opponent_shadow_right = side > 0 ? tip : position_x + 20.0f;
    if (!visible)
        tomori->opponent_shadow_right = tomori->opponent_shadow_left = -9999.0f;
}

// --- Lantern -------------------------------------------------------------------

void TomoriObject::update_lamp()
{
    Tomori *const tomori = owner_character;
    bool const lit = tomori->lamp_lit() && !tomori->in_darkness();
    if (sequence_index != !lit)
        select_sequence(!lit);
    position_x = tomori->lamp_x;
    position_y = tomori->lamp_y;
    center_y = 90.0f;
    if (tomori->lamp_state == Tomori::LampFlying)
        rotation_z += limited(tomori->lamp_velocity_x, -14.0f, 14.0f);
    else
        rotation_z = tomori->lamp_state == Tomori::LampOut ? 12.0f : 0.0f;
    color_alpha = approach(color_alpha, lit ? 255 : 170, 15);
    if (lit && tomori->lamp_state == Tomori::LampStanding && sequence_time % 24 == 0) {
        float params[4] = {-90.0f + RANDOM_FLOAT(40) - 20.0f, 1.6f, 8.0f, 0.0f};
        SPAWN_UNPARENTED_AT(TomoriObjectScrap, position_x + RANDOM_FLOAT(30) - 15.0f,
                            position_y + 130.0f, -1, 4);
    }
    advance_animation();
}

void TomoriObject::update_glow()
{
    Tomori *const tomori = owner_character;
    bool const lit = tomori->lamp_lit() && !tomori->in_darkness();
    position_x = tomori->lamp_x;
    position_y = tomori->lamp_y + 125.0f;
    fade_0 += ((lit ? 1.0f : 0.0f) - fade_0) * 0.12f;
    advance_animation();
    color_alpha = static_cast<unsigned char>(150.0f * fade_0);
    SET_SCALE(0.6f + 0.4f * fade_0);
}

void TomoriObject::update_darkness()
{
    bool const dark = owner_character->in_darkness();
    color_alpha = approach(color_alpha, dark ? 185 : 0, dark ? 9 : 14);
    if (!dark && color_alpha == 0)
        retire();
}

void TomoriObject::update_pin()
{
    Tomori *const tomori = owner_character;
    advance_animation();
    position_x = attack_state.opponent->position_x;
    position_y = stage_surface_height_at_x(this) + 20.0f;
    if (tomori->root_ticks <= 0)
        FADE_OR_RETIRE(25, 20);
}

// --- Shots ---------------------------------------------------------------------

void TomoriObject::update_butterfly()
{
    bool const spent = !keep_hitting(1, 2);
    if (flag_0 || spent || sequence_time > 85) {
        if (!flag_0 && attack_state.collision_result)
            burst_into_scraps(2, 4.0f);
        flag_0 = 1;
        attack_state.remaining_hits = 0;
        STEP_POSITION();
        FADE_OR_RETIRE(40, 40);
        advance_animation();
        return;
    }
    if (sequence_time > 6 && sequence_time < 50)
        turn_heading_toward_related(0.0f, 0.9f, 90.0f);
    float const flutter = lookup_orientation_sine(sequence_time * 24 % 360) * 9.0f;
    set_velocity_polar(spawn_params[SpawnParamHeading] + flutter, spawn_params[SpawnParamSpeed]);
    rotation_z = spawn_params[SpawnParamHeading] + flutter;
    STEP_POSITION();
    if (out_of_stage())
        RETIRE_AND_RETURN();
    advance_animation();
}

void TomoriObject::update_flower()
{
    bool const spent = !keep_hitting(6, 4);
    rotation_z += 9.0f;
    if (flag_0 || spent || sequence_time > 110) {
        if (!flag_0)
            burst_into_scraps(5, 6.0f);
        flag_0 = 1;
        attack_state.remaining_hits = 0;
        SET_SCALE(scale_x + 0.05f);
        FADE_OR_RETIRE(25, 25);
        return;
    }
    float &speed = spawn_params[SpawnParamSpeed];
    if (attack_state.collision_result)
        speed *= 0.9f;
    else if (speed < 13.0f && sequence_time > 20)
        speed += 0.15f;
    set_velocity_polar(spawn_params[SpawnParamHeading], speed);
    STEP_POSITION();
    if (out_of_stage())
        RETIRE_AND_RETURN();
    advance_animation();
}

void TomoriObject::update_fox()
{
    Character *const other = attack_state.opponent;
    float const size = scale_x;
    if (size < 1.0f)
        SET_SCALE(size + 0.16f > 1.0f ? 1.0f : size + 0.16f);
    if (spawn_params[3] != 0.0f)
        color = (color & 0xFF000000) | 0x00C090FF;
    if (sequence_index % 2 == 0) { // running
        count_projectile_graze(0);
        float const gap = (other->position_x - position_x) * facing;
        bool const close = gap < 150.0f && gap > -40.0f && other->position_y < 210.0f;
        if (close || attack_state.collision_result || sequence_time > 46) {
            select_sequence(sequence_index + 1);
            attack_state.remaining_hits = 1;
            attack_state.collision_result = CollisionNone;
            velocity_x = 19.0f;
            velocity_y = close && other->position_y > 60.0f ? 11.0f : 3.0f;
            owner_character->play_character_sound(TomoriSoundBite);
            return;
        }
        position_x += facing * velocity_x;
        float const ground = stage_surface_height_at_x(this);
        position_y = ground;
    } else {
        count_projectile_graze(0);
        velocity_x *= 0.9f;
        velocity_y -= 0.7f;
        STEP_POSITION();
        float const ground = stage_surface_height_at_x(this);
        if (position_y < ground)
            position_y = ground;
        if (frame_index == 2 && frame_timer == 1 && attack_state.collision_result)
            burst_into_scraps(4, 7.0f);
    }
    if (position_x < -100.0f || position_x > 1380.0f)
        RETIRE_AND_RETURN();
    short const sequence = sequence_index;
    if (advance_animation() || sequence_index != sequence) // the bite is over
        retire();
}

void TomoriObject::update_bird()
{
    bool const strong = sequence_index == 1;
    if (scale_x < 1.0f)
        SET_SCALE(scale_x + 0.13f > 1.0f ? 1.0f : scale_x + 0.13f);
    if (spawn_params[3] != 0.0f)
        color = (color & 0xFF000000) | 0x00C090FF;
    if (flag_0 || !keep_hitting(5, 0) || sequence_time > (strong ? 105 : 46)) {
        if (!flag_0)
            burst_into_scraps(6, 6.0f);
        flag_0 = 1;
        attack_state.remaining_hits = 0;
        STEP_POSITION();
        FADE_OR_RETIRE(25, 25);
        return;
    }
    float &heading = spawn_params[SpawnParamHeading];
    if (strong && sequence_time > 20 && sequence_time < 90)
        turn_heading_toward_related(0.0f, 5.0f, 90.0f);
    else if (!strong)
        heading += 0.5f;
    set_velocity_polar(heading, spawn_params[SpawnParamSpeed]);
    // Wings stay above: mirror the picture when it flies back.
    rotation_z = heading;
    scale_y = lookup_orientation_cosine_quantized_abs(heading) < 0.0f ? -scale_x : scale_x;
    STEP_POSITION();
    if (out_of_stage())
        RETIRE_AND_RETURN();
    advance_animation();
}

void TomoriObject::update_needle()
{
    Tomori *const tomori = owner_character;
    Character *const other = attack_state.opponent;
    bool const strong = spawn_params[SpawnParamVariant] != 0.0f;
    if (flag_0) { // stuck in the ground
        if (++count_1 > 20)
            FADE_OR_RETIRE(20, 20);
        return;
    }
    if (attack_state.collision_result == CollisionHitConfirm ||
        attack_state.collision_result == CollisionGuardContact) {
        tomori->root_opponent(strong ? 70 : 45);
        RETIRE_AND_RETURN();
    }
    if (!keep_hitting(1, 3))
        RETIRE_AND_RETURN();
    STEP_POSITION();
    bool const on_shadow = position_y < 75.0f && position_x > tomori->opponent_shadow_left &&
                           position_x < tomori->opponent_shadow_right;
    bool const in_the_dark = tomori->in_darkness() && fabs(position_x - other->position_x) < 70.0f &&
                             fabs(position_y - other->position_y - 90.0f) < 130.0f;
    if (on_shadow || in_the_dark) {
        tomori->root_opponent(strong ? 125 : 85);
        flag_0 = 1;
        attack_state.remaining_hits = 0;
        return;
    }
    if (position_y <= stage_surface_height_at_x(this) + 6.0f) {
        flag_0 = 1;
        attack_state.remaining_hits = 0;
        return;
    }
    if (out_of_stage())
        RETIRE_AND_RETURN();
}

// --- Spell cards ---------------------------------------------------------------

// A horse of the revolving lantern: six of them circle round her.
void TomoriObject::update_rider()
{
    Tomori *const tomori = owner_character;
    bool const ending = sequence_time > 330 || tomori->attack_state.health <= 0;
    angle_0 += 3.4f;
    if (angle_0 >= 360.0f)
        angle_0 -= 360.0f;
    float const grown = 80.0f + sequence_time * 1.3f;
    float const wide = grown > 330.0f ? 330.0f : grown;
    radius_2 += (wide - radius_2) * 0.1f;
    float const depth = lookup_orientation_sine_quantized_abs(angle_0); // 1 is in front
    float const across = lookup_orientation_cosine_quantized_abs(angle_0);
    position_x = tomori->position_x + across * radius_2;
    position_y = tomori->position_y + 95.0f - depth * 34.0f;
    facing = depth > 0.0f ? -1 : 1;
    draw_layer = depth > 0.0f ? 1 : -1;
    SET_SCALE(0.95f + depth * 0.15f);
    count_projectile_graze(0);
    count_recoverable_clash(0);
    if (attack_state.collision_result && ++count_4 > 22) {
        count_4 = 0;
        attack_state.collision_result = CollisionNone;
        attack_state.remaining_hits = 1;
    }
    if (ending) {
        attack_state.remaining_hits = 0;
        FADE_OR_RETIRE(12, 12);
    } else {
        color_alpha = approach(color_alpha, 255, 16);
    }
    advance_animation();
}

void TomoriObject::update_youkai()
{
    bool const last = sequence_index == 5;
    if (delay_2 > 0) { // waits for its place in the line
        if (--delay_2 == 0)
            owner_character->play_character_sound(last ? TomoriSoundBurst : TomoriSoundParade);
        position_y = -500.0f;
        return;
    }
    count_recoverable_clash(0);
    if (!keep_hitting(last ? 7 : 9, 0))
        flag_0 = 1;
    position_x += facing * velocity_x * (attack_state.collision_result ? 0.45f : 1.0f);
    float const hop = static_cast<float>(fabs(lookup_orientation_sine(sequence_time * 9 % 360)));
    position_y = stage_surface_height_at_x(this) + hop * (last ? 10.0f : 22.0f);
    rotation_z = lookup_orientation_sine(sequence_time * 9 % 360) * (last ? 2.0f : 5.0f);
    if (flag_0) {
        attack_state.remaining_hits = 0;
        FADE_OR_RETIRE(12, 12);
    } else {
        color_alpha = approach(color_alpha, 250, 14);
    }
    if (last && sequence_time % 20 == 10)
        shake_camera(3.0f);
    if (position_x < -260.0f || position_x > 1540.0f)
        RETIRE_AND_RETURN();
    ++sequence_time;
}

// Her last five seconds come back and are played once more.
void TomoriObject::update_yesterday()
{
    Tomori *const tomori = owner_character;
    if (tomori->yesterday_ticks <= 0 || flag_0) {
        flag_0 = 1;
        attack_state.remaining_hits = 0;
        scale_attack(1.0f);
        FADE_OR_RETIRE(15, 15);
        return;
    }
    Character *const other = attack_state.opponent;
    TomoriPose const &pose = tomori->pose(count_1);
    // It repeats her steps from where she called it, drawn toward the opponent.
    if (sequence_time == 0)
        echo().record_x = pose.position_x;
    float const step = (pose.position_x - echo().record_x) * (pose.facing == facing ? 1.0f : -1.0f);
    echo().record_x = pose.position_x;
    if (fabs(step) < 60.0f)
        position_x += step;
    float const gap = other->position_x - position_x;
    if (fabs(gap) > 85.0f)
        position_x += gap > 0.0f ? 4.5f : -4.5f;
    position_x = limited(position_x, 40.0f, 1240.0f);
    if (!is_attack(pose.action))
        face_opponent();
    follow_record(count_1, true);
    position_y = pose.position_y;
    SET_SCALE(1.0f);
    color_alpha = approach(color_alpha, 200, 14);
    color = (color & 0xFF000000) | YesterdayTone;
    if (sequence_time % 9 == 0) {
        float params[4] = {-90.0f, 2.0f, static_cast<float>(selector_random_roll(9)), 0.0f};
        SPAWN_UNPARENTED_AT(TomoriObjectScrap, position_x + RANDOM_FLOAT(80) - 40.0f,
                            position_y + RANDOM_FLOAT(150), -1, 4);
    }
    ++sequence_time;
}

void TomoriObject::update_curtain()
{
    enum { Closed = 26, Opening = 78, Open = 112 };
    int const side = sequence_index ? 1 : -1;
    float const away = 330.0f;
    int const t = ++count_0;
    float gone; // 1 open, 0 closed
    if (t < Closed) {
        float const x = 1.0f - static_cast<float>(t) / Closed;
        gone = x * x;
    } else if (t < Opening) {
        gone = 0.0f;
    } else {
        float const x = static_cast<float>(t - Opening) / (Open - Opening);
        gone = x * x;
    }
    position_x = 320.0f + side * away * gone;
    if (t == Closed && side < 0) {
        Character *const other = attack_state.opponent;
        float params[4] = {0.0f, 0.0f, 0.0f, 0.0f};
        SPAWN_UNPARENTED_AT(TomoriObjectCurtainFall, other->position_x, other->position_y, 1, 4);
        owner_character->play_character_sound(TomoriSoundCurtain);
        shake_camera(12.0f);
    }
    if (t >= Open)
        retire();
}

// --- -----------------------------------------------------------------------------

void TomoriObject::update_guard_barrier()
{
    Tomori *const tomori = owner_character;
    short const guard = tomori->current_action;
    if (sequence_index == 0) {
        bool const guarding = guard >= FighterStandingGuardFirst && guard <= FighterAirGuard;
        if (guarding) {
            position_x = facing * 57 + tomori->position_x;
            position_y = tomori->position_y + (guard <= FighterStandingGuardLast ? 94.0f
                                               : guard < FighterAirGuard         ? 60.0f
                                                                                 : 100.0f);
        } else {
            next_sequence_block();
            tomori->guard_barrier_spawned = 0;
        }
    }
    if (sequence_index == 1)
        FADE_OR_RETIRE(10, 10);
    RETIRE_AFTER_LAST_FRAME();
}

void TomoriObject::update_action()
{
    switch (current_action) {
    case TomoriObjectButterfly:
        update_butterfly();
        return;
    case TomoriObjectFlower:
        update_flower();
        return;
    case TomoriObjectLamp:
        update_lamp();
        return;
    case TomoriObjectGlow:
        update_glow();
        return;
    case TomoriObjectShadow:
        update_shadow();
        return;
    case TomoriObjectOpponentShadow:
        update_opponent_shadow();
        return;
    case TomoriObjectPin:
        update_pin();
        return;
    case TomoriObjectFox:
        update_fox();
        return;
    case TomoriObjectBird:
        update_bird();
        return;
    case TomoriObjectNeedle:
        update_needle();
        return;
    case TomoriObjectBurst:
        count_projectile_graze(0);
        ++count_0;
        advance_animation();
        if (count_0 >= (flag_1 ? 12 : 9))
            retire();
        return;
    case TomoriObjectDarkness:
        update_darkness();
        return;
    case TomoriObjectScrap:
        rotation_z += work_float_0;
        if (sequence_index != 8) // all but the sparks fall
            velocity_y -= 0.22f;
        velocity_x *= 0.96f;
        STEP_POSITION();
        if (++count_0 > 18)
            FADE_OR_RETIRE(14, 14);
        return;
    case TomoriObjectSpark:
        STEP_POSITION();
        FADE_OR_RETIRE(16, 16);
        return;
    case TomoriObjectRider:
        update_rider();
        return;
    case TomoriObjectYoukai:
        update_youkai();
        return;
    case TomoriObjectYesterday:
        update_yesterday();
        return;
    case TomoriObjectCurtain:
        update_curtain();
        return;
    case TomoriObjectCurtainFall:
        position_x = attack_state.opponent->position_x;
        position_y = attack_state.opponent->position_y;
        if (++count_0 > 6)
            retire();
        return;
    case FighterObjectParticle:
        update_ping_pong_motion_and_periodic_spawn();
        RETIRE_AFTER_LAST_FRAME();
    case FighterObjectGuardBarrier:
        update_guard_barrier();
        return;
    default:
        RETIRE_AFTER_LAST_FRAME();
    }
}
