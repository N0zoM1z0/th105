// Canonical exact JP1.06a 0x0064CD50 TenshiObject slot +0x28 action-state update root.
// Evidence: docs/TENSHI_OBJECT_UPDATE_2026_10_25.md.

#include "TenshiObjectUpdate.hpp"
#include "battle/GlobalBattlePairState.hpp"

#include <math.h>

namespace th105 {

#define D(v) static_cast<double>(v)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_340[0], params_340[1])
#define STEP() do { x_ec += facing_104 * velocity_x_f4; y_f0 += velocity_y_f8; } while (0)
#define SCALE(v) scale_y_120 = scale_x_11c = static_cast<float>(v)
#define FADE(t, d) do { if (color_a_113 >= (t)) color_a_113 -= (d); else { retire(); return; } } while (0)
#define FADEGT(t, d) do { if (color_a_113 > (t)) color_a_113 -= (d); else { retire(); return; } } while (0)
#define ENTRY(n) (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == (n))
#define OUTSIDE(xh, xl, yh, yl) (x_ec > (xh) || x_ec < (xl) || y_f0 > (yh) || y_f0 < (yl))
#define PACKET(p, a, b, c) do { (p)[0] = (a); (p)[1] = (b); (p)[2] = (c); } while (0)
#define SPAWN(a, l, p) spawn_unparented((a), x_ec, y_f0, static_cast<unsigned char>(facing_104), (l), reinterpret_cast<const unsigned *>(p), 3)

void TenshiObjectUpdateView::update_action_state()
{
    float fill_x;
    float p12[3], p24[3], p36[3], p48[3], p60[3], p72[3], p84[3], p96[3], p108[3], p120[3], p132[3], p144[3], p156[3], p168[3], p180[3], p192[3], p204[3], p216[3], p228[3], p244[4], p256[3], p268[3], p280[3], p292[3], p304[3], p316[3], p328[3], p340[3], p352[3], p364[3], p384[5], p396[3], p408[3], p420[3], p432[3], p444[3], p456[3], p468[3], p480[3], p492[3], p504[3], p520[4], p532[3], p544[3], p556[3], p568[3], p584[4], p596[3], p608[3], p620[3], p632[3], p644[3], p656[3];
    switch (action_id_13c) {
    case 800:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 1, 4)) {
                retire();
                return;
            }
            MOVE();
            rotation_12c = params_340[0];
            if (field_180 != 0) {
                next_sequence_block();
                float vx = RND(50)*D(0.1f);
                velocity_x_f4 = -vx-2.0;
                float vy = RND(50)*D(0.1f);
                velocity_y_f8 = vy+4.0;
                return;
            }
            STEP();
            break;
        case 1:
            velocity_y_f8 -= D(0.4f);
            rotation_12c += 12.0;
            FADEGT(10, 10);
            STEP();
            break;
        case 2:
            SCALE(scale_x_11c-D(0.005f));
            if (frame_index_140 >= 1) {
                FADEGT(20, 20);
                color_r_112 -= 20;
                color_g_111 -= 20;
            }
            break;
        case 3:
            field_370 += 6.0;
            if (field_370 > 90.0f) field_370 = 90;
            SCALE((lookup_orientation_cosine_quantized_abs(field_370)*D(0.2f)+D(0.01f))+scale_x_11c);
            FADEGT(10, 10);
            color_r_112 -= 10;
            color_g_111 -= 10;
            break;
        case 4:
            if (emit_repeated(0, 2, 5)) {
                retire();
                return;
            }
            MOVE();
            params_340[1] += 2.0;
            if (params_340[1] >= 17.5f) params_340[1] = 17.5f;
            rotation_12c = params_340[0];
            if (field_180 != 0) {
                advance_six(15);
                if (byte_184 > 0) {
                    params_340[1] = 3;
                    if (word_364 >= 5) {
                        word_364 = 0;
                        field_180 = 0;
                        if (byte_184 <= 3) {
                            short frame = frame_index_140;
                            next_sequence_block();
                            set_sequence_frame(frame);
                            return;
                        }
                    }
                    ++word_364;
                } else {
                    if (color_a_113 >= 10) {
                        params_340[1] = 1;
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            break;
        case 5:
            if (emit_repeated(0, 2, 5)) {
                retire();
                return;
            }
            MOVE();
            params_340[1] += 2.0;
            if (params_340[1] >= 17.5f) params_340[1] = 17.5f;
            rotation_12c = params_340[0];
            if (field_180 != 0) {
                advance_six(15);
                if (byte_184 > 0) {
                    params_340[1] = 3;
                    if (word_364 >= 5) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                    ++word_364;
                } else {
                    if (color_a_113 >= 10) {
                        params_340[1] = 1;
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            break;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1260.0f || y_f0 < -200.0) {
            retire();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 801:
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            advance_six(5);
            if (byte_184 <= 0) {
                PACKET(p456, 0, 0, 1);
                SPAWN(801, 1, p456);
                p456[2] = 2;
                SPAWN(801, 1, p456);
                p456[2] = 3;
                for (int count = 0; count < 6; ++count) {
                    p456[0] = RND(360);
                    p456[1] = RND(10)+5.0;
                    SPAWN(801, 1, p456);
                }
                {
                    retire();
                    return;
                }
            }
            if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 > 960.0 || y_f0 < -200.0) {
                retire();
                return;
            }
            break;
        case 1:
            SCALE(scale_x_11c+D(0.1f));
            FADE(15, 15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 2:
            SCALE(scale_x_11c*D(0.85f));
            FADE(15, 15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 3:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= 20) {
                FADE(10, 10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        case 4:
            if (word_364 == 0) {
                short owner_action = owner_348->action_id_13c;
                if (owner_action != 410 && owner_action != 411 && owner_action != 414 && owner_action != 415) {
                    word_364 = 2;
                    return;
                }
                MOVE();
                params_340[1] -= 3.0;
                if (params_340[1] < 0.0) {
                    params_340[1] = 0;
                    word_364 = 1;
                    for (float n = 0; n < 10.0f; n += 1.0) {
                        p584[3] = n*36.0+18.0;
                        p584[0] = lookup_orientation_sine_quantized_abs(p584[3])*10.0;
                        double c = lookup_orientation_cosine_quantized_abs(p584[3]);
                        p584[1] = c+c+20.0;
                        p584[2] = 0;
                        if (!(p584[3] <= 90.0f) && !(p584[3] >= 270.0f)) {
                            spawn_unparented(801, (lookup_orientation_cosine_quantized_abs(-p584[3])*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-p584[3])*45.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p584), 3);
                        } else {
                            spawn_unparented(801, (lookup_orientation_cosine_quantized_abs(-p584[3])*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-p584[3])*45.0+y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p584), 3);
                        }
                        p584[2] = 2;
                        if (!(p584[3] <= 90.0f) && !(p584[3] >= 270.0f)) {
                            spawn_unparented(801, (lookup_orientation_cosine_quantized_abs(-p584[3])*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-p584[3])*45.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p584), 3);
                        } else {
                            spawn_unparented(801, (lookup_orientation_cosine_quantized_abs(-p584[3])*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-p584[3])*45.0+y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p584), 3);
                        }
                    }
                    owner_348->dispatch_character_wave_handle(1);
                    return;
                }
                field_370 += facing_104*velocity_x_f4;
                field_374 += velocity_y_f8;
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
            }
            if (word_364 == 1) {
                short owner_action = owner_348->action_id_13c;
                if (owner_action != 410 && owner_action != 411 && owner_action != 414 && owner_action != 415) {
                    word_364 = 2;
                    return;
                }
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
                velocity_y_f8 = velocity_x_f4 = 0;
                if ((owner_348->action_id_13c == 410 || owner_348->action_id_13c == 411 || owner_348->action_id_13c == 414 || owner_348->action_id_13c == 415) && owner_348->sequence_index_13e == 3) word_364 = 2;
            }
            if (word_364 == 2) {
                velocity_y_f8 = velocity_x_f4 = 0;
                FADE(10, 10);
            }
            break;
        }
        STEP();
        if (advance_frame()) { retire(); return; }
        return;
    case 810:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                MOVE();
                signed char level = owner_348->byte_604;
                int limit = 20;
                if (level >= 2) limit = 25;
                if (level >= 4) limit = 35;
                if (time_counter_144 >= limit) {
                    retire();
                    return;
                }
                if (time_counter_144%5 == 0) {
                    PACKET(p644, RND(20)-75.0, 20, 1);
                    double surface = stage_surface_height();
                    spawn_unparented(810, RND(40)+x_ec, (surface-RND(50))-25.0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p644), 3);
                    owner_348->dispatch_character_wave_handle(10);
                    p644[2] = 6;
                    spawn_unparented(810, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p644), 3);
                    p644[1] = 20;
                    p644[2] = 5;
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        p644[0] = RND(360);
                        if (p644[0] >= 0.0 && p644[0] <= 180.0f) spawn_unparented(810, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p644), 3);
                        else spawn_unparented(810, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p644), 3);
                    }
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        PACKET(p644, -RND(90)-45.0, RND(10)+8.0, RND(3)+2.0);
                        spawn_unparented(810, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p644), 3);
                    }
                }
                STEP();
                break;
            }
        case 1:
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = stage_surface_height();
            velocity_y_f8 -= 3.0;
            velocity_x_f4 -= 0.5;
            if (velocity_x_f4 < 0.25f) velocity_x_f4 = 0.25f;
            if (velocity_y_f8 < -0.25f) velocity_y_f8 = -0.25f;
            if (time_counter_144 >= 20) {
                if (color_a_113 >= 5) color_a_113 -= 5;
                else retire();
            }
            STEP();
            break;
        case 2:
        case 3:
        case 4:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.25;
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (time_counter_144 >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame()) {
            retire();
            return;
        }
        return;
    case 811:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 2:
        case 3:
        case 4:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.25;
            if (velocity_y_f8 < 0.0) {
                if (y_f0 <= stage_surface_height()) velocity_y_f8 *= -0.75;
            }
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (time_counter_144 >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 815:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                aux_154->field_e8 = x_ec;
                aux_154->field_ec = stage_surface_height();
                velocity_y_f8 -= 0.5;
                if (y_f0 <= stage_surface_height()) {
                    y_f0 = stage_surface_height();
                    velocity_y_f8 = velocity_x_f4 = 0;
                    select_sequence(5);
                    p316[1] = 20;
                    p316[2] = 4;
                    for (float n = 0; n < 8.0f; n += 1.0) {
                        p316[0] = n*45.0+RND(30);
                        if (p316[0] >= 0.0 && p316[0] <= 180.0f) spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p316), 3);
                        else spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p316), 3);
                    }
                    publish_layout_scalar(10);
                    owner_348->dispatch_character_wave_handle(12);
                    return;
                }
                STEP();
                break;
            }
        case 1:
        case 2:
        case 3:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.5;
            if (time_counter_144 >= 15) FADE(10, 10);
            STEP();
            break;
        case 4:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 5:
        case 6:
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = stage_surface_height();
            if (((owner_348->action_id_13c == 520 || owner_348->action_id_13c == 521) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) || time_counter_144 >= owner_348->byte_605*20+90) {
                select_sequence(7);
                return;
            }
            STEP();
            break;
        case 7:
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = stage_surface_height();
            velocity_y_f8 = -1;
            FADE(10, 10);
            STEP();
            break;
        }
        if (x_ec > 1380.0f || x_ec < -100.0) {
            retire();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 816:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                if (owner_348->word_82e <= 0 || target_170->word_174 <= 0 || emit_repeated(0, 0, 0)) word_364 = 1;
                params_340[0] -= 3.0;
                if (word_364 == 0) {
                    if (color_a_113 <= 245) color_a_113 += 10;
                    else {
                        byte_184 = 1;
                        color_a_113 = 255;
                    }
                    if (field_180 != 0) field_180 = 0;
                    x_ec = (lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1])*facing_104+owner_348->x_ec;
                    y_f0 = ((lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]*field_370+100.0)-field_374)+owner_348->y_f0;
                    if (static_cast<int>(params_340[0])%360 >= -180) byte_33c = -1;
                    else byte_33c = 1;
                    field_374 *= D(0.95f);
                    if (field_374 <= 0.01f) field_374 = 0;
                    if (owner_348->word_830 == 1) {
                        facing_104 = static_cast<unsigned char>(owner_348->facing_104);
                        owner_348->word_830 = 0;
                        byte_184 = 1;
                        field_180 = 0;
                        select_sequence(1);
                        float direction = -atan2_degrees((target_170->y_f0+100.0)-y_f0, facing_104*(target_170->x_ec-x_ec));
                        params_340[0] = direction;
                        if (params_340[0] >= 45.0f) params_340[0] = 45;
                        if (params_340[0] <= -45.0f) params_340[0] = -45;
                        params_340[1] = 15;
                        color_a_113 = 255;
                        byte_33c = 1;
                        --owner_348->field_834;
                        return;
                    }
                    if (owner_348->word_830 == 2) {
                        facing_104 = static_cast<unsigned char>(owner_348->facing_104);
                        byte_184 = 1;
                        field_180 = 0;
                        select_sequence(2);
                        field_374 = 1;
                        field_378 = owner_348->x_ec;
                        field_37c = owner_348->y_f0+100.0;
                        color_a_113 = 255;
                        byte_33c = 1;
                        --owner_348->field_834;
                        return;
                    }
                } else {
                    owner_348->field_834 = 0;
                    for (int count = 0; count < 3; ++count) {
                        PACKET(p444, RND(360), RND(10)+4.0, 3);
                        SPAWN(816, 1, p444);
                    }
                    for (int count = 0; count < 4; ++count) {
                        PACKET(p444, RND(360), RND(10)+4.0, 4);
                        SPAWN(816, 1, p444);
                    }
                    retire();
                    return;
                }
                break;
            }
        case 1:
            {
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                if (field_180 != 0) {
                    for (int count = 0; count < 3; ++count) {
                        PACKET(p396, RND(360), RND(10)+4.0, 3);
                        SPAWN(816, 1, p396);
                    }
                    for (int count = 0; count < 4; ++count) {
                        PACKET(p396, RND(360), RND(10)+4.0, 4);
                        SPAWN(816, 1, p396);
                    }
                    {
                        retire();
                        return;
                    }
                }
                MOVE();
                STEP();
                if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
                    retire();
                    return;
                }
                break;
            }
        case 2:
            {
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
                params_340[0] -= 10.0;
                advance_six(0);
                if (field_180 != 0) {
                    for (int count = 0; count < 3; ++count) {
                        PACKET(p408, RND(360), RND(10)+4.0, 3);
                        SPAWN(816, 1, p408);
                    }
                    for (int count = 0; count < 4; ++count) {
                        PACKET(p408, RND(360), RND(10)+4.0, 4);
                        SPAWN(816, 1, p408);
                    }
                    {
                        retire();
                        return;
                    }
                }
                motion_004 . set_components(0, 5);
                field_378 += facing_104*velocity_x_f4;
                field_37c += velocity_y_f8;
                field_374 *= D(0.9f);
                field_370 = (1.0-field_374)*0.75+0.25;
                x_ec = (lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1])*facing_104+field_378;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]*field_370+field_37c;
                if (OUTSIDE(1580.0f, -300.0f, 1200.0f, -300.0f)) {
                    retire();
                    return;
                }
                break;
            }
        case 3:
        case 4:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.25;
            if (velocity_y_f8 < 0.0) {
                if (y_f0 <= stage_surface_height()) velocity_y_f8 *= -0.75;
            }
            FADE(10, 10);
            STEP();
            break;
        }
        if (advance_frame()) {
            retire();
            return;
        }
        return;
    case 820:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 4:
            if (related_34c != 0) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->frame_index_140 >= 2) {
                    SCALE(scale_x_11c*D(0.98f));
                    if (scale_x_11c <= 0.5f) {
                        if (color_a_113 < 15) {
                            retire();
                            return;
                        }
                        color_g_111 -= 15;
                        color_b_110 -= 15;
                        color_a_113 -= 15;
                    }
                } else {
                    if (time_counter_144%20 == 0) {
                        PACKET(p168, rotation_12c, 0, 2);
                        spawn_parented(820, x_ec, y_f0, static_cast<unsigned char>(facing_104), static_cast<unsigned char>(byte_33c), reinterpret_cast<const unsigned*>(p168), 3);
                    }
                }
            } else {
                SCALE(scale_x_11c*D(0.9f));
                if (scale_x_11c <= D(0.1f)) {
                    retire();
                    return;
                }
            }
            break;
        case 1:
        case 5:
            if (related_34c != 0) {
                x_ec = related_34c->x_ec+field_370;
                y_f0 = related_34c->y_f0+field_374;
                if (frame_index_140 == 0) {
                    field_378 += D(0.1f);
                    scale_y_120 = field_378*field_37c;
                    if (field_378 >= 1.0) {
                        field_378 = 1;
                        scale_y_120 = field_37c;
                        next_sequence_frame();
                        byte_184 = 1;
                        return;
                    }
                }
                if (frame_index_140 == 1) advance_six(0);
            } else {
                if (frame_index_140 < 2) {
                    set_sequence_frame(2);
                    byte_184 = 0;
                }
            }
            if (frame_index_140 == 2) {
                if (color_g_111 >= 15) {
                    color_g_111 -= 15;
                    color_b_110 -= 15;
                } else {
                    color_g_111 = 0;
                    color_b_110 = 0;
                    FADE(20, 20);
                }
                scale_y_120 *= D(0.95f);
                if (scale_y_120 <= 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (related_34c != 0) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
            }
            SCALE(scale_x_11c+D(0.1f));
            if (color_g_111 >= 15) {
                color_g_111 -= 15;
                color_b_110 -= 15;
            } else {
                color_g_111 = 0;
                color_b_110 = 0;
                FADE(20, 20);
            }
            break;
        case 3:
            if (word_364 == 0) {
                if (owner_348->action_id_13c != 540 && owner_348->action_id_13c != 541) {
                    emit_repeated(0, 3, 5);
                    word_364 = 2;
                    return;
                }
                MOVE();
                params_340[1] -= 3.0;
                if (params_340[1] < 0.0) {
                    params_340[1] = 0;
                    word_364 = 1;
                    return;
                }
                field_370 += facing_104*velocity_x_f4;
                field_374 += velocity_y_f8;
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
            }
            if (word_364 == 1) {
                if (owner_348->action_id_13c != 540 && owner_348->action_id_13c != 541) {
                    emit_repeated(0, 3, 5);
                    word_364 = 2;
                    return;
                }
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
                if (time_counter_144%2 == 0 && field_378 < 180.0f) {
                    PACKET(p544, lookup_orientation_sine_quantized_abs(field_378)*(-3.0), 0, 1);
                    if (owner_348->byte_606 >= 4) p544[2] = 5;
                    if (field_378 <= 90.0f) {
                        spawn_parented(820, (lookup_orientation_cosine_quantized_abs(field_378)*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(field_378)*60.0+y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p544), 3);
                    } else {
                        spawn_parented(820, (lookup_orientation_cosine_quantized_abs(field_378)*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(field_378)*60.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p544), 3);
                    }
                    PACKET(p544, lookup_orientation_sine_quantized_abs(field_378+180.0)*(-3.0), 0, 1);
                    if (owner_348->byte_606 >= 4) p544[2] = 5;
                    if (field_378 <= -90.0f || field_378 >= 90.0f) {
                        spawn_parented(820, (lookup_orientation_cosine_quantized_abs(field_378+180.0)*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(field_378+180.0)*60.0+y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p544), 3);
                    } else {
                        spawn_parented(820, (lookup_orientation_cosine_quantized_abs(field_378+180.0)*20.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(field_378+180.0)*60.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p544), 3);
                    }
                    field_378 += 12.0;
                    owner_348->dispatch_character_wave_handle(13);
                }
            }
            if (word_364 == 2) FADE(10, 10);
            break;
        }
        if (advance_frame()) {
            retire();
            return;
        }
        return;
    case 821:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 1:
            {
                if (owner_348->action_id_13c < 545 || owner_348->action_id_13c > 549) {
                    emit_repeated(0, 2, 5);
                    for (int count = 0; count < 4; ++count) {
                        PACKET(p556, RND(360), RND(10)+4.0, 4);
                        SPAWN(821, 1, p556);
                    }
                    for (int count = 0; count < 5; ++count) {
                        PACKET(p556, RND(360), RND(10)+4.0, 5);
                        SPAWN(821, 1, p556);
                    }
                    for (int count = 0; count < 6; ++count) {
                        PACKET(p556, RND(360), RND(10)+4.0, 6);
                        SPAWN(821, 1, p556);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (color_a_113 <= 235) color_a_113 += 20;
                else color_a_113 = 255;
                if (owner_348->sequence_index_13e <= 1) {
                    x_ec = owner_348->x_ec;
                    { double t = field_370; field_370 = static_cast<float>(t + field_374); }
                    field_374 *= D(0.85f);
                    if (field_374 < 2.0f) field_374 = 2;
                    y_f0 = (field_370+100.0)*params_340[1]+(owner_348->y_f0+100.0);
                }
                if (owner_348->sequence_index_13e == 2) {
                    field_370 = owner_348->x_ec;
                    float delta = y_f0-(owner_348->y_f0+100.0);
                    field_374 = static_cast<float>(fabs(delta));
                    color_a_113 = 255;
                    if (params_340[1] == 1.0) {
                        select_sequence(2);
                        field_378 = -90;
                    } else {
                        select_sequence(3);
                        field_378 = 90;
                    }
                    return;
                }
                break;
            }
        case 2:
        case 3:
            {
                if (emit_repeated(0, 2, 5)) {
                    for (int count = 0; count < 4; ++count) {
                        PACKET(p532, RND(360), RND(10)+4.0, 4);
                        SPAWN(821, 1, p532);
                    }
                    for (int count = 0; count < 5; ++count) {
                        PACKET(p532, RND(360), RND(10)+4.0, 5);
                        SPAWN(821, 1, p532);
                    }
                    for (int count = 0; count < 6; ++count) {
                        PACKET(p532, RND(360), RND(10)+4.0, 6);
                        SPAWN(821, 1, p532);
                    }
                    {
                        retire();
                        return;
                    }
                }
                x_ec = (lookup_orientation_cosine_quantized_abs(-field_378)*field_374)*facing_104+owner_348->x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-field_378)*field_374+(owner_348->y_f0+100.0);
                float delta = (owner_348->y_f0+100.0)-y_f0;
                if (fabs(delta) <= 50.0) {
                    for (int count = 0; count < 4; ++count) {
                        PACKET(p656, RND(360), RND(10)+4.0, 4);
                        SPAWN(821, 1, p656);
                    }
                    for (int count = 0; count < 5; ++count) {
                        PACKET(p656, RND(360), RND(10)+4.0, 5);
                        SPAWN(821, 1, p656);
                    }
                    for (int count = 0; count < 6; ++count) {
                        PACKET(p656, RND(360), RND(10)+4.0, 6);
                        SPAWN(821, 1, p656);
                    }
                    if (params_340[1] == 1.0) {
                        owner_348->publish_layout_scalar(10);
                        owner_348->dispatch_character_wave_handle(15);
                        for (int count = 0; count < 8; ++count) {
                            PACKET(p656, RND(360), RND(10)+4.0, 8);
                            spawn_unparented(821, x_ec, owner_348->y_f0+100.0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p656), 3);
                        }
                        p656[2] = 7;
                        spawn_unparented(821, x_ec, owner_348->y_f0+100.0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p656), 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                advance_six(0);
                field_378 *= 0.75;
                break;
            }
        case 4:
        case 5:
        case 6:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.25;
            if (velocity_y_f8 < 0.0) {
                if (y_f0 <= stage_surface_height()) velocity_y_f8 *= -0.75;
            }
            FADE(10, 10);
            STEP();
            break;
        case 7:
            SCALE(scale_x_11c+D(0.4f));
            FADE(10, 10);
            break;
        case 8:
            MOVE();
            FADE(15, 15);
            scale_y_120 *= D(0.9f);
            scale_x_11c += D(0.1f);
            STEP();
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 825:
        if (field_180 == 5) {
            retire();
            return;
        }
        if (sequence_index_13e == 0) {
            params_340[1] *= D(0.98f);
            MOVE();
            SCALE(scale_x_11c+D(0.005f));
            FADE(8, 8);
            STEP();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 848:
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->action_id_13c != 307) {
                retire();
                return;
            }
            if (owner_348->word_186 == 0) {
                field_370 += 15.0;
                if (field_370 >= 360.0f) field_370 = 0;
            }
            if (!(field_370 >= 0.0) || !(field_370 <= 180.0f)) byte_33c = 1;
            else byte_33c = -1;
            if (owner_348->frame_index_140 >= 7) {
                scale_x_11c *= D(0.85f);
                scale_y_120 += D(0.1f);
                if (scale_x_11c < D(0.05f)) {
                    retire();
                    return;
                }
            } else {
                x_ec = (lookup_orientation_cosine_quantized_abs(field_370)*params_340[1])*facing_104+owner_348->x_ec;
                double y = lookup_orientation_sine_quantized_abs(field_370)*(params_340[1]*0.5)+(owner_348->y_f0+100.0);
                y_f0 = lookup_orientation_cosine_quantized_abs(field_370)*params_340[1]*0.25+y;
            }
            break;
        case 1:
        case 3:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*D(0.15f);
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 2:
            if (word_364 == 0) {
                if (field_370 != 0.0) {
                    field_370 *= D(0.85f);
                    if (field_370 <= 0.01f) field_370 = 0;
                }
                SCALE(1.0-field_370);
                if (owner_348->action_id_13c == 547 || owner_348->action_id_13c == 548) {
                    position_relative(0, 0);
                    if (owner_348->sequence_index_13e == 3 && owner_348->frame_index_140 >= 2) word_364 = 1;
                } else if (owner_348->action_id_13c == 414 || owner_348->action_id_13c == 415) {
                    position_relative(0, 0);
                    if (owner_348->sequence_index_13e == 3 && owner_348->frame_index_140 >= 2) word_364 = 1;
                } else if (owner_348->action_id_13c == 404 || owner_348->action_id_13c == 406) {
                    position_relative(0, 0);
                    if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 >= 15) word_364 = 1;
                } else word_364 = 1;
            } else {
                scale_x_11c += D(0.1f);
                scale_y_120 *= D(0.95f);
                FADEGT(10, 10);
            }
            break;
        }
        if (owner_348->word_186 != 0) return;
        if (advance_frame()) retire();
        if (ENTRY(1)) retire();
        return;
    case 850:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                MOVE();
                if (time_counter_144 >= 80) {
                    retire();
                    return;
                }
                if (time_counter_144%20 == 0) {
                    PACKET(p620, RND(20)-75.0, 20, 1);
                    double surface = stage_surface_height();
                    spawn_unparented(850, RND(10)+x_ec, (surface-RND(50))-25.0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p620), 3);
                    owner_348->dispatch_character_wave_handle(10);
                    p620[2] = 6;
                    spawn_unparented(850, static_cast<float>(facing_104*100)+x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p620), 3);
                    p620[1] = 20;
                    p620[2] = 5;
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        p620[0] = RND(360);
                        if (p620[0] >= 0.0 && p620[0] <= 180.0f) spawn_unparented(850, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p620), 3);
                        else spawn_unparented(850, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p620), 3);
                    }
                    for (float n = 0; n < 5.0f; n += 1.0) {
                        PACKET(p620, -RND(90)-45.0, RND(10)+8.0, RND(3)+2.0);
                        spawn_unparented(850, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p620), 3);
                    }
                }
                STEP();
                break;
            }
        case 1:
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = stage_surface_height();
            velocity_y_f8 -= 3.0;
            velocity_x_f4 -= 0.5;
            if (velocity_x_f4 < 0.25f) velocity_x_f4 = 0.25f;
            if (velocity_y_f8 < -0.25f) velocity_y_f8 = -0.25f;
            if (time_counter_144 >= 20) {
                if (color_a_113 >= 5) color_a_113 -= 5;
                else retire();
            }
            STEP();
            break;
        case 2:
        case 3:
        case 4:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.25;
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (time_counter_144 >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame()) {
            retire();
            return;
        }
        return;
    case 851:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c-D(0.005f));
            params_340[1] *= D(0.85f);
            FADE(5, 5);
            color_g_111 -= 5;
            color_b_110 -= 5;
            if (params_340[1] <= D(0.1f)) params_340[1] = 0;
            if (time_counter_144 == 5) {
                if (params_340[1] != 0.0) {
                    PACKET(p84, 0, params_340[1], 0);
                    spawn_unparented(851, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p84), 3);
                } else {
                    PACKET(p596, 0, 0, 1);
                    spawn_unparented(851, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p596), 3);
                    p596[2] = 2;
                    spawn_unparented(851, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p596), 3);
                    p596[2] = 3;
                    spawn_unparented(851, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p596), 3);
                    p596[2] = 4;
                    spawn_unparented(851, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p596), 3);
                    for (int count = 0; count < 12; ++count) {
                        PACKET(p596, RND(360), RND(25)+10.0, 5);
                        spawn_unparented(851, x_ec, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p596), 3);
                    }
                }
            }
            break;
        case 1:
            SCALE(scale_x_11c+D(0.1f));
            FADE(10, 10);
            color_g_111 -= 10;
            color_b_110 -= 10;
            break;
        case 2:
            SCALE(scale_x_11c+D(0.005f));
            if (time_counter_144 >= 30) {
                FADE(10, 10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        case 3:
            SCALE(scale_x_11c*D(0.99f));
            FADE(20, 20);
            color_g_111 -= 20;
            color_b_110 -= 20;
            break;
        case 4:
            SCALE(scale_x_11c+D(0.2f));
            FADE(10, 10);
            color_g_111 -= 10;
            color_b_110 -= 10;
            break;
        case 5:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= 20) {
                FADE(10, 10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 852:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 1:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 2:
            MOVE();
            params_340[1] *= D(0.98f);
            rotation_12c += field_370;
            field_370 *= D(0.98f);
            SCALE(scale_x_11c+D(0.02f));
            FADEGT(4, 4);
            STEP();
            break;
        case 3:
            SCALE(params_340[1]+scale_x_11c);
            params_340[1] *= D(0.92f);
            if (params_340[1] < D(0.05f)) params_340[1] = 0.05f;
            FADEGT(6, 6);
            break;
        case 4:
            if (owner_348->action_id_13c != 602 || owner_348->sequence_index_13e > 1) {
                retire();
                return;
            }
            position_relative(0, 0);
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 853:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->word_174 <= 0 || target_170->word_174 <= 0) {
                retire();
                return;
            }
            if (time_counter_144 == 120) owner_348->publish_layout_scalar(3);
            if (time_counter_144 == 240) {
                owner_348->publish_layout_scalar(7);
                owner_348->dispatch_character_wave_handle(18);
            }
            if (time_counter_144 == 420) {
                owner_348->publish_layout_scalar(10);
                owner_348->dispatch_character_wave_handle(54);
            }
            if (time_counter_144 == 420 || time_counter_144 == 430 || time_counter_144 == 440 || time_counter_144 == 450 || time_counter_144 == 460 || time_counter_144 == 470) {
                double y = target_170->y_f0;
                if (target_170->stage_surface_height() == y) {
                    PACKET(p60, 0, 0, 6);
                    spawn_unparented(853, target_170->x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p60), 3);
                }
            }
            if (time_counter_144 == 420 || time_counter_144 == 440 || time_counter_144 == 460) {
                for (float n = 0; n < 22.0f; n += 1.0) {
                    PACKET(p608, RND(360), 20, 5);
                    spawn_unparented(853, n*60.0+RND(40), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p608), 3);
                }
                for (float n = 0; n < 14.0; n += 1.0) {
                    PACKET(p608, -RND(90)-45.0, RND(10)+5.0, 2);
                    spawn_unparented(853, n*90.0+RND(60), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p608), 3);
                }
                for (float n = 0; n < 10.0f; n += 1.0) {
                    PACKET(p608, -RND(90)-45.0, RND(8)+4.0, 3);
                    spawn_unparented(853, n*120.0+RND(100), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p608), 3);
                }
                for (float n = 0; n < 8.0f; n += 1.0) {
                    PACKET(p608, -RND(90)-45.0, RND(6)+3.0, 4);
                    spawn_unparented(853, n*160.0+RND(120), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p608), 3);
                }
                owner_348->dispatch_character_wave_handle(18);
                owner_348->publish_layout_scalar(10);
            }
            if (time_counter_144 == 480) {
                double y = target_170->y_f0;
                if (target_170->stage_surface_height() == y) {
                    PACKET(p36, 0, 0, 7);
                    spawn_unparented(853, target_170->x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p36), 3);
                }
                for (float n = 0; n < 22.0f; n += 1.0) {
                    PACKET(p632, RND(360), 20, 5);
                    spawn_unparented(853, n*60.0+RND(40), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p632), 3);
                }
                for (float n = 0; n < 14.0; n += 1.0) {
                    PACKET(p632, -RND(90)-45.0, RND(10)+5.0, 2);
                    spawn_unparented(853, n*90.0+RND(60), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p632), 3);
                }
                for (float n = 0; n < 10.0f; n += 1.0) {
                    PACKET(p632, -RND(90)-45.0, RND(8)+4.0, 3);
                    spawn_unparented(853, n*120.0+RND(100), 20.0-RND(40), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p632), 3);
                }
                for (float n = 0; n < 8.0f; n += 1.0) {
                    PACKET(p632, -RND(90)-45.0, RND(6)+3.0, 4);
                    float x = n*160.0+RND(120);
                    float y = 20.0-RND(40);
                    owner_348->factory_658->spawn(0, field_16c, 853, x, y, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p632), 3);
                }
                owner_348->dispatch_character_wave_handle(54);
                owner_348->publish_layout_scalar(20);
                {
                    retire();
                    return;
                }
            }
            break;
        case 2:
        case 3:
        case 4:
            rotation_12c += field_374;
            velocity_y_f8 -= 0.25;
            if (velocity_y_f8 < 0.0) {
                if (y_f0 <= stage_surface_height()) velocity_y_f8 *= -0.75;
            }
            FADE(15, 15);
            STEP();
            break;
        case 5:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 6:
            if (time_counter_144 >= 3) {
                retire();
                return;
            }
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 854:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            advance_six(0);
            scale_x_11c += D(0.1f);
            advance_phase(10);
            MOVE();
            if (time_counter_144%5 == 0) {
                PACKET(p12, params_340[0], 0, 2);
                SPAWN(854, 1, p12);
            }
            if (field_180 != 0) {
                field_370 = 0.1f;
                if (++word_364 >= 5) {
                    word_364 = 0;
                    field_180 = 0;
                }
            } else {
                field_370 += D(0.1f);
                if (field_370 >= 1.0) field_370 = 1;
            }
            if (time_counter_144%3 == 0) {
                PACKET(p24, RND(360), RND(75)*D(0.1f)+5.0, 4);
                double x = x_ec+100.0;
                spawn_unparented(854, x-RND(200), y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p24), 3);
            }
            x_ec += facing_104*velocity_x_f4*field_370;
            y_f0 += velocity_y_f8;
            break;
        case 1:
            scale_y_120 *= D(0.95f);
            scale_x_11c += field_370;
            field_370 *= D(0.95f);
            if (time_counter_144 >= 10) {
                FADE(10, 10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 2:
            scale_x_11c = scale_y_120 = scale_y_120+field_370;
            field_370 *= D(0.9f);
            if (time_counter_144 >= 10) {
                FADE(10, 10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 3:
            {
                rotation_12c += field_374;
                field_374 *= D(0.99f);
                x_ec = (lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1])*facing_104+owner_348->x_ec;
                y_f0 = (owner_348->y_f0+100.0)+lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1];
                params_340[1] *= D(0.95f);
                if (word_364 == 0) {
                    if (color_a_113 <= 245) color_a_113 += 10;
                    else {
                        color_a_113 = 255;
                        word_364 = 1;
                    }
                } else if (params_340[1] <= 75.0f) {
                    FADE(15, 15);
                    color_b_110 -= 15;
                    color_g_111 -= 15;
                }
                break;
            }
        case 4:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < D(0.1f)) params_340[1] = 0.1f;
            STEP();
            if (time_counter_144 >= 10) FADEGT(10, 10);
            break;
        case 5:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4*D(0.15f);
            y_f0 += velocity_y_f8;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 15) FADEGT(5, 5);
            break;
        case 6:
            advance_six(0);
            scale_x_11c += D(0.01f);
            advance_phase(0);
            MOVE();
            if (time_counter_144%2 == 0) {
                PACKET(p192, params_340[0], 0, 2);
                SPAWN(854, 1, p192);
            }
            if (field_180 != 0) {
                field_370 = 0.1f;
                if (++word_364 >= 5) {
                    word_364 = 0;
                    field_180 = 0;
                }
            } else {
                field_370 += D(0.1f);
                if (field_370 >= 1.0) field_370 = 1;
            }
            {
                PACKET(p420, RND(360), RND(75)*D(0.1f)+5.0, 4);
                double x = x_ec+100.0;
                spawn_unparented(854, x-RND(200), y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p420), 3);
            }
            {
                PACKET(p420, static_cast<float>(static_cast<unsigned>(selector_random_roll(90)+135)), RND(75)*D(0.1f)+5.0, 8);
                double x = x_ec+100.0;
                spawn_unparented(854, x-RND(200), y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p420), 3);
            }
            x_ec += facing_104*velocity_x_f4*field_370;
            y_f0 += velocity_y_f8;
            break;
        case 7:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < D(0.1f)) params_340[1] = 0.1f;
            scale_x_11c -= D(0.01f);
            STEP();
            if (time_counter_144 >= 2) FADEGT(10, 10);
            break;
        case 8:
            MOVE();
            params_340[1] *= D(0.8f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            STEP();
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 5) FADEGT(8, 8);
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -100.0)) {
            retire();
            return;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 855:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->action_id_13c != 605) {
                retire();
                return;
            }
            position_relative(0, 0);
            if (owner_348->sequence_index_13e == 4) {
                next_sequence_block();
                return;
            }
            break;
        case 1:
            if (owner_348->action_id_13c != 605) {
                retire();
                return;
            }
            position_relative(0, 0);
            if (owner_348->sequence_index_13e == 4 && owner_348->frame_index_140 >= 3) {
                owner_348->publish_layout_scalar(10);
                for (int count = 0; count < 6; ++count) {
                    PACKET(p568, RND(360), RND(12)+4.0, 2);
                    SPAWN(855, 1, p568);
                }
                for (int count = 0; count < 8; ++count) {
                    PACKET(p568, RND(360), RND(12)+4.0, 3);
                    SPAWN(855, 1, p568);
                }
                for (int count = 0; count < 10; ++count) {
                    PACKET(p568, RND(360), RND(12)+4.0, 4);
                    SPAWN(855, 1, p568);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 2:
        case 3:
        case 4:
            rotation_12c += field_374;
            velocity_y_f8 -= D(0.2f);
            if (time_counter_144 >= 30) FADE(15, 15);
            STEP();
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 856:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->field_838 <= 0) {
                retire();
                return;
            }
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0;
            break;
        case 1:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            break;
        case 2:
            SCALE(scale_x_11c*D(0.98f));
            FADE(10, 10);
            color_g_111 -= 10;
            color_b_110 -= 10;
            break;
        case 3:
            SCALE(scale_x_11c+D(0.2f));
            FADE(6, 6);
            color_g_111 -= 6;
            color_b_110 -= 6;
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 857:
        switch (sequence_index_13e) {
        case 1:
            rotation_12c += field_374;
            field_374 *= D(0.99f);
            MOVE();
            params_340[1] *= D(0.98f);
            if (time_counter_144 >= 15) FADE(10, 10);
            if (OUTSIDE(1380.0f, -100.0, 1080.0f, -280.0f)) {
                retire();
                return;
            }
            break;
        case 3:
        case 4:
            if (word_364 == 0) {
                rotation_12c = params_340[0];
                x_ec = static_cast<float>(facing_104*90)+owner_348->x_ec;
                y_f0 = owner_348->y_f0+130.0;
                if ((owner_348->action_id_13c != 607 && owner_348->action_id_13c != 657) || owner_348->sequence_index_13e >= 2) {
                    word_364 = 1;
                    return;
                }
                if (time_counter_144%2 == 0) {
                    double heading = params_340[0]+30.0;
                    PACKET(p96, heading-RND(60), RND(40)+30.0, 1);
                    SPAWN(857, 1, p96);
                }
                advance_six(0);
                advance_phase(0);
                if (field_180 != 0 && ++word_366 >= 4) {
                    word_366 = 0;
                    field_180 = 0;
                    byte_184 = 1;
                }
            }
            if (word_364 == 1) {
                byte_184 = 0;
                scale_y_120 *= D(0.97f);
                FADE(10, 10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 5:
            if (related_34c != 0) {
                params_340[0] = related_34c->params_340[0];
                if (related_34c->word_364 == 0) {
                    if (time_counter_144%10 == 0) {
                        PACKET(p228, params_340[0], 0, 6);
                        SPAWN(857, 1, p228);
                    }
                } else word_364 = 1;
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (word_364 == 0 && related_34c->word_364 == 1) {
                    word_364 = 1;
                    return;
                }
            } else word_364 = 1;
            if (word_364 == 1) {
                SCALE(scale_x_11c*D(0.98f));
                FADE(10, 10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 6:
            SCALE(scale_x_11c+D(0.4f));
            FADE(10, 10);
            color_b_110 -= 10;
            color_g_111 -= 10;
            break;
        }
        STEP();
        if (advance_frame()) { retire(); return; }
        return;
    case 900:
        switch (sequence_index_13e) {
        case 0:
            if (word_368 < 3 && owner_348->word_174 <= 0) word_364 = 3;
            if (word_364 == 0) {
                if (color_a_113 > 215) color_a_113 = 255;
                else color_a_113 += 40;
                if (scale_x_11c < 1.0) {
                    scale_x_11c += D(0.1f);
                    if (scale_x_11c > 1.0) scale_x_11c = 1;
                }
                if (scale_y_120 > 1.0) {
                    scale_y_120 -= D(0.2f);
                    if (scale_y_120 < 1.0) scale_y_120 = 1;
                }
                if (time_counter_144 >= 20) {
                    SCALE(1);
                    time_counter_144 = 0;
                    velocity_y_f8 = 0;
                    velocity_x_f4 = RND(25)+15.0;
                    owner_348->dispatch_character_wave_handle(11);
                    byte_184 = 1;
                    field_180 = 0;
                    word_364 = 1;
                }
            }
            if (word_364 == 1) {
                if (velocity_x_f4 > 0.0 && (x_ec > 1220.0f || x_ec < 60.0)) {
                    velocity_y_f8 = velocity_x_f4;
                    velocity_x_f4 = 0;
                }
                velocity_x_f4 -= D(0.4f);
                if (velocity_x_f4 < 0.0) velocity_x_f4 = 0;
                velocity_y_f8 -= D(0.4f);
                if (velocity_y_f8 < 0.0) velocity_y_f8 = 0;
                advance_six(0);
                advance_phase(0);
                if (!(velocity_x_f4 < 3.0f) || !(velocity_y_f8 < 3.0f)) {
                    if (time_counter_144%3 == 0) {
                        PACKET(p48, RND(360), RND(40)*D(0.1f)+2.0, 3);
                        double y = y_f0+20.0;
                        double x = 20.0+x_ec;
                        spawn_unparented(900, x-RND(40), y-RND(40), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p48), 3);
                    }
                } else byte_184 = 0;
                if (velocity_x_f4 <= 0.0 && velocity_y_f8 <= 0.0 && ++word_366 >= 45) {
                    word_364 = 2;
                    word_366 = 0;
                }
                STEP();
            }
            if (word_364 == 2) {
                // Native selector-zero/default paths leave the burst controls uninitialized.
                // 653294..6532A7 reloads interval/limit from a scratch home without a source initialization.
                float burst_count;
                int interval, max_bursts, lifetime;
                switch (g_battle_difficulty) {
                case 3:
                    burst_count = 16;
                    interval = 60;
                    lifetime = 300;
                    max_bursts = 5;
                    break;
                case 2:
                    burst_count = 12;
                    interval = 60;
                    lifetime = 240;
                    max_bursts = 4;
                    break;
                case 1:
                    burst_count = 10;
                    lifetime = 180;
                    interval = 60;
                    max_bursts = 2;
                    break;
                case 0:
                    lifetime = 60;
                    break;
                }
                if (time_counter_144%interval == 0 && g_battle_difficulty != 0 && word_368 < max_bursts) {
                    float n = 0;
                    if (0.0 < burst_count) {
                        do {
                            PACKET(p432, (n*360.0)/burst_count, 4, 1);
                            SPAWN(900, 1, p432);
                            n += 1.0;
                        } while (n < burst_count);
                    }
                    PACKET(p432, 0, 0, 2);
                    SPAWN(900, 1, p432);
                    owner_348->dispatch_character_wave_handle(1);
                    ++word_368;
                }
                if (time_counter_144 >= lifetime) word_364 = 3;
            }
            if (word_364 == 3) {
                scale_x_11c *= D(0.95f);
                scale_y_120 += D(0.1f);
                FADE(10, 10);
            }
            break;
        case 1:
            if (word_364 == 0) {
                if (OUTSIDE(1380.0f, -100.0, 1000.0, -200.0)) {
                    retire();
                    return;
                }
                if (field_180 != 0 || owner_348->word_174 <= 0) {
                    word_364 = 1;
                    SCALE(2);
                }
                STEP();
            } else {
                SCALE(scale_x_11c*D(0.95f));
                FADE(10, 10);
            }
            break;
        case 2:
            SCALE(scale_x_11c*D(0.95f));
            FADE(10, 10);
            break;
        case 3:
            rotation_12c += field_370;
            field_370 *= D(0.96f);
            velocity_x_f4 *= D(0.95f);
            velocity_y_f8 += D(0.1f);
            SCALE(scale_x_11c+D(0.01f));
            FADE(10, 10);
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 920:
        switch (sequence_index_13e) {
        case 0:
            y_f0 = stage_surface_height()-field_370;
            field_370 *= D(0.9f);
            if (field_370 <= D(0.05f) && field_370 > 0.0) {
                field_370 = 0;
                time_counter_144 = 0;
            }
            if (field_370 == 0.0 && time_counter_144 >= 30) {
                next_sequence_block();
                velocity_y_f8 = RND(70)+10.0;
                time_counter_144 = 0;
                return;
            }
            break;
        case 1:
            if (time_counter_144 >= 20) byte_184 = 0;
            velocity_y_f8 *= D(0.9f);
            if (velocity_y_f8 <= D(0.05f)) {
                next_sequence_block();
                byte_184 = 0;
                velocity_y_f8 = 0;
                return;
            }
            owner_348->pillar_x_7c4[word_364] = x_ec;
            owner_348->pillar_y_7f4[word_364] = y_f0;
            break;
        case 2:
            owner_348->pillar_x_7c4[word_364] = x_ec;
            owner_348->pillar_y_7f4[word_364] = y_f0;
            if ((owner_348->action_id_13c == 730 && owner_348->sequence_index_13e == 0) || owner_348->word_174 <= 0 || time_counter_144 >= 150) {
                next_sequence_block();
                owner_348->pillar_x_7c4[word_364] = -1;
                owner_348->pillar_y_7f4[word_364] = -1;
                return;
            }
            break;
        case 3:
            FADE(20, 20);
            break;
        case 4:
            {
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
                advance_six(0);
                for (int i = 0;i < 12;++i) {
                    double dy = square_float_value(y_f0-owner_348->pillar_y_7f4[i]);
                    double dx = square_float_value(x_ec-owner_348->pillar_x_7c4[i]);
                    if (dx+dy <= 10000.0) {
                        PACKET(p492, 0, 0, 5);
                        SPAWN(920, 1, p492);
                        p492[2] = 7;
                        SPAWN(920, 1, p492);
                        p492[2] = 6;
                        for (int count = 0; count < 2; ++count) {
                            p492[0] = RND(360);
                            p492[1] = RND(10)+5.0;
                            SPAWN(920, 1, p492);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (byte_184 <= 0 || y_f0 <= stage_surface_height()) {
                    PACKET(p480, 0, 0, 5);
                    SPAWN(920, 1, p480);
                    p480[2] = 7;
                    SPAWN(920, 1, p480);
                    p480[2] = 6;
                    for (int count = 0; count < 2; ++count) {
                        p480[0] = RND(360);
                        p480[1] = RND(10)+5.0;
                        SPAWN(920, 1, p480);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 > 960.0) {
                    retire();
                    return;
                }
                break;
            }
        case 5:
            SCALE(scale_x_11c+D(0.05f));
            FADE(10, 10);
            color_g_111 -= 10;
            color_b_110 -= 10;
            break;
        case 6:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= 5) {
                FADE(10, 10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        case 7:
            SCALE(scale_x_11c*D(0.9f));
            FADE(15, 15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 8:
            if (frame_index_140 == 0) {
                if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 731 || owner_348->sequence_index_13e >= 2) {
                    set_sequence_frame(2);
                    return;
                }
                MOVE();
                params_340[1] -= 3.0;
                if (params_340[1] < 0.0) {
                    params_340[1] = 0;
                    next_sequence_frame();
                    return;
                }
                field_370 += facing_104*velocity_x_f4;
                field_374 += velocity_y_f8;
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
            }
            if (frame_index_140 == 1) {
                if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 731 || owner_348->sequence_index_13e >= 2) {
                    set_sequence_frame(2);
                    return;
                }
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
                int interval;
                switch (g_battle_difficulty) {
                case 3:
                    interval = 1;
                    break;
                case 2:
                    interval = 2;
                    break;
                case 1:
                    interval = 4;
                    break;
                case 0:
                    interval = 10;
                    break;
                }
                if (time_counter_144%interval == 0) {
                    owner_348->dispatch_character_wave_handle(1);
                    PACKET(p292, RND(360), 5, 4);
                    spawn_unparented(920, (lookup_orientation_cosine_quantized_abs(-p292[0])*50.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-p292[0])*50.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p292), 3);
                    field_378 += 4.0;
                }
            }
            if (frame_index_140 == 2) {
                velocity_y_f8 = velocity_x_f4 = 0;
                FADE(10, 10);
            }
            break;
        case 9:
            if (word_364 != 2 && owner_348->word_174 <= 0) word_364 = 2;
            if (word_364 == 0) {
                velocity_x_f4 *= D(0.99f);
                aux_154->field_e8 = x_ec;
                if (velocity_y_f8+y_f0 <= stage_surface_height()) {
                    owner_348->dispatch_character_wave_handle(2);
                    y_f0 = stage_surface_height();
                    word_364 = 2;
                    velocity_y_f8 = velocity_x_f4 = 0;
                    PACKET(p144, owner_348->field_824, RND(70)+10.0, 1);
                    SPAWN(920, 1, p144);
                    if (owner_348->field_824 <= 10.0f) owner_348->field_824 += 1.0;
                    else owner_348->field_824 = 0;
                    return;
                }
            }
            if (word_364 == 2) {
                velocity_x_f4 *= D(0.98f);
                velocity_y_f8 *= D(0.98f);
                SCALE(scale_x_11c*D(0.99f));
                FADE(10, 10);
            }
            break;
        case 10:
            if (word_364 == 0) {
                if (related_34c != 0) {
                    x_ec = related_34c->x_ec;
                    y_f0 = stage_surface_height();
                    if (related_34c->y_f0 >= 255.0) {
                        color_a_113 = 0;
                    } else {
                        color_a_113 = static_cast<unsigned char>(static_cast<int>(255.0-related_34c->y_f0));
                        SCALE(((255.0-related_34c->y_f0)*0.5)/255.0+1.0);
                        if (related_34c->word_364 == 2) {
                            word_364 = 1;
                            break;
                        }
                    }
                }
            } else {
                scale_x_11c += D(0.1f);
                scale_y_120 += D(0.1f);
                FADE(10, 10);
            }
            break;
        default:
            break;
        }
        STEP();
        if (advance_frame()) { retire(); return; }
        return;
    case 930:
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->word_174 <= 0) {
                retire();
                return;
            }
            advance_six(5);
            velocity_y_f8 -= D(0.075f);
            if (byte_184 <= 0 || y_f0 <= stage_surface_height()) {
                PACKET(p504, 0, 0, 1);
                SPAWN(930, 1, p504);
                p504[2] = 3;
                SPAWN(930, 1, p504);
                p504[2] = 2;
                for (int count = 0; count < 9; ++count) {
                    p504[0] = RND(360);
                    p504[1] = RND(10)+5.0;
                    SPAWN(930, 1, p504);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            SCALE(scale_x_11c+D(0.05f));
            FADE(5, 5);
            color_g_111 -= 5;
            color_b_110 -= 5;
            break;
        case 2:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= 20) {
                FADE(10, 10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        case 3:
            SCALE(scale_x_11c*D(0.9f));
            FADE(15, 15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        }
        STEP();
        if (advance_frame()) { retire(); return; }
        return;
    case 940:
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->action_id_13c != 750) {
                retire();
                return;
            }
            position_relative(58, 107);
            if (owner_348->word_738 == 1 && time_counter_144%2 == 0) {
                PACKET(p72, RND(360), RND(600)+100.0, 1);
                spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p72), 3);
            }
            if (owner_348->word_738 == 2 && owner_348->word_732 == 0) {
                owner_348->word_732 = 1;
                time_counter_144 = 0;
                word_364 = 0;
                field_370 = 0;
                PACKET(p244, 0, 0, 14);
                switch (g_battle_difficulty) {
                case 3:
                    p244[3] = 5;
                    break;
                case 2:
                    p244[3] = 4;
                    break;
                case 1:
                    p244[3] = 3;
                    break;
                case 0:
                    p244[3] = 1;
                    break;
                }
                spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p244), 4);
            }
            if (owner_348->word_738 == 3 && owner_348->word_732 == 0) {
                owner_348->word_732 = 1;
                time_counter_144 = 0;
                word_364 = 0;
                field_370 = 0;
                p384[0] = 0;
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50) p384[0] = 45;
                p384[1] = 4;
                if (static_cast<unsigned>(selector_random_roll(100)) <= 50) p384[1] = -4;
                p384[2] = 15;
                p384[3] = 100;
                switch (g_battle_difficulty) {
                case 3:
                    p384[4] = 360;
                    break;
                case 2:
                    p384[4] = 360;
                    break;
                case 1:
                    p384[4] = 300;
                    break;
                case 0:
                    p384[4] = 180;
                    break;
                }
                spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p384), 5);
                owner_348->dispatch_character_wave_handle(13);
            }
            if (owner_348->word_738 == 4) {
                switch (g_battle_difficulty) {
                case 1:
                    turn_heading(0, 0.5f, 100);
                    break;
                case 2:
                    turn_heading(0, 0.75f, 100);
                    break;
                case 3:
                    turn_heading(0, 1, 100);
                    break;
                }
                if (owner_348->word_732 == 0) {
                    owner_348->word_732 = 1;
                    time_counter_144 = 0;
                    word_364 = 0;
                    field_374 = field_370 = 0;
                    word_368 = 360;
                    params_340[0] = -atan2_degrees((target_170->y_f0+100.0)-y_f0, facing_104*(target_170->x_ec-x_ec));
                }
                int spread = word_368;
                float half_spread = spread*0.5;
                double heading = half_spread+params_340[0];
                PACKET(p120, heading-RND(spread), RND(30)+20.0, 8);
                SPAWN(940, 1, p120);
                word_368 = 10;
            }
            if (owner_348->word_738 == 5) {
                turn_heading(0, 0.2f, 100);
                if (owner_348->word_732 == 0) {
                    owner_348->word_732 = 1;
                    time_counter_144 = 0;
                    PACKET(p216, params_340[0], 0, 13);
                    spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p216), 3);
                }
            }
            if (owner_348->word_738 == 6) {
                turn_heading(0, 0.2f, 100);
                if (owner_348->word_732 == 0) {
                    owner_348->word_732 = 1;
                    time_counter_144 = 0;
                    PACKET(p520, params_340[0], 0, 13);
                    spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p520), 3);
                    switch (g_battle_difficulty) {
                    case 2:
                        PACKET(p520, 0, 0, 14);
                        p520[3] = 1;
                        spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p520), 4);
                        break;
                    case 3:
                        PACKET(p520, 0, 0, 14);
                        p520[3] = 2;
                        spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p520), 4);
                        break;
                    }
                }
            }
            rotation_12c -= 23.0;
            break;
        case 1:
            {
                rotation_12c += field_374;
                field_374 *= D(0.99f);
                if (related_34c != 0) {
                    x_ec = (lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1])*facing_104+related_34c->x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+related_34c->y_f0;
                    params_340[1] *= D(0.95f);
                    if (word_364 == 0) {
                        if (color_a_113 <= 245) color_a_113 += 10;
                        else {
                            color_a_113 = 255;
                            word_364 = 1;
                        }
                    } else if (params_340[1] <= 75.0f) {
                        FADE(15, 15);
                        color_b_110 -= 15;
                        color_g_111 -= 15;
                    }
                } else {
                    FADE(30, 30);
                    color_b_110 -= 30;
                    color_g_111 -= 30;
                    return;
                }
                break;
            }
        case 2:
            advance_six(2);
            if (field_180 != 0 || y_f0 <= stage_surface_height() || owner_348->word_174 <= 0 || owner_348->field_74c > 0.0) {
                PACKET(p468, 0, 0, 3);
                SPAWN(940, 1, p468);
                p468[2] = 5;
                SPAWN(940, 1, p468);
                p468[2] = 4;
                for (int count = 0; count < 2; ++count) {
                    p468[0] = RND(360);
                    p468[1] = RND(10)+5.0;
                    SPAWN(940, 1, p468);
                }
                {
                    retire();
                    return;
                }
            }
            if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 > 960.0) {
                retire();
                return;
            }
            break;
        case 3:
            SCALE(scale_x_11c+D(0.05f));
            FADE(5, 5);
            color_g_111 -= 5;
            color_b_110 -= 5;
            break;
        case 4:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= 20) {
                FADE(10, 10);
                color_g_111 -= 10;
                color_b_110 -= 10;
            }
            break;
        case 5:
            SCALE(scale_x_11c*D(0.9f));
            FADE(15, 15);
            color_g_111 -= 15;
            color_b_110 -= 15;
            break;
        case 6:
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (related_34c->frame_index_140 >= 2) SCALE(scale_x_11c*D(0.98f));
            break;
        case 7:
            if (frame_index_140 <= 1 && (owner_348->word_174 <= 0 || owner_348->field_74c > 0.0)) {
                byte_184 = 0;
                set_sequence_frame(2);
                return;
            }
            if (related_34c != 0) {
                if (frame_index_140 == 0) {
                    scale_y_120 += D(0.05f);
                    if (scale_y_120 >= 1.5f) {
                        scale_y_120 = 1.5f;
                        next_sequence_frame();
                        byte_184 = 1;
                        return;
                    }
                }
                if (frame_index_140 == 1) advance_six(0);
            }
            if (frame_index_140 == 2) {
                if (color_g_111 < 10) {
                    retire();
                    return;
                }
                color_g_111 -= 10;
                color_b_110 -= 10;
                color_a_113 -= 10;
                scale_y_120 *= D(0.9f);
            }
            break;
        case 8:
            rotation_12c += field_374;
            field_374 *= D(0.99f);
            MOVE();
            params_340[1] *= D(0.98f);
            if (time_counter_144 >= 15) FADE(10, 10);
            if (OUTSIDE(1380.0f, -100.0, 1080.0f, -280.0f)) {
                retire();
                return;
            }
            break;
        case 9:
        case 10:
            if (related_34c != 0) {
                rotation_12c = params_340[0];
                x_ec = (lookup_orientation_cosine_quantized_abs(-params_340[0])*100.0)*facing_104+related_34c->x_ec;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*100.0+related_34c->y_f0;
            }
            if (word_364 == 0) {
                if (owner_348->word_174 <= 0 || owner_348->field_74c > 0.0 || static_cast<double>(time_counter_144) > params_340[1]) {
                    word_364 = 1;
                    return;
                }
                if (time_counter_144%2 == 0) {
                    double heading = params_340[0]+20.0;
                    PACKET(p204, heading-RND(40), RND(40)+30.0, 8);
                    SPAWN(940, 1, p204);
                }
                advance_six(0);
                advance_phase(0);
                if (field_180 != 0 && ++word_366 >= 4) {
                    word_366 = 0;
                    field_180 = 0;
                    byte_184 = 1;
                }
            }
            if (word_364 == 1) {
                byte_184 = 0;
                scale_y_120 *= D(0.97f);
                FADE(10, 10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 11:
            if (related_34c != 0) {
                params_340[0] = related_34c->params_340[0];
                if (related_34c->word_364 == 0 && time_counter_144%10 == 0) {
                    PACKET(p180, params_340[0], 0, 12);
                    SPAWN(940, 1, p180);
                }
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (word_364 == 0 && related_34c->word_364 == 1) {
                    word_364 = 1;
                    return;
                }
            } else word_364 = 1;
            if (word_364 == 1) {
                SCALE(scale_x_11c*D(0.95f));
                FADE(10, 10);
                color_b_110 -= 10;
                color_g_111 -= 10;
            }
            break;
        case 12:
            SCALE(scale_x_11c+D(0.4f));
            FADE(10, 10);
            color_b_110 -= 10;
            color_g_111 -= 10;
            break;
        case 13:
            turn_heading(0, 0.2f, 100);
            if (time_counter_144 >= 240) {
                retire();
                return;
            }
            break;
        case 14:
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (time_counter_144%10 == 0) {
                if (!(field_370 <= params_340[3])) {
                    retire();
                    return;
                }
                owner_348->dispatch_character_wave_handle(1);
                for (float n = 0; n < 16.0f; n += 1.0) {
                    field_374 = n*22.5-field_370*3.0;
                    p156[0] = field_374+45.0;
                    p156[1] = 6.0-field_370;
                    p156[2] = 2;
                    spawn_unparented(940, (lookup_orientation_cosine_quantized_abs(-field_374)*100.0)*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-field_374)*100.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p156), 3);
                }
                field_370 += 1.0;
            }
            break;
        case 15:
            {
                if (owner_348->word_174 <= 0 || static_cast<double>(time_counter_144) >= params_340[4] || related_34c == 0) {
                    retire();
                    return;
                }
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                int interval;
                switch (g_battle_difficulty) {
                case 3:
                    interval = 4;
                    break;
                case 2:
                    interval = 6;
                    break;
                case 1:
                    interval = 10;
                    break;
                case 0:
                    interval = 20;
                    break;
                }
                if (time_counter_144%interval == 0) {
                    for (float n = 0; n < 4.0f; n += 1.0) {
                        PACKET(p268, n*90.0-params_340[0], params_340[3], 7);
                        spawn_parented(940, (lookup_orientation_cosine_quantized_abs(-p268[0])*params_340[3])*facing_104+x_ec, lookup_orientation_sine_quantized_abs(-p268[0])*params_340[3]+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p268), 3);
                    }
                    params_340[0] += params_340[1];
                    params_340[3] += 6.0;
                }
                break;
            }
        case 18:
            SCALE(scale_x_11c+D(0.35f));
            FADE(10, 10);
            color_b_110 -= 10;
            color_g_111 -= 10;
            break;
        }
        STEP();
        if (advance_frame()) { retire(); return; }
        return;
    case 960:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (g_update_weather != 14) {
                if (color_r_112 <= 250) {
                    color_r_112 += 5;
                    color_g_111 += 5;
                } else {
                    color_r_112 = 255;
                    color_g_111 = 255;
                }
            } else if (color_r_112 >= 133) {
                color_r_112 -= 5;
                color_g_111 -= 5;
            } else {
                color_r_112 = 128;
                color_g_111 = 128;
            }
            if (word_36c == 0) {
                if (owner_348->byte_82c == 0) {
                    if (time_counter_144%8 == 0) {
                        p256[1] = 20;
                        p256[2] = 4;
                        p256[0] = RND(360);
                        if (p256[0] >= 0.0 && p256[0] <= 180.0f) spawn_unparented(815, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p256), 3);
                        else spawn_unparented(815, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p256), 3);
                    }
                    if (velocity_y_f8 > 0.0) velocity_y_f8 = 0;
                    velocity_y_f8 -= 0.25;
                    if (y_f0 <= 0.0) {
                        fill_x = static_cast<float>(sequence_index_13e*160);
                        surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, 0);
                        velocity_y_f8 = y_f0 = 0;
                        if (owner_348->byte_55a == 1) {
                            if (*owner_348->slots_55c.subscript(0) >= 16 && *owner_348->slots_55c.subscript(0) <= 19 && g_battle_stage == 5) {
                                word_36c = 1;
                                return;
                            }
                            {
                                retire();
                                return;
                            }
                        }
                    }
                    {
                        fill_x = static_cast<float>(sequence_index_13e*160);
                        surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, y_f0);
                    }
                    owner_348->terrain_y_7a4[sequence_index_13e] = y_f0;
                } else {
                    aux_154->field_ec = -owner_348->field_828;
                    if (y_f0 < owner_348->terrain_y_7a4[sequence_index_13e]) {
                        if (word_364 == 0) {
                            field_180 = 0;
                            byte_184 = 1;
                            word_364 = 1;
                            p364[1] = 20;
                            p364[2] = 4;
                            for (float n = 0; n < 8.0f; n += 1.0) {
                                p364[0] = n*45.0+RND(30);
                                if (p364[0] >= 0.0 && p364[0] <= 180.0f) spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p364), 3);
                                else spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p364), 3);
                            }
                        }
                        velocity_y_f8 = (owner_348->terrain_y_7a4[sequence_index_13e]-y_f0)*0.5;
                        if (velocity_y_f8 > 60.0) velocity_y_f8 = 60;
                        if (velocity_y_f8 < 1.0) {
                            byte_184 = 0;
                            velocity_y_f8 = 0;
                            word_364 = 0;
                            y_f0 = owner_348->terrain_y_7a4[sequence_index_13e];
                        }
                    } else if (y_f0 > owner_348->terrain_y_7a4[sequence_index_13e]) {
                        if (word_364 == 0) {
                            byte_184 = 0;
                            word_364 = 1;
                            p328[1] = 20;
                            p328[2] = 4;
                            for (float n = 0; n < 8.0f; n += 1.0) {
                                p328[0] = n*45.0+RND(30);
                                if (p328[0] >= 0.0 && p328[0] <= 180.0f) spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p328), 3);
                                else spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p328), 3);
                            }
                        }
                        velocity_y_f8 = (owner_348->terrain_y_7a4[sequence_index_13e]-y_f0)*0.5;
                        if (velocity_y_f8 < -60.0) velocity_y_f8 = -60;
                        if (velocity_y_f8 > -1.0f) {
                            velocity_y_f8 = 0;
                            word_364 = 0;
                            y_f0 = owner_348->terrain_y_7a4[sequence_index_13e];
                        }
                    }
                    x_ec = static_cast<float>(sequence_index_13e*160)+80.0;
                    fill_x = static_cast<float>(sequence_index_13e*160);
                    surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, y_f0);
                }
            }
            if (word_36c == 1) {
                velocity_x_f4 = 0;
                if (owner_348->action_id_13c == 99 && owner_348->sequence_index_13e >= 5) {
                    retire();
                    return;
                }
            }
            break;
        }
        y_f0 += velocity_y_f8;
        if (advance_frame()) {
            retire();
            return;
        }
        return;
    case 961:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (g_update_weather != 14) {
                if (color_r_112 <= 250) {
                    color_r_112 += 5;
                    color_g_111 += 5;
                } else {
                    color_r_112 = 255;
                    color_g_111 = 255;
                }
            } else if (color_r_112 >= 133) {
                color_r_112 -= 5;
                color_g_111 -= 5;
            } else {
                color_r_112 = 128;
                color_g_111 = 128;
            }
            if (owner_348->byte_82c == 0) {
                if (time_counter_144%8 == 0) {
                    p280[1] = 20;
                    p280[2] = 4;
                    p280[0] = RND(360);
                    if (p280[0] >= 0.0 && p280[0] <= 180.0f) spawn_unparented(815, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p280), 3);
                    else spawn_unparented(815, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p280), 3);
                }
                if (velocity_y_f8 > 0.0) velocity_y_f8 = 0;
                velocity_y_f8 -= 0.25;
                if (y_f0 <= 0.0) {
                    fill_x = static_cast<float>(sequence_index_13e*160);
                    surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, 0);
                    {
                        retire();
                        return;
                    }
                }
                {
                    fill_x = static_cast<float>(sequence_index_13e*160);
                    surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, y_f0);
                }
                owner_348->terrain_y_7a4[sequence_index_13e] = y_f0;
            } else {
                if (y_f0 < owner_348->terrain_y_7a4[sequence_index_13e]) {
                    if (word_364 == 0) {
                        field_180 = 0;
                        byte_184 = 1;
                        word_364 = 1;
                        p304[1] = 20;
                        p304[2] = 4;
                        for (float n = 0; n < 8.0f; n += 1.0) {
                            p304[0] = n*45.0+RND(30);
                            if (p304[0] >= 0.0 && p304[0] <= 180.0f) spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p304), 3);
                            else spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p304), 3);
                        }
                    }
                    velocity_y_f8 = (owner_348->terrain_y_7a4[sequence_index_13e]-y_f0)*0.5;
                    if (velocity_y_f8 > 60.0) velocity_y_f8 = 60;
                    if (velocity_y_f8 < 1.0) {
                        byte_184 = 0;
                        velocity_y_f8 = 0;
                        word_364 = 0;
                        y_f0 = owner_348->terrain_y_7a4[sequence_index_13e];
                    }
                } else if (y_f0 > owner_348->terrain_y_7a4[sequence_index_13e]) {
                    if (word_364 == 0) {
                        byte_184 = 1;
                        word_364 = 1;
                        p352[1] = 20;
                        p352[2] = 4;
                        for (float n = 0; n < 8.0f; n += 1.0) {
                            p352[0] = n*45.0+RND(30);
                            if (p352[0] >= 0.0 && p352[0] <= 180.0f) spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p352), 3);
                            else spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p352), 3);
                        }
                    }
                    velocity_y_f8 = (owner_348->terrain_y_7a4[sequence_index_13e]-y_f0)*0.5;
                    if (velocity_y_f8 < -60.0) velocity_y_f8 = -60;
                    if (velocity_y_f8 > -1.0f) {
                        byte_184 = 0;
                        velocity_y_f8 = 0;
                        word_364 = 0;
                        y_f0 = owner_348->terrain_y_7a4[sequence_index_13e];
                    }
                }
                if (y_f0 == 0.0) color_a_113 = 0;
                else color_a_113 = 255;
                x_ec = static_cast<float>(sequence_index_13e*160)+80.0;
                fill_x = static_cast<float>(sequence_index_13e*160);
                surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, y_f0);
            }
            break;
        }
        y_f0 += velocity_y_f8;
        if (advance_frame()) {
            retire();
            return;
        }
        return;
    case 962:
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            if (g_update_weather == 14 && g_battle_stage != 6) {
                if (color_r_112 >= 133) {
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    color_r_112 = 128;
                    color_g_111 = 128;
                }
            } else if (color_r_112 <= 250) {
                color_r_112 += 5;
                color_g_111 += 5;
            } else {
                color_r_112 = 255;
                color_g_111 = 255;
            }
            y_f0 = owner_348->terrain_y_7a4[sequence_index_13e];
            x_ec = static_cast<float>(sequence_index_13e*160)+80.0;
            {
                fill_x = static_cast<float>(sequence_index_13e*160);
                surface_130.fill_stage_surface_range(fill_x, 159.0+fill_x, y_f0);
            }
            if (word_366 == 0) {
                if (owner_348->action_id_13c == 99 && owner_348->word_730 == 0 && time_counter_144%8 == 0) {
                    p340[1] = 20;
                    p340[2] = 4;
                    p340[0] = RND(360);
                    if (p340[0] >= 0.0 && p340[0] <= 180.0f) spawn_unparented(815, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p340), 3);
                    else spawn_unparented(815, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p340), 3);
                }
                if (owner_348->action_id_13c != 99) {
                    word_366 = 1;
                    release_auxiliary();
                }
            }
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 980:
        update_ping_pong_motion();
        if (advance_frame()) { retire(); return; }
        return;
    case 997:
        switch (sequence_index_13e) {
        case 0:
            if (x_ec > g_global_battle_setup_state.viewport_right_64 && facing_104*velocity_x_f4 > 0.0) velocity_x_f4 *= -1.0;
            if (x_ec < g_global_battle_setup_state.viewport_left_5c && facing_104*velocity_x_f4 < 0.0) velocity_x_f4 *= -1.0;
            velocity_y_f8 -= 0.25;
            field_108 = 3;
            field_10c = 45;
            rotation_12c -= 48.0;
            if (y_f0 <= 0.0) {
                rotation_12c = y_f0 = velocity_y_f8 = velocity_x_f4 = 0;
                next_sequence_block();
                owner_348->word_840 = 2;
            }
            STEP();
            break;
        case 2:
            y_f0 = stage_surface_height();
            if (owner_348->action_id_13c == 750) {
                retire();
                return;
            }
            if (owner_348->word_732 == 3 && word_364 == 0) {
                PACKET(p132, -90, 0, 4);
                spawn_parented(997, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p132), 3);
            }
            if (owner_348->word_732 == 2 && time_counter_144%2 == 0) {
                PACKET(p108, -75.0-RND(30), RND(30)+20.0, 3);
                SPAWN(997, 1, p108);
            }
            break;
        case 3:
            rotation_12c += field_374;
            field_374 *= D(0.99f);
            MOVE();
            params_340[1] *= D(0.98f);
            if (time_counter_144 >= 15) FADE(10, 10);
            STEP();
            if (OUTSIDE(1380.0f, -100.0, 1080.0f, -280.0f)) {
                retire();
                return;
            }
            break;
        case 4:
        case 5:
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (owner_348->action_id_13c == 750) {
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) { retire(); return; }
        return;
    case 998:
        if (sequence_index_13e == 0) {
            if (owner_348->action_id_13c > 153 && owner_348->action_id_13c < 158) {
                x_ec = static_cast<float>(facing_104*57)+owner_348->x_ec;
                y_f0 = owner_348->y_f0+60.0;
            }
            if (owner_348->action_id_13c > 149 && owner_348->action_id_13c < 154) {
                x_ec = static_cast<float>(facing_104*57)+owner_348->x_ec;
                y_f0 = owner_348->y_f0+94.0;
            }
            if (owner_348->action_id_13c == 158) {
                x_ec = static_cast<float>(facing_104*57)+owner_348->x_ec;
                y_f0 = owner_348->y_f0+100.0;
            }
            if (owner_348->action_id_13c < 150 || owner_348->action_id_13c > 158) {
                next_sequence_block();
                owner_348->byte_751 = 0;
            }
        }
        if (sequence_index_13e == 1) FADE(10, 10);
        if (advance_frame()) { retire(); return; }
        return;
    default:
        advance_frame();
        return;
    }
}

#undef SPAWN
#undef PACKET
#undef OUTSIDE
#undef ENTRY
#undef FADEGT
#undef FADE
#undef SCALE
#undef STEP
#undef MOVE
#undef RND
#undef D

} // namespace th105
