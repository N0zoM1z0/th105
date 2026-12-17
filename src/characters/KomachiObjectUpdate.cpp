#include "characters/KomachiObjectUpdate.hpp"
#include <math.h>

namespace th105 {

#define D(x) static_cast<double>(x)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define RND_OFFSET(n, k) static_cast<float>(static_cast<unsigned>(selector_random_roll(n) - (k)))
#define MOVE() motion_004.set_components(params_340[0], params_340[1])
#define STEP() { x_ec += facing_104 * velocity_x_f4; y_f0 = velocity_y_f8 + y_f0; }
#define RETIRE() { --lifetime_330; return; }
#define FRAME_EXIT() { if (advance_frame()) --lifetime_330; return; }
#define FADE_GE(step) { if (color_a_113 >= (step)) color_a_113 -= (step); else RETIRE(); }
#define FADE_GT(step) { if (color_a_113 > (step)) color_a_113 -= (step); else RETIRE(); }
#define SCALE(expr) { scale_y_120 = scale_x_11c = static_cast<float>(expr); }
#define SPAWN(a, l, p) spawn_unparented((a), x_ec, y_f0, facing_104, (l), reinterpret_cast<const unsigned *>(p), 3)
#define BURST(a, r, base, kind) \
    { \
        for (float n = 0; n < 8.0f; n += 1.0) { \
            float pkt[3]; \
            pkt[0] = n * 45.0 + RND(40); \
            pkt[1] = RND(r) * D(0.01f) + (base); \
            pkt[2] = (kind); \
            SPAWN((a), 1, pkt); \
        } \
    }
#define BURST_AND_VEL(a, r, base, kind) \
    { \
        float pkt[3]; \
        for (float n = 0; n < 8.0f; n += 1.0) { \
            pkt[0] = n * 45.0 + RND(40); \
            pkt[1] = RND(r) * D(0.01f) + (base); \
            pkt[2] = (kind); \
            SPAWN((a), 1, pkt); \
        } \
        pkt[0] = velocity_x_f4; pkt[1] = velocity_y_f8; pkt[2] = 0; SPAWN(826, 1, pkt); \
    }
#define TRAIL(a, kind) \
    { \
        float pkt[3]; \
        pkt[0] = RND(360); \
        pkt[1] = RND(20) * D(0.1f); \
        pkt[2] = (kind); \
        spawn_unparented((a), RND_OFFSET(100, 50) + x_ec, y_f0, facing_104, 1, reinterpret_cast<const unsigned *>(pkt), 3); \
    }
#define TRAIL_Y(a, kind) \
    { \
        float pkt[3]; \
        pkt[0] = RND(360); \
        pkt[1] = RND(20) * D(0.1f); \
        pkt[2] = (kind); \
        spawn_unparented((a), RND_OFFSET(100, 50) + x_ec, static_cast<float>(y_f0 + 25.0 - RND(50)), facing_104, 1, reinterpret_cast<const unsigned *>(pkt), 3); \
    }
#define OUTSIDE(xh, xl, yh, yl) (x_ec > (xh) || x_ec < (xl) || y_f0 > (yh) || y_f0 < (yl))
#define RETURN_ON_ENTRY_PHASE(p) (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == (p))
#define CURVED_FADE_VALUES() \
    { \
        if (time_counter_144 >= word_364) FADE_GE(10); \
        SCALE(scale_x_11c * D(0.995f)); \
        field_370 += 0.25; \
        params_340[0] -= D(0.2f); \
        if (params_340[0] < D(0.2f)) params_340[0] = 0.2f; \
        MOVE(); \
        velocity_y_f8 = field_370 + velocity_y_f8; \
    }
#define CURVED_FADE() { CURVED_FADE_VALUES(); STEP(); }
#define ORBIT_WAVE_FACING() \
    { \
        SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3)) * D(0.2f) + 1.0); \
        MOVE(); \
        double facing = facing_104; \
        field_370 = static_cast<float>(field_370 + facing * velocity_x_f4); \
        field_374 = velocity_y_f8 + field_374; \
        double radius_wave = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4)); \
        float radius_scale = time_counter_144 * 0.75; \
        field_378 = radius_wave * radius_scale; \
        x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(facing_104 * (-params_340[0] - 90.0))) * field_378 * facing_104 + field_370; \
        y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(facing_104 * (-params_340[0] - 90.0))) * field_378 + field_374; \
    }
#define ORBIT_WAVE_CAPTURED() \
    { \
        SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3)) * D(0.2f) + 1.0); \
        MOVE(); \
        field_370 += facing_104 * velocity_x_f4; \
        field_374 = velocity_y_f8 + field_374; \
        double radius_wave = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4)); \
        float radius_scale = time_counter_144 * 0.75; \
        field_378 = radius_wave * radius_scale; \
        double facing = facing_104; \
        x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(facing_104 * (-params_340[0] - 90.0))) * field_378 * facing + field_370; \
        y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(facing * (-params_340[0] - 90.0))) * field_378 + field_374; \
    }
#define ORBIT_WAVE_UNCAPTURED() \
    { \
        SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3)) * D(0.2f) + 1.0); \
        MOVE(); \
        double facing = facing_104; \
        field_370 = static_cast<float>(field_370 + facing * velocity_x_f4); \
        field_374 = velocity_y_f8 + field_374; \
        double radius_wave = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 4)); \
        float radius_scale = time_counter_144 * 0.75; \
        field_378 = radius_wave * radius_scale; \
        x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(facing_104 * (-params_340[0] - 90.0))) * field_378 + field_370; \
        y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(facing_104 * (-params_340[0] - 90.0))) * field_378 + field_374; \
    }
#define EXPANDING_TAIL() \
    { \
        SCALE(field_370 + scale_x_11c); \
        field_370 *= D(0.85f); \
        if (time_counter_144 >= 0) FADE_GT(5); \
    }
#define RESET_MOTION_RETURN() \
    { \
        velocity_x_f4 = 0; \
        velocity_y_f8 = 0; \
        scale_x_11c = 1; \
        scale_y_120 = 1; \
        return; \
    }

