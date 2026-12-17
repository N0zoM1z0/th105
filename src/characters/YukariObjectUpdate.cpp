// Canonical exact JP1.06a 0x0058DB80 YukariObject slot +0x28 action-state update root.
// Evidence: docs/YUKARI_OBJECT_UPDATE_2026_10_25.md.
#include "characters/YukariObjectUpdate.hpp"
#include "battle/GlobalBattlePairState.hpp"
#include <math.h>
namespace th105 {
#define D(v) static_cast<double>(v)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_340[0],params_340[1])
#define STEP() do {x_ec+=facing_104*velocity_x_f4;y_f0+=velocity_y_f8;}while(0)
#define SCALE(v) scale_y_120=scale_x_11c=static_cast<float>(v)
#define FADE(t,d) do {if(color_a_113>=t)color_a_113-=d;else{retire();return;}}while(0)
#define FADEGT(t,d) do {if(color_a_113>t)color_a_113-=d;else{retire();return;}}while(0)
#define COLORFADE(t,d) do {if(color_a_113>=t){color_a_113-=d;color_r_112-=d;color_g_111-=d;}else{retire();return;}}while(0)
#define ENTRY(n) (time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==n)
#define OUTSIDE(xh,xl,yh,yl) (x_ec>xh || x_ec<xl || y_f0>yh || y_f0<yl)
#define PACKET(p,a,b,c) do{p[0]=a;p[1]=b;p[2]=c;}while(0)
#define SPAWN(a,l,p) spawn_unparented(a,x_ec,y_f0,static_cast<unsigned char>(facing_104),l,reinterpret_cast<const unsigned *>(p),3)
void YukariObjectUpdateView::update_action_state()
{
    float p544[3], p568[3], p556[3], p36[3], p312[3], p448[3], p84[3], p460[3], p60[3], p300[3], p12[3], p144[3], p264[3], p72[3], p240[3], p120[3], p216[3], p24[3], p436[3], p192[3], p96[3], p168[3], p360[4], p344[4], p328[4], p376[4], p48[3], p532[3], p520[3], p288[3], p412[3], p252[3], p228[3], p204[3], p180[3], p592[3], p400[3], p156[3], p472[3], p108[3], p388[3], p580[3];
    float p484[3], p276[3], p132[3], p424[3], p508[3], p496[3];
    switch (action_id_13c) {
    case 800:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (frame_index_140 == 0) {
                if (emit_repeated(0, 0, 2)) {
                    retire();
                    return;
                }
                if (field_180 != 0) {
                    next_sequence_frame();
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
                rotation_12c = params_340[0];
                MOVE();
            }
            if (frame_index_140 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) color_a_113 -= 20;
                else {
                    color_a_113 = 0;
                    retire();
                    return;
                }
            }
            break;
        case 1:
            if (frame_index_140 == 0) {
                if (time_counter_144 == 5) release_auxiliary();
                if (emit_repeated(0, 0, 2)) {
                    retire();
                    return;
                }
                if (field_180 != 0) {
                    next_sequence_frame();
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
                rotation_12c = params_340[0];
                MOVE();
            }
            if (frame_index_140 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) color_a_113 -= 20;
                else {
                    color_a_113 = 0;
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (frame_index_140 == 0) {
                if (time_counter_144 == 5) release_auxiliary();
                if (emit_repeated(0, 0, 2)) {
                    retire();
                    return;
                }
                if (field_180 != 0) {
                    next_sequence_frame();
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
                rotation_12c = params_340[0];
                MOVE();
            }
            if (frame_index_140 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) color_a_113 -= 20;
                else {
                    color_a_113 = 0;
                    retire();
                    return;
                }
            }
            break;
        case 3:
            if (owner_348->action_id_13c == 402 && owner_348->frame_index_140 <= 10) position_relative(0, 0);
            else if (owner_348->action_id_13c == 406 && owner_348->frame_index_140 <= 11)position_relative(0, 30);
            else if (frame_index_140 <= 20) {
                set_sequence_frame(21);
                return;
            }
            break;
        }
        STEP();
        if (OUTSIDE(1380.0f, -100.0, 800.0, -120.0)) {
            retire();
            return;
        }
        if (advance_frame()) retire();
        return;
    case 801:
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            MOVE();
            if (time_counter_144 >= params_340[3]) {
                next_sequence_block();
                SCALE(1.0);
                params_340[0] -= 90.0;
                params_340[1] = 10;
                return;
            }
            break;
        case 1:
            if (time_counter_144 == 0) replace_secondary(991, 5, 20, 1, 2);
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            advance_six(5);
            if (field_180 != 0) {
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                PACKET(p544, RND(360), 0, 3);
                SPAWN(801, 1, p544);
                p544[2] = 4;
                float n = 0;
                do {
                    p544[0] = RND(360);
                    p544[1] = RND(20)+10.0;
                    SPAWN(801, 1, p544);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            params_340[1] += 1.0;
            if (params_340[1] > 30.0) params_340[1] = 30;
            MOVE();
            if (OUTSIDE(1680.0, -400.0, 1400.0f, -520.0f)) {
                retire();
                return;
            }
            break;
        case 2:
            SCALE(scale_x_11c*D(0.98f));
            if (time_counter_144 >= 10) {
                release_secondary();
                COLORFADE(15, 15);
            } else {
                field_370 -= 25.0;
                if (field_370 <= 0.0) field_370 = 0;
                set_secondary_alpha(static_cast<unsigned char>(field_370));
            }
            break;
        case 3:
            scale_x_11c += D(0.3f);
            scale_y_120 += D(0.3f);
            COLORFADE(10, 10);
            break;
        case 4:
            if (time_counter_144 >= 20) COLORFADE(10, 10);
            params_340[1] *= D(0.9f);
            MOVE();
            break;
        case 5:
            if (time_counter_144 == 0) replace_secondary(991, 5, 20, 1, 2);
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            MOVE();
            if (time_counter_144 >= params_340[3]) {
                select_sequence(7);
                time_counter_144 = 0;
                SCALE(1.0);
                params_340[0] += 90.0;
                params_340[1] = 10;
                word_364 = 0;
                return;
            }
            break;
        case 6:
            if (time_counter_144 == 0) replace_secondary(991, 5, 20, 1, 2);
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            MOVE();
            if (time_counter_144 >= params_340[3]) {
                select_sequence(8);
                time_counter_144 = 0;
                SCALE(1.0);
                params_340[0] -= 90.0;
                params_340[1] = 10;
                word_364 = 0;
                return;
            }
            break;
        case 7:
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            advance_six(5);
            if (field_180 != 0) {
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                PACKET(p568, RND(360), 0, 3);
                SPAWN(801, 1, p568);
                p568[2] = 4;
                float n = 0;
                do {
                    p568[0] = RND(360);
                    p568[1] = RND(20)+10.0;
                    SPAWN(801, 1, p568);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            if (time_counter_144 >= params_340[3] && word_364 == 0) {
                params_340[0] += 45.0;
                ++word_364;
            }
            params_340[1] += 1.0;
            if (params_340[1] > 30.0) params_340[1] = 30;
            MOVE();
            if (OUTSIDE(1680.0, -400.0, 1400.0f, -520.0f)) {
                retire();
                return;
            }
            break;
        case 8:
            if (emit_repeated(0, 0, 5)) {
                retire();
                return;
            }
            advance_six(5);
            if (field_180 != 0) {
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                PACKET(p556, RND(360), 0, 3);
                SPAWN(801, 1, p556);
                p556[2] = 4;
                float n = 0;
                do {
                    p556[0] = RND(360);
                    p556[1] = RND(20)+10.0;
                    SPAWN(801, 1, p556);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            if (time_counter_144 >= params_340[3] && word_364 == 0) {
                word_364 = 1;
                params_340[0] -= 45.0;
            }
            params_340[1] += 1.0;
            if (params_340[1] > 30.0) params_340[1] = 30;
            MOVE();
            if (OUTSIDE(1680.0, -400.0, 1400.0f, -520.0f)) {
                retire();
                return;
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 810:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150 && frame_index_140 <= 20) {
                set_sequence_frame(21);
                return;
            }
            if (frame_timer_142 == 0 && frame_index_140 == 10) {
                PACKET(p36, 0, 0, 1);
                SPAWN(810, 1, p36);
            }
            break;
        case 1:
        case 2:
        case 3:
            if (frame_index_140 == 0) {
                velocity_y_f8 -= 0.5;
                if (velocity_y_f8+y_f0 <= stage_surface_height()) {
                    release_auxiliary();
                    velocity_y_f8 = 0;
                    y_f0 = stage_surface_height();
                    next_sequence_frame();
                    owner_348->publish_layout_scalar(5);
                    owner_348->dispatch_character_wave_handle(11);
                    p312[2] = 4;
                    float n = 0;
                    do {
                        p312[0] = n*60.0-20.0+RND(40);
                        p312[1] = RND(8)+20.0;
                        if (p312[0] < 0.0 || p312[0] > 180.0f) word_364 = -1;
                        else word_364 = 1;
                        SPAWN(810, static_cast<unsigned char>(word_364), p312);
                        n += 1.0;
                    } while (n < 6.0f);
                }
            }
            if (frame_index_140 == 1) FADE(5, 5);
            STEP();
            break;
        case 4:
            params_340[1] *= D(0.9f);
            MOVE();
            FADE(10, 10);
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            break;
        }
        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -120.0) {
            retire();
            return;
        }
        if (advance_frame()) retire();
        if (ENTRY(1)) retire();
        return;
    case 811:
        switch (sequence_index_13e) {
        case 0:
            {
                if (word_364 == 0) {
                    SCALE(field_370+scale_x_11c);
                    field_370 *= D(0.8f);
                    if (field_370 <= 0.01f) field_370 = 0;
                    if (time_counter_144 == 2) {
                        float n = 0;
                        do {
                            PACKET(p448, n*10.0-30.0, 35, 1);
                            spawn_unparented(811, facing_104*(lookup_orientation_cosine_quantized_abs(-p448[0])*100.0-100.0)+x_ec, lookup_orientation_sine_quantized_abs(-p448[0])*100.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p448), 3);
                            n += 1.0;
                        } while (n < 7.0);
                    }
                } else {
                    scale_x_11c *= D(0.85f);
                    scale_y_120 += D(0.1f);
                    if (scale_x_11c <= 0.01f) {
                        retire();
                        return;
                    }
                }
                if (owner_348->action_id_13c != 505 || (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 >= 8) || (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 6)) word_364 = 1;
            }
            break;
        case 1:
            {
                MOVE();
                advance_six(0);
                if (time_counter_144 >= 4 && word_364 == 0) {
                    if (word_36c == 0) word_36c = byte_184 != 0 ? 2 : 1;
                    byte_184 = 0;
                    params_340[1] *= 0.25;
                    if (params_340[1] <= 0.01f) {
                        params_340[1] = 0;
                        byte_184 = 0;
                        word_364 = 1;
                        time_counter_144 = 0;
                    }
                    if (owner_348->action_id_13c != 505) {
                        word_364 = 1;
                        byte_184 = 0;
                        time_counter_144 = 0;
                    }
                }
                if (word_364 == 1 && (time_counter_144 >= 20 || owner_348->action_id_13c != 505)) {
                    word_364 = 2;
                    if (time_counter_144 >= 20 && owner_348->byte_608 >= 4 && word_36c == 2) {
                        word_364 = 3;
                        byte_184 = 1;
                        field_180 = 0;
                    }
                    time_counter_144 = 0;
                }
                if (word_364 == 2) {
                    params_340[1] = -40;
                    if (time_counter_144 >= 10) {
                        retire();
                        return;
                    }
                }
                if (word_364 == 3) {
                    if (emit_repeated(0, 1, 2)) {
                        retire();
                        return;
                    }
                    motion_004 . set_components(params_340[0], static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0])*10.0+20.0));
                    advance_six(0);
                    if (byte_184 <= 0) FADE(5, 5);
                    if (x_ec > 1680.0 || x_ec < -400.0) {
                        retire();
                        return;
                    }
                }
                STEP();
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 812:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += 3.0;
            if (time_counter_144 >= 80) {
                SCALE(scale_x_11c+D(0.2f));
                COLORFADE(25, 25);
            } else {
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%6 == 0) {
                    PACKET(p84, rotation_12c, scale_x_11c, 3);
                    SPAWN(812, 1, p84);
                }
                if (time_counter_144 == 40 || time_counter_144 == 45 || time_counter_144 == 50 || (time_counter_144 == 55 && owner_348->byte_60c >= 4)) {
                    PACKET(p460, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                    spawn_unparented(812, lookup_orientation_cosine_quantized_abs(180.0f-p460[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p460[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p460), 3);
                    owner_348->dispatch_character_wave_handle(22);
                }
                SCALE(1.0-field_370);
                field_370 *= D(0.9f);
            }
            break;
        case 1:
            {
                float width = static_cast<float>(18.0-field_370);
                scale_x_11c = width+width;
                scale_y_120 *= D(0.95f);
                field_370 *= D(0.8f);
                if (color_g_111 >= 3) {
                    color_r_112 -= 3;
                    color_g_111 -= 3;
                } else {
                    color_r_112 = 0;
                    color_g_111 = 0;
                }
                if (time_counter_144 == params_340[1]) {
                    PACKET(p60, params_340[0], 80, 2);
                    SPAWN(812, 1, p60);
                }
                if (scale_y_120 <= D(0.005f)) {
                    retire();
                    return;
                }
                break;
            }
        case 2:
            MOVE();
            scale_x_11c += 0.75;
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 40) {
                byte_184 = 0;
                COLORFADE(5, 5);
            }
            STEP();
            break;
        case 3:
            rotation_12c -= 3.0;
            SCALE(scale_x_11c+D(0.1f));
            COLORFADE(10, 10);
            break;
        case 4:
            rotation_12c += 3.0;
            if (time_counter_144 >= 80) {
                SCALE(scale_x_11c+D(0.2f));
                COLORFADE(25, 25);
            } else {
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%6 == 0) {
                    PACKET(p300, rotation_12c, scale_x_11c, 3);
                    SPAWN(812, 1, p300);
                }
                if (time_counter_144 == 40 || time_counter_144 == 45 || time_counter_144 == 50 || time_counter_144 == 55 || time_counter_144 == 60 || (time_counter_144 == 65 && owner_348->byte_60c >= 4)) {
                    PACKET(p484, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                    spawn_unparented(812, lookup_orientation_cosine_quantized_abs(180.0f-p484[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p484[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p484), 3);
                    owner_348->dispatch_character_wave_handle(22);
                }
                SCALE(1.0-field_370);
                field_370 *= D(0.9f);
            }
            break;
        case 5:
            rotation_12c -= 6.0;
            SCALE(scale_x_11c+D(0.15f));
            COLORFADE(20, 20);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 815:
        if (sequence_index_13e == 0) {
            rotation_12c += 20.0;
            if (word_364 == 0) {
                if (owner_348->action_id_13c == 520 || owner_348->action_id_13c == 521) {
                    position_relative(0, 135);
                    if ((owner_348->action_id_13c == 520 && owner_348->sequence_index_13e >= 2) || (owner_348->action_id_13c == 521 && owner_348->sequence_index_13e >= 2)) {
                        word_364 = 1;
                        return;
                    }
                } else word_364 = 1;
            } else FADE(20, 20);
        }
        if (sequence_index_13e == 1) {
            rotation_12c -= 20.0;
            if (word_364 == 0) {
                if (owner_348->action_id_13c == 520 || owner_348->action_id_13c == 521) {
                    position_relative(0, 135);
                    if ((owner_348->action_id_13c == 520 && owner_348->sequence_index_13e >= 2) || (owner_348->action_id_13c == 521 && owner_348->sequence_index_13e >= 2)) {
                        word_364 = 1;
                        return;
                    }
                } else word_364 = 1;
            } else FADE(20, 20);
        }
        if (advance_frame()) retire();
        return;
    case 816:
        rotation_12c += 20.0;
        if (sequence_index_13e == 0 || sequence_index_13e == 2) {
            if (owner_348->action_id_13c != 525 && owner_348->action_id_13c != 526) {
                next_sequence_block();
                return;
            }
            if (field_180 != 0 && ++word_364 >= 10) {
                word_364 = 0;
                field_180 = 0;
                byte_184 = 1;
            }
            if (owner_348->sequence_index_13e == 1 || (owner_348->sequence_index_13e == 2 && owner_348->frame_index_140 <= 7)) position_relative(0, 135);
            if (owner_348->sequence_index_13e == 2 && owner_348->frame_index_140 == 8) {
                field_180 = 0;
                if (owner_348->byte_609 >= 4) byte_184 = 5;
                if (owner_348->byte_609 <= 3) byte_184 = 4;
                if (owner_348->byte_609 <= 1) byte_184 = 3;
                time_counter_144 = 0;
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 1 || sequence_index_13e == 3) {
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            MOVE();
            if (byte_184 <= 0 || time_counter_144 >= 120) {
                byte_184 = 0;
                params_340[1] *= D(0.85f);
                FADE(10, 10);
            } else {
                params_340[1] += 0.5;
                if (params_340[1] > 15.0) params_340[1] = 15;
            }
            advance_six(0);
            if (field_180 != 0) {
                if (word_366 == 0) {
                    params_340[1] = 1;
                    ++word_366;
                } else if (++word_366 >= 10) {
                    field_180 = 0;
                    word_366 = 0;
                }
            }
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 820:
        if (OUTSIDE(1380.0f, -100.0, 1000.0, -120.0)) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            if (sequence_index_13e <= 1 && emit_repeated(0, 2, 8)) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                scale_x_11c += D(0.1f);
                if (scale_x_11c >= 1.0) {
                    scale_x_11c = 1;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 1) {
                if (field_180 == 8) {
                    field_180 = 0;
                    byte_184 = 1;
                    ++owner_348->word_7a6;
                    if (owner_348->byte_606 >= 4) ++owner_348->word_7a6;
                    if (owner_348->word_7a6 >= 14) owner_348->word_7a6 = 13;
                }
                if (time_counter_144 >= (owner_348->byte_606+4)*15) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 2) {
                scale_x_11c *= D(0.85f);
                if (scale_x_11c <= 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            if (word_364 <= 1 && emit_repeated(0, 2, 8)) {
                owner_348->word_7a6 = 0;
                {
                    retire();
                    return;
                }
            }
            if (word_364 == 0) {
                scale_x_11c += D(0.1f);
                if (scale_x_11c >= 1.0) {
                    scale_x_11c = 1;
                    word_364 = 1;
                    time_counter_144 = 0;
                    return;
                }
            }
            if (word_364 == 1 && time_counter_144%5 == 0) {
                if (owner_348->word_7a6 >= 1) {
                    owner_348->dispatch_character_wave_handle(1);
                    PACKET(p12, RND(360), 12, 7);
                    SPAWN(820, 1, p12);
                    --owner_348->word_7a6;
                } else {
                    word_364 = 2;
                    return;
                }
            }
            if (word_364 == 2) {
                scale_x_11c *= D(0.85f);
                if (scale_x_11c <= 0.01f) {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            // Native58FCCB retains its explicit cached-WORD comparison with5.
            if (sequence_index_13e == 5) scale_x_11c *= D(0.85f);
            break;
        case 7:
            if (emit_repeated(0, 0, 3)) {
                retire();
                return;
            }
            if (time_counter_144 == 0) replace_secondary(991, 20, 10, 1, 2);
            if (word_364 == 0) {
                params_340[1] -= 0.5;
                if (params_340[1] < 0.0) {
                    params_340[1] = 0;
                    word_364 = 1;
                    turn_heading(0, 180, 100);
                }
            } else {
                params_340[1] += 1.0;
                if (params_340[1] > 30.0) params_340[1] = 30;
                turn_heading(0, 0.5f, 100);
            }
            if (byte_184 == 0) {
                retire();
                PACKET(p144, 0, 0, 8);
                SPAWN(820, 1, p144);
                return;
            }
            MOVE();
            STEP();
            break;
        case 8:
            if (color_a_113 < 30) {
                retire();
                return;
            }
            SCALE(scale_x_11c+D(0.2f));
            color_a_113 -= 30;
            color_g_111 -= 30;
            color_r_112 -= 30;
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(3)) {
            retire();
            return;
        }
        if (ENTRY(6)) retire();
        return;
    case 821:
        switch (sequence_index_13e) {
        case 0:
            scale_x_11c = lookup_orientation_cosine_quantized_abs(time_counter_144*5.0)*0.25+0.75;
            scale_y_120 = lookup_orientation_cosine_quantized_abs(time_counter_144*5.0+135.0f)*0.25+0.75;
            if (params_340[1] == 1.0) rotation_12c += 0.5;
            if (params_340[1] == 2.0f) rotation_12c -= 0.5;
            if (time_counter_144%60 == 0) {
                PACKET(p264, RND(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(10)-5))*D(0.2f), 4);
                spawn_parented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p264), 3);
            }
            if (word_36c == 1 && emit_repeated(0, 2, 4)) {
                owner_348->word_7bc = 0;
                {
                    retire();
                    return;
                }
            }
            if (owner_348->word_7bc == 0) {
                next_sequence_block();
                return;
            }
            if (owner_348->word_174 <= 0 || target_170->word_174 <= 0) {
                owner_348->word_7bc = 0;
                next_sequence_block();
                return;
            }
            if (owner_348->word_7bc == 2) {
                word_36c = 1;
                if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0 && owner_348->action_id_13c >= 545 && owner_348->action_id_13c <= 549) {
                    owner_348->word_7bc = 0;
                    next_sequence_block();
                    return;
                }
                if (params_340[1] == 1.0) {
                    params_340[0] = -atan2_degrees(owner_348->bridge_7ac[3]-y_f0, facing_104*(owner_348->bridge_7ac[1]-x_ec));
                    owner_348->bridge_7ac[0] = x_ec;
                    owner_348->bridge_7ac[2] = y_f0;
                }
                if (params_340[1] == 2.0f) {
                    params_340[0] = -atan2_degrees(owner_348->bridge_7ac[2]-y_f0, facing_104*(owner_348->bridge_7ac[0]-x_ec));
                    owner_348->bridge_7ac[1] = x_ec;
                    owner_348->bridge_7ac[3] = y_f0;
                }
                if (square_float_value(owner_348->bridge_7ac[2]-owner_348->bridge_7ac[3])+square_float_value(owner_348->bridge_7ac[0]-owner_348->bridge_7ac[1]) <= square_int_value(10)) {
                    if (params_340[1] == 2.0f) {
                        PACKET(p72, 0, 0, 2);
                        spawn_unparented(821, (owner_348->bridge_7ac[1]+x_ec)*0.5, (owner_348->bridge_7ac[3]+y_f0)*0.5, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p72), 3);
                        owner_348->word_7bc = 0;
                        owner_348->dispatch_character_wave_handle(20);
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        retire();
                        return;
                    }
                }
                field_370 += D(0.3f);
                double limit = 2.0+owner_348->byte_60a*2.0;
                if (field_370 >= limit) field_370 = static_cast<float>(limit);
                motion_004 . set_components(params_340[0], field_370);
                STEP();
            }
            break;
        case 1:
            if (params_340[1] == 1.0) rotation_12c += 10.0;
            if (params_340[1] == 2.0f) rotation_12c -= 10.0;
        case 3:
            scale_x_11c *= D(0.85f);
            scale_y_120 += D(0.1f);
            if (scale_x_11c <= 0.01f) {
                retire();
                return;
            }
            break;
        case 2:
            advance_six(0);
            if (field_370 != 1.0) {
                field_370 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*15)));
                if (field_370 == 1.0) {
                    byte_184 = 10;
                    time_counter_144 = 0;
                }
            } else {
                if (byte_184 <= 0 || time_counter_144 >= ((owner_348->byte_60a >= 4)+2)*30) {
                    next_sequence_block();
                    return;
                }
                if (field_180 != 0 && ++word_364 >= 5) {
                    word_364 = 0;
                    field_180 = 0;
                }
                if (time_counter_144%3 == 0) {
                    PACKET(p240, RND(360), RND(20)+10.0, 5);
                    SPAWN(821, 1, p240);
                }
                if (time_counter_144%7 == 0) {
                    PACKET(p120, RND(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(20)-10)), 6);
                    spawn_parented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p120), 3);
                }
            }
            scale_x_11c = (lookup_orientation_cosine_quantized_abs(time_counter_144*50.0)*0.5+1.5)*field_370;
            scale_y_120 = (lookup_orientation_cosine_quantized_abs(time_counter_144*50.0+135.0f)*0.5+1.5)*field_370;
            break;
        case 4:
            SCALE(scale_x_11c+D(0.01f));
            rotation_12c += params_340[1];
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            FADEGT(2, 2);
            break;
        case 5:
            if (time_counter_144 >= 20) COLORFADE(10, 10);
            params_340[1] *= D(0.85f);
            scale_x_11c *= D(0.9f);
            scale_y_120 += D(0.2f);
            MOVE();
            STEP();
            break;
        case 6:
            SCALE(field_370+scale_x_11c);
            field_370 *= D(0.95f);
            rotation_12c += params_340[1];
            FADEGT(10, 10);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 825:
        switch (sequence_index_13e) {
        case 0:
            {
                if (word_364 == 0) {
                    short owner_action = owner_348->action_id_13c;
                    if (owner_action == 560 || owner_action == 561 || owner_action == 562 || owner_action == 563) {
                        position_relative(0, 100);
                        if (owner_348->frame_index_140 <= 4 && owner_348->sequence_index_13e == 0) {
                            scale_x_11c += field_370;
                            field_370 *= D(0.9f);
                        }
                        if (owner_348->frame_index_140 == 5 && owner_348->sequence_index_13e == 0) scale_x_11c *= D(0.8f);
                        if (owner_348->frame_index_140 == 6 && owner_348->sequence_index_13e == 0) {
                            retire();
                            return;
                        }
                    } else word_364 = 1;
                }
                if (word_364 == 1) {
                    scale_x_11c *= D(0.8f);
                    if (scale_x_11c <= 0.01f) {
                        retire();
                        return;
                    }
                }
            }
            break;
        case 1:
            {
                scale_x_11c += field_370;
                field_370 *= D(0.9f);
                if (field_370 <= 0.01f || (owner_348->action_id_13c != 560 && owner_348->action_id_13c != 562)) {
                    owner_348->release_auxiliary();
                    FADE(5, 5);
                }
            }
            break;
        case 2:
            {
                if (time_counter_144 >= 10) owner_348->release_auxiliary();
                if (owner_348->action_id_13c != 561 && owner_348->action_id_13c != 563) {
                    owner_348->release_auxiliary();
                    if (frame_index_140 <= 20) {
                        set_sequence_frame(21);
                        return;
                    }
                }
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 826:
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->word_186 == 0) rotation_12c += 20.0;
            if (related_34c != 0) {
                x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
                y_f0 = related_34c->y_f0+130.0f+related_34c->velocity_y_f8;
                aux_154->field_ec = stage_surface_height();
            } else {
                release_auxiliary();
                x_ec = facing_104*owner_348->velocity_x_f4+owner_348->x_ec;
                y_f0 = owner_348->y_f0+130.0f+owner_348->velocity_y_f8;
                if (owner_348->action_id_13c != 565 && owner_348->action_id_13c != 566) {
                    retire();
                    return;
                }
                if (owner_348->sequence_index_13e == 3) FADE(20, 20);
            }
            break;
        case 1:
        case 6:
            if (owner_348->action_id_13c == 565 || owner_348->action_id_13c == 566) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0;
            }
            break;
        case 2:
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0;
            if ((owner_348->action_id_13c != 565 && owner_348->action_id_13c != 566) || (owner_348->action_id_13c == 565 && owner_348->sequence_index_13e != 0) || (owner_348->action_id_13c == 566 && owner_348->sequence_index_13e != 0)) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
            rotation_12c += field_370;
            field_370 *= D(0.95f);
            SCALE(scale_x_11c+params_340[1]);
            params_340[1] *= D(0.95f);
            FADE(5, 5);
            break;
        case 5:
            velocity_y_f8 = -20;
            x_ec = owner_348->x_ec;
            if (y_f0 <= owner_348->y_f0-230.0) {
                retire();
                return;
            }
            y_f0 += velocity_y_f8;
            break;
        case 7:
            if (owner_348->action_id_13c == 565 || owner_348->action_id_13c == 566) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->stage_surface_height();
            }
            if ((owner_348->action_id_13c != 565 && owner_348->action_id_13c != 566) || (owner_348->action_id_13c == 565 && owner_348->sequence_index_13e >= 2) || (owner_348->action_id_13c == 566 && owner_348->sequence_index_13e >= 2)) {
                next_sequence_block();
                return;
            }
            break;
        case 9:
            x_ec = owner_348->x_ec;
            velocity_y_f8 -= 0.5;
            rotation_12c -= 40.0;
            aux_154->field_ec = stage_surface_height();
            field_370 += velocity_y_f8;
            y_f0 = field_370+owner_348->y_f0;
            owner_348->rotation_12c = rotation_12c;
            if (field_370 >= 0.0) {
                owner_348->select_sequence(2);
                owner_348->x_ec = x_ec;
                owner_348->y_f0 = y_f0;
                owner_348->velocity_y_f8 = velocity_y_f8;
                owner_348->field_100 = 1;
                retire();
                return;
            }
            break;
        case 10:
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0+field_370;
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = stage_surface_height();
            field_370 += 20.0;
            if (field_370 > -115.0) field_370 = -115;
            if (owner_348->word_186 == 0) rotation_12c -= 40.0;
            if (owner_348->action_id_13c != 566) {
                retire();
                return;
            }
            if (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 == 2) {
                next_sequence_block();
                velocity_y_f8 = 17.5f;
            }
            break;
        case 11:
            x_ec = owner_348->x_ec;
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = stage_surface_height();
            velocity_y_f8 -= 0.5;
            rotation_12c -= 40.0;
            field_370 += velocity_y_f8;
            y_f0 = field_370+owner_348->y_f0;
            owner_348->rotation_12c = rotation_12c;
            if (field_370 >= 0.0) {
                owner_348->select_sequence(2);
                owner_348->x_ec = x_ec;
                owner_348->y_f0 = y_f0;
                owner_348->velocity_y_f8 = velocity_y_f8;
                owner_348->field_100 = 1;
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(4)) {
            retire();
            return;
        }
        if (ENTRY(9)) retire();
        return;
    case 848:
        switch (sequence_index_13e) {
        case 0:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 301) {
                retire();
                return;
            }
            break;
        case 1:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 306 && owner_348->action_id_13c != 408) {
                retire();
                return;
            }
            break;
        case 2:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 305 && owner_348->action_id_13c != 309) {
                retire();
                return;
            }
            break;
        case 3:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 307) {
                retire();
                return;
            }
            break;
        case 5:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 321 && owner_348->action_id_13c != 322) {
                retire();
                return;
            }
            break;
        case 6:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 304 && owner_348->action_id_13c != 418) {
                retire();
                return;
            }
            break;
        }
        if (owner_348->word_186 == 0 && advance_frame()) {
            retire();
            return;
        }
        if (frame_index_140 == 0 && frame_timer_142 == 0) retire();
        return;
    case 849:
        switch (sequence_index_13e) {
        case 0:
            {
                velocity_y_f8 -= D(0.1f);
                if (time_counter_144 >= 60) FADE(10, 10);
            }
            break;
        case 1:
            {
                if (owner_348->action_id_13c != 201) {
                    retire();
                    return;
                }
                velocity_y_f8 -= D(0.1f);
                if (velocity_y_f8+y_f0 <= stage_surface_height()) {
                    retire();
                    owner_348->select_sequence(6);
                    owner_348->facing_104 = static_cast<unsigned char>(facing_104);
                    return;
                }
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 850:
        switch (sequence_index_13e) {
        case 0:
            {
                rotation_12c -= 10.0;
                if (owner_348->action_id_13c == 600) {
                    if (scale_x_11c != 1.0) {
                        SCALE(lookup_orientation_sine(time_counter_144*18));
                        if (scale_x_11c == 1.0) {
                            word_364 = 1;
                            byte_184 = 1;
                        }
                    }
                    if (time_counter_144%5 == 0) {
                        PACKET(p216, rotation_12c, scale_x_11c, 2);
                        SPAWN(850, 1, p216);
                    }
                    if (owner_348->frame_index_140 <= 6) {
                        position_relative(150, 145);
                        advance_six(0);
                        if (field_180 != 0 && ++word_366 >= 5) {
                            word_366 = 0;
                            field_180 = 0;
                            byte_184 = 1;
                        }
                    } else {
                        field_180 = 0;
                        byte_184 = 1;
                        next_sequence_block();
                        return;
                    }
                } else {
                    next_sequence_block();
                    byte_184 = 0;
                }
            }
            break;
        case 1:
            rotation_12c -= 10.0;
            if (time_counter_144 == 2) byte_184 = 0;
            if (time_counter_144 >= 2) FADE(15, 15);
            break;
        case 2:
            {
                SCALE(scale_x_11c+D(0.025f));
                rotation_12c -= 5.0;
                COLORFADE(10, 10);
                motion_004 . set_components(-30, 3);
                STEP();
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 851:
        if (sequence_index_13e < 3) {
            if (owner_348->action_id_13c >= 600 && owner_348->action_id_13c <= 689 && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                SCALE(1.0);
                rotation_12c = 0;
                select_sequence(3);
                return;
            }
            if (emit_repeated(0, 0, 0)) {
                SCALE(1.0);
                rotation_12c = 0;
                select_sequence(3);
                return;
            }
        }
        switch (sequence_index_13e) {
        case 0:
            scale_x_11c = 1.0-field_370;
            scale_y_120 = field_370*2+1.0;
            field_370 *= D(0.8f);
            if (field_370 <= 0.005f) {
                field_370 = 0;
                word_344 = 0;
            }
            if (owner_348->action_id_13c == 601 && owner_348->frame_index_140 == 6) {
                SCALE(1.0);
                next_sequence_block();
                return;
            }
            if (owner_348->action_id_13c != 601) {
                SCALE(1.0);
                select_sequence(3);
                return;
            }
            break;
        case 1:
            x_ec += facing_104*25;
            {
                float dx = x_ec-target_170->x_ec;
                float distance = fabs(dx);
                if (distance <= 50.0) {
                    owner_348->dispatch_character_wave_handle(52);
                    next_sequence_block();
                    byte_184 = 15;
                    PACKET(p24, 0, 0, 4);
                    spawn_parented(851, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p24), 3);
                    return;
                }
            }
            if (x_ec > 1480.0f || x_ec < -200.0) {
                retire();
                owner_348->byte_7a8 = 0;
            }
            break;
        case 2:
            rotation_12c -= 30.0;
            x_ec += facing_104;
            if (byte_184 > 0) {
                advance_six(0);
                if (field_180 != 0 && ++word_364 >= 4) {
                    word_364 = 0;
                    field_180 = 0;
                }
            } else {
                rotation_12c = 0;
                next_sequence_block();
                return;
            }
            break;
        case 3:
            scale_x_11c *= D(0.8f);
            scale_y_120 += D(0.1f);
            if (scale_x_11c <= 0.01f) {
                retire();
                owner_348->byte_7a8 = 0;
                return;
            }
            break;
        case 4:
            rotation_12c -= 30.0;
            if (related_34c != 0) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->sequence_index_13e != 2) {
                    retire();
                    return;
                }
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(3)) rotation_12c = 0;
        return;
    case 852:
        if (owner_348->word_174 <= 0 && sequence_index_13e < 2) {
            select_sequence(2);
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
            {
                STEP();
                if (params_340[0] == 0.0) {
                    y_f0 = 0;
                    if (facing_104 != 0 && x_ec >= g_global_battle_setup_state.viewport_right_64) {
                        x_ec = g_global_battle_setup_state.viewport_right_64;
                        params_340[0] = -90;
                        byte_184 = 1;
                        field_180 = 0;
                        ++word_364;
                    }
                    if (facing_104 == -1 && x_ec <= g_global_battle_setup_state.viewport_left_5c) {
                        x_ec = g_global_battle_setup_state.viewport_left_5c;
                        params_340[0] = -90;
                        byte_184 = 1;
                        field_180 = 0;
                        ++word_364;
                    }
                }
                if (params_340[0] == -90.0f) {
                    if (facing_104 != 0) x_ec = g_global_battle_setup_state.viewport_right_64;
                    if (facing_104 == -1) x_ec = g_global_battle_setup_state.viewport_left_5c;
                    if (y_f0 >= g_global_battle_setup_state.viewport_top_60) {
                        y_f0 = g_global_battle_setup_state.viewport_top_60;
                        params_340[0] = 180;
                        byte_184 = 1;
                        field_180 = 0;
                        ++word_364;
                    }
                }
                if (params_340[0] == 180.0f) {
                    y_f0 = g_global_battle_setup_state.viewport_top_60;
                    if (facing_104 == -1 && x_ec >= g_global_battle_setup_state.viewport_right_64) {
                        x_ec = g_global_battle_setup_state.viewport_right_64;
                        params_340[0] = 90;
                        byte_184 = 1;
                        field_180 = 0;
                        ++word_364;
                    }
                    if (facing_104 == 1 && x_ec <= g_global_battle_setup_state.viewport_left_5c) {
                        x_ec = g_global_battle_setup_state.viewport_left_5c;
                        params_340[0] = 90;
                        byte_184 = 1;
                        field_180 = 0;
                        ++word_364;
                    }
                }
                if (params_340[0] == 90.0f) {
                    if (facing_104 == -1) x_ec = g_global_battle_setup_state.viewport_right_64;
                    if (facing_104 == 1) x_ec = g_global_battle_setup_state.viewport_left_5c;
                    if (y_f0 <= 0.0) {
                        y_f0 = 0;
                        params_340[0] = 0;
                        byte_184 = 1;
                        field_180 = 0;
                        ++word_364;
                    }
                }
                if (sequence_index_13e < 2 && word_364 >= 5) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 2) {
                    byte_184 = 0;
                    COLORFADE(6, 6);
                    params_340[1] *= D(0.95f);
                }
                MOVE();
                rotation_12c = params_340[0];
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 853:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c -= 10.0;
            if (owner_348->action_id_13c == 603) {
                if (scale_x_11c != 1.0) {
                    SCALE(lookup_orientation_sine(time_counter_144*18));
                    if (scale_x_11c == 1.0) {
                        word_364 = 1;
                        byte_184 = 1;
                    }
                } else {
                    field_370 += D(0.2f);
                    if (field_370 > 8.0f) field_370 = 8;
                    owner_348->field_6ac = field_370;
                    if ((target_170->x_ec > x_ec && target_170->facing_104 == 1) || (target_170->x_ec < x_ec && target_170->facing_104 == -1)) owner_348->field_6ac = -field_370;
                }
                if (time_counter_144%5 == 0) {
                    PACKET(p436, rotation_12c, scale_x_11c, 2);
                    SPAWN(853, 1, p436);
                    p436[2] = 3;
                    SPAWN(853, 1, p436);
                }
                if (time_counter_144%15 == 0) {
                    PACKET(p192, 0, 0, 4);
                    spawn_unparented(853, x_ec, owner_348->y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p192), 3);
                }
                if (owner_348->frame_index_140 <= 7) {
                    position_relative(150, 145);
                    advance_six(0);
                    if (field_180 != 0 && ++word_366 >= 5) {
                        word_366 = 0;
                        field_180 = 0;
                        byte_184 = 1;
                    }
                } else {
                    field_180 = 0;
                    byte_184 = 1;
                    next_sequence_block();
                    return;
                }
            } else {
                next_sequence_block();
                byte_184 = 0;
            }
            break;
        case 1:
            rotation_12c -= 10.0;
            if (time_counter_144 == 2) byte_184 = 0;
            if (time_counter_144 >= 2) FADE(15, 15);
            break;
        case 2:
            SCALE(scale_x_11c+D(0.025f));
            rotation_12c -= 5.0;
            COLORFADE(10, 10);
            motion_004 . set_components(-30, 10);
            STEP();
            break;
        case 3:
            SCALE(scale_x_11c-D(0.025f));
            rotation_12c += 5.0;
            COLORFADE(10, 10);
            motion_004 . set_components(-30, -10);
            STEP();
            break;
        case 4:
            if (word_364 == 0) {
                if (color_a_113 <= 240) color_a_113 += 15;
                else {
                    color_a_113 = 255;
                    word_364 = 1;
                }
                if (owner_348->action_id_13c != 603 || owner_348->frame_index_140 > 7) word_364 = 2;
            }
            if (word_364 == 1 && scale_x_11c < 0.25f) FADE(10, 10);
            if (word_364 == 2) FADE(10, 10);
            SCALE(scale_x_11c*D(0.9f));
            break;
        }
        if (advance_frame()) retire();
        return;
    case 854:
        if (sequence_index_13e < 3) {
            if (owner_348->action_id_13c >= 600 && owner_348->action_id_13c <= 689 && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                SCALE(1.0);
                rotation_12c = 0;
                select_sequence(3);
                return;
            }
            if (emit_repeated(0, 0, 0)) {
                SCALE(1.0);
                rotation_12c = 0;
                select_sequence(3);
                return;
            }
        }
        switch (sequence_index_13e) {
        case 0:
            scale_x_11c = 1.0-field_370;
            scale_y_120 = field_370*2+1.0;
            field_370 *= D(0.8f);
            if (field_370 <= 0.005f) {
                field_370 = 0;
                word_344 = 0;
            }
            if (owner_348->action_id_13c == 604 && owner_348->frame_index_140 == 6) {
                SCALE(1.0);
                next_sequence_block();
                velocity_x_f4 = 8;
                velocity_y_f8 = 20;
                field_100 = 0.75f;
                return;
            }
            if (owner_348->action_id_13c != 604) {
                SCALE(1.0);
                select_sequence(3);
                return;
            }
            break;
        case 1:
        case 2:
            {
                if ((facing_104*velocity_x_f4 > 0.0 && x_ec >= g_global_battle_setup_state.viewport_right_64) || (facing_104*velocity_x_f4 < 0.0 && x_ec <= g_global_battle_setup_state.viewport_left_5c)) {
                    velocity_x_f4 = -velocity_x_f4;
                    owner_348->dispatch_character_wave_handle(57);
                }
                if (velocity_y_f8 < 0.0 && y_f0 <= stage_surface_height()) {
                    velocity_y_f8 *= -1.0;
                    if (velocity_y_f8 < 20.0f) velocity_y_f8 = 20;
                    if (velocity_x_f4 > 30.0) velocity_y_f8 = 30;
                    byte_184 = 1;
                    field_180 = 0;
                    owner_348->dispatch_character_wave_handle(57);
                }
                rotation_12c -= 30.0;
                velocity_y_f8 -= field_100;
                STEP();
                if (time_counter_144 >= 240) {
                    rotation_12c = 0;
                    next_sequence_block();
                    return;
                }
                break;
            }
        case 3:
            scale_x_11c *= D(0.8f);
            scale_y_120 += D(0.1f);
            if (scale_x_11c <= 0.01f) {
                retire();
                owner_348->byte_7a8 = 0;
                return;
            }
            break;
        case 4:
            rotation_12c -= 30.0;
            if (related_34c != 0) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->sequence_index_13e != 2) {
                    retire();
                    return;
                }
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) {
            PACKET(p96, 0, 0, 4);
            spawn_parented(851, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p96), 3);
            time_counter_144 = 0;
        }
        return;
    case 855:
        if (owner_348->word_174 <= 0 && (sequence_index_13e == 0 || sequence_index_13e == 3)) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            MOVE();
            if (time_counter_144%2 == 0) {
                PACKET(p168, RND(360), RND(30)*D(0.1f)+2.0, 1);
                SPAWN(855, 1, p168);
            }
            if (x_ec >= g_global_battle_setup_state.viewport_right_64 && params_340[0] == 0.0) {
                PACKET(p360, 90, 6, 3);
                p360[3] = 1;
                spawn_unparented(855, g_global_battle_setup_state.viewport_right_64, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p360), 4);
                p360[0] = -90;
                spawn_unparented(855, g_global_battle_setup_state.viewport_right_64, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p360), 4);
                {
                    retire();
                    return;
                }
            }
            if (x_ec <= g_global_battle_setup_state.viewport_left_5c && params_340[0] == 180.0f) {
                PACKET(p344, 90, 6, 3);
                p344[3] = -1;
                spawn_unparented(855, g_global_battle_setup_state.viewport_left_5c, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p344), 4);
                p344[0] = -90;
                spawn_unparented(855, g_global_battle_setup_state.viewport_left_5c, y_f0, 1, 1, reinterpret_cast<const unsigned*>(p344), 4);
                {
                    retire();
                    return;
                }
            }
            if (y_f0 >= g_global_battle_setup_state.viewport_top_60 && params_340[0] == -90.0f) {
                PACKET(p328, 0, 6, 3);
                p328[3] = 2;
                spawn_unparented(855, x_ec, g_global_battle_setup_state.viewport_top_60, 1, 1, reinterpret_cast<const unsigned*>(p328), 4);
                p328[0] = 180;
                spawn_unparented(855, x_ec, g_global_battle_setup_state.viewport_top_60, 1, 1, reinterpret_cast<const unsigned*>(p328), 4);
                {
                    retire();
                    return;
                }
            }
            if (y_f0 <= 0.0 && params_340[0] == 90.0f) {
                PACKET(p376, 0, 6, 3);
                p376[3] = -2;
                spawn_unparented(855, x_ec, 0, 1, 1, reinterpret_cast<const unsigned*>(p376), 4);
                p376[0] = 180;
                spawn_unparented(855, x_ec, 0, 1, 1, reinterpret_cast<const unsigned*>(p376), 4);
                {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        case 1:
            params_340[1] *= D(0.98f);
            MOVE();
            SCALE(scale_x_11c*D(0.99f));
            FADE(8, 8);
            STEP();
            break;
        case 3:
            if (time_counter_144 >= 240) {
                retire();
                return;
            }
            if (time_counter_144%5 == 0) {
                PACKET(p48, RND(360), RND(50)*D(0.1f)+3.0, 1);
                SPAWN(855, 1, p48);
            }
            STEP();
            if (time_counter_144%5 == 0) {
                if (params_340[3] == -2.0f) p532[0] = 0;
                if (params_340[3] == 2.0f) p532[0] = 180;
                if (params_340[3] == -1.0f) p532[0] = 90;
                if (params_340[3] == 1.0) p532[0] = -90;
                p532[1] = 0;
                p532[2] = 4;
                SPAWN(855, 1, p532);
            }
            if (params_340[3] == -2.0f) {
                y_f0 = 0;
                if (x_ec >= g_global_battle_setup_state.viewport_right_64 && velocity_x_f4 > 0.0) {
                    x_ec = g_global_battle_setup_state.viewport_right_64;
                    velocity_x_f4 = -velocity_x_f4;
                    byte_184 = 1;
                    field_180 = 0;
                }
                if (x_ec <= g_global_battle_setup_state.viewport_left_5c && velocity_x_f4 < 0.0) {
                    x_ec = g_global_battle_setup_state.viewport_left_5c;
                    velocity_x_f4 = -velocity_x_f4;
                    byte_184 = 1;
                    field_180 = 0;
                }
            }
            if (params_340[3] == 2.0f) {
                y_f0 = g_global_battle_setup_state.viewport_top_60;
                if (x_ec >= g_global_battle_setup_state.viewport_right_64 && velocity_x_f4 > 0.0) {
                    x_ec = g_global_battle_setup_state.viewport_right_64;
                    velocity_x_f4 = -velocity_x_f4;
                    byte_184 = 1;
                    field_180 = 0;
                }
                if (x_ec <= g_global_battle_setup_state.viewport_left_5c && velocity_x_f4 < 0.0) {
                    x_ec = g_global_battle_setup_state.viewport_left_5c;
                    velocity_x_f4 = -velocity_x_f4;
                    byte_184 = 1;
                    field_180 = 0;
                }
            }
            if (params_340[3] == 1.0) {
                x_ec = g_global_battle_setup_state.viewport_right_64;
                if (y_f0 >= g_global_battle_setup_state.viewport_top_60 && velocity_y_f8 > 0.0) {
                    y_f0 = g_global_battle_setup_state.viewport_top_60;
                    velocity_y_f8 = -velocity_y_f8;
                    byte_184 = 1;
                    field_180 = 0;
                }
                if (y_f0 <= 0.0 && velocity_y_f8 < 0.0) {
                    y_f0 = 0;
                    velocity_y_f8 = -velocity_y_f8;
                    byte_184 = 1;
                    field_180 = 0;
                }
            }
            if (params_340[3] == -1.0f) {
                x_ec = g_global_battle_setup_state.viewport_left_5c;
                if (y_f0 >= g_global_battle_setup_state.viewport_top_60 && velocity_y_f8 > 0.0) {
                    y_f0 = g_global_battle_setup_state.viewport_top_60;
                    velocity_y_f8 = -velocity_y_f8;
                    byte_184 = 1;
                    field_180 = 0;
                }
                if (y_f0 <= 0.0 && velocity_y_f8 < 0.0) {
                    y_f0 = 0;
                    velocity_y_f8 = -velocity_y_f8;
                    byte_184 = 1;
                    field_180 = 0;
                }
            }
            break;
        case 4:
            scale_x_11c += D(0.025f);
            scale_y_120 *= D(0.95f);
            FADE(15, 15);
            {
                if (params_340[0] == 0.0) y_f0 = 0;
                if (params_340[0] == 180.0f) y_f0 = g_global_battle_setup_state.viewport_top_60;
                if (params_340[0] == -90.0f) x_ec = g_global_battle_setup_state.viewport_right_64;
                if (params_340[0] == 90.0f) x_ec = g_global_battle_setup_state.viewport_left_5c;
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 856:
        switch (sequence_index_13e) {
        case 0:
            {
                if (owner_348->action_id_13c == 606 || owner_348->action_id_13c == 656) {
                    if (target_170->x_ec-x_ec > 0.0) facing_104 = 1;
                    else facing_104 = -1;
                    if (owner_348->sequence_index_13e == 2 && word_364 == 0 && ++word_366 >= params_340[1]*2) {
                        PACKET(p520, RND(14)-7.0, RND(15)+60.0, 1);
                        SPAWN(856, 1, p520);
                        p520[2] = 2;
                        SPAWN(856, 1, p520);
                        owner_348->dispatch_character_wave_handle(2);
                        word_364 = 1;
                    }
                } else word_364 = 1;
                if (word_364 == 1) {
                    SCALE(scale_x_11c*D(0.95f));
                    FADE(6, 6);
                } else {
                    scale_y_120 = field_370*(1.0-field_374);
                    field_374 *= D(0.95f);
                    if (time_counter_144 >= 15) {
                        scale_x_11c = field_370*(1.0-field_378);
                        field_378 *= D(0.95f);
                    }
                }
            }
            break;
        case 1:
            {
                if (word_364 == 0) {
                    if (time_counter_144 >= 20) release_auxiliary();
                    if (owner_348->word_174 <= 0) word_364 = 1;
                } else {
                    release_auxiliary();
                    scale_y_120 *= D(0.9f);
                    scale_x_11c += D(0.05f);
                    FADE(10, 10);
                }
                if (OUTSIDE(1480.0f, -200.0, 1100.0f, -150.0f)) {
                    retire();
                    return;
                }
                STEP();
            }
            break;
        case 2:
            {
                SCALE(field_370+scale_x_11c);
                field_370 *= D(0.9f);
                FADE(10, 10);
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 857:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += 3.0;
            if (time_counter_144 >= 80) {
                SCALE(scale_x_11c+D(0.2f));
                COLORFADE(25, 25);
            } else {
                if (time_counter_144%6 == 0) {
                    PACKET(p288, rotation_12c, scale_x_11c, 3);
                    SPAWN(857, 1, p288);
                }
                if (time_counter_144 == 40 || time_counter_144 == 45 || time_counter_144 == 50) {
                    PACKET(p412, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                    spawn_unparented(857, lookup_orientation_cosine_quantized_abs(180.0f-p412[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p412[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p412), 3);
                    owner_348->dispatch_character_wave_handle(22);
                }
                SCALE(1.0-field_370);
                field_370 *= D(0.9f);
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            {
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
                float width = static_cast<float>(18.0-field_370);
                scale_x_11c = width+width;
                scale_y_120 *= D(0.95f);
                field_370 *= D(0.8f);
                if (color_g_111 >= 3) {
                    color_r_112 -= 3;
                    color_g_111 -= 3;
                } else {
                    color_r_112 = 0;
                    color_g_111 = 0;
                }
                if (time_counter_144 == params_340[1]) {
                    PACKET(p276, params_340[0], 80, 2);
                    SPAWN(857, 1, p276);
                }
                if (scale_y_120 <= D(0.005f)) {
                    retire();
                    return;
                }
                break;
            }
        case 2:
            if (owner_348->word_174 <= 0) {
                time_counter_144 = 40;
                byte_184 = 0;
            }
            MOVE();
            scale_x_11c += 0.75;
            if (scale_x_11c >= 36.0f) scale_x_11c = 36;
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 40) {
                byte_184 = 0;
                COLORFADE(5, 5);
            }
            STEP();
            break;
        case 3:
            rotation_12c -= 3.0;
            SCALE(scale_x_11c+D(0.1f));
            COLORFADE(10, 10);
            break;
        case 5:
            rotation_12c -= 6.0;
            SCALE(scale_x_11c+D(0.15f));
            COLORFADE(20, 20);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 865:
        switch (sequence_index_13e) {
        case 0:
            {
                if (word_364 == 0) {
                    SCALE(field_370+scale_x_11c);
                    field_370 *= D(0.8f);
                    if (field_370 <= 0.01f) field_370 = 0;
                    if (time_counter_144 == 4) {
                        PACKET(p252, 0, 0, 1);
                        spawn_unparented(865, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p252), 3);
                        owner_348->dispatch_character_wave_handle(55);
                        owner_348->dispatch_character_wave_handle(54);
                    }
                    if (time_counter_144 == 40) {
                        PACKET(p228, 0, 0, 1);
                        spawn_unparented(865, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p228), 3);
                    }
                    if (time_counter_144 == 76) {
                        PACKET(p204, 0, 0, 1);
                        spawn_unparented(865, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p204), 3);
                    }
                    if (time_counter_144 == 112) {
                        PACKET(p180, 0, 0, 1);
                        spawn_unparented(865, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p180), 3);
                    }
                } else {
                    scale_x_11c *= D(0.85f);
                    scale_y_120 += D(0.1f);
                    if (scale_x_11c <= 0.01f) {
                        retire();
                        return;
                    }
                }
                if (owner_348->action_id_13c != 615 || owner_348->frame_index_140 >= 8) word_364 = 1;
            }
            break;
        case 1:
            {
                velocity_x_f4 = 30;
                int mod = time_counter_144%60;
                if (mod == 0 || mod == 10) owner_348->publish_layout_scalar(4);
                if (x_ec >= 2280.0f || x_ec < -1000.0) {
                    retire();
                    return;
                }
                STEP();
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 899:
        switch (sequence_index_13e) {
        case 0:
            scale_x_11c += field_370;
            field_370 *= D(0.9f);
            if (time_counter_144 >= 60) {
                owner_348->release_auxiliary();
                FADE(5, 5);
            }
            break;
        case 1:
            x_ec = owner_348->x_ec;
            break;
        case 2:
            x_ec = owner_348->x_ec;
            if (owner_348->action_id_13c != 794 || owner_348->sequence_index_13e == 1) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
            rotation_12c += field_370;
            field_370 *= D(0.95f);
            SCALE(scale_x_11c+params_340[1]);
            params_340[1] *= D(0.95f);
            FADE(5, 5);
            break;
        case 5:
            velocity_y_f8 -= D(0.3f);
            if (velocity_y_f8 < -5.0f) velocity_y_f8 = -5;
            if (y_f0 <= -230.0) {
                retire();
                return;
            }
            y_f0 += velocity_y_f8;
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(4)) retire();
        return;
    case 900:
        switch (sequence_index_13e) {
        case 0:
            {
                x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]))*params_340[1]+field_370;
                y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]))*params_340[1]+field_374;
                if (word_364 == 0) {
                    advance_six(0);
                    advance_phase(0);
                    params_340[1] += field_378;
                    params_340[0] += facing_104*2;
                    if (field_180 != 0 && ++word_366 >= 15) {
                        word_366 = 0;
                        field_180 = 0;
                        byte_184 = 1;
                    }
                    if (owner_348->word_174 <= 0 || params_340[1] >= 1280.0f) {
                        word_364 = 1;
                        byte_184 = 0;
                        SCALE(4);
                    }
                } else {
                    byte_184 = 0;
                    SCALE(scale_x_11c*D(0.9f));
                    FADE(10, 10);
                }
            }
            break;
        case 1:
            {
                x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0]))*params_340[1]+field_370;
                y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0]))*params_340[1]+field_374;
                if (word_364 == 0) {
                    advance_six(0);
                    advance_phase(0);
                    params_340[0] += facing_104*2;
                    params_340[1] += field_378;
                    field_378 -= D(0.2f);
                    if (field_378 < 0.0) field_378 = 0;
                    if (field_378 == 0.0 && ++word_36a >= 40) {
                        word_36a = 0;
                        field_378 = 10;
                    }
                    if (field_180 != 0 && ++word_366 >= 15) {
                        word_366 = 0;
                        field_180 = 0;
                        byte_184 = 1;
                    }
                    if (owner_348->word_174 <= 0 || params_340[1] >= 1280.0f) {
                        word_364 = 1;
                        byte_184 = 0;
                        SCALE(4);
                    }
                } else {
                    byte_184 = 0;
                    SCALE(scale_x_11c*D(0.9f));
                    FADE(10, 10);
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(4)) retire();
        return;
    case 910:
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->word_186 == 0) rotation_12c += 20.0;
            if (related_34c != 0) {
                x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
                y_f0 = related_34c->y_f0+130.0f+related_34c->velocity_y_f8;
            } else {
                release_auxiliary();
                x_ec = facing_104*owner_348->velocity_x_f4+owner_348->x_ec;
                y_f0 = owner_348->y_f0+130.0f+owner_348->velocity_y_f8;
                if (owner_348->action_id_13c != 720 && owner_348->action_id_13c != 721) {
                    retire();
                    return;
                }
                if (owner_348->sequence_index_13e == 3) FADE(20, 20);
            }
            break;
        case 1:
        case 6:
            if (owner_348->action_id_13c == 720 || owner_348->action_id_13c == 721) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0;
            }
            break;
        case 2:
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0;
            if ((owner_348->action_id_13c != 720 && owner_348->action_id_13c != 721) || (owner_348->action_id_13c == 720 && owner_348->sequence_index_13e != 0) || (owner_348->action_id_13c == 721 && owner_348->sequence_index_13e != 0)) {
                next_sequence_block();
                return;
            }
            break;
        case 4:
            rotation_12c += field_370;
            field_370 *= D(0.95f);
            SCALE(scale_x_11c+params_340[1]);
            params_340[1] *= D(0.95f);
            FADE(5, 5);
            break;
        case 5:
            velocity_y_f8 = -20;
            x_ec = owner_348->x_ec;
            if (y_f0 <= owner_348->y_f0-230.0) {
                retire();
                return;
            }
            y_f0 += velocity_y_f8;
            break;
        case 7:
            if (owner_348->action_id_13c == 720 || owner_348->action_id_13c == 721) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0;
            }
            if ((owner_348->action_id_13c != 720 && owner_348->action_id_13c != 721) || (owner_348->action_id_13c == 720 && owner_348->sequence_index_13e >= 2) || (owner_348->action_id_13c == 721 && owner_348->sequence_index_13e >= 2)) {
                next_sequence_block();
                return;
            }
            break;
        case 9:
            x_ec = owner_348->x_ec;
            velocity_y_f8 -= D(0.3f);
            rotation_12c -= 40.0;
            aux_154->field_ec = stage_surface_height();
            field_370 += velocity_y_f8;
            y_f0 = field_370+owner_348->y_f0;
            owner_348->rotation_12c = rotation_12c;
            if (field_370 >= 0.0) {
                owner_348->select_sequence(2);
                owner_348->x_ec = x_ec;
                owner_348->y_f0 = y_f0;
                owner_348->velocity_y_f8 = velocity_y_f8;
                owner_348->field_100 = 0.3f;
                {
                    retire();
                    return;
                }
            }
            break;
        case 10:
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0+field_370;
            aux_154->field_e8 = x_ec;
            aux_154->field_ec = owner_348->y_f0;
            field_370 += 20.0;
            if (field_370 > -115.0) field_370 = -115;
            if (owner_348->word_186 == 0) rotation_12c -= 40.0;
            if (owner_348->action_id_13c != 721) {
                retire();
                return;
            }
            if (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 == 2) {
                next_sequence_block();
                velocity_y_f8 = 17.5f;
            }
            if (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 == 1) {
                switch (g_battle_difficulty) {
                case 1:
                    if (time_counter_144%6 == 0) {
                        PACKET(p592, -50.0-RND(50), RND(50)*D(0.1f)+5.0, 12);
                        spawn_unparented(910, facing_104*150+x_ec, owner_348->y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p592), 3);
                    }
                    break;
                case 2:
                    if (time_counter_144%4 == 0) {
                        PACKET(p592, -50.0-RND(50), RND(80)*D(0.1f)+8.0, 12);
                        spawn_unparented(910, facing_104*150+x_ec, owner_348->y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p592), 3);
                    }
                    break;
                case 3:
                    if (time_counter_144%2 == 0) {
                        PACKET(p592, -50.0-RND(50), RND(100)*D(0.1f)+10.0, 12);
                        spawn_unparented(910, facing_104*150+x_ec, owner_348->y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p592), 3);
                    }
                    break;
                }
            }
            break;
        case 11:
            if (owner_348->action_id_13c != 721) {
                retire();
                return;
            }
            x_ec = owner_348->x_ec;
            aux_154->field_e8 = x_ec;
            velocity_y_f8 -= 0.5;
            rotation_12c -= 40.0;
            field_370 += velocity_y_f8;
            y_f0 = field_370+owner_348->y_f0;
            owner_348->rotation_12c = rotation_12c;
            if (field_370 >= 0.0) {
                owner_348->select_sequence(2);
                owner_348->x_ec = x_ec;
                owner_348->y_f0 = y_f0;
                owner_348->velocity_y_f8 = velocity_y_f8;
                owner_348->field_100 = 1;
                {
                    retire();
                    return;
                }
            }
            break;
        case 12:
            if (word_364 == 0) {
                if (field_180 != 0 || owner_348->word_174 <= 0 || (y_f0 <= 0.0 && velocity_y_f8 < 0.0)) {
                    SCALE(3);
                    word_364 = 1;
                }
                velocity_y_f8 -= D(0.15f);
                STEP();
            } else {
                SCALE(scale_x_11c*D(0.9f));
                COLORFADE(10, 10);
            }
            if (x_ec < -50.0 || x_ec > 1330.0f) {
                retire();
                return;
            }
            break;
        case 13:
            velocity_y_f8 -= D(0.15f);
            STEP();
            SCALE(scale_x_11c*D(0.9f));
            COLORFADE(10, 10);
            if (x_ec < -50.0 || x_ec > 1330.0f) {
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(4)) {
            retire();
            return;
        }
        if (ENTRY(9)) retire();
        return;
    case 920:
        switch (sequence_index_13e) {
        case 0:
            {
                if (time_counter_144 >= 60) {
                    if (target_170->x_ec-x_ec > 0.0) facing_104 = 1;
                    else facing_104 = -1;
                    if (time_counter_144 == 60) {
                        PACKET(p400, 0, RND(10)+30.0, 1);
                        SPAWN(920, 1, p400);
                        p400[2] = 2;
                        SPAWN(920, 1, p400);
                        owner_348->dispatch_character_wave_handle(2);
                    }
                    SCALE(scale_x_11c*D(0.95f));
                    FADE(6, 6);
                } else {
                    scale_y_120 = field_370*(1.0-field_374);
                    field_374 *= D(0.95f);
                    if (time_counter_144 >= 15) {
                        scale_x_11c = field_370*(1.0-field_378);
                        field_378 *= D(0.95f);
                    }
                }
            }
            break;
        case 1:
            {
                if (word_364 == 0) {
                    if (time_counter_144 >= 20) release_auxiliary();
                    if (owner_348->word_174 <= 0) word_364 = 1;
                } else {
                    release_auxiliary();
                    scale_y_120 *= D(0.9f);
                    scale_x_11c += D(0.05f);
                    FADE(10, 10);
                }
                if (OUTSIDE(1480.0f, -200.0, 1100.0f, -150.0f)) {
                    retire();
                    return;
                }
                STEP();
            }
            break;
        case 2:
            {
                SCALE(field_370+scale_x_11c);
                field_370 *= D(0.9f);
                FADE(10, 10);
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 930:
        switch (sequence_index_13e) {
        case 0:
            rotation_12c += 3.0;
            if (time_counter_144 >= 80) {
                SCALE(scale_x_11c+D(0.2f));
                COLORFADE(25, 25);
            } else {
                if (time_counter_144%6 == 0) {
                    PACKET(p156, rotation_12c, scale_x_11c, 3);
                    SPAWN(930, 1, p156);
                }
                switch (g_battle_difficulty) {
                case 3:
                    if (time_counter_144 == 40 || time_counter_144 == 45 || time_counter_144 == 50) {
                        PACKET(p424, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                        spawn_unparented(930, lookup_orientation_cosine_quantized_abs(180.0f-p424[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p424[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p424), 3);
                        owner_348->dispatch_character_wave_handle(22);
                    }
                    break;
                case 2:
                    if (time_counter_144 == 40 || time_counter_144 == 45 || time_counter_144 == 50) {
                        PACKET(p508, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                        spawn_unparented(930, lookup_orientation_cosine_quantized_abs(180.0f-p508[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p508[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p508), 3);
                        owner_348->dispatch_character_wave_handle(22);
                    }
                    break;
                case 1:
                    if (time_counter_144 == 45 || time_counter_144 == 50) {
                        PACKET(p496, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                        spawn_unparented(930, lookup_orientation_cosine_quantized_abs(180.0f-p496[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p496[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p496), 3);
                        owner_348->dispatch_character_wave_handle(22);
                    }
                    break;
                case 0:
                    if (time_counter_144 == 50) {
                        PACKET(p472, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                        spawn_unparented(930, lookup_orientation_cosine_quantized_abs(180.0f-p472[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p472[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p472), 3);
                        owner_348->dispatch_character_wave_handle(22);
                    }
                    break;
                }
                SCALE(1.0-field_370);
                field_370 *= D(0.9f);
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            {
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
                float width = static_cast<float>(18.0-field_370);
                scale_x_11c = width+width;
                scale_y_120 *= D(0.95f);
                field_370 *= D(0.8f);
                if (color_g_111 >= 3) {
                    color_r_112 -= 3;
                    color_g_111 -= 3;
                } else {
                    color_r_112 = 0;
                    color_g_111 = 0;
                }
                if (time_counter_144 == params_340[1]) {
                    PACKET(p132, params_340[0], 80, 2);
                    SPAWN(930, 1, p132);
                }
                if (scale_y_120 <= D(0.005f)) {
                    retire();
                    return;
                }
                break;
            }
        case 2:
            if (owner_348->word_174 <= 0) {
                time_counter_144 = 40;
                byte_184 = 0;
            }
            MOVE();
            scale_x_11c += 0.75;
            scale_y_120 *= D(0.98f);
            if (time_counter_144 >= 40) {
                byte_184 = 0;
                COLORFADE(5, 5);
            }
            STEP();
            break;
        case 3:
            rotation_12c -= 3.0;
            SCALE(scale_x_11c+D(0.1f));
            COLORFADE(10, 10);
            break;
        case 4:
            rotation_12c += 3.0;
            if (time_counter_144 >= 80) {
                SCALE(scale_x_11c+D(0.2f));
                COLORFADE(25, 25);
            } else {
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%6 == 0) {
                    PACKET(p108, rotation_12c, scale_x_11c, 3);
                    SPAWN(812, 1, p108);
                }
                if (time_counter_144 == 40 || time_counter_144 == 45 || time_counter_144 == 50 || time_counter_144 == 55 || time_counter_144 == 60) {
                    PACKET(p388, RND(360), 80.0-static_cast<float>(time_counter_144), 1);
                    spawn_unparented(812, lookup_orientation_cosine_quantized_abs(180.0f-p388[0])*1280.0*facing_104+x_ec, lookup_orientation_sine_quantized_abs(180.0f-p388[0])*1280.0+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p388), 3);
                    owner_348->dispatch_character_wave_handle(22);
                }
                SCALE(1.0-field_370);
                field_370 *= D(0.9f);
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
            }
            break;
        case 5:
            rotation_12c -= 6.0;
            SCALE(scale_x_11c+D(0.15f));
            COLORFADE(20, 20);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 940:
        switch (sequence_index_13e) {
        case 1:
            if (word_364 == 0) {
                if (owner_348->word_174 <= 0) {
                    word_364 = 1;
                    return;
                }
                scale_x_11c = (1.0-field_370)*15.0;
                field_370 *= D(0.95f);
                rotation_12c = (1.0-field_374)*360.0+params_340[0];
                field_374 *= D(0.92f);
                if (time_counter_144 >= 60) {
                    if (scale_y_120 < 2.0f) scale_y_120 += D(0.05f);
                    if (scale_y_120 >= 2.0f) {
                        word_364 = 0;
                        scale_y_120 = 2;
                        next_sequence_block();
                        byte_184 = 1;
                        return;
                    }
                }
            } else {
                byte_184 = 0;
                scale_y_120 *= D(0.9f);
                COLORFADE(5, 5);
            }
            break;
        case 2:
            advance_six(0);
            advance_phase(0);
            if (word_364 != 0) {
                byte_184 = 0;
                scale_y_120 *= D(0.9f);
                COLORFADE(5, 5);
                break;
            }
            if (owner_348->word_174 <= 0) {
                word_364 = 1;
                return;
            }
            {
                int counter = time_counter_144;
                if (counter >= 30) {
                    int interval;
                    switch (g_battle_difficulty) {
                    case 3:
                        interval = 6;
                        break;
                    case 2:
                        interval = 8;
                        break;
                    case 1:
                        interval = 10;
                        break;
                    case 0:
                        interval = 20;
                        break;
                    }
                    if (counter%interval == 0) {
                        float radius = static_cast<float>(counter-20)*10.0;
                        if (radius <= 1480.0f) {
                            owner_348->dispatch_character_wave_handle(2);
                            PACKET(p580, rotation_12c+90.0+params_340[1]*0.5, 3, 3);
                            spawn_unparented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(-rotation_12c))*radius+x_ec, static_cast<float>(lookup_orientation_sine_quantized_abs(-rotation_12c))*radius+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p580), 3);
                            p580[0] = (rotation_12c-90.0)-params_340[1]*0.5;
                            spawn_unparented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(-rotation_12c))*radius+x_ec, static_cast<float>(lookup_orientation_sine_quantized_abs(-rotation_12c))*radius+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p580), 3);
                            PACKET(p580, 0, 0, 4);
                            spawn_unparented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(-rotation_12c))*radius+x_ec, static_cast<float>(lookup_orientation_sine_quantized_abs(-rotation_12c))*radius+y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p580), 3);
                        }
                    }
                    if (time_counter_144 >= 90) word_364 = 1;
                }
            }
            break;
        case 3:
            scale_x_11c += D(0.01f);
            if (field_180 != 0 || y_f0 <= 0.0 || owner_348->word_174 <= 0) {
                SCALE(2);
                select_sequence(4);
                return;
            }
            STEP();
            if (OUTSIDE(1480.0f, -200.0, 1100.0f, -150.0f)) {
                retire();
                return;
            }
            break;
        case 4:
            SCALE(scale_x_11c*D(0.9f));
            COLORFADE(10, 10);
            break;
        case 5:
            SCALE(scale_x_11c+D(0.2f));
            COLORFADE(10, 10);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 980:
        update_ping_pong_motion();
        if (advance_frame()) retire();
        return;
    case 981:
        if (sequence_index_13e == 0 || sequence_index_13e == 1) {
            short owner_action = owner_348->action_id_13c;
            if ((owner_action == 199 || owner_action == 198 || owner_action == 197) && owner_348->frame_index_140 <= 8) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0;
            }
            if (sequence_index_13e == 1 && (owner_348->action_id_13c == 199 || owner_348->action_id_13c == 198 || owner_348->action_id_13c == 197) && owner_348->frame_index_140 >= 9) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 3 || sequence_index_13e == 4) {
            short owner_action = owner_348->action_id_13c;
            if ((owner_action == 199 || owner_action == 198 || owner_action == 197) && owner_348->frame_index_140 >= 10 && owner_348->frame_index_140 <= 22) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0+228.0;
            }
            if (sequence_index_13e == 4 && (owner_348->action_id_13c == 199 || owner_348->action_id_13c == 198 || owner_348->action_id_13c == 197) && owner_348->frame_index_140 >= 22) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 6) {
            rotation_12c += field_370;
            field_370 *= D(0.95f);
            SCALE(scale_x_11c+params_340[1]);
            params_340[1] *= D(0.95f);
            FADE(5, 5);
        }
        if (advance_frame()) retire();
        if (ENTRY(3)) {
            retire();
            return;
        }
        if (ENTRY(6)) retire();
        return;
    case 998:
        rotation_12c += params_340[0];
        if (sequence_index_13e == 0) {
            if (owner_348->action_id_13c > 153 && owner_348->action_id_13c < 158) {
                x_ec = facing_104*60+owner_348->x_ec;
                y_f0 = owner_348->y_f0+80.0;
            }
            if (owner_348->action_id_13c > 149 && owner_348->action_id_13c < 154) {
                x_ec = facing_104*80+owner_348->x_ec;
                y_f0 = owner_348->y_f0+130.0;
            }
            if (owner_348->action_id_13c == 158) {
                x_ec = facing_104*75+owner_348->x_ec;
                y_f0 = owner_348->y_f0+140.0;
            }
            if (owner_348->action_id_13c < 150 || owner_348->action_id_13c > 158) {
                next_sequence_block();
                owner_348->byte_751 = 0;
            }
        }
        if (sequence_index_13e == 1) FADE(10, 10);
        if (advance_frame()) retire();
        return;
    case 999:
        color_a_113 = owner_348->color_a_113;
        if (sequence_index_13e == 0) y_f0 = owner_348->y_f0;
        if (sequence_index_13e < 3) x_ec = owner_348->x_ec;
        owner_348->word_7a4 = 1;
        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0 && ((owner_348->action_id_13c >= 70 && owner_348->action_id_13c <= 88) || owner_348->action_id_13c == 181 || owner_348->action_id_13c == 180 || owner_348->action_id_13c == 145)) {
            retire();
            owner_348->word_7a4 = 0;
            return;
        }
        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0 && owner_348->action_id_13c >= 100 && owner_348->action_id_13c <= 111) {
            retire();
            owner_348->word_7a4 = 0;
            return;
        }
        if (sequence_index_13e == 0 && (owner_348->action_id_13c == 96 || owner_348->action_id_13c == 97) && owner_348->sequence_index_13e == 3) {
            next_sequence_block();
            rotation_12c = 0;
            return;
        }
        if ((sequence_index_13e == 1 || sequence_index_13e == 2) && (owner_348->action_id_13c == 199 || owner_348->action_id_13c == 198 || owner_348->action_id_13c == 197 || owner_348->action_id_13c == 796 || owner_348->action_id_13c == 771) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 1) {
            select_sequence(3);
            return;
        }
        if (sequence_index_13e == 0) rotation_12c -= 35.0;
        if (advance_frame()) {
            retire();
            owner_348->word_7a4 = 0;
        }
        return;
    default:
        advance_frame();
        return;
    }
}
#undef D
#undef RND
#undef MOVE
#undef STEP
#undef SCALE
#undef FADE
#undef FADEGT
#undef COLORFADE
#undef ENTRY
#undef OUTSIDE
#undef PACKET
#undef SPAWN

} // namespace th105
