#include "characters/udonge/UdongeActionState.hpp"
// Canonical JP1.06a 0x005BFD50 Udonge Character +0x28 action-state root.
// See docs/UDONGE_ACTION_STATE_2026_10_28.md.

namespace th105 {

void UdongeActionStateView::dispatch_action_state_vslot28() {
    default_center_x = 0;
    default_center_y = 95;
    if (word_7ae > 0 && !time_stop) --word_7ae;
    if (word_7ac > 0) {
        ++bullet_invulnerable_time;
        if (!time_stop) --word_7ac;
        if (field_7a8 >= 0.5f) {
            field_7a8 = static_cast<float>(field_7a8 - static_cast<double>(0.05f));
            if (field_7a8 <= 0.5f) field_7a8 = 0.5f;
        }
    } else {
        if (field_7a8 < 1.0f) {
            field_7a8 = static_cast<float>(field_7a8 + static_cast<double>(0.05f));
            if (field_7a8 > 1.0f) field_7a8 = 1.0f;
        }
    }
    if (current_action > 149 && current_action < 159 && !work_flag_1) {
        work_flag_1 = 1;
        float p[3];
        p[0] = 0.0f;
        p[2] = 0.0f;
        if (current_action > 149 && current_action < 154) {
            p[1] = 0.0f; spawn_offset(998, 20, 130.0, p, 3);
            p[1] = 1.0f; spawn_offset(998, 60, 130.0, p, 3);
        }
        if (current_action > 153 && current_action < 158) {
            p[1] = 0.0f; spawn_offset(998, 30, 80.0, p, 3);
            p[1] = 1.0f; spawn_offset(998, 70, 80.0, p, 3);
        }
        if (current_action == 158) {
            p[1] = 0.0f; spawn_offset(998, 30, 150.0, p, 3);
            p[1] = 1.0f; spawn_offset(998, 70, 150.0, p, 3);
        }
    }
    if (field_7b4 != 0.0f) {
        if (field_7b4 > 4.0f) field_7b4 = 4.0f;
        attack_multiplier = static_cast<float>((field_7b4 * static_cast<double>(0.05f) + static_cast<double>(1.05f)) * attack_multiplier);
        damage_taken_multiplier = static_cast<float>((static_cast<double>(0.975f) - field_7b4 * static_cast<double>(0.025f)) * damage_taken_multiplier);
        if (field_7b8 % 30 == 0) {
            float p[3] = {0.0f, 0.0f, 4.0f};
            spawn_offset(859, 0, 100.0, p, 3);
        }
        if (field_7b4 > 1.0f && field_7b8 % 45 == 0) {
            float p[3] = {0.0f, 0.0f, 5.0f};
            spawn(859,
                  static_cast<float>(static_cast<float>(udonge_random(200)) + position_x - 100.0),
                  static_cast<float>(static_cast<float>(udonge_random(100)) + position_y - 50.0),
                  facing, 1, p, 3);
        }
        if (field_7b4 > 2.0f && field_7b8 % 40 == 0) {
            float p[3] = {0.0f, 0.0f, 5.0f};
            spawn(859,
                  static_cast<float>(static_cast<float>(udonge_random(200)) + position_x - 100.0),
                  static_cast<float>(static_cast<float>(udonge_random(100)) + position_y - 50.0),
                  facing, 1, p, 3);
        }
        ++field_7b8;
    } else {
        field_7b8 = 0;
    }
    if (health > 0) {
        float scale = field_7a8;
        float alpha = scale * word_7a6;
        color_alpha = static_cast<unsigned char>(alpha);
        if (word_7a6 <= 235) word_7a6 = static_cast<short>(word_7a6 + 20);
        else word_7a6 = 255;
    }
    if (hit_stop || opponent->time_stop) return;

    switch (current_action) {
    case 0:
        landing();
        if (velocity_x == 0.0f) landing_slide = 0;
        idle_motion();
        break;
    case 1:
        landing();
        idle_motion();
        if (advance() && !frame_index) set_action_and_finalize(2);
        return;
    case 2:
        landing();
        idle_motion();
        break;
    case 3:
        landing();
        idle_motion();
        if (advance() && !frame_index) set_action_and_finalize(0);
        return;
    case 4:
        landing();
        velocity_x = 4.0f;
        break;
    case 5:
        landing();
        velocity_x = -4.0f;
        break;
    case 6:
        if (!sequence_index) landing();
        if (!sequence_index && !landing_slide) zero_motion();
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10);
                position_y = udonge_surface(this);
                zero_motion();
                return;
            }
        }
        advance();
        if (entry(1)) { velocity_x = 0.0f; velocity_y = 15.0f; acceleration_y = 0.6f; landing_slide = 0; }
        return;
    case 7:
        if (!sequence_index) landing();
        if (!sequence_index && !landing_slide) zero_motion();
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10);
                position_y = udonge_surface(this);
                zero_motion();
                return;
            }
        }
        advance();
        if (entry(1)) { velocity_x = 5.0f; velocity_y = 15.0f; acceleration_y = 0.6f; landing_slide = 0; }
        return;
    case 8:
        if (!sequence_index) landing();
        if (!sequence_index && !landing_slide) zero_motion();
        if (sequence_index > 0) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                set_action_and_finalize(10);
                position_y = udonge_surface(this);
                zero_motion();
                return;
            }
        }
        advance();
        if (entry(1)) { velocity_x = -5.0f; velocity_y = 15.0f; acceleration_y = 0.6f; landing_slide = 0; }
        return;
    case 9:
    case 11:
        if (acceleration_y == 0.0f) acceleration_y = 0.6f;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) {
            set_action_and_finalize(10);
            position_y = udonge_surface(this);
            zero_motion();
            return;
        }
        break;
    case 10:
        landing();
        zero_motion();
        if (advance()) {
            if (!input_vertical) { set_action_and_finalize(0); return; }
            set_action_and_finalize(2);
        }
        return;
    case 197:
        if ((!sequence_index && frame_index <= 2) || sequence_index == 3) landing();
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                position_y = udonge_surface(this);
                zero_motion();
                select_sequence(3);
                return;
            }
        }
        if (advance()) {
            if (fighter_category == 2) { set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3; return; }
            set_action_and_finalize(0);
            if (input_vertical > 0) set_action_and_finalize(1);
        }
        if (sequence_index == 3 && frame_index == 2 && !frame_timer) face_without_velocity();
        if (entry(1)) { velocity_y = 4.5f; velocity_x = 12.5f; acceleration_y = 0.35f; }
        return;
    case 198:
        if ((!sequence_index && frame_index <= 2) || sequence_index == 3) landing();
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                position_y = udonge_surface(this);
                zero_motion();
                select_sequence(3);
                return;
            }
        }
        if (advance()) {
            if (fighter_category == 2) { set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3; return; }
            set_action_and_finalize(0);
            if (input_vertical > 0) set_action_and_finalize(1);
        }
        if (sequence_index == 3 && frame_index == 2 && !frame_timer) face_without_velocity();
        if (entry(1)) { velocity_y = 4.5f; velocity_x = -12.5f; acceleration_y = 0.35f; }
        return;
    case 199:
        landing();
        if (advance()) {
            if (fighter_category == 2) { set_action_and_finalize(700); melee_invulnerable_time = 3; bullet_invulnerable_time = 3; return; }
            set_action_and_finalize(0);
            if (input_vertical > 0) set_action_and_finalize(1);
        }
        if (!sequence_index && frame_index == 11 && !frame_timer) face_without_velocity();
        return;
    case 200:
        landing(); landing_slide = 1; advance();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) dash_dust(false);
            if (input_vertical < 0) {
                if (input_horizontal * facing > 0) { set_action_and_finalize(212); return; }
                set_action_and_finalize(211); return;
            }
            ++work_short_0;
            if ((input_horizontal * facing <= 0 && work_short_0 > 5) || work_short_0 > 45) {
                set_action_and_finalize(204); return;
            }
        }
        if (entry(1)) { velocity_x = 9.0f; dash_effects(false, 80.0, true); }
        return;
    case 201:
        if ((!sequence_index && frame_index <= 1) || sequence_index == 3) landing();
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x + 2.0);
            if (velocity_x > 0.0f) velocity_x = 0.0f;
        }
        if (!udonge_on_surface(this) && sequence_time % 5 == 0) dash_dust(true);
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                velocity_y = 0.0f; acceleration_y = 0.0f; position_y = udonge_surface(this); select_sequence(3); return;
            }
        }
        if (advance()) { set_action_and_finalize(0); velocity_x = 0.0f; return; }
        if (!sequence_index && frame_index == 2 && !frame_timer) {
            velocity_x = -12.0f; velocity_y = 4.0f; acceleration_y = 0.5f; dash_effects(true, 80.0, false);
        }
        return;
    case 202:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0) dash_dust(false);
        advance();
        if (!sequence_index && !frame_timer && frame_index == 3) {
            work_short_0 = 0; velocity_x = 9.0f; velocity_y = 4.0f; acceleration_y = 0.5f; dash_effects(false, 110.0, true);
        }
        if (entry(2)) flip();
        return;
    case 203:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; }
        if (sequence_index < 3 && sequence_time % 5 == 0) dash_dust(true);
        advance();
        if (entry(1)) { velocity_x = -9.0f; velocity_y = 4.0f; acceleration_y = 0.5f; dash_effects(true, 120.0, false); }
        if (entry(2)) flip();
        return;
    case 204:
        landing();
        velocity_x = static_cast<float>(velocity_x - 0.5);
        if (velocity_x < 0.0f) { velocity_x = 0.0f; landing_slide = 0; }
        if (advance()) { set_action_and_finalize(0); landing_slide = 0; }
        return;
    case 208:
        if (!sequence_index) landing();
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (udonge_on_surface(this) || velocity_y > 0.0f) graze_time = 2;
        if (sequence_index > 0) { velocity_y -= acceleration_y; if (velocity_y < -20.0f) velocity_y = -20.0f; }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance();
        if (entry(1)) { velocity_x = 0.0f; velocity_y = 20.0f; acceleration_y = 0.75f; landing_slide = 0; effect(63, position_x, position_y, facing, 1); }
        return;
    case 211:
        if (!sequence_index) landing();
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (udonge_on_surface(this) || velocity_y > 0.0f) graze_time = 2;
        if (sequence_index > 0) { velocity_y -= acceleration_y; if (velocity_y < -20.0f) velocity_y = -20.0f; }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance();
        if (entry(1)) { velocity_x = 2.0f; velocity_y = 20.0f; acceleration_y = 0.75f; landing_slide = 0; effect(63, position_x, position_y, facing, 1); }
        return;
    case 212:
        if (!sequence_index) landing();
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (udonge_on_surface(this) || velocity_y > 0.0f) graze_time = 2;
        if (sequence_index > 0) { velocity_y -= acceleration_y; if (velocity_y < -20.0f) velocity_y = -20.0f; }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance();
        if (entry(1)) { velocity_x = 8.5f; velocity_y = 15.5f; acceleration_y = 0.65f; landing_slide = 0; effect(63, position_x, position_y, facing, 1); }
        return;
    case 214: {
        if (advance()) { flip(); set_action_and_finalize(9); return; }
        if (entry(6)) { flip(); set_action_and_finalize(9); return; }
        if (entry(1)) event(31);
        if (input_vertical > 0) { if (input_horizontal * facing > 0) work_short_1 = -45; else if (input_horizontal * facing < 0) work_short_1 = -135; else work_short_1 = -90; }
        else if (input_vertical < 0) { if (input_horizontal * facing > 0) work_short_1 = 45; else if (input_horizontal * facing < 0) work_short_1 = 135; else work_short_1 = 90; }
        else { if (input_horizontal * facing > 0) work_short_1 = 0; else if (input_horizontal * facing < 0) work_short_1 = 180; }
        if (sequence_index == 5 || sequence_index == 6) velocity_y -= acceleration_y;
        if (sequence_index > 0 && sequence_index < 5) {
            ++work_short_3;
            work_short_2 = static_cast<short>(work_short_1 - static_cast<short>(static_cast<int>(work_float_1)));
            if (work_short_2 > 180) work_short_2 = static_cast<short>(work_short_2 - 360);
            if (work_short_2 < -180) work_short_2 = static_cast<short>(work_short_2 + 360);
            if (work_short_2 > 0) {
                if (!weather) work_float_1 = static_cast<float>(work_float_1 + 1.5);
                else work_float_1 = static_cast<float>(work_float_1 + 0.5);
            }
            if (work_short_2 < 0) {
                if (!weather) work_float_1 = static_cast<float>(work_float_1 - 1.5);
                else work_float_1 = static_cast<float>(work_float_1 - 0.5);
            }
            velocity_x = static_cast<float>(udonge_cosine(work_float_1) * work_float_0);
            velocity_y = static_cast<float>(udonge_sine(work_float_1) * work_float_0);
            if (position_y > 680.0f && velocity_y > 0.0f) velocity_y = 0.0f;
            work_float_0 = static_cast<float>(work_float_0 + static_cast<double>(0.3f));
            if (work_float_0 > 12.0f) work_float_0 = 12.0f;
            if (!weather) counter(5, 1);
            else counter(10, 1);
            rotation_z = -work_float_1;
            if (velocity_x < 0.0f) rotation_z = static_cast<float>(180.0 - work_float_1);
            if (velocity_x < 0.0f && sequence_index == 1) select_sequence(3);
            if (velocity_x >= 0.0f && sequence_index == 3) select_sequence(1);
            if (velocity_x < 0.0f && sequence_index == 2) select_sequence(4);
            if (velocity_x >= 0.0f && sequence_index == 4) select_sequence(2);
            if (sequence_time % 5 == 1) {
                effect(
                    125,
                    static_cast<float>(udonge_cosine(work_float_1) * 100.0 * static_cast<signed char>(facing) + position_x),
                    static_cast<float>(udonge_sine(work_float_1) * 100.0 + position_y + 100.0),
                    facing,
                    1);
            }
            if ((!input_d && work_short_3 > 10) || spirit <= 0) {
                reset_action_scratch();
                if (sequence_index == 1 || sequence_index == 2) {
                    if (facing == 1) {
                        if (position_x > opponent->position_x) { facing = -1; velocity_x = -velocity_x; select_sequence(6); }
                        else select_sequence(5);
                    } else {
                        if (position_x < opponent->position_x) { facing = static_cast<signed char>(-facing); velocity_x = -velocity_x; select_sequence(6); }
                        else select_sequence(5);
                    }
                }
                if (sequence_index == 3 || sequence_index == 4) {
                    if (facing == 1) {
                        if (position_x > opponent->position_x) { facing = -1; velocity_x = -velocity_x; select_sequence(5); return; }
                        select_sequence(6); return;
                    }
                    if (position_x < opponent->position_x) { facing = static_cast<signed char>(-facing); velocity_x = -velocity_x; select_sequence(5); return; }
                    select_sequence(6); return;
                }
                return;
            }
        }
        if (static_cast<unsigned char>(crossed())) {
            position_y = udonge_surface(this); velocity_y = 0.0f; acceleration_y = 0.0f;
            if (sequence_index < 5) { reset_action_scratch(); set_action_and_finalize(215); return; }
            set_action_and_finalize(10); zero_motion(); return;
        }
        return;
    }
    case 215:
        landing();
        if (velocity_x > 0.0f) { velocity_x = static_cast<float>(velocity_x - 0.75); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (velocity_x < 0.0f) { velocity_x = static_cast<float>(velocity_x + 0.75); if (velocity_x > 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        return;
    case 220:
        if (!sequence_index) landing();
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (udonge_on_surface(this) || velocity_y > 0.0f) graze_time = 2;
        if (sequence_index > 0) { velocity_y -= acceleration_y; if (velocity_y < -20.0f) velocity_y = -20.0f; }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance();
        if (entry(1)) { velocity_x = 0.0f; velocity_y = 20.0f; acceleration_y = 0.75f; landing_slide = 0; effect(63, position_x, position_y, facing, 1); }
        return;
    case 209:
    case 221:
        if (!sequence_index) landing();
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (udonge_on_surface(this) || velocity_y > 0.0f) graze_time = 2;
        if (sequence_index > 0) { velocity_y -= acceleration_y; if (velocity_y < -20.0f) velocity_y = -20.0f; }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance();
        if (entry(1)) { velocity_x = 8.0f; velocity_y = 17.5f; acceleration_y = 0.75f; landing_slide = 0; effect(63, position_x, position_y, facing, 1); }
        return;
    case 210:
    case 222:
        if (!sequence_index) landing();
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (udonge_on_surface(this) || velocity_y > 0.0f) graze_time = 2;
        if (sequence_index > 0) { velocity_y -= acceleration_y; if (velocity_y < -20.0f) velocity_y = -20.0f; }
        if (sequence_index == 1 && velocity_y < 4.0f) select_sequence(2);
        advance();
        if (entry(1)) { velocity_x = -8.0f; velocity_y = 17.5f; acceleration_y = 0.75f; landing_slide = 0; effect(63, position_x, position_y, facing, 1); }
        return;
    case 223:
        landing(); landing_slide = 1; advance();
        if (sequence_index == 1) {
            if (sequence_time % 5 == 0) dash_dust(false);
            ++work_short_0;
            if ((input_horizontal * facing <= 0 && work_short_0 > 15) || work_short_0 > 45) {
                set_action_and_finalize(204); return;
            }
        }
        if (entry(1)) { velocity_x = 4.5f; dash_effects(false, 80.0, true); }
        return;
    case 224:
        if ((!sequence_index && frame_index <= 1) || sequence_index == 3) landing();
        if (sequence_index == 2) {
            velocity_x = static_cast<float>(velocity_x + 2.0);
            if (velocity_x > 0.0f) velocity_x = 0.0f;
        }
        if (!udonge_on_surface(this) && sequence_time % 5 == 0) dash_dust(true);
        if (sequence_index < 3) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                velocity_y = 0.0f; position_y = udonge_surface(this); select_sequence(3); return;
            }
        }
        if (advance()) { set_action_and_finalize(0); velocity_x = 0.0f; return; }
        if (!sequence_index && frame_index == 2 && !frame_timer) {
            velocity_x = -12.0f; velocity_y = 4.0f; acceleration_y = 0.5f; dash_effects(true, 80.0, false);
        }
        return;
    case 225:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; }
        if (sequence_index < 3 && sequence_time % 5 == 0) dash_dust(true);
        advance();
        if (entry(1)) { velocity_x = -9.0f; velocity_y = 4.0f; acceleration_y = 0.5f; dash_effects(true, 120.0, false); }
        if (entry(2)) flip();
        return;
    case 226:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; }
        if ((sequence_index == 1 || sequence_index == 2) && sequence_time % 5 == 0) dash_dust(false);
        advance();
        if (!sequence_index && !frame_timer && frame_index == 3) {
            work_short_0 = 0; velocity_x = 9.0f; velocity_y = 4.0f; acceleration_y = 0.5f; dash_effects(false, 110.0, true);
        }
        if (entry(2)) flip();
        return;
    case 300:
        landing(); if (directional(0)) return;
        if (landing_slide) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) { velocity_x = 0.0f; landing_slide = 0; } }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer && frame_index == 4) { event(27); landing_slide = 0; }
        return;
    case 301:
        landing(); if (directional(0)) return;
        if (landing_slide || frame_index >= 4) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) { velocity_x = 0.0f; landing_slide = 0; } }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer && frame_index == 4) { float p[3] = {0.0f, 0.0f, 1.0f}; spawn_offset(849, 0, 0.0, p, 3); }
        if (!frame_timer && frame_index == 5) dispatch_character_wave_handle(0);
        if (!frame_timer && frame_index == 4) { velocity_x = 7.5f; landing_slide = 0; }
        return;
    case 302:
        landing(); if (directional(1)) return;
        if (!input_a) work_flag_0 = 0;
        if (entry(1)) velocity_x = 17.5f;
        if (!sequence_index) { if (velocity_x > 0.0f) velocity_x = static_cast<float>(velocity_x - 0.75); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) {
            if (work_flag_0 == 1) { select_sequence(3); effect(62, static_cast<float>(position_x - 86 * facing), static_cast<float>(position_y + 108.0), facing, 1); remaining_hits = 1; return; }
            event(29); float p[3] = {0.0f, 0.0f, 4.0f}; spawn_offset(848, 0, 0.0, p, 3); word_7a6 = 0; color_alpha = 0; velocity_x = -250.0f;
        }
        if (entry(3)) set_action_and_finalize(0);
        if (entry(4)) { velocity_x = 17.5f; event(29); }
        if (sequence_index == 1) {
            velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.05f));
            if (word_7a6 <= 250) word_7a6 = static_cast<short>(word_7a6 + 5); else word_7a6 = 255;
            if (sequence_time >= 18 || collision_result) { word_7a6 = 255; next_sequence_block(); return; }
        }
        if (sequence_index == 2) { velocity_x = static_cast<float>(velocity_x - 1.0); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (sequence_index == 4) { velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.1f)); if (sequence_time >= 24 || collision_result) { next_sequence_block(); return; } }
        if (sequence_index == 5) { velocity_x = static_cast<float>(velocity_x - 1.0); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        return;
    case 303:
        landing(); if (directional(0)) return;
        if (entry(0)) { if (!landing_slide) zero_motion(); remaining_hits = 1; collision_result = 0; }
        if (landing_slide > 0) { velocity_x = static_cast<float>(velocity_x - static_cast<double>(0.6f)); if (velocity_x < 0.0f) { velocity_x = 0.0f; landing_slide = 0; } }
        if (advance()) set_action_and_finalize(2);
        if (!frame_timer && frame_index == 2) event(27);
        return;
    case 304:
        landing(); if (directional(1)) return;
        if (entry(0)) { landing_slide = 0; remaining_hits = 1; collision_result = 0; zero_motion(); work_flag_0 = 1; }
        if (entry(3)) { velocity_x = work_float_0; remaining_hits = 1; }
        if (!input_a) work_flag_0 = 0;
        if ((!sequence_index || sequence_index == 2 || sequence_index == 4) && velocity_x > 0.0f) {
            velocity_x = static_cast<float>(velocity_x - 1.0); if (velocity_x < 0.0f) velocity_x = 0.0f;
        }
        if (advance()) set_action_and_finalize(0);
        if (entry(3)) { set_action_and_finalize(0); return; }
        if (!sequence_index && !frame_timer && frame_index == 3) { velocity_x = 12.5f; event(28); }
        if (sequence_index == 1 && sequence_time > 16) {
            if (!work_flag_0) { next_sequence_block(); return; }
            float p[3] = {0.0f, velocity_x, 10.0f}; spawn_offset(848, 0, 0.0, p, 3);
            word_7a6 = 0; color_alpha = 0; remaining_hits = 0; collision_result = 0; work_float_0 = velocity_x; velocity_x = -280.0f; select_sequence(3);
            effect(62, static_cast<float>(position_x - 15 * facing), static_cast<float>(position_y + 60.0), facing, 1);
            return;
        }
        if (sequence_index == 3 && sequence_time > 32) { next_sequence_block(); return; }
        return;
    case 305:
        landing(); if (directional(1)) return;
        if (frame_index > 5) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer && frame_index == 3) { float p[3] = {0.0f, 0.0f, 5.0f}; spawn_offset(849, 0, 0.0, p, 3); }
        if (!frame_timer && frame_index == 5) dispatch_character_wave_handle(1);
        return;
    case 306:
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (advance()) set_action_and_finalize(11);
        if (!frame_timer && frame_index == 4) event(28);
        return;
    case 307:
        if (!input_a) work_flag_0 = 0;
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (advance()) set_action_and_finalize(9);
        if (entry(1)) set_action_and_finalize(9);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 5) { float p[3] = {0.0f, 0.0f, 3.0f}; spawn_offset(849, 0, 0.0, p, 3); }
            if (!frame_timer && frame_index == 6) { dispatch_character_wave_handle(1); velocity_x = -7.0f; velocity_y = 6.0f; acceleration_y = 0.5f; }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { dispatch_character_wave_handle(1); velocity_x = -7.0f; velocity_y = 6.0f; acceleration_y = 0.5f; }
        return;
    case 308:
        ++work_short_0; if (work_short_0 <= 10) word_7a6 = 0;
        if (!sequence_index) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) { select_sequence(1); position_y = udonge_surface(this); zero_motion(); return; }
        }
        if (!input_a) work_flag_0 = 0;
        if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(9); return; }
        if (!sequence_index && !frame_timer && frame_index == 9) event(28);
        return;
    case 309:
        if (!input_a) work_flag_0 = 0;
        if (sequence_index != 1) velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; }
        if (advance()) set_action_and_finalize(9);
        if (entry(2)) velocity_y = static_cast<float>(velocity_y * 0.25);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            dispatch_character_wave_handle(1); velocity_x = 4.0f; velocity_y = 15.0f; acceleration_y = 0.5f;
            float p[3] = {0.0f, 0.0f, 7.0f}; spawn_offset(849, 0, 0.0, p, 3);
        }
        return;
    case 310:
        if (entry(0)) { velocity_x = 0.0f; velocity_y = 0.0f; acceleration_y = 0.5f; work_short_0 = 0; remaining_hits = 99; collision_result = 0; }
        if (collision_result) { ++work_short_0; if (work_short_0 > 5) { collision_result = 0; work_short_0 = 0; } }
        if (sequence_index == 1) {
            if (!sequence_time) velocity_x = 15.0f;
            if (sequence_time % 8 == 0) event(27);
            if (collision_result) { ++work_short_0; if (work_short_0 > 5) { collision_result = 0; work_short_0 = 0; } }
            if (sequence_time > 30) { next_sequence_block(); velocity_y = 6.0f; velocity_x = static_cast<float>(velocity_x * 0.5); }
        }
        if (sequence_index == 2) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) { velocity_y = 0.0f; acceleration_y = 0.0f; position_y = udonge_surface(this); set_action_and_finalize(9); return; }
        }
        if (advance()) set_action_and_finalize(9);
        return;
    case 320:
        landing(); if (directional(0)) return;
        if (!frame_timer && !frame_index) { landing_slide = 0; remaining_hits = 1; collision_result = 0; }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer && frame_index == 2) { event(27); landing_slide = 0; }
        return;
    case 321:
        landing(); if (directional(0)) return;
        if (!frame_timer && !frame_index) { if (!landing_slide) zero_motion(); remaining_hits = 1; collision_result = 0; }
        if (frame_index > 4) { velocity_x = static_cast<float>(velocity_x - 0.75); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer && frame_index == 3) { float p[3] = {0.0f, 0.0f, 1.0f}; spawn_offset(849, 0, 0.0, p, 3); }
        if (!frame_timer && frame_index == 4) { dispatch_character_wave_handle(0); velocity_x = 10.0f; landing_slide = 0; }
        if (!frame_timer && frame_index == 6) velocity_x = 0.0f;
        return;
    case 322:
        landing(); if (directional(1)) return;
        if (!frame_timer && !frame_index) { if (!landing_slide) zero_motion(); remaining_hits = 1; collision_result = 0; }
        if (frame_index >= 5) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer && frame_index == 3) { velocity_x = 15.0f; float p[3] = {0.0f, 0.0f, 5.0f}; spawn_offset(849, 0, 0.0, p, 3); }
        if (!frame_timer && frame_index == 5) { dispatch_character_wave_handle(1); velocity_x = 5.0f; landing_slide = 0; }
        return;
    case 400:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0) { next_sequence_block(); effect(62, static_cast<float>(80 * facing + position_x), static_cast<float>(position_y + 108.0), facing, 1); return; }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) { counter(200, 45); collision_result = 1; }
                aim_to_peer(); if (work_float_2 < -20.0f) work_float_2 = -20.0f; if (work_float_2 > 20.0f) work_float_2 = 20.0f;
                fan800(76, 106.0, true);
            }
        }
        if (sequence_index == 1 && !frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 || frame_index == 13)) {
            if (frame_index == 1) { counter(200, 45); collision_result = 1; }
            aim_to_peer(); if (work_float_2 < -20.0f) work_float_2 = -20.0f; if (work_float_2 > 20.0f) work_float_2 = 20.0f;
            fan800(76, 106.0, true);
        }
        return;
    case 401:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0) { next_sequence_block(); effect(62, static_cast<float>(72 * facing + position_x), static_cast<float>(position_y + 136.0), facing, 1); return; }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) { counter(200, 45); collision_result = 1; }
                aim_to_peer(); if (work_float_2 < -60.0) work_float_2 = -60.0f; if (work_float_2 > -20.0f) work_float_2 = -20.0f;
                fan800(73, 138.0, true);
            }
        }
        if (sequence_index == 1 && !frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 || frame_index == 13)) {
            if (frame_index == 1) { counter(200, 45); collision_result = 1; }
            aim_to_peer(); if (work_float_2 < -60.0) work_float_2 = -60.0f; if (work_float_2 > -20.0f) work_float_2 = -20.0f;
            fan800(73, 138.0, true);
        }
        return;
    case 402:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) set_action_and_finalize(2);
        if (entry(1)) { set_action_and_finalize(2); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0) { next_sequence_block(); effect(62, static_cast<float>(70 * facing + position_x), static_cast<float>(position_y + 64.0), facing, 1); return; }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) { counter(200, 45); collision_result = 1; }
                fan800(70, 64.0, false);
            }
        }
        if (sequence_index == 1 && !frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 || frame_index == 13)) {
            if (frame_index == 1) { counter(200, 45); collision_result = 1; }
            fan800(70, 64.0, false);
        }
        return;
    case 404:
        if (sequence_index == 2) landing(); if (!input_b) work_flag_0 = 0;
        if (sequence_index < 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { select_sequence(2); byte_47f = 0; position_y = udonge_surface(this); zero_motion(); return; } }
        if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(9); return; }
        if (entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0) { next_sequence_block(); effect(62, static_cast<float>(66 * facing + position_x), static_cast<float>(position_y + 129.0), facing, 1); return; }
            if (!frame_timer && (frame_index == 3 || frame_index == 6 || frame_index == 9)) {
                if (frame_index == 3) { counter(200, 45); collision_result = 1; }
                aim_to_peer(); if (work_float_2 < -20.0f) work_float_2 = -20.0f; if (work_float_2 > 20.0f) work_float_2 = 20.0f; fan800(67, 130.0, true);
            }
            if (!frame_timer && frame_index == 12) acceleration_y = 0.6f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 || frame_index == 13)) {
                if (frame_index == 1) { counter(200, 45); collision_result = 1; }
                aim_to_peer(); if (work_float_2 < -20.0f) work_float_2 = -20.0f; if (work_float_2 > 20.0f) work_float_2 = 20.0f; fan800(67, 130.0, true);
            }
            if (!frame_timer && frame_index == 15) acceleration_y = 0.6f;
        }
        return;
    case 406:
        if (sequence_index == 2) landing(); if (!input_b) work_flag_0 = 0;
        if (sequence_index < 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { select_sequence(2); byte_47f = 0; position_y = udonge_surface(this); zero_motion(); return; } }
        if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(9); return; }
        if (entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 4 && work_flag_0) { next_sequence_block(); effect(62, static_cast<float>(56 * facing + position_x), static_cast<float>(position_y + 100.0), facing, 1); return; }
            if (!frame_timer && (frame_index == 4 || frame_index == 7 || frame_index == 10)) {
                if (frame_index == 4) { counter(200, 45); collision_result = 1; }
                aim_to_peer(); if (work_float_2 < 20.0f) work_float_2 = 20.0f; if (work_float_2 > 60.0) work_float_2 = 60.0f; fan800(56, 100.0, true);
            }
            if (!frame_timer && frame_index == 12) acceleration_y = 0.6f;
        }
        if (sequence_index == 1) {
            if (!frame_timer && (frame_index == 1 || frame_index == 4 || frame_index == 7 || frame_index == 10 || frame_index == 13)) {
                if (frame_index == 1) { counter(200, 45); collision_result = 1; }
                aim_to_peer(); if (work_float_2 < 20.0f) work_float_2 = 20.0f; if (work_float_2 > 60.0) work_float_2 = 60.0f; fan800(56, 100.0, true);
            }
            if (!frame_timer && frame_index == 15) acceleration_y = 0.6f;
        }
        return;
    case 408:
        landing();
        if (entry(0)) { landing_slide = 0; remaining_hits = 1; velocity_x = 12.0f; collision_result = 0; zero_motion(); work_flag_0 = 1; }
        if (!input_a) work_flag_0 = 0;
        if (sequence_index == 2 && velocity_x > 0.0f) { velocity_x = static_cast<float>(velocity_x - 1.0); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 1) { velocity_x = 12.0f; float p[3] = {0.0f, 0.0f, 3.0f}; spawn_offset(848, 0, 0.0, p, 3); color_alpha = 0; word_7a6 = 0; }
        if (sequence_index == 1) { if (!sequence_time) event(29); if (sequence_time > 12) { next_sequence_block(); return; } }
        return;
    case 409:
        if (entry(0)) { acceleration_y = 0.35f; landing_slide = 0; work_short_0 = 0; remaining_hits = 1; collision_result = 0; }
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); zero_motion(); position_y = udonge_surface(this); return; }
        if (advance()) set_action_and_finalize(9);
        return;
    case 410:
        if (entry(0)) { collision_result = 1; zero_motion(); work_short_0 = 0; work_short_1 = 0; work_short_3 = 0; work_flag_0 = 1; }
        if (!input_c) work_flag_0 = 0;
        if (advance() || entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0 == 1) { effect(62, static_cast<float>(position_x - 46 * facing), static_cast<float>(position_y + 128.0), facing, 1); next_sequence_block(); return; }
            if (!frame_timer && frame_index == 4) { counter(200, 60); aim_short(-10, 10); fan801(72, 95.0, false); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { counter(200, 60); aim_short(-10, 10); fan801(72, 95.0, true); }
        return;
    case 411:
        if (entry(0)) { collision_result = 1; zero_motion(); work_short_0 = 0; work_short_1 = 0; work_short_3 = 0; work_flag_0 = 1; }
        if (!input_c) work_flag_0 = 0;
        if (advance() || entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0 == 1) { effect(62, static_cast<float>(position_x - 46 * facing), static_cast<float>(position_y + 128.0), facing, 1); next_sequence_block(); return; }
            if (!frame_timer && frame_index == 4) { counter(200, 60); aim_short(-50, -20); fan801(66, 128.0, false); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { counter(200, 60); aim_short(-50, -20); fan801(66, 128.0, true); }
        return;
    case 412:
        if (!sequence_index && frame_index == 3 && !frame_timer) { dispatch_character_wave_handle(7); collision_result = 1; spawn(802, position_x, position_y, facing, 1, 0, 0); counter(200, 60); charge_card_gauge(50); }
        if (advance()) set_action_and_finalize(2);
        return;
    case 414:
        if (!input_c) work_flag_0 = 0;
        if (sequence_index < 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { select_sequence(2); zero_motion(); position_y = udonge_surface(this); return; } }
        if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(9); return; }
        if (entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0 == 1) { effect(62, static_cast<float>(position_x - 47 * facing), static_cast<float>(position_y + 142.0), facing, 1); next_sequence_block(); return; }
            if (!frame_timer && frame_index == 4) { counter(200, 60); aim_short(-10, 10); fan801(62, 127.0, false, true); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { counter(200, 60); aim_short(-10, 10); fan801(62, 127.0, true, true); }
        return;
    case 415:
        if (!input_c) work_flag_0 = 0;
        if (sequence_index < 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { select_sequence(2); zero_motion(); position_y = udonge_surface(this); return; } }
        if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(9); return; }
        if (entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0 == 1) { effect(62, static_cast<float>(position_x - 47 * facing), static_cast<float>(position_y + 142.0), facing, 1); next_sequence_block(); return; }
            if (!frame_timer && frame_index == 4) { counter(200, 60); aim_short(-10, 10); fan801(62, 127.0, false, true); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { counter(200, 60); aim_short(-10, 10); fan801(62, 127.0, true, true); }
        return;
    case 416:
        if (!input_c) work_flag_0 = 0;
        if (sequence_index < 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { select_sequence(2); zero_motion(); position_y = udonge_surface(this); return; } }
        if (advance()) { set_action_and_finalize(0); return; }
        if (entry(1)) { set_action_and_finalize(9); return; }
        if (entry(2)) { set_action_and_finalize(9); return; }
        if (!sequence_index) {
            if (!frame_timer && frame_index == 3 && work_flag_0 == 1) { next_sequence_block(); effect(62, static_cast<float>(position_x - 47 * facing), static_cast<float>(position_y + 142.0), facing, 1); return; }
            if (!frame_timer && frame_index == 4) { counter(200, 60); aim_short(20, 50); fan801(64, 105.0, false, true); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { counter(200, 60); aim_short(-10, 10); fan801(64, 105.0, true, true); }
        return;
    case 418:
        if ((sequence_index > 0 && sequence_index < 5) || (!sequence_index && frame_index > 0)) {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) { position_y = udonge_surface(this); zero_motion(); select_sequence(5); return; }
            if (collision_result && sequence_index == 1) { zero_motion(); select_sequence(4); return; }
        }
        if (!sequence_index && !frame_index) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (sequence_index == 1 && sequence_time >= 24) { next_sequence_block(); return; }
        if (sequence_index == 4) { velocity_x = static_cast<float>(velocity_x + static_cast<double>(0.2f)); if (velocity_x > 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (entry(5)) { select_sequence(3); return; }
        if (!sequence_index) {
            if (!frame_timer) {
                if (frame_index == 1) { velocity_x = 12.0f; velocity_y = 6.0f; acceleration_y = 0.35f; float p[3] = {0.0f, velocity_x, 9.0f}; spawn_offset(848, 0, 0.0, p, 3); }
                if (!frame_timer && frame_index == 8) event(29);
            }
            if (frame_index >= 1 && frame_index <= 3) word_7a6 = 0;
        }
        if (sequence_index == 4 && !frame_timer && frame_index == 3) { acceleration_y = 0.5f; velocity_x = -10.0f; velocity_y = 7.0f; }
        return;
    case 500:
        landing(); if (!input_b) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            collision_result = 1; counter(200, 120); charge_card_gauge(50); aim_to_peer(); if (work_float_2 < -10.0f) work_float_2 = -10.0f; if (work_float_2 > 10.0f) work_float_2 = 10.0f;
            float p[3] = {work_float_2, 1.0f, 0.0f}; spawn_offset(810, 72, 95.0, p, 3);
            p[2] = 5.0f; spawn_offset(810, 72, 95.0, p, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { collision_result = 1; dispatch_character_wave_handle(5); }
        return;
    case 501:
        landing(); if (!input_c) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            collision_result = 1; counter(200, 120); charge_card_gauge(50); aim_to_peer(); if (work_float_2 < -50.0) work_float_2 = -50.0f; if (work_float_2 > -30.0) work_float_2 = -30.0f;
            float p[3] = {work_float_2, 1.0f, 0.0f}; spawn_offset(810, 68, 127.0, p, 3);
            p[2] = 5.0f; spawn_offset(810, 68, 127.0, p, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { collision_result = 1; dispatch_character_wave_handle(5); }
        return;
    case 505:
        landing(); if (!input_b) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            collision_result = 1; counter(200, 120); charge_card_gauge(50); aim_to_peer(); if (work_float_2 < -10.0f) work_float_2 = -10.0f; if (work_float_2 > 10.0f) work_float_2 = 10.0f;
            float p[3] = {work_float_2, 20.0f, 0.0f}; spawn_offset(811, 72, 95.0, p, 3);
            p[2] = 4.0f; spawn_offset(811, 72, 95.0, p, 3);
            dispatch_character_wave_handle(15);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { collision_result = 1; dispatch_character_wave_handle(5); }
        return;
    case 506:
        landing(); if (!input_c) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            collision_result = 1; counter(200, 120); charge_card_gauge(50); aim_to_peer(); if (work_float_2 < -50.0) work_float_2 = -50.0f; if (work_float_2 > -30.0) work_float_2 = -30.0f;
            float p[3] = {work_float_2, 20.0f, 0.0f}; spawn_offset(811, 68, 127.0, p, 3);
            p[2] = 4.0f;
            dispatch_character_wave_handle(15);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { collision_result = 1; dispatch_character_wave_handle(5); }
        return;
    case 510:
        landing(); if (!input_b) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            collision_result = 1; counter(200, 120); charge_card_gauge(50);
            float p[3] = {-40.0f, 30.0f, 0.0f}; spawn_offset(812, 68, 127.0, p, 3);
            p[2] = 5.0f; spawn_offset(812, 68, 127.0, p, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { collision_result = 1; dispatch_character_wave_handle(5); }
        return;
    case 511:
        landing(); if (!input_c) work_flag_0 = 0;
        if (advance()) set_action_and_finalize(0); if (entry(1)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) {
            collision_result = 1; counter(200, 120); charge_card_gauge(50);
            float p[3] = {-30.0f, 50.0f, 0.0f}; spawn_offset(812, 68, 127.0, p, 3);
            p[2] = 5.0f; spawn_offset(812, 68, 127.0, p, 3);
            dispatch_character_wave_handle(5);
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { collision_result = 1; dispatch_character_wave_handle(5); }
        return;
    case 520:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(4)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 8) { dispatch_character_wave_handle(7); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(815, 60, 108.0, p, 3); }
        if (sequence_index == 2 && sequence_time >= 20) next_sequence_block();
        if (sequence_index == 4 && !frame_timer && frame_index == 6) { dispatch_character_wave_handle(7); collision_result = 1; }
        if (sequence_index == 6 && sequence_time >= 20) next_sequence_block();
        return;
    case 521:
        landing(); if (!input_c) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(4)) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 4) { dispatch_character_wave_handle(7); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {-25.0f, -0.5f, 0.0f}; spawn_offset(815, 20, 145.0, p, 3); }
        if (sequence_index == 2 && sequence_time >= 30) next_sequence_block();
        if (entry(5)) { dispatch_character_wave_handle(7); collision_result = 1; }
        if (sequence_index == 6 && sequence_time >= 20) next_sequence_block();
        return;
    case 525:
        landing(); if (!input_b) work_flag_0 = 0; expand_cone();
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) { float p[3] = {0.0f, 1.0f, 4.0f}; spawn_offset(816, 50, 110.0, p, 3); p[1] = -1.0f; p[2] = 4.0f; spawn_offset(816, 50, 110.0, p, 3); }
            if (!work_flag_0 || sequence_time >= 180) { next_sequence_block(); work_short_0 = 0; return; }
        }
        if (work_short_0 == 1) { if (work_short_1 % 60 == 0) dispatch_character_wave_handle(13); ++work_short_1; }
        if (entry(2)) {
            float p[3] = {static_cast<float>(udonge_random(360)), 0.0f, 3.0f}; spawn_at_peer(816, p); dispatch_character_wave_handle(14);
            if (peer_in_cone()) { p[2] = 1.0f; spawn_at_peer(816, p); }
        }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            work_short_0 = 1; counter(200, 120); charge_card_gauge(50); collision_result = 1;
            float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(816, 50, 110.0, p, 3); p[1] = 1.0f; p[2] = 0.0f; spawn_offset(816, 50, 110.0, p, 3);
            field_7b0 = 0.0f; work_float_0 = 1.2f;
        }
        return;
    case 526:
        landing(); if (!input_c) work_flag_0 = 0; expand_cone();
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) { float p[3] = {0.0f, 1.0f, 4.0f}; spawn_offset(816, 50, 110.0, p, 3); p[1] = -1.0f; p[2] = 4.0f; spawn_offset(816, 50, 110.0, p, 3); }
            if (!work_flag_0 || sequence_time >= 180) { next_sequence_block(); work_short_0 = 0; return; }
        }
        if (work_short_0 == 1) { if (work_short_1 % 60 == 0) dispatch_character_wave_handle(13); ++work_short_1; }
        if (entry(2)) {
            float p[3] = {static_cast<float>(udonge_random(360)), 0.0f, 3.0f}; spawn_at_peer(816, p); dispatch_character_wave_handle(14);
            if (peer_in_cone()) { p[2] = 1.0f; spawn_at_peer(816, p); }
        }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            work_short_0 = 1; counter(200, 120); charge_card_gauge(50); collision_result = 1;
            float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(816, 50, 110.0, p, 3); p[1] = 1.0f; p[2] = 0.0f; spawn_offset(816, 50, 110.0, p, 3);
            field_7b0 = 0.0f; work_float_0 = 1.2f;
        }
        return;
    case 527:
        if (!input_b) work_flag_0 = 0; expand_cone();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(529); return; }
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) { float p[3] = {0.0f, 1.0f, 4.0f}; spawn_offset(816, 50, 140.0, p, 3); p[1] = -1.0f; p[2] = 4.0f; spawn_offset(816, 50, 140.0, p, 3); }
            if (!work_flag_0 || sequence_time >= 180) { next_sequence_block(); work_short_0 = 0; return; }
        }
        if (work_short_0 == 1) { if (work_short_1 % 60 == 0) dispatch_character_wave_handle(13); ++work_short_1; }
        if (entry(2)) {
            float p[3] = {static_cast<float>(udonge_random(360)), 0.0f, 3.0f}; spawn_at_peer(816, p); dispatch_character_wave_handle(14);
            if (peer_in_cone()) { p[2] = 1.0f; spawn_at_peer(816, p); }
        }
        if (advance()) set_action_and_finalize(9);
        if (entry(3)) acceleration_y = 0.5f;
        if (!sequence_index && !frame_timer && frame_index == 6) {
            work_short_0 = 1; counter(200, 120); charge_card_gauge(50); collision_result = 1;
            float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(816, 50, 140.0, p, 3); p[1] = 1.0f; p[2] = 0.0f; spawn_offset(816, 50, 140.0, p, 3);
            field_7b0 = 0.0f; work_float_0 = 1.2f;
        }
        return;
    case 528:
        if (!input_c) work_flag_0 = 0; expand_cone();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(529); return; }
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) { float p[3] = {0.0f, 1.0f, 4.0f}; spawn_offset(816, 50, 140.0, p, 3); p[1] = -1.0f; p[2] = 4.0f; spawn_offset(816, 50, 140.0, p, 3); }
            if (!work_flag_0 || sequence_time >= 180) { next_sequence_block(); work_short_0 = 0; return; }
        }
        if (work_short_0 == 1) { if (work_short_1 % 60 == 0) dispatch_character_wave_handle(13); ++work_short_1; }
        if (entry(2)) {
            float p[3] = {static_cast<float>(udonge_random(360)), 0.0f, 3.0f}; spawn_at_peer(816, p); dispatch_character_wave_handle(14);
            if (peer_in_cone()) { p[2] = 1.0f; spawn_at_peer(816, p); }
        }
        if (advance()) set_action_and_finalize(9);
        if (entry(3)) acceleration_y = 0.5f;
        if (!sequence_index && !frame_timer && frame_index == 6) {
            work_short_0 = 1; counter(200, 120); charge_card_gauge(50); collision_result = 1;
            float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(816, 50, 140.0, p, 3); p[1] = 1.0f; p[2] = 0.0f; spawn_offset(816, 50, 140.0, p, 3);
            field_7b0 = 0.0f; work_float_0 = 1.2f;
        }
        return;
    case 529:
        landing(); if (advance()) set_action_and_finalize(0);
        return;
    case 530:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4 && work_flag_0 == 1) { next_sequence_block(); effect(62, static_cast<float>(position_x - 45 * facing), static_cast<float>(position_y + 132.0), facing, 1); }
            if (!frame_timer && frame_index == 6) { float p[3] = {0.0f, 10.0f, 0.0f}; spawn_offset(817, 60, 100.0, p, 3); collision_result = 1; counter(200, 120); charge_card_gauge(50); dispatch_character_wave_handle(12); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 3) { float p[3] = {0.0f, 10.0f, 1.0f}; spawn_offset(817, 60, 100.0, p, 3); collision_result = 1; counter(200, 120); charge_card_gauge(50); dispatch_character_wave_handle(12); }
        return;
    case 531:
        landing(); if (!input_c) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(1)) { set_action_and_finalize(0); return; }
        if (!sequence_index && !frame_timer) {
            if (frame_index == 3 && work_flag_0 == 1) { next_sequence_block(); effect(62, static_cast<float>(32 * facing + position_x), static_cast<float>(position_y + 57.0), facing, 1); }
            if (!frame_timer && frame_index == 5) { float p[3] = {-30.0f, 10.0f, 0.0f}; spawn_offset(817, 25, 145.0, p, 3); collision_result = 1; counter(200, 120); charge_card_gauge(50); dispatch_character_wave_handle(12); }
        }
        if (sequence_index == 1 && !frame_timer && frame_index == 2) { float p[3] = {-30.0f, 10.0f, 1.0f}; spawn_offset(817, 25, 145.0, p, 3); collision_result = 1; counter(200, 120); charge_card_gauge(50); dispatch_character_wave_handle(12); }
        return;
    case 540:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(4)) set_action_and_finalize(0);
        if (entry(1)) { dispatch_character_wave_handle(8); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {2.5f, static_cast<float>(skill_level_2 * 45.0 + 120.0), 0.0f}; spawn_offset(820, -8, 120.0, p, 3); }
        if (sequence_index == 2 && sequence_time >= 12) next_sequence_block();
        if (entry(5)) { dispatch_character_wave_handle(8); collision_result = 1; }
        if (sequence_index == 6 && sequence_time >= 20) next_sequence_block();
        return;
    case 541:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(4)) set_action_and_finalize(0);
        if (entry(1)) { dispatch_character_wave_handle(8); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {1.5f, static_cast<float>(skill_level_2 * 20.0 + 60.0), 0.0f}; spawn(820, opponent->position_x, static_cast<float>(opponent->position_y + 120.0), facing, 1, p, 3); }
        if (sequence_index == 2 && sequence_time >= 12) next_sequence_block();
        if (entry(5)) { dispatch_character_wave_handle(8); collision_result = 1; }
        if (sequence_index == 6 && sequence_time >= 20) next_sequence_block();
        return;
    case 545:
        landing(); if (!input_b) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(4)) set_action_and_finalize(0);
        if (entry(1)) { dispatch_character_wave_handle(17); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {static_cast<float>(skill_level_6 * static_cast<double>(0.3f) + static_cast<double>(2.2f)), 180.0f, 0.0f}; spawn_offset(821, -8, 120.0, p, 3); }
        if (sequence_index == 2 && sequence_time >= 12) next_sequence_block();
        if (entry(5)) { dispatch_character_wave_handle(8); collision_result = 1; }
        if (sequence_index == 6 && sequence_time >= 20) next_sequence_block();
        return;
    case 546:
        landing(); if (!input_c) work_flag_0 = 0; if (advance()) set_action_and_finalize(0); if (entry(4)) set_action_and_finalize(0);
        if (entry(1)) { dispatch_character_wave_handle(8); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {static_cast<float>(skill_level_6 * 0.25 + 1.5), 90.0f, 0.0f}; spawn(821, opponent->position_x, static_cast<float>(opponent->position_y + 120.0), facing, 1, p, 3); }
        if (sequence_index == 2 && sequence_time >= 12) next_sequence_block();
        if (entry(5)) { dispatch_character_wave_handle(8); collision_result = 1; }
        if (sequence_index == 6 && sequence_time >= 20) next_sequence_block();
        return;
    case 550:
        landing(); if (!input_b) work_flag_0 = 0; if (work_short_3 && !sequence_index) graze_time = 2;
        if (advance()) set_action_and_finalize(0);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1) return;
            dispatch_character_wave_handle(18); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(822, 0, 120.0, p, 3);
        }
        if (sequence_index == 1 && sequence_time >= 25) next_sequence_block();
        return;
    case 551:
        landing(); if (!input_b) work_flag_0 = 0; if (work_short_3 && !sequence_index) graze_time = 2;
        if (advance()) set_action_and_finalize(0);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1) return;
            dispatch_character_wave_handle(18); collision_result = 1; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(822, 0, 120.0, p, 3);
        }
        if (sequence_index == 1 && sequence_time >= 25) next_sequence_block();
        return;
    case 560:
        if (!input_b) work_flag_0 = 0; if (!sequence_index) landing();
        velocity_y -= acceleration_y;
        if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; }
        if (sequence_index == 1 || sequence_index == 2) { if (color_alpha <= 245) color_alpha += 10; else color_alpha = 255; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) { color_alpha = 0; dispatch_character_wave_handle(9); collision_result = 1; velocity_x = -4.0f; velocity_y = 12.5f; acceleration_y = 0.45f; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(825, 0, 0.0, p, 3); }
        return;
    case 561:
        landing(); if (!input_b) work_flag_0 = 0;
        if (sequence_index == 1 || sequence_index == 2) { if (color_alpha <= 245) color_alpha += 10; else color_alpha = 255; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) { dispatch_character_wave_handle(9); collision_result = 1; color_alpha = 0; counter(200, 120); charge_card_gauge(50); float p[3] = {0.0f, 0.0f, 2.0f}; spawn_offset(825, 0, 0.0, p, 3); }
        return;
    case 565:
        if (!input_b) work_flag_0 = 0;
        if (sequence_index == 2) landing();
        if (sequence_index == 1) {
            if (!work_short_0) { work_float_0 = work_float_1 + work_float_0; if (work_float_0 >= 200.0) { work_float_0 = 200.0f; work_short_0 = 1; } }
            if (work_short_0 >= 1 && work_short_0 < 20) { work_float_0 += work_float_1; work_float_1 = static_cast<float>(work_float_1 - 8.0); if (work_float_1 < 1.0) { work_float_1 = 1.0f; ++work_short_0; } }
            if (work_short_0 >= 20) { work_float_0 = static_cast<float>(work_float_0 - 40.0); if (work_float_0 < 0.0f) { work_float_0 = 0.0f; next_sequence_block(); return; } }
        }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) begin_beams826(false);
        return;
    case 566:
        if (!input_b) work_flag_0 = 0;
        if (sequence_index == 2) landing();
        if (sequence_index == 1) {
            if (!work_short_0) { work_float_0 = work_float_1 + work_float_0; if (work_float_0 >= 200.0) { work_float_0 = 200.0f; work_short_0 = 1; } }
            if (work_short_0 >= 1 && work_short_0 < 20) { work_float_0 += work_float_1; work_float_1 = static_cast<float>(work_float_1 - 8.0); if (work_float_1 < 1.0) { work_float_1 = 1.0f; ++work_short_0; } }
            if (work_short_0 >= 20) { work_float_0 = static_cast<float>(work_float_0 - 40.0); if (work_float_0 < 0.0f) { work_float_0 = 0.0f; next_sequence_block(); return; } }
        }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) begin_beams826(true);
        return;
    case 567:
        if (!input_b) work_flag_0 = 0;
        if (sequence_index == 4) landing();
        velocity_y -= acceleration_y;
        if (sequence_index < 4 && static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); select_sequence(4); return; }
        if (sequence_index == 1) {
            if (!work_short_0) { work_float_0 = work_float_1 + work_float_0; if (work_float_0 >= 200.0) { work_float_0 = 200.0f; work_short_0 = 1; } }
            if (work_short_0 >= 1 && work_short_0 < 20) { work_float_0 += work_float_1; work_float_1 = static_cast<float>(work_float_1 - 8.0); if (work_float_1 < 1.0) { work_float_1 = 1.0f; ++work_short_0; } }
            if (work_short_0 >= 20) { work_float_0 = static_cast<float>(work_float_0 - 40.0); if (work_float_0 < 0.0f) { work_float_0 = 0.0f; next_sequence_block(); return; } }
        }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) begin_beams826(false);
        if (entry(4)) { set_action_and_finalize(9); return; }
        if (sequence_index == 2 && !frame_timer && frame_index == 6) acceleration_y = 0.5f;
        return;
    case 568:
        if (!input_b) work_flag_0 = 0;
        if (sequence_index == 4) landing();
        velocity_y -= acceleration_y;
        if (sequence_index < 4 && static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); select_sequence(4); return; }
        if (sequence_index == 1) {
            if (!work_short_0) { work_float_0 = work_float_1 + work_float_0; if (work_float_0 >= 200.0) { work_float_0 = 200.0f; work_short_0 = 1; } }
            if (work_short_0 >= 1 && work_short_0 < 20) { work_float_0 += work_float_1; work_float_1 = static_cast<float>(work_float_1 - 8.0); if (work_float_1 < 1.0) { work_float_1 = 1.0f; ++work_short_0; } }
            if (work_short_0 >= 20) { work_float_0 = static_cast<float>(work_float_0 - 40.0); if (work_float_0 < 0.0f) { work_float_0 = 0.0f; next_sequence_block(); return; } }
        }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) begin_beams826(true);
        if (entry(4)) { set_action_and_finalize(9); return; }
        if (sequence_index == 2 && !frame_timer && frame_index == 6) acceleration_y = 0.5f;
        return;
    case 600:
        landing(); texture(0, 2); if (advance()) set_action_and_finalize(0);
        if (!frame_timer) {
            if (frame_index == 3) spell_flash(-45, 143.0, 1);
            if (!frame_timer && frame_index == 6) { float p[3] = {0.0f, 10.0f, 0.0f}; spawn_offset(850, 60, 100.0, p, 3); dispatch_character_wave_handle(12); }
        }
        return;
    case 602:
        texture(0, 2); if (sequence_index == 1 && sequence_time >= 30) { next_sequence_block(); return; }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) {
            { float n = 0.0f; float p[4]; do { p[0] = static_cast<float>(n * 60.0); p[1] = 25.0f; p[2] = 0.0f; p[3] = 5.0f; orbit852(p); n = static_cast<float>(n + 1.0); } while (n < 6.0f); }
            { float n = 0.0f; float p[4]; do { p[0] = static_cast<float>(n * 60.0 + 30.0); p[1] = 25.0f; p[2] = 0.0f; p[3] = 20.0f; orbit852(p); n = static_cast<float>(n + 1.0); } while (n < 6.0f); }
            { float n = 0.0f; float p[4]; do { p[0] = static_cast<float>(60.0 + n * 60.0); p[1] = 25.0f; p[2] = 0.0f; p[3] = 35.0f; orbit852(p); n = static_cast<float>(n + 1.0); } while (n < 6.0f); }
        }
        if (!sequence_index && frame_index == 7 && !frame_timer) spell_flash(0, 100.0, 3);
        return;
    case 603:
        landing(); texture(0, 2);
        if (sequence_index == 1) {
            if (sequence_time % 10 == 0 && work_short_0 < 10) { float p[3] = {0.0f, 25.0f, 0.0f}; spawn_offset(853, 60, 100.0, p, 3); dispatch_character_wave_handle(12); ++work_short_0; }
            if (sequence_time >= 120) { next_sequence_block(); return; }
        }
        if (advance()) set_action_and_finalize(0);
        if (entry(1)) sequence_time = 0;
        if (!sequence_index && !frame_timer && frame_index == 3) spell_flash(-45, 143.0, 3);
        return;
    case 605:
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7)) texture(0, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 120) { next_sequence_block(); return; }
            if (sequence_time % 5 == 0) {
                if (!sequence_time) dispatch_character_wave_handle(50);
                if (work_short_0 <= 15) {
                    float p[3] = {0.0f, 0.0f, 0.0f};
                    if (work_short_0 == 15) { dispatch_character_wave_handle(51); p[2] = 1.0f; }
                    spawn_offset(855, 0, 130.0, p, 3); ++work_short_0;
                }
            }
        }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index && frame_index == 7 && !frame_timer) spell_flash(0, 100.0, 5);
        return;
    case 606:
        landing(); texture(0, 2); if (advance()) set_action_and_finalize(0);
        if (!frame_timer) {
            if (frame_index == 3) spell_flash(-45, 143.0, 1);
            if (!frame_timer && frame_index == 5) {
                float p[3] = {0.0f, 10.0f, 0.0f}; spawn_offset(856, 150, 110.0, p, 3);
                int angle = 0;
                do {
                    p[0] = static_cast<float>(static_cast<float>(udonge_random(30)) + (static_cast<float>(angle) + 30.0));
                    p[1] = 10.0f; p[2] = 8.0f;
                    if (p[0] >= 0.0f && p[0] <= 180.0f) spawn_offset(856, 150, 0.0, p, 3, 1);
                    else spawn_offset(856, 150, 0.0, p, 3, -1);
                    angle += 60;
                } while (angle < 360);
                dispatch_character_wave_handle(55);
            }
        }
        return;
    case 607:
        landing(); texture(0, 2); if (advance()) set_action_and_finalize(0);
        if (!frame_timer) {
            if (frame_index == 2) spell_flash(-47, 122.0, 3);
            if (!frame_timer && frame_index == 4) {
                float p[3] = {0.0f, 5.0f, 9.0f}; spawn_offset(857, 70, 96.0, p, 3);
                p[2] = 1.0f; spawn_offset(857, 70, 96.0, p, 3);
                int angle = 0;
                do {
                    p[0] = static_cast<float>(static_cast<float>(udonge_random(30)) + (static_cast<float>(angle) + 30.0));
                    p[1] = 10.0f; p[2] = 8.0f;
                    if (p[0] >= 0.0f && p[0] <= 180.0f) spawn_offset(856, 96, 0.0, p, 3, 1);
                    else spawn_offset(856, 96, 0.0, p, 3, -1);
                    angle += 60;
                } while (angle < 360);
                dispatch_character_wave_handle(5);
            }
        }
        return;
    case 608:
        landing(); if (sequence_index > 0 || (!sequence_index && frame_index >= 7)) texture(0, 2);
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer) {
            if (frame_index == 3) spell_flash(35, 160.0, 2);
            if (!frame_timer && frame_index == 6) { float p[3] = {80.0f, 40.0f, 0.0f}; spawn_offset(858, 50, 50.0, p, 3); }
        }
        return;
    case 609:
        if (sequence_index <= 2) landing();
        else {
            velocity_y -= acceleration_y;
            if (static_cast<unsigned char>(crossed())) {
                work_short_0 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_x)) * 100);
                work_short_1 = static_cast<short>(static_cast<short>(static_cast<int>(velocity_y)) * 100);
                zero_motion(); position_y = 0.0f; set_action_and_finalize(97); layout(5.0f); event(22); return;
            }
        }
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7)) texture(0, 2);
        if (sequence_index == 1 && sequence_time >= 45) {
            if (work_short_0 == 1) {
                field_7b4 = 0.0f; layout(10.0f); float p[3] = {0.0f, 0.0f, 6.0f}; spawn_offset(859, 0, 100.0, p, 3);
                select_sequence(3); dispatch_character_wave_handle(56); velocity_x = -30.0f; velocity_y = 15.0f; acceleration_y = 0.5f; return;
            }
            next_sequence_block(); return;
        }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 3) spell_flash(35, 160.0, 3);
        if (!sequence_time) {
            if (!frame_timer && !frame_index && sequence_index == 1) {
                if (field_7b4 <= 2.0f) field_7b4 = static_cast<float>(field_7b4 + 1.0);
                else work_short_0 = 1;
                dispatch_character_wave_handle(54); float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(859, 0, 100.0, p, 3);
            }
            if (entry(3)) { set_action_and_finalize(0); return; }
        }
        return;
    case 650:
        texture(0, 2); velocity_y -= acceleration_y;
        if (sequence_index == 2 && static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; }
        if (advance()) set_action_and_finalize(9);
        if (!sequence_index && !frame_timer) {
            if (frame_index == 4) { spell_flash(-10, 145.0, 1); zero_motion(); }
            if (!frame_timer && frame_index == 6) { float p[3] = {0.0f, 10.0f, 0.0f}; spawn_offset(850, 60, 135.0, p, 3); dispatch_character_wave_handle(12); velocity_x = -7.0f; velocity_y = 6.0f; acceleration_y = 0.35f; }
        }
        return;
    case 652:
        texture(0, 2); if (sequence_index == 1 && sequence_time >= 30) { next_sequence_block(); acceleration_y = 0.5f; return; }
        if (sequence_index == 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { zero_motion(); position_y = udonge_surface(this); set_action_and_finalize(10); return; } }
        if (advance()) set_action_and_finalize(9);
        if (entry(1)) {
            { float n = 0.0f; float p[4]; do { p[0] = static_cast<float>(n * 60.0); p[1] = 25.0f; p[2] = 0.0f; p[3] = 5.0f; orbit852(p); n = static_cast<float>(n + 1.0); } while (n < 6.0f); }
            { float n = 0.0f; float p[4]; do { p[0] = static_cast<float>(n * 60.0 + 30.0); p[1] = 25.0f; p[2] = 0.0f; p[3] = 20.0f; orbit852(p); n = static_cast<float>(n + 1.0); } while (n < 6.0f); }
            { float n = 0.0f; float p[4]; do { p[0] = static_cast<float>(60.0 + n * 60.0); p[1] = 25.0f; p[2] = 0.0f; p[3] = 35.0f; orbit852(p); n = static_cast<float>(n + 1.0); } while (n < 6.0f); }
        }
        if (!sequence_index && frame_index == 7 && !frame_timer) spell_flash(0, 100.0, 3);
        return;
    case 655:
        if (sequence_index > 0 || (!sequence_index && frame_index >= 7)) texture(0, 2);
        if (sequence_index == 1) {
            if (sequence_time >= 120) { next_sequence_block(); acceleration_y = 0.5f; return; }
            if (sequence_time % 5 == 0) {
                if (!sequence_time) dispatch_character_wave_handle(50);
                if (work_short_0 <= 15) {
                    float p[3] = {0.0f, 0.0f, 0.0f};
                    if (work_short_0 == 15) { dispatch_character_wave_handle(51); p[2] = 1.0f; }
                    spawn_offset(855, 0, 130.0, p, 3); ++work_short_0;
                }
            }
        }
        if (sequence_index >= 2) { velocity_y -= acceleration_y; if (static_cast<unsigned char>(crossed())) { set_action_and_finalize(10); position_y = udonge_surface(this); zero_motion(); return; } }
        if (advance()) set_action_and_finalize(9);
        if (!sequence_index && frame_index == 7 && !frame_timer) spell_flash(0, 100.0, 5);
        return;
    case 695:
        landing(); if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            event(55);
            effect(140, position_x, static_cast<float>(position_y + 100.0), facing, 1);
            effect(140, position_x, static_cast<float>(position_y + 100.0), facing, 1);
            effect(140, position_x, static_cast<float>(position_y + 100.0), facing, 1);
            effect(141, position_x, static_cast<float>(position_y + 100.0), facing, -1);
            effect(142, position_x, position_y, facing, -1);
        }
        return;
    case 696:
        landing();
        if (!frame_timer && !frame_index) { if (!landing_slide) zero_motion(); remaining_hits = 1; collision_result = 0; }
        if (frame_index >= 5) { velocity_x = static_cast<float>(velocity_x - 0.5); if (velocity_x < 0.0f) velocity_x = 0.0f; }
        if (advance()) set_action_and_finalize(0);
        if (!frame_timer) {
            if (frame_index == 3) velocity_x = 15.0f;
            if (!frame_timer && frame_index == 5) { dispatch_character_wave_handle(1); velocity_x = 5.0f; landing_slide = 0; }
        }
        return;
    case 710:
        landing(); if (advance()) set_action_and_finalize(700);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1) return;
            work_float_0 = 90.0f;
            switch (g_battle_difficulty) {
            case 3: work_short_0 = 8; break;
            case 2: work_short_0 = 6; break;
            case 1: work_short_0 = 4; break;
            case 0: work_short_0 = 2; break;
            }
        }
        if (sequence_index != 1) return;
        if (sequence_time % 12 == 0 && work_short_0 > 0) {
            float p[3] = {work_float_0, 20.0f, 0.0f}; orbit900(p);
            p[0] = -work_float_0; p[1] = 20.0f; p[2] = 0.0f; orbit900(p);
            dispatch_character_wave_handle(5); --work_short_0; work_float_0 = static_cast<float>(work_float_0 + 10.0);
        }
        if (!work_short_0) { ++work_short_1; if (work_short_1 >= 90) next_sequence_block(); }
        return;
    case 725:
        landing(); if (advance()) set_action_and_finalize(0);
        if (!sequence_time && !frame_timer && !frame_index) {
            if (sequence_index != 1) return;
            dispatch_character_wave_handle(8); float p[3];
            switch (g_battle_difficulty) {
            case 3: p[0] = 3.0f; p[1] = 360.0f; p[2] = 0.0f; spawn_offset(911, -8, 120.0, p, 3); break;
            case 2: p[0] = 2.75f; p[1] = 300.0f; p[2] = 0.0f; spawn_offset(911, -8, 120.0, p, 3); break;
            case 1: p[0] = 2.5f; p[1] = 240.0f; p[2] = 0.0f; spawn_offset(911, -8, 120.0, p, 3); break;
            case 0: p[0] = 2.5f; p[1] = 240.0f; p[2] = 0.0f; spawn_offset(911, -8, 120.0, p, 3); break;
            }
        }
        if (sequence_index == 1 && sequence_time >= 48) next_sequence_block();
        return;
    case 726:
        landing(); expand_cone();
        if (sequence_index == 1) {
            if (sequence_time % 30 == 0) {
                float p[3] = {0.0f, 1.0f, 4.0f}; spawn_offset(912, 50, 110.0, p, 3);
                p[1] = -1.0f; p[2] = 4.0f; spawn_offset(912, 50, 110.0, p, 3);
            }
            if (peer_in_cone()) word_7ae = 3;
            if (sequence_time >= 180) { next_sequence_block(); work_short_0 = 0; return; }
        }
        if (work_short_0 == 1) { if (work_short_1 % 60 == 0) dispatch_character_wave_handle(13); ++work_short_1; }
        if (entry(2)) {
            float p[3] = {static_cast<float>(udonge_random(360)), 0.0f, 3.0f}; spawn_at_peer(912, p); dispatch_character_wave_handle(14);
        }
        if (advance()) set_action_and_finalize(0);
        if (!sequence_index && !frame_timer && frame_index == 8) {
            work_short_0 = 1; float p[3] = {0.0f, 0.0f, 0.0f}; spawn_offset(912, 50, 110.0, p, 3);
            p[1] = 1.0f; p[2] = 0.0f; spawn_offset(912, 50, 110.0, p, 3); field_7b0 = 0.0f;
            switch (g_battle_difficulty) {
            case 3: work_float_0 = 1.5f; return;
            case 2: work_float_0 = 1.2f; return;
            case 1: work_float_0 = 0.8f; return;
            case 0: work_float_0 = 0.6f; return;
            }
        }
        return;
    case 730:
        if (sequence_index == 1) {
            switch (g_battle_difficulty) {
            case 3: work_short_3 = 6; break;
            case 2: work_short_3 = 5; break;
            case 1: work_short_3 = 4; break;
            case 0: work_short_3 = 2; break;
            }
            if (entry(1)) work_short_1 = static_cast<short>(udonge_random(work_short_3));
            if (work_short_0 >= work_short_3) { if (word_7a6 < 30) { next_sequence_block(); return; } word_7a6 = static_cast<short>(word_7a6 - 30); }
            if (sequence_time % 15 == 0 && work_short_0 < work_short_3) {
                dispatch_character_wave_handle(19);
                float p[4]; p[0] = static_cast<float>(-45.0 - static_cast<float>(udonge_random(40)));
                p[1] = static_cast<float>(static_cast<float>(udonge_random(5)) + 20.0); p[2] = 1.0f; p[3] = 0.0f;
                if (work_short_1 == work_short_0) p[3] = 1.0f;
                if (work_short_0 % 2 == 0) spawn(920, position_x, position_y, facing, 1, p, 4);
                else spawn(920, position_x, position_y, static_cast<unsigned char>(-facing), 1, p, 4);
                ++work_short_0;
            }
        }
        if (advance()) set_action_and_finalize(0);
        return;
    case 770:
        if (advance()) set_action_and_finalize(700);
        if (!sequence_index && !frame_timer && frame_index == 5) {
            byte_655 = 1; finalize(-1); texture(2, -1); copy_health();
            control_step = 0; control_phase = 1; control_word_1 = 0; control_delay = 0; control_word_0 = 0; event(23);
        }
        return;
    case 795:
        if (!sequence_index) {
            velocity_y = static_cast<float>(velocity_y - static_cast<double>(0.3f));
            if (static_cast<unsigned char>(crossed())) { select_sequence(1); position_y = udonge_surface(this); zero_motion(); event(30); return; }
        }
        if (advance()) set_action_and_finalize(700);
        return;
    case 797:
        velocity_x = 3.0f;
        if (work_short_0 < 252) work_short_0 = static_cast<short>(work_short_0 + 3); else work_short_0 = 255;
        word_7a6 = work_short_0;
        if (position_x >= 480.0) { position_x = 480.0f; word_7a6 = 255; zero_motion(); set_action_and_finalize(0); return; }
        if (advance()) set_action_and_finalize(0);
        return;
    case 798:
        velocity_x = 3.0f;
        if (work_short_0 < 252) work_short_0 = static_cast<short>(work_short_0 + 3); else work_short_0 = 255;
        word_7a6 = work_short_0;
        if (position_x <= 800.0) { position_x = 800.0f; word_7a6 = 255; zero_motion(); set_action_and_finalize(700); return; }
        if (advance()) set_action_and_finalize(700);
        return;
    default:
        common_update();
        return;
    }
    advance();
}

}