void KomachiObjectUpdateView::update_action_state() {

    switch (action_id_13c) {
    case 800:
        if (field_180 == 5) RETIRE();
        if (sequence_index_13e <= 2 && emit_repeated(0, 0, 4)) RETIRE();
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            const double next_rotation = rotation_12c + 2.0;
            rotation_12c = static_cast<float>(next_rotation);
            if (frame_index_140 == 0) {
                const double next_speed = params_340[1] + D(0.05f);
                params_340[1] = static_cast<float>(next_speed);
                MOVE();
                if (field_180 != 0) {
                    owner_348->dispatch_character_wave_handle(3);
                    velocity_x_f4 *= -0.5;
                    float speed = RND(25) * D(0.1f);
                    time_counter_144 = 0;
                    velocity_y_f8 = speed + 5.0;
                    next_sequence_frame();
                    return;
                }
            }
            if (frame_index_140 == 1) {
                velocity_y_f8 -= D(0.3f);
                if (time_counter_144 >= 30) FADE_GE(5);
            }
            STEP();
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) RETIRE();
        if (advance_frame()) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(1)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(2)) RETIRE();
        return;

    case 801:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 3, 5) || emit_owner_gated_pair()) RETIRE();
            ORBIT_WAVE_UNCAPTURED();
            advance_six(0);
            if (field_180 != 0) {
                BURST_AND_VEL(801, 50, 5.0, 1);
                RETIRE();
            }
            break;
        case 1:
            CURVED_FADE();
            break;
        case 2: {
            float pkt[3];
            if (emit_repeated(0, 2, 5)) RETIRE();
            rotation_12c -= 40.0;
            advance_six(0);
            advance_phase(3);
            if (frame_index_140 == 0) {
                params_340[1] -= D(0.1f);
                if (params_340[1] < 10.0f) params_340[1] = 10.0f;
                if (field_180 != 0) {
                    next_sequence_frame();
                    return;
                }
                if (time_counter_144 % 6 == 1) {
                    pkt[0] = rotation_12c;
                    pkt[1] = 0;
                    pkt[2] = 3;
                    SPAWN(801, 1, pkt);
                }
            }
            if (frame_index_140 == 1) {
                params_340[1] -= 0.75;
                if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                SCALE(scale_x_11c + D(0.1f));
                FADE_GT(15);
            }
            MOVE();
            STEP();
            break;
        }
        case 3:
            rotation_12c -= 10.0;
            FADE_GT(15);
            break;
        case 4:
            SCALE(scale_x_11c + 0.5);
            FADE_GT(8);
            break;
        }
        if (OUTSIDE(1680.0, -400.0, 1360.0f, -400.0)) RETIRE();
        if (advance_frame()) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(1)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(2)) RETIRE();
        return;

    }
    case 810:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            if (emit_repeated(0, 2, 5)) RETIRE();
            if (time_counter_144 % 3 == 0) TRAIL(810, 2);
            advance_six(0);
            if (field_180 != 0) {
                BURST(810, 150, 15.0, 3);
                RETIRE();
            }
            if ((fabsf(x_ec - target_170->x_ec) < 60.0 && target_170->y_f0 > y_f0) || y_f0 != stage_surface_height()) {
                float pkt[3];
                if (owner_348->byte_604 <= 2) {
                    pkt[0] = -90;
                    pkt[1] = 0;
                    pkt[2] = 1;
                    SPAWN(810, 1, pkt);
                }
                if (owner_348->byte_604 == 3) {
                    pkt[0] = -70;
                    pkt[1] = 0;
                    pkt[2] = 4;
                    SPAWN(810, 1, pkt);
                    pkt[0] = -110;
                    pkt[2] = 4;
                    SPAWN(810, 1, pkt);
                }
                if (owner_348->byte_604 == 4) {
                    pkt[0] = -70;
                    pkt[1] = 0;
                    pkt[2] = 4;
                    SPAWN(810, 1, pkt);
                    pkt[0] = -110;
                    pkt[2] = 4;
                    SPAWN(810, 1, pkt);
                    pkt[0] = -50;
                    pkt[2] = 4;
                    SPAWN(810, 1, pkt);
                    pkt[0] = -130;
                    pkt[2] = 4;
                    SPAWN(810, 1, pkt);
                }
                RETIRE();
            }
            MOVE();
            break;
        }
        case 1:
            if (emit_repeated(0, 2, 5) || emit_owner_gated_pair()) RETIRE();
            advance_six(0);
            if (time_counter_144 % 3 == 0) TRAIL_Y(810, 2);
            if (field_180 != 0) {
                BURST(810, 150, 15.0, 3);
                RETIRE();
            }
            params_340[1] = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 6)) * 3.0 + 5.0;
            MOVE();
            break;
        case 2:
            params_340[1] *= D(0.995f);
            MOVE();
            FADE_GE(10);
            break;
        case 3:
            params_340[1] *= D(0.9f);
            MOVE();
            if (time_counter_144 >= word_364) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GE(5);
            }
            break;
        case 4:
            if (emit_repeated(0, 1, 5)) RETIRE();
            if (emit_owner_gated_pair()) RETIRE();
            advance_six(0);
            if (time_counter_144 % 3 == 0) TRAIL_Y(810, 2);
            if (field_180 != 0) {
                BURST(810, 150, 15.0, 3);
                RETIRE();
            }
            params_340[1] = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 6)) * 3.0 + 5.0;
            MOVE();
            field_370 *= D(0.98f);
            velocity_x_f4 *= field_370;
            break;
        case 5:
            if (emit_repeated(0, 1, 2)) RETIRE();
            if (emit_owner_gated_pair()) RETIRE();
            advance_six(0);
            if (time_counter_144 % 3 == 0) TRAIL_Y(810, 2);
            if (field_180 != 0) {
                BURST(810, 150, 15.0, 3);
                RETIRE();
            }
            params_340[1] = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 6)) * 3.0 + 5.0;
            MOVE();
            field_370 *= D(0.98f);
            velocity_x_f4 *= field_370;
            break;
        }
        if (OUTSIDE(1680.0, -400.0, 1360.0f, -400.0)) RETIRE();
        STEP();
        FRAME_EXIT();

    }
    case 811:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: advance_six(0); break;
        case 1: advance_six(0); break;
        case 2: advance_six(0); break;
        case 3: advance_six(0); break;
        case 4: advance_six(0); break;
        }
        if (advance_frame()) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(1)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(2)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(3)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(4)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(5)) RETIRE();
        return;

    case 812:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 2, 5)) RETIRE();
            if (time_counter_144 % 3 == 0) TRAIL(810, 2);
            advance_six(0);
            if (field_180 != 0 || y_f0 != stage_surface_height()) {
                BURST(812, 150, 15.0, 1);
                RETIRE();
            }
            MOVE();
            break;
        case 1:
            params_340[1] *= D(0.9f);
            MOVE();
            if (time_counter_144 >= word_364) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GE(5);
            }
            break;
        case 2:
            if (emit_repeated(0, 2, 5)) RETIRE();
            if (time_counter_144 % 2 == 0) TRAIL(812, 3);
            advance_six(0);
            advance_phase(3);
            if (field_180 != 0 || y_f0 != stage_surface_height()) {
                BURST(812, 150, 15.0, 1);
                RETIRE();
            }
            MOVE();
            break;
        case 3:
            if (color_a_113 >= 6) {
                velocity_y_f8 += field_370;
                color_a_113 -= 6;
            } else {
                RETIRE();
            }
            break;
        }
        if (OUTSIDE(1680.0, -400.0, 1360.0f, -400.0)) RETIRE();
        STEP();
        FRAME_EXIT();

    case 815:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 2, 5)) {
                BURST(815, 50, 5.0, 2);
                RETIRE();
            }
            if (emit_owner_gated_pair()) RETIRE();
            velocity_y_f8 -= 0.5;
            if (velocity_y_f8 < -6.0f) velocity_y_f8 = -6.0f;
            advance_six(10);
            advance_phase(4);
            if (field_180 != 0 || time_counter_144 >= 120) {
                BURST_AND_VEL(815, 50, 5.0, 2);
                RETIRE();
            }
            break;
        case 1:
            FADE_GT(15);
            break;
        case 2:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1360.0f, -100.0)) RETIRE();
        STEP();
        FRAME_EXIT();

    case 817:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c + D(0.015f));
            rotation_12c -= 34.0;
            FADE_GE(10);
            params_340[1] *= D(0.85f);
            MOVE();
            STEP();
            break;
        case 2:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c + D(0.02f));
            if (time_counter_144 >= 0) FADE_GT(5);
            x_ec += facing_104 * velocity_x_f4;
            y_f0 += velocity_y_f8 * 0.25;
            break;
        }
        FRAME_EXIT();

    case 820:
    {
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += 2.0;
            if (word_364 == 0) {
                if (color_a_113 <= 235) {
                    color_a_113 += 20;
                } else {
                    color_a_113 = 255;
                    word_364 = 1;
                }
            }
            if (word_364 <= 1) {
                SCALE(scale_x_11c + D(0.005f));
                if ((owner_348->action_id_13c <= 539 || (owner_348->action_id_13c >= 545 && owner_348->action_id_13c != 731)) || owner_348->word_738 == 1) {
                    word_364 = 2;
                    return;
                }
                if (params_340[1] == 0.0) {
                    x_ec = owner_348->x_ec;
                    y_f0 = owner_348->y_f0 + 100.0;
                }
                if (params_340[1] == 1.0) {
                    x_ec = target_170->x_ec;
                    y_f0 = target_170->y_f0 + 100.0;
                }
            }
            if (word_364 == 2) {
                SCALE(scale_x_11c + D(0.05f));
                FADE_GE(10);
            }
            break;
        case 1:
            if (frame_index_140 == 0) {
                SCALE(scale_x_11c + D(0.2f));
            } else {
                scale_x_11c += D(0.02f);
                scale_y_120 *= D(0.95f);
                FADE_GE(10);
            }
            break;
        case 2:
            SCALE(scale_x_11c + D(0.3f));
            FADE_GT(10);
            break;
        case 3:
            MOVE();
            params_340[1] *= D(0.9f);
            SCALE(scale_x_11c * D(0.99f));
            FADE_GT(10);
            STEP();
            break;
        case 4: {
            if (time_counter_144 % 10 == 0) {
                float pkt[3];
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 5;
                spawn_unparented(820, (RND(50) - 25.0) + x_ec, (RND(50) - 25.0) + y_f0, facing_104, -1, reinterpret_cast<const unsigned *>(pkt), 3);
            }
            if (emit_repeated(0, 1, 1)) {
                BURST(815, 50, 5.0, 2);
                RETIRE();
            }
            if (emit_owner_gated_pair()) RETIRE();
            velocity_y_f8 += D(0.05f);
            if (field_180 != 0 || time_counter_144 >= 30) {
                BURST(815, 50, 5.0, 2);
                RETIRE();
            }
            STEP();
            break;
        }
        case 5:
            FADE_GE(13);
            SCALE(scale_x_11c * D(0.94f));
            velocity_y_f8 -= D(0.1f);
            STEP();
            break;
        }
        FRAME_EXIT();

    }
    case 821:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            SCALE(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 15) {
                if (time_counter_144 == 15) {
                    pkt[0] = params_340[0];
                    pkt[1] = 0;
                    pkt[2] = 1;
                    SPAWN(821, 1, pkt);
                }
                FADE_GE(10);
            }
            break;
        }
        case 1: {
            float pkt[3];
            advance_six(0);
            if (time_counter_144 >= 4) byte_184 = 0;
            if (field_370 != 0.0) {
                scale_x_11c = (1.0 - field_370) * params_340[0];
                field_370 *= 0.75;
                if (field_370 <= 0.01f) {
                    field_370 = 0;
                    pkt[0] = params_340[0];
                    pkt[1] = 0;
                    pkt[2] = 2;
                    SPAWN(821, 1, pkt);
                    pkt[2] = 3;
                    SPAWN(821, 1, pkt);
                }
            } else {
                FADE_GE(10);
            }
            break;
        }
        case 2:
            field_370 += 2.0;
            field_370 += (params_340[0] - scale_x_11c) * 10.0;
            set_sprite_uv_size(0, field_370);
            if (word_364 == 0 && (time_counter_144 >= (owner_348->byte_60a + 6) * 30 || (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0 && (owner_348->action_id_13c == 545 || owner_348->action_id_13c == 546))))
                word_364 = 1;
            if (word_364 == 1) {
                FADE_GE(5);
                scale_x_11c *= D(0.98f);
            } else if (fabsf(x_ec - target_170->x_ec) <= scale_x_11c * 50.0) {
                target_170->field_4dc = 0.2f;
            }
            break;
        case 3:
            field_370 += 8.0;
            field_370 += (params_340[0] - scale_x_11c) * 30.0;
            set_sprite_uv_size(0, field_370);
            if (word_364 == 0 && (time_counter_144 >= (owner_348->byte_60a + 6) * 30 || (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0 && (owner_348->action_id_13c == 545 || owner_348->action_id_13c == 546))))
                word_364 = 1;
            if (word_364 == 1) {
                FADE_GE(5);
                scale_x_11c *= D(0.98f);
            }
            break;
        case 4:
            EXPANDING_TAIL();
            break;
        }
        FRAME_EXIT();

    }
    case 822:
        if (sequence_index_13e == 0) {
            if (lookup_orientation_sine_quantized_abs(params_340[0]) > 0.0) byte_33c = -1;
            else byte_33c = 1;
            params_340[0] += field_370;
            params_340[1] *= D(0.95f);
            field_374 += field_378;
            field_378 += D(0.1f);
            x_ec = lookup_orientation_cosine_quantized_abs(params_340[0]) * (params_340[1] + 50.0) * facing_104 + owner_348->x_ec;
            y_f0 = (params_340[1] + 50.0) * lookup_orientation_sine_quantized_abs(params_340[0]) * 0.25 + owner_348->y_f0 + field_374;
            if (word_364 == 0) {
                if (color_a_113 <= 245) {
                    color_a_113 += 10;
                } else {
                    color_a_113 = 255;
                    word_364 = 1;
                }
            } else {
                FADE_GE(7);
            }
        }
        FRAME_EXIT();

    case 825:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 3, 5)) {
                BURST(825, 50, 5.0, 1);
                RETIRE();
            }
            if (emit_owner_gated_pair()) RETIRE();
            ORBIT_WAVE_FACING();
            if (field_180 == 6) {
                ++byte_184;
                field_180 = 0;
            }
            if (field_180 != 0) {
                BURST_AND_VEL(825, 50, 5.0, 1);
                RETIRE();
            }
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE(1480.0f, -200.0, 1860.0, -600.0f)) RETIRE();
        STEP();
        FRAME_EXIT();

    case 826:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            if (emit_repeated(0, 0, 0)) RETIRE();
            if (time_counter_144 >= 90) {
                FADE_GE(10);
            } else {
                if (owner_348->field_7a8 != 0) {
                    select_sequence(1);
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 2;
                    SPAWN(826, 1, pkt);
                    RESET_MOTION_RETURN();
                }
            }
            SCALE(scale_x_11c * D(0.995f));
            velocity_y_f8 += D(0.025f);
            params_340[0] *= D(0.95f);
            params_340[1] *= D(0.95f);
            x_ec += facing_104 * params_340[0];
            y_f0 += params_340[1] + velocity_y_f8;
            break;
        }
        case 1:
            if (time_counter_144 < 15) {
                advance_six(0);
            } else {
                byte_184 = 0;
                SCALE(scale_x_11c * D(0.95f));
                FADE_GE(10);
            }
            break;
        case 2:
            SCALE(scale_x_11c + D(0.15f));
            FADE_GE(20);
            break;
        }
        FRAME_EXIT();

    }
    case 827:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_owner_gated_pair()) RETIRE();
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3)) * D(0.2f) + 1.0);
            if ((x_ec - target_170->x_ec) * facing_104 < 0.0) {
                velocity_x_f4 += D(0.2f);
                if (velocity_x_f4 > 6.0f) velocity_x_f4 = 6.0f;
            }
            if ((x_ec - target_170->x_ec) * facing_104 > 0.0) {
                velocity_x_f4 -= D(0.2f);
                if (velocity_x_f4 < -6.0f) velocity_x_f4 = -6.0f;
            }
            if (y_f0 - target_170->y_f0 - 100.0 > 0.0) {
                velocity_y_f8 -= D(0.2f);
                if (velocity_y_f8 < -6.0f) velocity_y_f8 = -6.0f;
            }
            if (y_f0 - target_170->y_f0 - 100.0 < 0.0) {
                velocity_y_f8 += D(0.2f);
                if (velocity_y_f8 > 6.0f) velocity_y_f8 = 6.0f;
            }
            if (time_counter_144 >= (owner_348->byte_60b + 3) * 60 || ((owner_348->action_id_13c == 565 || owner_348->action_id_13c == 566) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0)) {
                BURST_AND_VEL(827, 50, 5.0, 1);
                RETIRE();
            }
            if (target_170->word_174 <= 0 || owner_348->word_174 <= 0) {
                BURST(827, 50, 5.0, 1);
                RETIRE();
            }
            STEP();
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE(1680.0, -400.0, 1360.0f, -400.0)) RETIRE();
        if (advance_frame()) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(1)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(2)) RETIRE();
        return;

    case 850:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 1:
            SCALE(scale_x_11c + field_370);
            velocity_y_f8 -= D(0.3f);
            field_370 -= D(0.3f);
            if (field_370 < D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 30) FADE_GE(15);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 852:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_owner_gated_pair()) RETIRE();
            ORBIT_WAVE_UNCAPTURED();
            advance_six(0);
            advance_phase(2);
            if (field_180 != 0) {
                BURST_AND_VEL(852, 50, 5.0, 1);
                RETIRE();
            }
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE(1680.0, -400.0, 1360.0f, -400.0)) RETIRE();
        if (advance_frame()) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(1)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(2)) RETIRE();
        return;

    case 853:
    {
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            velocity_x_f4 += D(0.1f);
            velocity_y_f8 = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3)) * params_340[1];
            advance_six(0);
            if (time_counter_144 % 3 == 0) {
                pkt[0] = 0;
                pkt[1] = 0;
                pkt[2] = 1;
                spawn_unparented(853, (RND(50) - 25.0) + x_ec, (RND(50) - 25.0) + y_f0, facing_104, -1, reinterpret_cast<const unsigned *>(pkt), 3);
            }
            break;
        }
        case 1:
            FADE_GE(13);
            SCALE(scale_x_11c * D(0.94f));
            velocity_y_f8 -= D(0.1f);
            break;
        case 3:
            SCALE(scale_x_11c + field_370);
            velocity_y_f8 -= D(0.3f);
            field_370 -= D(0.3f);
            if (field_370 < D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 30) FADE_GE(15);
            break;
        }
        if (OUTSIDE(1480.0f, -200.0, 1860.0, -600.0f)) RETIRE();
        STEP();
        FRAME_EXIT();

    }
    case 854:
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->action_id_13c != 604) RETIRE();
            if (word_364 == 0) {
                params_340[0] += 2.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + owner_348->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + owner_348->y_f0) * D(0.2f) + 100.0 + field_370;
                if (lookup_orientation_sine_quantized_abs(params_340[0]) >= 0.0) byte_33c = -1;
                else byte_33c = 1;
                {
                    float *params = params_340;
                    params[1] += field_374;
                }
                field_374 *= D(0.95f);
                field_370 = velocity_y_f8 + field_370;
                if (y_f0 >= 150.0f) {
                    velocity_y_f8 -= 0.5;
                    if (velocity_y_f8 < 0.0) {
                        velocity_x_f4 = 0;
                        word_364 = 1;
                    }
                }
            }
            if (word_364 == 1) {
                params_340[0] += 2.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + owner_348->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + owner_348->y_f0) * D(0.2f) + 100.0 + field_370;
                if (lookup_orientation_sine_quantized_abs(params_340[0]) >= 0.0) byte_33c = -1;
                else byte_33c = 1;
                ++word_366;
                if (word_366 >= 45) {
                    word_364 = 2;
                    word_366 = 0;
                }
            }
            if (word_364 == 2) {
                params_340[1] -= 10.0;
                if (params_340[1] < 0.0) params_340[1] = 0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + owner_348->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + owner_348->y_f0) * D(0.2f) + 100.0 + field_370;
                byte_33c = 1;
                if (params_340[1] == 0.0) word_364 = 3;
            }
            if (word_364 == 3) {
                float dy = target_170->y_f0 + 100.0 - y_f0;
                float dx = target_170->x_ec - x_ec;
                params_340[0] = -atan2_degrees(dy, dx * D(facing_104));
                motion_004.set_components(params_340[0], 20);
                if (square_float_value(dx) + square_float_value(dy) <= 100.0) {
                    x_ec = target_170->x_ec;
                    y_f0 = target_170->y_f0 + 100.0;
                    if (owner_348->word_730 == 0) owner_348->word_730 = 1;
                    RETIRE();
                }
                STEP();
            }
            break;
        case 1:
            if (owner_348->action_id_13c != 604) RETIRE();
            if (word_364 == 0) {
                params_340[0] -= 2.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + target_170->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + owner_348->y_f0) * D(0.2f) + 100.0 + field_370;
                if (lookup_orientation_sine_quantized_abs(params_340[0]) >= 0.0) byte_33c = -1;
                else byte_33c = 1;
                {
                    float *params = params_340;
                    params[1] += field_374;
                }
                field_374 *= D(0.95f);
                field_370 = velocity_y_f8 + field_370;
                if (y_f0 >= 150.0f) {
                    velocity_y_f8 -= 0.5;
                    if (velocity_y_f8 < 0.0) {
                        velocity_x_f4 = 0;
                        word_364 = 1;
                    }
                }
            }
            if (word_364 == 1) {
                params_340[0] -= 2.0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + target_170->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + owner_348->y_f0) * D(0.2f) + 100.0 + field_370;
                if (lookup_orientation_sine_quantized_abs(params_340[0]) >= 0.0) byte_33c = -1;
                else byte_33c = 1;
                ++word_366;
                if (word_366 >= 45) {
                    word_364 = 2;
                    word_366 = 0;
                }
            }
            if (word_364 == 2) {
                params_340[1] -= 10.0;
                if (params_340[1] < 0.0) params_340[1] = 0;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0]) * params_340[1] * facing_104 + target_170->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0]) * params_340[1] + owner_348->y_f0) * D(0.2f) + 100.0 + field_370;
                if (lookup_orientation_sine_quantized_abs(params_340[0]) >= 0.0) byte_33c = -1;
                else byte_33c = 1;
                if (params_340[1] == 0.0) word_364 = 3;
            }
            if (word_364 == 3) {
                float dy = owner_348->y_f0 + 100.0 - y_f0;
                float dx = owner_348->x_ec - x_ec;
                params_340[0] = -atan2_degrees(dy, dx * D(facing_104));
                motion_004.set_components(params_340[0], 20);
                if (square_float_value(dx) + square_float_value(dy) <= 100.0) {
                    x_ec = owner_348->x_ec;
                    y_f0 = owner_348->y_f0 + 100.0;
                    retire();
                    return;
                }
                STEP();
            }
            break;
        case 2:
        case 3:
            FADE_GE(13);
            SCALE(scale_x_11c * D(0.94f));
            velocity_y_f8 -= D(0.1f);
            STEP();
            break;
        case 4:
            SCALE(scale_x_11c * D(0.98f));
            MOVE();
            params_340[1] *= D(0.95f);
            if (time_counter_144 >= 30) FADE_GE(15);
            STEP();
            break;
        case 5:
            SCALE(scale_x_11c + D(0.2f));
            FADE_GE(15);
            break;
        }
        FRAME_EXIT();

    case 855:
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0:
            if (emit_owner_gated_pair()) RETIRE();
            SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144 * 3)) * D(0.2f) + 1.0);
            if ((x_ec - target_170->x_ec) * facing_104 < 0.0) {
                velocity_x_f4 += D(0.2f);
                if (velocity_x_f4 > 6.0f) velocity_x_f4 = 6.0f;
            }
            if ((x_ec - target_170->x_ec) * facing_104 > 0.0) {
                velocity_x_f4 -= D(0.2f);
                if (velocity_x_f4 < -6.0f) velocity_x_f4 = -6.0f;
            }
            if (y_f0 - target_170->y_f0 - 100.0 > 0.0) {
                velocity_y_f8 -= D(0.2f);
                if (velocity_y_f8 < -6.0f) velocity_y_f8 = -6.0f;
            }
            if (y_f0 - target_170->y_f0 - 100.0 < 0.0) {
                velocity_y_f8 += D(0.2f);
                if (velocity_y_f8 > 6.0f) velocity_y_f8 = 6.0f;
            }
            if (time_counter_144 >= 900) {
                BURST_AND_VEL(855, 50, 5.0, 1);
                RETIRE();
            }
            if (target_170->word_174 <= 0 || owner_348->word_174 <= 0) {
                BURST(855, 50, 5.0, 1);
                RETIRE();
            }
            STEP();
            break;
        case 1:
            CURVED_FADE();
            break;
        }
        if (OUTSIDE(1680.0, -400.0, 1360.0f, -400.0)) RETIRE();
        if (advance_frame()) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(1)) RETIRE();
        if (RETURN_ON_ENTRY_PHASE(2)) RETIRE();
        return;

    case 856:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            {
                float pkt[3];
                pkt[0] = RND(360);
                pkt[1] = RND(50) * D(0.01f) + 5.0;
                pkt[2] = 1;
                spawn_unparented(856, (30.0 + x_ec) - RND(60), (y_f0 + 30.0) - RND(60), facing_104, 1, reinterpret_cast<const unsigned *>(pkt), 3);
            }
            if (time_counter_144 % 2 == 0) {
                float pkt[3];
                pkt[0] = params_340[0];
                pkt[1] = 0;
                pkt[2] = 4;
                SPAWN(856, 1, pkt);
            }
            if (has_crossed_stage_surface_while_descending() == 0) {
                y_f0 += velocity_y_f8;
                break;
            }
            owner_348->publish_battle_layout_scalar(5);
            owner_348->dispatch_character_wave_handle(54);
            {
                float p[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    p[0] = -RND(160) - 10.0;
                    p[1] = RND(200) * D(0.01f) + 20.0;
                    p[2] = 1;
                    SPAWN(856, 1, p);
                }
                p[0] = 0;
                p[1] = 0;
                p[2] = 2;
                SPAWN(856, -1, p);
            }
            RETIRE();
        }
        case 1:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= word_364) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GE(5);
            }
            STEP();
            break;
        case 2:
        case 4:
            EXPANDING_TAIL();
            break;
        case 3:
            params_340[1] *= D(0.95f);
            MOVE();
            rotation_12c += field_374;
            field_374 *= D(0.95f);
            SCALE(scale_x_11c + D(0.005f));
            FADE_GE(5);
            STEP();
            break;
        }
        FRAME_EXIT();

    }
    case 861:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            SCALE(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 15) {
                if (time_counter_144 == 15) {
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 1;
                    SPAWN(861, 1, pkt);
                }
                FADE_GE(10);
            }
            break;
        }
        case 1: {
            float pkt[3];
            advance_six(0);
            if (time_counter_144 >= 4) byte_184 = 0;
            if (field_370 != 0.0) {
                scale_x_11c = 1.0 - field_370;
                field_370 *= 0.75;
                if (field_370 <= 0.01f) {
                    field_370 = 0;
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 2;
                    SPAWN(861, 1, pkt);
                    pkt[2] = 3;
                    SPAWN(861, 1, pkt);
                }
            } else {
                FADE_GE(10);
            }
            break;
        }
        case 2: {
            field_370 += 2.0;
            field_370 += (1.0 - scale_x_11c) * 10.0;
            set_sprite_uv_size(0, field_370);
            if (time_counter_144 >= 480 || target_170->word_174 <= 0) word_364 = 1;
            if (word_364 == 0) {
                if (fabsf(x_ec - target_170->x_ec) <= 100.0) target_170->field_4dc = 0.1f;
            } else {
                FADE_GE(5);
                scale_x_11c *= D(0.98f);
            }
            break;
        }
        case 3: {
            field_370 += 8.0;
            field_370 += (1.0 - scale_x_11c) * 30.0;
            set_sprite_uv_size(0, field_370);
            if (time_counter_144 >= 180) {
                FADE_GE(5);
                scale_x_11c *= D(0.98f);
            }
            break;
        }
        case 4:
            EXPANDING_TAIL();
            break;
        }
        FRAME_EXIT();

    }
    case 900:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            if (owner_348->word_174 <= 0) {
                float pkt[3];
                for (float n = 0; n < 4.0f; n += 1.0) {
                    pkt[0] = RND(360);
                    pkt[1] = RND(10) + 6.0;
                    pkt[2] = 1;
                    SPAWN(900, 1, pkt);
                }
                RETIRE();
            }
            if (color_a_113 < 245) color_a_113 += 10;
            else color_a_113 = 255;
            velocity_y_f8 = lookup_orientation_sine_quantized_abs(time_counter_144 * 4.0) * field_370;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144 * 6.0) * D(0.2f) + 1.0);
            {
                double facing = facing_104;
                x_ec = static_cast<float>(x_ec + facing * velocity_x_f4);
                y_f0 = velocity_y_f8 + y_f0;
            }
            if (owner_348->action_id_13c == 711 && owner_348->word_730 == 1) word_364 = 1;
            if (word_364 == 1) {
                ++word_366;
                if (word_366 >= params_340[1] * 2.0f) {
                    byte_184 = 1;
                    select_sequence(2);
                    float pkt[3];
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 3;
                    color_a_113 = 255;
                    SPAWN(900, 1, pkt);
                    if (g_battle_difficulty == 3) {
                        for (float n = 0; n < 4.0f; n += 1.0) {
                            pkt[0] = RND(360);
                            pkt[1] = RND(16) + 6.0;
                            pkt[2] = 4;
                            SPAWN(900, 1, pkt);
                        }
                    }
                    RESET_MOTION_RETURN();
                }
            }
            break;
        }
        case 1:
            params_340[1] -= 0.5;
            if (params_340[1] <= D(0.2f)) params_340[1] = 0.2f;
            MOVE();
            FADE_GE(10);
            STEP();
            break;
        case 2:
            if (time_counter_144 < 60) {
                advance_six(0);
            } else {
                byte_184 = 0;
                SCALE(scale_x_11c * D(0.95f));
                FADE_GE(10);
            }
            break;
        case 3:
            SCALE(scale_x_11c + D(0.3f));
            FADE_GE(20);
            break;
        case 4:
            field_370 *= D(0.7f);
            if (field_370 <= 0.25f) field_370 = 0.25f;
            turn_heading(0, 0.5f, 100);
            motion_004.set_components(params_340[0], params_340[1] * field_370);
            advance_six(2);
            if (byte_184 <= 0 || owner_348->word_174 <= 0 || time_counter_144 >= 180) word_364 = 1;
            if (word_364 == 1) {
                byte_184 = 0;
                FADE_GE(10);
            }
            STEP();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -200.0)) RETIRE();
            break;
        case 5:
            params_340[1] -= 0.5;
            if (params_340[1] <= D(0.2f)) params_340[1] = 0.2f;
            MOVE();
            FADE_GE(10);
            STEP();
            break;
        case 6:
            SCALE(scale_x_11c + 0.5);
            FADE_GT(8);
            break;
        }
        FRAME_EXIT();

    }
    case 901:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            float pkt[3];
            SCALE(scale_x_11c * D(0.9f));
            if (time_counter_144 >= 15) {
                if (time_counter_144 == 15) {
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 1;
                    SPAWN(901, 1, pkt);
                }
                FADE_GE(10);
            }
            break;
        }
        case 1: {
            float pkt[3];
            advance_six(0);
            if (time_counter_144 >= 4) byte_184 = 0;
            if (field_370 != 0.0) {
                scale_x_11c = (1.0 - field_370) * 2.0;
                field_370 *= 0.75;
                if (field_370 <= 0.01f) {
                    field_370 = 0;
                    pkt[0] = 0;
                    pkt[1] = 0;
                    pkt[2] = 2;
                    SPAWN(901, 1, pkt);
                    pkt[2] = 3;
                    SPAWN(901, 1, pkt);
                }
            } else {
                FADE_GE(10);
            }
            break;
        }
        case 2: {
            field_370 += 2.0;
            field_370 += (2.0 - scale_x_11c) * 10.0;
            set_sprite_uv_size(0, field_370);
            if (owner_348->action_id_13c != 720) word_364 = 1;
            if (word_364 == 1) {
                FADE_GE(5);
                scale_x_11c *= D(0.98f);
            } else if (fabsf(x_ec - target_170->x_ec) <= scale_x_11c * 100.0) {
                target_170->field_4dc = 0.1f;
            }
            break;
        }
        case 3: {
            field_370 += 8.0;
            field_370 += (2.0 - scale_x_11c) * 30.0;
            set_sprite_uv_size(0, field_370);
            if (owner_348->action_id_13c != 720) word_364 = 1;
            if (word_364 == 1) {
                FADE_GE(5);
                scale_x_11c *= D(0.98f);
            }
            break;
        }
        case 4:
            EXPANDING_TAIL();
            break;
        case 5:
            break;
        case 6:
            params_340[1] *= D(0.95f);
            MOVE();
            rotation_12c += field_374;
            field_374 *= D(0.95f);
            SCALE(scale_x_11c + D(0.005f));
            FADE_GE(5);
            STEP();
            break;
        case 7:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= word_364) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GE(5);
            }
            STEP();
            break;
        case 8:
            SCALE(scale_x_11c + field_370);
            field_370 *= D(0.85f);
            if (time_counter_144 >= 6) FADE_GT(5);
            break;
        case 9:
            SCALE(scale_x_11c * D(0.98f));
            if (time_counter_144 >= 6) FADE_GT(5);
            break;
        case 10: {
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(50) * D(0.01f) + 5.0;
            pkt[2] = 6;
            SPAWN(901, 1, pkt);
            if (has_crossed_stage_surface_while_descending() != 0) {
                owner_348->dispatch_character_wave_handle(54);
                float p[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    p[0] = -RND(160) - 10.0;
                    p[1] = RND(200) * D(0.01f) + 20.0;
                    p[2] = 7;
                    SPAWN(901, 1, p);
                }
                p[0] = 0;
                p[1] = 0;
                p[2] = 8;
                SPAWN(901, -1, p);
                p[2] = 9;
                SPAWN(901, -1, p);
                RETIRE();
            }
            y_f0 += velocity_y_f8;
            break;
        }
        case 11: {
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(50) * D(0.01f) + 5.0;
            pkt[2] = 6;
            SPAWN(901, 1, pkt);
            if (has_crossed_stage_surface_while_descending() != 0) {
                owner_348->dispatch_character_wave_handle(54);
                float p[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    p[0] = -RND(160) - 10.0;
                    p[1] = RND(200) * D(0.01f) + 20.0;
                    p[2] = 7;
                    SPAWN(901, 1, p);
                }
                p[0] = 0;
                p[1] = 0;
                p[2] = 8;
                SPAWN(901, -1, p);
                p[2] = 9;
                SPAWN(901, -1, p);
                RETIRE();
            }
            y_f0 += velocity_y_f8;
            break;
        }
        case 12: {
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(50) * D(0.01f) + 5.0;
            pkt[2] = 6;
            SPAWN(901, 1, pkt);
            if (has_crossed_stage_surface_while_descending() != 0) {
                owner_348->dispatch_character_wave_handle(54);
                float p[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    p[0] = -RND(160) - 10.0;
                    p[1] = RND(200) * D(0.01f) + 20.0;
                    p[2] = 7;
                    SPAWN(901, 1, p);
                }
                p[0] = 0;
                p[1] = 0;
                p[2] = 8;
                SPAWN(901, -1, p);
                p[2] = 9;
                SPAWN(901, -1, p);
                RETIRE();
            }
            y_f0 += velocity_y_f8;
            break;
        }
        case 13: {
            float pkt[3];
            pkt[0] = RND(360);
            pkt[1] = RND(50) * D(0.01f) + 5.0;
            pkt[2] = 6;
            SPAWN(901, 1, pkt);
            if (has_crossed_stage_surface_while_descending() != 0) {
                owner_348->dispatch_character_wave_handle(54);
                float p[3];
                for (float n = 0; n < 8.0f; n += 1.0) {
                    p[0] = -RND(160) - 10.0;
                    p[1] = RND(200) * D(0.01f) + 20.0;
                    p[2] = 7;
                    SPAWN(901, 1, p);
                }
                p[0] = 0;
                p[1] = 0;
                p[2] = 8;
                SPAWN(901, -1, p);
                p[2] = 9;
                SPAWN(901, -1, p);
                RETIRE();
            }
            y_f0 += velocity_y_f8;
            break;
        }
        }
        FRAME_EXIT();

    }
    case 902:
    {
        if (field_180 == 5) RETIRE();
        switch (sequence_index_13e) {
        case 0: {
            advance_six(0);
            advance_phase(1);
            if (byte_184 <= 0 || owner_348->word_174 <= 0 || time_counter_144 >= word_364) {
                float pkt[3];
                for (float n = 0; n < 4.0f; n += 1.0) {
                    pkt[0] = n * 90.0 + RND(40);
                    pkt[1] = RND(150) * D(0.01f) + 15.0;
                    pkt[2] = 1;
                    SPAWN(902, 1, pkt);
                }
                RETIRE();
            }
            MOVE();
            STEP();
            break;
        }
        case 1:
            params_340[1] *= D(0.9f);
            MOVE();
            if (time_counter_144 >= word_364) {
                SCALE(scale_x_11c * D(0.98f));
                FADE_GE(5);
            }
            STEP();
            break;
        case 2:
            SCALE(scale_x_11c + D(0.15f));
            FADE_GE(10);
            break;
        case 3:
            SCALE(scale_x_11c * D(0.95f));
            FADE_GE(5);
            break;
        }
        FRAME_EXIT();

    }
    case 930:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += 2.0;
            if (word_364 == 0) {
                if (color_a_113 <= 235) {
                    color_a_113 += 20;
                } else {
                    color_a_113 = 255;
                    word_364 = 1;
                }
            }
            if (word_364 <= 1) {
                SCALE(scale_x_11c + D(0.005f));
                if (owner_348->action_id_13c != 732 || owner_348->word_738 == 1) {
                    word_364 = 2;
                    return;
                }
                if (params_340[1] == 0.0) {
                    x_ec = owner_348->x_ec;
                    y_f0 = owner_348->y_f0 + 100.0;
                }
                if (params_340[1] == 1.0) {
                    x_ec = target_170->x_ec;
                    y_f0 = target_170->y_f0 + 100.0;
                }
            }
            if (word_364 == 2) {
                SCALE(scale_x_11c + D(0.05f));
                FADE_GE(10);
            }
            break;
        case 1:
            if (frame_index_140 == 0) {
                SCALE(scale_x_11c + D(0.2f));
            } else {
                scale_x_11c += D(0.02f);
                scale_y_120 *= D(0.95f);
                FADE_GE(10);
            }
            break;
        case 2:
            SCALE(scale_x_11c + D(0.3f));
            FADE_GT(10);
            break;
        case 3:
            MOVE();
            params_340[1] *= D(0.9f);
            SCALE(scale_x_11c * D(0.99f));
            FADE_GT(10);
            STEP();
            break;
        }
        FRAME_EXIT();

    case 980:
        update_ping_pong_motion();
        FRAME_EXIT();

    case 990:
        x_ec = owner_348->x_ec - facing_104 * 82;
        y_f0 = owner_348->y_f0 + 132.0;
        if (owner_348->action_id_13c != 600 || owner_348->sequence_index_13e != 1) RETIRE();
        FRAME_EXIT();

    case 999:
        switch (sequence_index_13e) {
        case 0:
        case 1:
            owner_348->x_ec = x_ec;
            if (x_ec > 1480.0f || x_ec < -200.0) RETIRE();
            if (sequence_index_13e >= 1) velocity_y_f8 -= field_100;
            break;
        case 2:
            velocity_y_f8 -= D(0.35f);
            if (D(velocity_y_f8) + y_f0 <= stage_surface_height()) {
                owner_348->word_78c = 1;
                y_f0 = stage_surface_height();
                velocity_x_f4 = 0;
                velocity_y_f8 = 0;
                field_100 = 0;
                select_sequence(3);
                return;
            }
            break;
        case 4:
            if (owner_348->word_78e == 1) {
                next_sequence_block();
                facing_104 = 1;
                return;
            }
            break;
        case 5:
        case 6:
            if (sequence_index_13e >= 6) velocity_y_f8 -= field_100;
            break;
        }
        x_ec += facing_104 * velocity_x_f4;
        y_f0 = velocity_y_f8 + y_f0;
        if (advance_frame()) retire();
        if (RETURN_ON_ENTRY_PHASE(1)) {
            velocity_x_f4 = 15.0f;
            velocity_y_f8 = 15.0f;
            field_100 = 0.2f;
        }
        if (RETURN_ON_ENTRY_PHASE(6)) {
            velocity_x_f4 = 15.0f;
            velocity_y_f8 = 15.0f;
            field_100 = 0.2f;
        }
        return;

    default:
        advance_frame();
        return;
    }
}

} // namespace th105
