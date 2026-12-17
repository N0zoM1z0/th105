// Canonical exact JP1.06a 0x00632C30 IkuObject slot +0x28 action-state update root.
// Evidence: docs/IKU_OBJECT_UPDATE_2026_10_25.md.
#include "characters/IkuObjectUpdate.hpp"
#include <math.h>
namespace th105 {
#define D(x) static_cast<double>(x)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_340[0],params_340[1])
#define STEP() do {x_ec+=facing_104*velocity_x_f4;y_f0+=velocity_y_f8;} while(0)
#define SCALE(v) scale_y_120=scale_x_11c=static_cast<float>(v)
#define ENTRY(p) (time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==p)
#define SPAWN(a,l,p) spawn_unparented(a,x_ec,y_f0,static_cast<unsigned char>(facing_104),l,reinterpret_cast<const unsigned *>(p),3)
#define PACKET(p,a,b,c) do {p[0]=a;p[1]=b;p[2]=c;} while(0)
#define FADE(t,d) do {if(color_a_113>=t)color_a_113-=d;else{retire();return;}} while(0)
#define FADEGT(t,d) do {if(color_a_113>t)color_a_113-=d;else{retire();return;}} while(0)
#define COLORFADE(d) do {if(color_a_113>=d){color_r_112-=d;color_g_111-=d;color_a_113-=d;}else{retire();return;}} while(0)
#define WARMCOLOR(d) do {if(color_g_111>=d){color_g_111-=d;color_r_112-=d;}else{color_g_111=0;color_r_112=0;FADE(d,d);}} while(0)
#define OUTSIDE(xh,xl,yh,yl) (x_ec>xh || x_ec<xl || y_f0>yh || y_f0<yl)
void IkuObjectUpdateView::update_action_state()
{
    // Each packet is consumed by a real object request. Names are provisional.
    float p312[3], p24[3], p384[3], p192[3], p468[3], p360[3], p96[3], p336[3], p556[3], p168[3], p420[3], p48[3], p288[3], p456[3], p504[3], p144[3], p264[3], p568[3], p444[3], p72[3], p240[3], p120[3], p216[3], p408[3], p492[3], p396[3], p372[3], p540[3], p348[3], p324[3], p300[3], p276[3], p252[3], p228[3], p432[3], p480[3], p204[3], p516[3], p180[3], p156[3], p132[3], p108[3], p528[3], p84[3], p60[3], p36[3], p580[3], p12[3];
    switch (action_id_13c) {
    case 800:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 0, 3)) {
                retire();
                return;
            }
            MOVE();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (frame_timer_142 > 180 || field_180 != 0 || y_f0 <= 0.0) {
                rotation_12c = RND(360);
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            break;
        case 1:
            SCALE(scale_x_11c+D(0.05f));
            break;
        }
        STEP();
        if (advance_frame()) retire();
        if (ENTRY(2)) retire();
        return;
    case 801:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            params_340[1] -= 0.5;
            if (params_340[1] < 2.0f) params_340[1] = 2;
            MOVE();
            if (advance_six(15)) {
                rotation_12c = RND(360);
                select_sequence(2);
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 15) {
                field_180 = 0;
                word_364 = 0;
            }
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (time_counter_144 >= 60) {
                owner_348->dispatch_character_wave_handle(2);
                p312[1] = 15;
                p312[2] = 1;
                for (int angle = 0; angle < 360; angle += 90) {
                    p312[0] = angle+45.0;
                    SPAWN(801, 1, p312);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            if (emit_repeated(0, 0, 3)) {
                retire();
                return;
            }
            params_340[1] -= D(0.7f);
            if (params_340[1] < 1.0f) params_340[1] = 1;
            MOVE();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (time_counter_144 >= 60 || byte_184 <= 0) {
                rotation_12c = RND(360);
                select_sequence(2);
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            break;
        case 2:
            SCALE(scale_x_11c+D(0.05f));
            break;
        case 3:
            if (time_counter_144%10 == 0) params_340[0] = -params_340[0];
            advance_six(0);
            advance_phase(1);
            if (field_180 == 4 || field_180 == 8) {
                PACKET(p24, RND(360), 0, 2);
                SPAWN(801, 1, p24);
                field_180 = 0;
                {
                    retire();
                    return;
                }
            }
            if (field_180 != 0) {
                PACKET(p384, RND(360), 0, 2);
                SPAWN(801, 1, p384);
                field_180 = 0;
                byte_184 = 0;
            }
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            MOVE();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            break;
        case 4:
            if (related_34c != 0) {
                x_ec = RND(40)+related_34c->x_ec-20.0;
                y_f0 = RND(40)+related_34c->y_f0-20.0;
            } else {
                color_a_113 = 0;
                word_364 -= 5;
                if (word_364 <= 0) {
                    word_364 = 0;
                    {
                        retire();
                        return;
                    }
                }
                set_secondary_flags(0, 1);
                set_secondary_alpha(static_cast<unsigned char>(word_364));
            }
            break;
        case 5:
            {
                if (emit_repeated(0, 2, 4)) {
                    retire();
                    return;
                }
                advance_six(5);
                if (advance_phase(3)) {
                    retire();
                    return;
                }
                if (field_180 != 0) {
                    if (byte_184 <= 0) {
                        retire();
                        return;
                    }
                    if (++word_364 >= 4) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                }
                if (time_counter_144%5 == 0) {
                    PACKET(p192, -atan2_degrees(velocity_y_f8, velocity_x_f4), 0, 6);
                    SPAWN(801, 1, p192);
                }
                if (D(velocity_y_f8)+y_f0 <= stage_surface_height() && velocity_y_f8 < 0.0) velocity_y_f8 *= -1.0;
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1280.0f) {
                    retire();
                    return;
                }
                break;
            }
        case 6:
            if (time_counter_144 >= 10) {
                byte_184 = 0;
                WARMCOLOR(10);
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        if (ENTRY(3)) retire();
        return;
    case 802:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                if (emit_repeated(0, 2, 5)) {
                    retire();
                    return;
                }
                if (y_f0 < stage_surface_height()) {
                    next_sequence_block();
                    return;
                }
                rotation_12c += 38.0;
                advance_six(0);
                if (time_counter_144 >= 90) {
                    byte_184 = 0;
                    next_sequence_block();
                    return;
                }
                if (field_180 != 0) {
                    if (byte_184 <= 0) {
                        next_sequence_block();
                        return;
                    }
                    if (++word_366 > 5) {
                        field_180 = 0;
                        word_366 = 0;
                    }
                }
                if (time_counter_144%20 == 0) {
                    if (y_f0-stage_surface_height() <= 200.0) {
                        for (int angle = 0; angle < 360; angle += 60) {
                            p468[0] = angle+30.0+RND(30);
                            p468[1] = 20;
                            p468[2] = 2;
                            if (p468[0] >= 0.0 && p468[0] <= 180.0f) {
                                spawn_unparented(802, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p468), 3);
                            } else {
                                spawn_unparented(802, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p468), 3);
                            }
                        }
                    }
                }
                params_340[1] -= 0.5;
                if (params_340[1] <= 3.0f) params_340[1] = 3;
                MOVE();
                STEP();
                break;
            }
        case 1:
            rotation_12c += 38.0;
            SCALE(scale_x_11c*D(0.85f));
            FADE(7, 7);
            STEP();
            break;
        case 2:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            break;
        case 3:
            rotation_12c -= 25.0;
            if (related_34c) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->sequence_index_13e != 0) {
                    SCALE(scale_x_11c-D(0.02f));
                    FADEGT(10, 10);
                } else if (time_counter_144%10 == 0) {
                    PACKET(p360, field_124, 0, 4);
                    SPAWN(802, 1, p360);
                }
            } else {
                FADEGT(10, 10);
            }
            break;
        case 4:
            rotation_12c -= 25.0;
            SCALE(scale_x_11c+D(0.05f));
            velocity_x_f4 *= D(0.95f);
            FADEGT(10, 10);
            STEP();
            break;
        case 5:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            x_ec += facing_104*velocity_x_f4*0.25;
            y_f0 += velocity_y_f8;
            break;
        }
        if (advance_frame()) retire();
        return;
    case 810:
        if (field_180 == 5 || (owner_348->action_id_13c != 500 && owner_348->action_id_13c != 501)) {
            retire();
            return;
        }
        position_relative(130, 125);
        if (sequence_index_13e == 1 && owner_348->frame_index_140 >= 12) {
            select_sequence(2);
            return;
        }
        if (owner_348->word_186 > 0 && sequence_index_13e <= 1) return;
        if (advance_frame()) retire();
        return;
    case 811:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                field_370 += 3.0;
                if (field_370 >= 90.0f) field_370 = 90;
                double wave = lookup_orientation_sine_quantized_abs(field_370);
                SCALE(wave+wave);
                if (time_counter_144 >= 5) FADE(15, 15);
            }
            break;
        case 1:
            {
                if (owner_348->action_id_13c != 520 && owner_348->action_id_13c != 521) {
                    retire();
                    return;
                }
                position_relative(0, 0);
            }
            break;
        }
        if (owner_348->word_186 == 0 && advance_frame()) retire();
        if (ENTRY(2)) retire();
        return;
    case 812:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                    for (int n = 0; n < 30; ++n) {
                        emit_fighter_effect_433cc0(201, static_cast<float>(static_cast<float>(static_cast<unsigned>(selector_random_roll(30)-15))+x_ec), static_cast<float>(facing_104*n*30+y_f0+RND(15)), static_cast<unsigned char>(facing_104), 1);
                    }
                    {
                        retire();
                        return;
                    }
                }
                y_f0 -= 160.0;
                if (y_f0 < stage_surface_height()) y_f0 = stage_surface_height();
                advance_six(0);
                if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 10) {
                    word_364 = 0;
                    field_180 = 0;
                }
                if (time_counter_144 >= 30) {
                    scale_x_11c *= D(0.95f);
                    if (time_counter_144 >= 25) FADE(15, 15);
                }
                break;
            }
        case 1:
            if (owner_348->action_id_13c != 540) {
                retire();
                return;
            }
            field_370 -= 120.0;
            if (field_370 < 0.0) field_370 = 0;
            y_f0 = owner_348->y_f0+320.0+field_370;
            x_ec = owner_348->x_ec;
            advance_six(0);
            if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 10) {
                word_364 = 0;
                field_180 = 0;
            }
            if (time_counter_144 >= 20) {
                scale_x_11c *= D(0.95f);
                if (time_counter_144 >= 25) FADE(15, 15);
            }
            break;
        case 2:
            if (owner_348->action_id_13c != 540) {
                retire();
                return;
            }
            y_f0 = owner_348->y_f0;
            x_ec = owner_348->x_ec;
            advance_six(0);
            advance_phase(5);
            if (time_counter_144 >= 20) COLORFADE(15);
            break;
        case 3:
            if (owner_348->action_id_13c != 540) {
                retire();
                return;
            }
            y_f0 = owner_348->y_f0;
            x_ec = owner_348->x_ec;
            if (time_counter_144 >= 20) COLORFADE(15);
            break;
        case 4:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*D(0.2f);
            SCALE(scale_x_11c*D(0.99f));
            if (time_counter_144 >= 12) FADEGT(5, 5);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 813:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                if (owner_348->action_id_13c != 560 && owner_348->action_id_13c != 561 && owner_348->action_id_13c != 562 && owner_348->action_id_13c != 563) word_364 = 1;
                advance_six(0);
                advance_phase(3);
                if (time_counter_144%5 == 0) {
                    PACKET(p96, params_340[0], 0, 2);
                    SPAWN(813, 1, p96);
                }
                if (time_counter_144%2 == 0) {
                    PACKET(p336, RND(360), RND(10)+2.0, 4);
                    SPAWN(813, 1, p336);
                }
                if (time_counter_144 >= 25 && owner_348->byte_750 != 0 && word_364 == 0) {
                    byte_184 = 0;
                    field_180 = 0;
                    select_sequence(3);
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
                if (time_counter_144 >= 180) {
                    retire();
                    return;
                }
                MOVE();
                STEP();
                break;
            }
        case 1:
            SCALE(scale_x_11c+D(0.01f));
            break;
        case 2:
            if (time_counter_144 >= 20) WARMCOLOR(10);
            break;
        case 3:
            if (emit_repeated(0, 3, 5) || time_counter_144 >= 180) {
                retire();
                return;
            }
            advance_six(0);
            advance_phase(3);
            if (time_counter_144 <= 10) {
                byte_184 = 0;
                if (owner_348->byte_607 >= 4) time_counter_144 = 10;
                if (time_counter_144 == 10) {
                    params_340[0] = -atan2_degrees(target_170->y_f0+100.0-y_f0, facing_104*(target_170->x_ec-x_ec));
                    byte_184 = 1;
                    PACKET(p556, RND(360), 0, 1);
                    SPAWN(813, 1, p556);
                    if (owner_348->byte_607 >= 4) {
                        PACKET(p556, params_340[0]+20.0, params_340[1], 5);
                        SPAWN(813, 1, p556);
                        PACKET(p556, params_340[0]-20.0, params_340[1], 5);
                        SPAWN(813, 1, p556);
                    }
                }
            } else {
                MOVE();
                if (time_counter_144%5 == 0) {
                    PACKET(p168, params_340[0], 0, 2);
                    SPAWN(813, 1, p168);
                }
                if (time_counter_144%2 == 0) {
                    PACKET(p420, RND(360), RND(10)+2.0, 4);
                    SPAWN(813, 1, p420);
                }
            }
            STEP();
            break;
        case 4:
            params_340[1] *= D(0.9f);
            MOVE();
            scale_x_11c += D(0.1f);
            scale_y_120 *= D(0.9f);
            if (time_counter_144 >= 25) {
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        case 5:
            if (emit_repeated(0, 1, 2)) {
                retire();
                return;
            }
            if (time_counter_144 >= 180) {
                retire();
                return;
            }
            advance_six(0);
            advance_phase(1);
            MOVE();
            if (time_counter_144%5 == 0) {
                PACKET(p48, params_340[0], 0, 2);
                SPAWN(813, 1, p48);
            }
            if (time_counter_144%10 == 0) {
                PACKET(p288, RND(360), RND(10)+2.0, 4);
                SPAWN(813, 1, p288);
            }
            STEP();
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) {
            retire();
            return;
        }
        if (ENTRY(3)) retire();
        return;
    case 815:
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            if (owner_348->action_id_13c != 505) {
                retire();
                return;
            }
            if ((owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 >= 13) || (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 7)) {
                word_366 = 1;
                byte_184 = 0;
            } else {
                position_relative(150, 120);
                advance_six(0);
                if (field_180 != 0 && ++word_364 >= 6) {
                    field_180 = 0;
                    word_364 = 0;
                }
            }
            if (word_366 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_r_112 -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            if (owner_348->action_id_13c != 505) {
                retire();
                return;
            }
            if ((owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 13) || (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 7)) {
                word_366 = 1;
                byte_184 = 0;
            } else {
                position_relative(150, 120);
                advance_six(0);
                if (field_180 != 0 && ++word_364 >= 6) {
                    field_180 = 0;
                    word_364 = 0;
                }
            }
            if (word_366 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_r_112 -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            break;
        case 3:
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            if (owner_348->action_id_13c != 506) {
                retire();
                return;
            }
            if ((owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 >= 13) || (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 7)) {
                word_366 = 1;
                byte_184 = 0;
            } else {
                position_relative(150, 195);
                advance_six(0);
                if (field_180 != 0 && ++word_364 >= 6) {
                    field_180 = 0;
                    word_364 = 0;
                }
            }
            if (word_366 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_r_112 -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            if (owner_348->action_id_13c != 506) {
                retire();
                return;
            }
            if ((owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 13) || (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 7)) {
                word_366 = 1;
                byte_184 = 0;
            } else {
                position_relative(150, 195);
                advance_six(0);
                if (field_180 != 0 && ++word_364 >= 6) {
                    field_180 = 0;
                    word_364 = 0;
                }
            }
            if (word_366 == 1) {
                SCALE(scale_x_11c*D(0.85f));
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_r_112 -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) {
            retire();
            return;
        }
        if (ENTRY(3)) retire();
        return;
    case 816:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 6:
            {
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                if (y_f0 < stage_surface_height()) {
                    select_sequence(1);
                    return;
                }
                rotation_12c += 38.0;
                advance_six(0);
                if (field_180 != 0 || time_counter_144 >= (owner_348->byte_609+6)*10) {
                    for (int angle = 0; angle < 360; angle += 60) {
                        PACKET(p456, angle+30.0+RND(30), 20, 2);
                        if (p456[0] >= 0.0 && p456[0] <= 180.0f) {
                            SPAWN(816, 1, p456);
                        } else {
                            SPAWN(816, -1, p456);
                        }
                    }
                    select_sequence(1);
                    return;
                }
                if (time_counter_144%20 == 0) {
                    if (y_f0-stage_surface_height() <= 200.0) {
                        for (int angle = 0; angle < 360; angle += 60) {
                            PACKET(p504, angle+30.0+RND(30), 20, 2);
                            if (p504[0] >= 0.0 && p504[0] <= 180.0f) {
                                spawn_unparented(816, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p504), 3);
                            } else {
                                spawn_unparented(816, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p504), 3);
                            }
                        }
                    }
                }
                params_340[1] -= 0.5;
                if (params_340[1] <= 1.5f) params_340[1] = 1.5f;
                MOVE();
                STEP();
                break;
            }
        case 1:
            rotation_12c += 38.0;
            SCALE(scale_x_11c*D(0.85f));
            FADE(7, 7);
            STEP();
            break;
        case 2:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*0.25;
            break;
        case 3:
            rotation_12c -= 25.0;
            if (related_34c) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->sequence_index_13e == 0 || related_34c->sequence_index_13e == 6) {
                    if (time_counter_144%10 == 0) {
                        PACKET(p144, rotation_12c, 0, 4);
                        SPAWN(816, 1, p144);
                    }
                    break;
                }
                SCALE(scale_x_11c-D(0.02f));
            }
            FADEGT(10, 10);
            break;
        case 4:
            rotation_12c -= 25.0;
            SCALE(scale_x_11c+D(0.05f));
            velocity_x_f4 *= D(0.95f);
            FADEGT(10, 10);
            STEP();
            break;
        case 5:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) FADEGT(5, 5);
            x_ec += facing_104*velocity_x_f4*0.25;
            y_f0 += velocity_y_f8;
            break;
        }
        if (advance_frame()) retire();
        return;
    case 817:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c*D(0.9f));
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_r_112 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            scale_x_11c *= D(0.99f);
            scale_y_120 -= D(0.001f);
            advance_six(0);
            advance_phase(0);
            field_370 *= D(0.95f);
            if (field_370 <= D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_r_112 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            {
                double scale = scale_x_11c;
                SCALE(scale+field_370);
            }
            field_370 *= D(0.85f);
            if (field_370 <= D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 3) {
                if (color_a_113 >= 25) {
                    color_a_113 -= 25;
                    color_g_111 -= 25;
                    color_r_112 -= 25;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*D(0.2f);
            SCALE(scale_x_11c*D(0.99f));
            if (time_counter_144 >= 12) FADEGT(5, 5);
            break;
        case 5:
            velocity_y_f8 = 6;
            y_f0 += 6.0;
            if (emit_repeated(0, 0, 0)) word_364 = 1;
            scale_x_11c *= D(0.95f);
            scale_y_120 += 0.5;
            if (scale_x_11c <= 0.01f && word_364 == 0) {
                PACKET(p264, 0, params_340[1], 8);
                SPAWN(817, 1, p264);
                {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            y_f0 *= D(0.85f);
            scale_x_11c *= D(0.99f);
            scale_y_120 *= D(0.95f);
            if (time_counter_144 >= 45) {
                retire();
                PACKET(p568, 0, 0, 2);
                spawn_unparented(817, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p568), 3);
                p568[2] = 3;
                spawn_unparented(817, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p568), 3);
                p568[2] = 7;
                spawn_unparented(817, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p568), 3);
                for (int angle = 0; angle < 360; angle += 45) {
                    PACKET(p568, angle+22.5+field_370, 30, 4);
                    if (p568[0] >= 0.0 && p568[0] <= 180.0f) {
                        SPAWN(817, 1, p568);
                    } else {
                        SPAWN(817, -1, p568);
                    }
                }
                owner_348->dispatch_character_wave_handle(13);
                return;
            }
            break;
        case 7:
            if (time_counter_144%4 == 0) rotation_12c = RND(360);
            SCALE(scale_x_11c*D(0.95f));
            field_370 *= D(0.95f);
            if (field_370 <= D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_r_112 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 8:
            if (emit_repeated(0, 0, 0) || target_170->word_174 <= 0) {
                retire();
                return;
            }
            if (time_counter_144 >= owner_348->byte_60a*40+180 || (owner_348->field_6c0 == 0 && params_340[1] == 0.0) || (owner_348->field_6c4 == 0 && params_340[1] == 1.0)) {
                PACKET(p444, 0, 0, 6);
                if (params_340[1] == 0.0) {
                    spawn_unparented(817, target_170->x_ec, 640, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p444), 3);
                } else {
                    spawn_unparented(817, owner_348->x_ec, 640, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p444), 3);
                }
                {
                    retire();
                    return;
                }
            }
            break;
        case 9:
            if (color_a_113 <= 245) color_a_113 += 10;
            else color_a_113 = 255;
            if (related_34c == 0) {
                retire();
                return;
            }
            SCALE(scale_x_11c+D(0.02f));
            break;
        }
        if (advance_frame()) retire();
        return;
    case 818:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (time_counter_144 == 12) {
                turn_heading(0, 360, 100);
                if (owner_348->byte_60b <= 1) {
                    if (params_340[0] > 30.0) params_340[0] = 30;
                    if (params_340[0] < -30.0) params_340[0] = -30;
                } else if (owner_348->byte_60b <= 3) {
                    if (params_340[0] > 45.0f) params_340[0] = 45;
                    if (params_340[0] < -45.0f) params_340[0] = -45;
                } else {
                    if (params_340[0] > 60.0) params_340[0] = 60;
                    if (params_340[0] < -60.0) params_340[0] = -60;
                }
                params_340[1] = 25;
                MOVE();
                byte_184 = 1;
            }
            if (time_counter_144 >= 12 && owner_348->byte_60b >= 4 && velocity_y_f8 < 0.0 && y_f0 <= 0.0) {
                velocity_y_f8 = -velocity_y_f8;
                velocity_x_f4 *= 0.5;
            }
            advance_six(0);
            advance_phase(1);
            if (field_180 == 4 || field_180 == 8) {
                PACKET(p72, RND(360), 0, 2);
                SPAWN(801, 1, p72);
                field_180 = 0;
                {
                    retire();
                    return;
                }
            }
            if (field_180 != 0) {
                PACKET(p240, RND(360), 0, 2);
                SPAWN(801, 1, p240);
                field_180 = 0;
                byte_184 = 0;
            }
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            if (OUTSIDE(1480.0f, -200.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            break;
        case 1:
            if (related_34c != 0) {
                x_ec = RND(60)+related_34c->x_ec-30.0;
                y_f0 = RND(60)+related_34c->y_f0-30.0;
                if (time_counter_144%3 == 0 && related_34c->time_counter_144 >= 12) {
                    PACKET(p120, RND(360), RND(7)+4.0, 2);
                    SPAWN(818, 1, p120);
                }
            } else {
                color_a_113 = 0;
                word_364 -= 5;
                if (word_364 <= 0) {
                    word_364 = 0;
                    {
                        retire();
                        return;
                    }
                }
                set_secondary_flags(0, 1);
                set_secondary_alpha(static_cast<unsigned char>(word_364));
            }
            break;
        case 2:
            params_340[1] *= D(0.9f);
            MOVE();
            if (time_counter_144 >= 25) {
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            SCALE(scale_x_11c*D(0.7f));
            if (scale_x_11c < D(0.1f)) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            {
                double scale = scale_x_11c;
                SCALE(scale+field_370);
            }
            field_370 *= D(0.95f);
            if (time_counter_144 >= 12) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        if (ENTRY(3)) retire();
        return;
    case 823:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                if (emit_repeated(0, 2, 3)) {
                    retire();
                    return;
                }
                SCALE(scale_x_11c+D(0.005f));
                if (related_34c) {
                    if (time_counter_144%60 == 0) {
                        PACKET(p216, 0, 0, 1);
                        spawn_parented(823, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p216), 3);
                    }
                    x_ec = lookup_orientation_cosine_quantized_abs(-related_34c->rotation_12c)*50.0*related_34c->scale_x_11c*facing_104*params_340[1]+related_34c->x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(-related_34c->rotation_12c)*50.0*related_34c->scale_x_11c*params_340[1]+related_34c->y_f0;
                    if (related_34c->byte_184 > 0) {
                        if (time_counter_144%5 == 0) {
                            PACKET(p408, RND(360), RND(7)+4.0, 3);
                            SPAWN(823, 1, p408);
                        }
                        break;
                    }
                }
                SCALE(scale_x_11c*D(0.9f));
                if (scale_x_11c <= 0.5f) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_r_112 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
        case 1:
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 15) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            {
                if (emit_repeated(0, 0, 0)) byte_184 = 0;
                if (advance_six(10) || time_counter_144 >= 360 || ((owner_348->action_id_13c == 570 || owner_348->action_id_13c == 571 || owner_348->action_id_13c == 572 || owner_348->action_id_13c == 573) && owner_348->frame_index_140 == 0 && owner_348->sequence_index_13e == 0)) byte_184 = 0;
                if (field_180 != 0) {
                    if (word_364 <= 10) {
                        ++word_364;
                        return;
                    }
                    if (byte_184 > 0) {
                        if (++word_364 >= 20) {
                            word_364 = 0;
                            field_180 = 0;
                        }
                    }
                }
                if (byte_184 == 0) {
                    scale_y_120 *= D(0.9f);
                    if (scale_y_120 <= 0.5f) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_r_112 -= 10;
                            color_g_111 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    rotation_12c += params_340[0];
                    scale_x_11c += D(0.05f);
                    if (scale_x_11c >= 5.0f) scale_x_11c = 5;
                    publish_bounds(static_cast<int>(scale_x_11c*-50.0), 10, static_cast<int>(scale_x_11c*50.0), -10, static_cast<short>(rotation_12c), 0, 0);
                    x_ec += facing_104*4;
                }
                break;
            }
        case 3:
            params_340[1] *= D(0.9f);
            MOVE();
            SCALE(scale_x_11c*D(0.9f));
            if (time_counter_144 >= 25) {
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        }
        if (advance_frame()) retire();
        return;
    case 850:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            params_340[1] -= 1.0;
            if (params_340[1] < 1.0f) {
                params_340[1] = 1;
                owner_348->dispatch_character_wave_handle(2);
                p492[1] = 0;
                p492[2] = 1;
                for (int angle = 0; angle < 360; angle += 45) {
                    p492[0] = static_cast<float>(angle);
                    SPAWN(850, 1, p492);
                }
                p492[2] = 4;
                SPAWN(850, 1, p492);
                owner_348->dispatch_character_wave_handle(51);
                {
                    retire();
                    return;
                }
            }
            MOVE();
            if (time_counter_144%5 == 0) {
                PACKET(p396, 0, 0, 5);
                SPAWN(850, 1, p396);
            }
            if (advance_six(15)) {
                rotation_12c = RND(360);
                select_sequence(2);
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 15) {
                field_180 = 0;
                word_364 = 0;
            }
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            break;
        case 1:
            {
                if (params_340[1] < 1.0f) params_340[1] = 1;
                params_340[1] = (1.0-field_378)*250.0;
                field_378 *= D(0.96f);
                params_340[0] += 4.0;
                advance_six(0);
                advance_phase(2);
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*facing_104+field_370;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+field_374;
                if (time_counter_144 < 60 && byte_184 > 0) break;
                select_sequence(2);
                for (int n = 0; n < 6; ++n) {
                    PACKET(p372, RND(360), RND(6)+6.0, 3);
                    SPAWN(850, 1, p372);
                }
                rotation_12c = RND(360);
                break;
            }
        case 2:
            SCALE(scale_x_11c+D(0.05f));
            break;
        case 3:
            MOVE();
            params_340[1] *= D(0.95f);
            if (time_counter_144 >= 15) {
                SCALE(scale_x_11c*D(0.99f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            {
                double scale = scale_x_11c;
                SCALE(scale+field_370);
            }
            field_370 *= D(0.9f);
            if (time_counter_144 >= 15) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 5:
            if (time_counter_144 >= 6) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        if (ENTRY(3)) retire();
        return;
    case 851:
        if (field_180 == 5 || owner_348->action_id_13c != 601) {
            retire();
            return;
        }
        position_relative(130, 125);
        if (sequence_index_13e == 1 && owner_348->frame_index_140 >= 12) {
            select_sequence(2);
            return;
        }
        if (owner_348->word_186 > 0 && sequence_index_13e <= 1) return;
        if (advance_frame()) retire();
        return;
    case 852:
        switch (sequence_index_13e) {
        case 0:
            {
                y_f0 -= 160.0;
                if (y_f0 < stage_surface_height()) y_f0 = stage_surface_height();
                advance_six(0);
                if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 10) {
                    word_364 = 0;
                    field_180 = 0;
                }
                if (time_counter_144 >= 30) {
                    scale_x_11c *= D(0.95f);
                    if (time_counter_144 >= 25) FADE(15, 15);
                }
                break;
            }
        case 1:
            if (owner_348->action_id_13c != 602) {
                retire();
                return;
            }
            field_370 -= 120.0;
            if (field_370 < 0.0) field_370 = 0;
            y_f0 = owner_348->y_f0+320.0+field_370;
            x_ec = owner_348->x_ec;
            advance_six(0);
            if (time_counter_144 >= 20) {
                scale_x_11c *= D(0.95f);
                if (time_counter_144 >= 25) FADE(15, 15);
            }
            break;
        case 2:
            if (owner_348->action_id_13c != 602) {
                retire();
                return;
            }
            if (owner_348->sequence_index_13e <= 1) {
                advance_six(0);
                advance_phase(0);
                y_f0 = owner_348->y_f0;
                x_ec = owner_348->x_ec;
                if (field_180 != 0 && ++word_364 >= 5) {
                    word_364 = 0;
                    byte_184 = 1;
                    field_180 = 0;
                }
            } else COLORFADE(15);
            break;
        case 3:
            if (owner_348->action_id_13c != 602) {
                retire();
                return;
            }
            if (owner_348->sequence_index_13e <= 1) {
                y_f0 = owner_348->y_f0;
                x_ec = owner_348->x_ec;
            } else COLORFADE(15);
            break;
        case 4:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*D(0.2f);
            SCALE(scale_x_11c*D(0.99f));
            if (time_counter_144 >= 12) FADEGT(5, 5);
            break;
        case 5:
            SCALE(scale_x_11c*D(0.9f));
            if (time_counter_144 >= 5) {
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            SCALE(scale_x_11c+D(0.15f));
            if (color_a_113 > 15) {
                color_a_113 -= 15;
                color_g_111 -= 15;
                color_r_112 -= 15;
            } else {
                retire();
                return;
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 853:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (word_364 <= 1 && owner_348->word_174 <= 0) word_364 = 2;
            if (word_364 == 0) {
                SCALE(scale_x_11c+D(0.1f));
                if (scale_x_11c >= 1.0) {
                    word_364 = 1;
                    for (int angle = 0; angle < 360; angle += 45) {
                        PACKET(p540, angle+22.5+field_370, 40, 4);
                        if (p540[0] >= 0.0 && p540[0] <= 180.0f) {
                            SPAWN(853, 1, p540);
                        } else {
                            SPAWN(853, -1, p540);
                        }
                    }
                    PACKET(p540, 0, 0, 2);
                    spawn_parented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p540), 3);
                    p540[2] = 1;
                    SPAWN(853, 1, p540);
                }
            }
            if (word_364 == 1) {
                velocity_y_f8 += D(0.1f);
                if (velocity_y_f8 > 2.0f) velocity_y_f8 = 2;
                if (time_counter_144%2 == 0) {
                    rotation_12c = RND(360);
                    SCALE(static_cast<float>(RND(10)*D(0.1f))+2.0);
                }
                if (time_counter_144 >= 160) word_364 = 2;
            }
            if (word_364 == 2) {
                SCALE(scale_x_11c*D(0.9f));
                COLORFADE(15);
            }
            y_f0 += velocity_y_f8;
            break;
        case 1:
            scale_x_11c *= D(0.99f);
            if (owner_348->action_id_13c != 603) {
                retire();
                return;
            }
            if (owner_348->sequence_index_13e <= 1) {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0+360.0;
            }
            if (frame_index_140 == 4) {
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_r_112 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            if (related_34c == 0) word_364 = 1;
            else {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->word_364 == 2) word_364 = 1;
            }
            if (word_364 == 0) {
                if (time_counter_144%7 == 0) {
                    PACKET(p348, 0, 0, 3);
                    SPAWN(853, 1, p348);
                }
                SCALE((1.0-field_370)+1.0);
                field_370 *= D(0.9f);
                publish_bounds(static_cast<int>(scale_x_11c*-80.0), static_cast<int>(scale_x_11c*80.0), static_cast<int>(scale_x_11c*80.0), static_cast<int>(scale_x_11c*-80.0), 0, 0, 0);
                if (related_34c) {
                    if (related_34c->word_364 == 1) {
                        advance_six(0);
                        if (field_180 != 0 && ++word_366 >= 5) {
                            word_366 = 0;
                            byte_184 = 1;
                            field_180 = 0;
                        }
                    } else word_364 = 1;
                }
            }
            if (word_364 == 1) {
                byte_184 = 0;
                SCALE(scale_x_11c*D(0.9f));
                COLORFADE(15);
            }
            break;
        case 3:
            SCALE(scale_x_11c+D(0.3f));
            COLORFADE(20);
            break;
        case 4:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*D(0.2f);
            SCALE(scale_x_11c*D(0.99f));
            if (time_counter_144 >= 12) FADEGT(5, 5);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 856:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            advance_six(0);
            advance_phase(3);
            if (time_counter_144%5 == 0) {
                PACKET(p324, params_340[0], 0, 2);
                SPAWN(856, 1, p324);
            }
            if (time_counter_144%2 == 0) {
                PACKET(p300, RND(360), RND(10)+2.0, 4);
                SPAWN(856, 1, p300);
            }
            if (time_counter_144 >= 30) {
                byte_184 = 0;
                field_180 = 0;
                select_sequence(3);
                word_386 = 0;
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            MOVE();
            STEP();
            break;
        case 1:
            SCALE(scale_x_11c+D(0.01f));
            break;
        case 2:
            if (time_counter_144 >= 20) WARMCOLOR(10);
            break;
        case 3:
            if (time_counter_144 >= 180) {
                retire();
                return;
            }
            advance_six(0);
            advance_phase(3);
            if (time_counter_144 <= 5) {
                byte_184 = 0;
                if (time_counter_144 == 5) {
                    params_340[0] = -atan2_degrees(target_170->y_f0+100.0-y_f0, facing_104*(target_170->x_ec-x_ec));
                    byte_184 = 1;
                    PACKET(p276, RND(360), 0, 1);
                    SPAWN(856, 1, p276);
                }
            } else {
                MOVE();
                if (time_counter_144%5 == 0) {
                    PACKET(p252, params_340[0], 0, 2);
                    SPAWN(856, 1, p252);
                }
                if (time_counter_144%2 == 0) {
                    PACKET(p228, RND(360), RND(10)+2.0, 4);
                    SPAWN(856, 1, p228);
                }
                if (time_counter_144 >= 30 && word_364 < 2) {
                    ++word_364;
                    byte_184 = 0;
                    field_180 = 0;
                    select_sequence(3);
                    word_386 = 0;
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
            }
            STEP();
            break;
        case 4:
            params_340[1] *= D(0.9f);
            MOVE();
            scale_x_11c += D(0.1f);
            scale_y_120 *= D(0.9f);
            if (time_counter_144 >= 25) {
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        case 5:
            if (time_counter_144 >= 6) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) {
            retire();
            return;
        }
        if (ENTRY(3)) retire();
        return;
    case 857:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                y_f0 = owner_348->y_f0;
                x_ec = owner_348->x_ec;
                if (owner_348->word_7b0 <= 0) word_364 = 1;
                if (word_364 == 1) FADEGT(10, 10);
                else {
                    if (time_counter_144%10 == 0) {
                        PACKET(p432, RND(360), 0, 1);
                        if (static_cast<unsigned>(selector_random_roll(100)) > 50) {
                            spawn_unparented(857, x_ec, y_f0+100.0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p432), 3);
                        } else {
                            spawn_unparented(857, x_ec, y_f0+100.0, static_cast<unsigned char>(-facing_104), 1, reinterpret_cast<const unsigned*>(p432), 3);
                        }
                    }
                    if (owner_348->y_f0 == owner_348->stage_surface_height()) {
                        if (color_a_113 <= 245) color_a_113 += 10;
                        else color_a_113 = 255;
                        if (time_counter_144%60 == 0) {
                            for (int angle = 0; angle < 360; angle += 60) {
                                PACKET(p480, angle+30.0+RND(30), 12, 2);
                                if (p480[0] >= 0.0 && p480[0] <= 180.0f) {
                                    SPAWN(815, 1, p480);
                                } else {
                                    SPAWN(815, -1, p480);
                                }
                            }
                        }
                    } else if (color_a_113 > 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                }
            }
            break;
        case 1:
            {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0+100.0;
                rotation_12c += 15.0;
                SCALE(scale_x_11c+D(0.05f));
                FADEGT(15, 15);
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 859:
        if (owner_348->word_174 <= 0 && word_364 == 0) word_364 = 1;
        switch (sequence_index_13e) {
        case 1:
            if (owner_348->action_id_13c != 609 && word_364 == 0) word_364 = 1;
            if (word_364 == 1) {
                SCALE(scale_x_11c*D(0.9f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            } else {
                position_relative(0, 275);
                SCALE(scale_x_11c*D(0.9f));
            }
            break;
        case 2:
            position_relative(0, 100);
            ++word_368;
            if (word_364 < 2 && (word_368 >= 300 || owner_348->word_174 <= 0 || target_170->word_174 <= 0 || (owner_348->action_id_13c >= 600 && owner_348->action_id_13c <= 689 && (owner_348->action_id_13c != 609 || owner_348->sequence_index_13e < 1)))) {
                word_364 = 2;
                byte_184 = 0;
            }
            if (word_364 == 0) {
                if (time_counter_144%4 == 0) {
                    rotation_12c = RND(360);
                    SCALE(static_cast<float>(RND(75)*D(0.01f))+0.75);
                    PACKET(p204, RND(360), RND(15)+10.0, 4);
                    SPAWN(859, 1, p204);
                }
                if (field_180 == 6) {
                    byte_184 = 1;
                    field_180 = 0;
                    ++word_366;
                }
                if (field_180 != 0) word_366 += 15;
                if (word_366 >= 15) {
                    word_366 = 0;
                    byte_184 = 0;
                    word_364 = 1;
                    word_36a = 0;
                    return;
                }
            }
            if (word_364 == 1) {
                scale_x_11c -= D(0.1f);
                if (scale_x_11c < 0.5f) scale_x_11c = 1;
                scale_y_120 = scale_x_11c;
                byte_184 = 0;
                if (++word_36a >= 40) {
                    owner_348->dispatch_character_wave_handle(0);
                    word_36a = 0;
                    word_364 = 0;
                    word_366 = 0;
                    byte_184 = 1;
                    field_180 = 0;
                    PACKET(p516, 0, 0, 6);
                    spawn_parented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p516), 3);
                    p516[2] = 5;
                    spawn_parented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p516), 3);
                    p516[2] = 9;
                    spawn_parented(859, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p516), 3);
                    return;
                }
            }
            if (word_364 == 2) {
                byte_184 = 0;
                SCALE(scale_x_11c*D(0.95f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            if (word_364 <= 1 && related_34c) {
                if (related_34c->word_364 == 2) {
                    word_364 = 2;
                    return;
                }
                x_ec = related_34c->x_ec;
                y_f0 = stage_surface_height();
                if (related_34c->y_f0 >= 150.0f) {
                    SCALE(1.0);
                    if (related_34c->y_f0 <= 405.0) color_a_113 = static_cast<unsigned char>(405.0-related_34c->y_f0);
                    else color_a_113 = 0;
                } else {
                    SCALE((150.0-related_34c->y_f0)/150.0+1.0);
                    color_a_113 = 255;
                }
            }
            if (word_364 == 2) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            MOVE();
            params_340[1] *= D(0.98f);
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        case 5:
            if (related_34c == 0 || related_34c->word_364 != 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (frame_timer_142 == 0 && frame_index_140 == 4) rotation_12c = RND(360);
            break;
        case 6:
            SCALE(scale_x_11c+D(0.35f));
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 7:
            MOVE();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (field_180 != 0 || y_f0 <= 0.0 || word_364 == 1) {
                rotation_12c = RND(360);
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            STEP();
            break;
        case 8:
            SCALE(scale_x_11c+D(0.05f));
            break;
        case 9:
            if (related_34c != 0) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                if (related_34c->word_364 != 0) word_364 = 1;
            } else word_364 = 1;
            if (word_364 == 0) {
                if (color_a_113 <= 250) color_a_113 += 5;
                else color_a_113 = 255;
                SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0))*D(0.3f)+D(1.2f));
            } else {
                SCALE(scale_x_11c*D(0.995f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(1)) retire();
        if (ENTRY(2)) retire();
        if (ENTRY(9)) retire();
        return;
    case 860:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (word_364 == 0) {
                if (time_counter_144 >= 2) {
                    float dx = x_ec-field_370;
                    float dy = y_f0-field_374;
                    float radius = sqrt_float_value(dx*dx+dy*dy);
                    velocity_x_f4 = (dx*2.0+facing_104*dy*7.0)/radius;
                    velocity_y_f8 = (dy*2.0-dx*facing_104*7.0)/radius;
                    params_340[0] = -atan2_degrees(velocity_y_f8, facing_104*velocity_x_f4);
                }
                advance_six(0);
                advance_phase(3);
                if (time_counter_144 >= 8 && time_counter_144%8 == 0) {
                    PACKET(p180, params_340[0], 0, 2);
                    SPAWN(860, 1, p180);
                }
                if (time_counter_144 >= 300) {
                    word_364 = 1;
                    return;
                }
            }
            if (word_364 == 1) {
                SCALE(scale_x_11c*D(0.99f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            x_ec += velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 1:
            SCALE(scale_x_11c+D(0.01f));
            break;
        case 2:
            advance_six(0);
            advance_phase(3);
            if (time_counter_144 >= 0) WARMCOLOR(10);
            break;
        case 3:
            params_340[1] *= D(0.9f);
            MOVE();
            if (time_counter_144 >= 10) {
                SCALE(scale_x_11c*D(0.98f));
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            x_ec += velocity_x_f4;
            y_f0 += velocity_y_f8;
            break;
        case 4:
            if (word_364 == 0) {
                SCALE(scale_x_11c+D(0.1f));
                if (scale_x_11c >= 1.0) word_364 = 1;
            }
            if (word_364 == 1 && time_counter_144%2 == 0) {
                rotation_12c = RND(360);
                SCALE(static_cast<float>(RND(10)*D(0.1f))+2.0);
            }
            if (word_364 <= 1) {
                if ((owner_348->action_id_13c == 610 || owner_348->action_id_13c == 660) && owner_348->sequence_index_13e <= 1) {
                    x_ec = owner_348->x_ec;
                    y_f0 = owner_348->y_f0+275.0;
                } else word_364 = 2;
            }
            if (word_364 == 2) {
                SCALE(scale_x_11c*D(0.9f));
                COLORFADE(15);
            }
            break;
        case 5:
            SCALE(scale_x_11c+0.5);
            COLORFADE(15);
            break;
        case 6:
            advance_six(0);
            advance_phase(0);
            if (time_counter_144 >= 4) byte_184 = 0;
            SCALE(scale_x_11c*D(0.95f));
            COLORFADE(15);
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) retire();
        return;
    case 898:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                if (frame_index_140 == 4) {
                    scale_x_11c *= D(0.995f);
                    scale_y_120 *= D(0.9995f);
                    FADEGT(5, 5);
                }
            }
            break;
        case 1:
            {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0+100.0;
                if (time_counter_144 == 2) SCALE(1.0);
                if (time_counter_144 > 30) {
                    FADE(5, 5);
                    if (color_r_112 >= 15) {
                        color_r_112 -= 15;
                        color_g_111 -= 15;
                    }
                }
                SCALE(scale_x_11c*D(0.95f));
            }
            break;
        case 2:
            {
                x_ec = owner_348->x_ec;
                y_f0 = owner_348->y_f0+100.0;
                if (time_counter_144 > 10) {
                    FADE(5, 5);
                    if (color_r_112 >= 5) {
                        color_r_112 -= 5;
                        color_g_111 -= 5;
                    }
                }
                SCALE(scale_x_11c+D(0.01f));
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 899:
        switch (sequence_index_13e) {
        case 4:
            {
                if (word_364 == 0) {
                    x_ec = facing_104*166+owner_348->x_ec;
                    y_f0 = owner_348->y_f0+137.0;
                    if (owner_348->action_id_13c != 408) {
                        retire();
                        return;
                    }
                    if (owner_348->frame_index_140 >= 8) {
                        word_364 = 1;
                        SCALE(1.5);
                        return;
                    }
                }
                if (word_364 > 0) {
                    SCALE(scale_x_11c*D(0.85f));
                    if (scale_x_11c <= 0.01) {
                        retire();
                        return;
                    }
                }
            }
            break;
        case 5:
            {
                x_ec = facing_104*166+owner_348->x_ec;
                y_f0 = owner_348->y_f0+137.0;
                if (time_counter_144 >= 6) {
                    SCALE(scale_x_11c*D(0.85f));
                    if (scale_x_11c <= 0.01) {
                        retire();
                        return;
                    }
                }
                if (owner_348->action_id_13c != 408 && owner_348->action_id_13c != 322) {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            {
                if (word_364 == 1) {
                    x_ec = facing_104*96+owner_348->x_ec;
                    y_f0 = owner_348->y_f0+129.0;
                    if (owner_348->action_id_13c != 300 || owner_348->frame_index_140 >= 6) word_364 = 1;
                } else {
                    SCALE(scale_x_11c*D(0.95f));
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                        color_g_111 -= 15;
                        color_r_112 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 900:
        if (owner_348->word_174 <= 0 && word_364 == 0) word_364 = 1;
        switch (sequence_index_13e) {
        case 0:
            {
                SCALE(scale_x_11c+D(0.005f));
                if (related_34c) {
                    if (time_counter_144%60 == 0) {
                        PACKET(p156, 0, 0, 1);
                        spawn_parented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p156), 3);
                    }
                    x_ec = lookup_orientation_cosine_quantized_abs(-related_34c->rotation_12c)*50.0*related_34c->scale_x_11c*facing_104*params_340[1]+related_34c->x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(-related_34c->rotation_12c)*50.0*related_34c->scale_x_11c*params_340[1]+related_34c->y_f0;
                    if (related_34c->byte_184 == 0) {
                        SCALE(scale_x_11c*D(0.9f));
                        if (scale_x_11c <= 0.5f) {
                            if (color_a_113 >= 10) {
                                color_a_113 -= 10;
                                color_r_112 -= 10;
                                color_g_111 -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                    } else {
                        if (time_counter_144%5 == 0) {
                            PACKET(p132, RND(360), RND(7)+4.0, 3);
                            SPAWN(900, 1, p132);
                        }
                        if (time_counter_144%10 == 0 && g_battle_difficulty == 3) {
                            PACKET(p108, related_34c->rotation_12c+90.0, 0, 7);
                            SPAWN(900, 1, p108);
                        }
                    }
                } else {
                    SCALE(scale_x_11c*D(0.9f));
                    if (scale_x_11c <= 0.5f) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_r_112 -= 10;
                            color_g_111 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                break;
            }
        case 1:
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 15) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            rotation_12c += params_340[0];
            switch (g_battle_difficulty) {
            case 3:
                scale_x_11c += D(0.05f);
                if (scale_x_11c >= 7.0) scale_x_11c = 7;
                break;
            case 2:
                scale_x_11c += D(0.06f);
                if (scale_x_11c >= 6.0f) scale_x_11c = 6;
                break;
            case 1:
                scale_x_11c += D(0.04f);
                if (scale_x_11c >= 4.0f) scale_x_11c = 4;
                break;
            case 0:
                scale_x_11c += D(0.025f);
                if (scale_x_11c >= 2.5f) scale_x_11c = 2.5f;
                break;
            }
            advance_six(0);
            advance_phase(0);
            if (word_364 == 1 || owner_348->word_174 <= 0) byte_184 = 0;
            publish_bounds(static_cast<int>(scale_x_11c*-50.0), 10, static_cast<int>(scale_x_11c*50.0), -10, static_cast<short>(rotation_12c), 0, 0);
            if (field_180 != 0 && byte_184 > 0 && ++word_366 >= 10) {
                word_366 = 0;
                field_180 = 0;
            }
            if (byte_184 == 0 || time_counter_144 >= 300) {
                byte_184 = 0;
                scale_y_120 *= D(0.9f);
                if (scale_y_120 <= D(0.1f)) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_r_112 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            x_ec = lookup_orientation_cosine_quantized_abs(-params_340[1])*(facing_104*3)+x_ec;
            y_f0 = lookup_orientation_sine_quantized_abs(-params_340[1])*3.0+y_f0;
            break;
        case 3:
            params_340[1] *= D(0.9f);
            MOVE();
            SCALE(scale_x_11c*D(0.9f));
            if (time_counter_144 >= 25) {
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        case 4:
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            scale_x_11c *= D(0.95f);
            break;
        case 5:
            if (owner_348->action_id_13c != 710 && word_364 == 0) word_364 = 1;
            if (word_364 == 1) {
                SCALE(scale_x_11c*D(0.9f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            } else {
                position_relative(100, 145);
                SCALE(scale_x_11c*D(0.9f));
            }
            break;
        case 6:
            SCALE(scale_x_11c+D(0.3f));
            if (color_a_113 >= 10) {
                color_a_113 -= 10;
                color_r_112 -= 10;
                color_g_111 -= 10;
            } else {
                retire();
                return;
            }
            break;
        case 7:
            if (field_180 != 0 || time_counter_144 >= 60) {
                byte_184 = 0;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_r_112 -= 15;
                    color_g_111 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(5)) retire();
        if (sequence_index_13e == 4 && frame_timer_142 == 0 && frame_index_140 == 3) {
            p528[0] = static_cast<float>(RND(10)*D(0.1f))+1.0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50) p528[0] *= -1.0;
            p528[1] = -atan2_degrees(target_170->y_f0+100.0-y_f0, facing_104*(target_170->x_ec-x_ec));
            p528[2] = 2;
            SPAWN(900, 1, p528);
            PACKET(p528, 0, 0, 6);
            SPAWN(900, 1, p528);
        }
        return;
    case 910:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->word_174 <= 0) {
                retire();
                return;
            }
            if (params_340[1] == 0.0) {
                int limit, period;
                switch (g_battle_difficulty) {
                case 3:
                    limit = 5;
                    period = 30;
                    break;
                case 2:
                    limit = 4;
                    period = 30;
                    break;
                case 1:
                    limit = 3;
                    period = 30;
                    break;
                case 0:
                    limit = 2;
                    period = 45;
                    break;
                }
                if (time_counter_144%period == 0) {
                    if (word_364 >= limit) {
                        retire();
                        return;
                    }
                    ++word_364;
                    PACKET(p84, 0, 45, 4);
                    spawn_unparented(910, target_170->x_ec, target_170->stage_surface_height(), static_cast<unsigned char>(1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50)), 1, reinterpret_cast<const unsigned*>(p84), 3);
                }
            }
            if (params_340[1] == 1.0) {
                int limit, period;
                switch (g_battle_difficulty) {
                case 3:
                    limit = 10;
                    period = 13;
                    break;
                case 2:
                    limit = 8;
                    period = 15;
                    break;
                case 1:
                    limit = 6;
                    period = 20;
                    break;
                case 0:
                    limit = 4;
                    period = 25;
                    break;
                }
                if (time_counter_144%period == 0) {
                    if (word_364 >= limit) {
                        retire();
                        return;
                    }
                    ++word_364;
                    PACKET(p60, 0, 15, 4);
                    spawn_unparented(910, RND(600)+x_ec-300.0, stage_surface_height(), static_cast<unsigned char>(1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50)), 1, reinterpret_cast<const unsigned*>(p60), 3);
                }
            }
            if (params_340[1] == 2.0f) {
                int limit, period;
                switch (g_battle_difficulty) {
                case 3:
                    limit = 8;
                    period = 40;
                    break;
                case 2:
                    limit = 6;
                    period = 40;
                    break;
                case 1:
                    limit = 4;
                    period = 40;
                    break;
                case 0:
                    limit = 3;
                    period = 40;
                    break;
                }
                if (time_counter_144%period == 0) {
                    if (word_364 >= limit) {
                        retire();
                        return;
                    }
                    ++word_364;
                    PACKET(p36, 0, 45, 4);
                    spawn_unparented(910, RND(1280), 0, static_cast<unsigned char>(1 - 2 * (static_cast<unsigned>(selector_random_roll(100)) > 50)), 1, reinterpret_cast<const unsigned*>(p36), 3);
                }
            }
            break;
        case 1:
            scale_x_11c *= D(0.98f);
            scale_y_120 -= D(0.001f);
            advance_six(0);
            advance_phase(0);
            field_370 *= D(0.95f);
            if (field_370 <= D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_r_112 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 2:
            {
                double scale = scale_x_11c;
                SCALE(scale+field_370);
            }
            field_370 *= D(0.85f);
            if (field_370 <= D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 3) {
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_r_112 -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            x_ec += facing_104*velocity_x_f4;
            y_f0 += velocity_y_f8*D(0.2f);
            SCALE(scale_x_11c*D(0.99f));
            if (time_counter_144 >= 12) FADEGT(5, 5);
            break;
        case 4:
            y_f0 *= D(0.85f);
            scale_x_11c *= D(0.99f);
            scale_y_120 *= D(0.95f);
            if (static_cast<double>(time_counter_144) >= params_340[1]) {
                retire();
                PACKET(p580, 0, 0, 5);
                spawn_unparented(910, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p580), 3);
                p580[2] = 1;
                spawn_unparented(910, x_ec, 0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p580), 3);
                p580[2] = 2;
                spawn_unparented(910, x_ec, 0, static_cast<unsigned char>(facing_104), -1, reinterpret_cast<const unsigned*>(p580), 3);
                for (int angle = 0; angle < 360; angle += 45) {
                    PACKET(p580, angle+22.5+field_370, 30, 3);
                    if (p580[0] >= 0.0 && p580[0] <= 180.0f) {
                        SPAWN(910, 1, p580);
                    } else {
                        SPAWN(910, -1, p580);
                    }
                }
                if (g_battle_difficulty == 3) {
                    for (int n = 0; n < 7; ++n) {
                        PACKET(p580, -10.0-RND(160), RND(25)+10.0, 7);
                        SPAWN(910, 1, p580);
                    }
                }
                owner_348->dispatch_character_wave_handle(13);
                return;
            }
            break;
        case 5:
            if (time_counter_144%4 == 0) rotation_12c = RND(360);
            SCALE(scale_x_11c*D(0.95f));
            field_370 *= D(0.95f);
            if (field_370 <= D(0.05f)) field_370 = 0.05f;
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_r_112 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 6:
            if (color_a_113 <= 245) color_a_113 += 10;
            else color_a_113 = 255;
            if (related_34c == 0) {
                retire();
                return;
            }
            SCALE(scale_x_11c+D(0.02f));
            break;
        case 7:
            if (owner_348->word_174 <= 0 && word_364 == 0) word_364 = 1;
            if (time_counter_144 >= 60) word_364 = 1;
            MOVE();
            params_340[1] *= D(0.9f);
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (field_180 != 0 || word_364 == 1) {
                rotation_12c = RND(360);
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            STEP();
            break;
        case 8:
            SCALE(scale_x_11c+D(0.05f));
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) retire();
        return;
    case 920:
        if (owner_348->word_174 <= 0 && word_364 == 0) word_364 = 1;
        switch (sequence_index_13e) {
        case 1:
            if (owner_348->action_id_13c != 730 && word_364 == 0) word_364 = 1;
            if (word_364 == 1) {
                SCALE(scale_x_11c*D(0.9f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_r_112 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            } else {
                position_relative(0, 275);
                SCALE(scale_x_11c*D(0.9f));
            }
            break;
        case 2:
            if (owner_348->action_id_13c == 730) position_relative(0, 100);
            else word_364 = 1;
            if (word_364 == 0) {
                if (time_counter_144%4 == 0) {
                    rotation_12c = RND(360);
                    SCALE(static_cast<float>(RND(75)*D(0.01f))+0.75);
                    PACKET(p12, RND(360), RND(15)+10.0, 4);
                    SPAWN(920, 1, p12);
                }
                if (field_180 == 6) {
                    byte_184 = 1;
                    field_180 = 0;
                    ++word_366;
                }
                if (field_180 == 4) {
                    byte_184 = 1;
                    field_180 = 0;
                    word_366 += 2;
                }
                if (field_180 == 8) {
                    byte_184 = 1;
                    field_180 = 0;
                    word_366 += 20;
                }
                if (field_180 != 0 && ++word_366 >= 10) {
                    word_366 = 0;
                    field_180 = 0;
                    byte_184 = 1;
                }
                float lifetime;
                switch (g_battle_difficulty) {
                case 3:
                    lifetime = 600;
                    break;
                case 2:
                    lifetime = 540;
                    break;
                case 1:
                    lifetime = 480;
                    break;
                case 0:
                    lifetime = 360;
                    break;
                }
                if (static_cast<float>(word_366+time_counter_144) >= lifetime || owner_348->action_id_13c != 730) word_364 = 1;
            } else {
                byte_184 = 0;
                SCALE(scale_x_11c*D(0.95f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            if (word_364 != 0) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            } else if (related_34c) {
                if (related_34c->word_364 == 1) {
                    word_364 = 1;
                    return;
                }
                x_ec = related_34c->x_ec;
                y_f0 = stage_surface_height();
                if (related_34c->y_f0 >= 150.0f) {
                    SCALE(1.0);
                    if (related_34c->y_f0 <= 405.0) color_a_113 = static_cast<unsigned char>(405.0-related_34c->y_f0);
                    else color_a_113 = 0;
                } else {
                    SCALE((150.0-related_34c->y_f0)/150.0+1.0);
                    color_a_113 = 255;
                }
            }
            break;
        case 4:
            MOVE();
            params_340[1] *= D(0.98f);
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            break;
        case 5:
            if (related_34c == 0 || related_34c->word_364 != 0) {
                retire();
                return;
            }
            x_ec = related_34c->x_ec;
            y_f0 = related_34c->y_f0;
            if (frame_timer_142 == 0 && frame_index_140 == 4) rotation_12c = RND(360);
            break;
        case 6:
            SCALE(scale_x_11c+D(0.35f));
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 7:
            MOVE();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (field_180 != 0 || y_f0 <= 0.0 || word_364 == 1) {
                rotation_12c = RND(360);
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            STEP();
            break;
        case 8:
            SCALE(scale_x_11c+D(0.05f));
            break;
        case 9:
            if (related_34c != 0) {
                x_ec = related_34c->x_ec;
                y_f0 = related_34c->y_f0;
                word_364 = related_34c->word_364;
            } else word_364 = 1;
            if (word_364 == 0) {
                if (color_a_113 <= 250) color_a_113 += 5;
                else color_a_113 = 255;
                SCALE(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0))*D(0.3f)+D(1.2f));
            } else {
                SCALE(scale_x_11c*D(0.995f));
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(1)) retire();
        if (ENTRY(9)) retire();
        return;
    case 930:
        if (owner_348->word_174 <= 0 && word_364 == 0) word_364 = 1;
        switch (sequence_index_13e) {
        case 0:
            MOVE();
            if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                retire();
                return;
            }
            if (field_180 != 0 || y_f0 <= 0.0 || word_364 == 1) {
                rotation_12c = RND(360);
                next_sequence_block();
                velocity_y_f8 = velocity_x_f4 = 0;
                return;
            }
            STEP();
            break;
        case 1:
            SCALE(scale_x_11c+D(0.05f));
            break;
        case 2:
            if (word_364 == 0) {
                scale_y_120 += D(0.01f);
                if (scale_y_120 > 0.25f) scale_y_120 = 0.25f;
                if (time_counter_144 >= 60) {
                    owner_348->dispatch_character_wave_handle(1);
                    next_sequence_block();
                    byte_184 = 1;
                    scale_y_120 = 2;
                    return;
                }
            } else {
                scale_y_120 *= D(0.98f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 3:
            if (word_364 == 0) {
                advance_six(0);
                advance_phase(0);
                if (time_counter_144 >= 30) word_364 = 1;
            } else {
                byte_184 = 0;
                scale_y_120 *= D(0.98f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            SCALE(scale_x_11c+0.5);
            if (time_counter_144 >= 10) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_r_112 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        if (ENTRY(2)) retire();
        return;
    case 980:
        update_ping_pong_motion();
        if (advance_frame()) retire();
        return;
    case 995:
        switch (sequence_index_13e) {
        case 0:
            {
                field_370 -= 15.0;
                color_g_111 = owner_348->byte_7b2;
                color_b_110 = owner_348->byte_7b2;
                set_sprite_uv_size(0, field_370);
                if (owner_348->word_78c > 0) FADE(5, 5);
            }
            break;
        case 1:
        case 2:
            {
                color_g_111 = owner_348->byte_7b2;
                color_b_110 = owner_348->byte_7b2;
                if (owner_348->word_78c > 0) FADE(5, 5);
                y_f0 += 30.0;
                if (y_f0 > 800.0) {
                    retire();
                    return;
                }
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 998:
        rotation_12c += 20.0;
        SCALE(scale_x_11c+D(0.05f));
        if (owner_348->action_id_13c > 153 && owner_348->action_id_13c < 158) {
            x_ec = facing_104*58+owner_348->x_ec;
            y_f0 = owner_348->y_f0+87.0;
        }
        if (owner_348->action_id_13c > 149 && owner_348->action_id_13c < 154) {
            x_ec = facing_104*71+owner_348->x_ec;
            y_f0 = owner_348->y_f0+137.0;
        }
        if (owner_348->action_id_13c == 158) {
            x_ec = facing_104*43+owner_348->x_ec;
            y_f0 = owner_348->y_f0+136.0;
        }
        if (sequence_index_13e == 1) FADE(10, 10);
        if (advance_frame()) retire();
        if (ENTRY(1)) owner_348->byte_751 = 0;
        return;
    }
    return;
}
#undef D
#undef RND
#undef MOVE
#undef STEP
#undef SCALE
#undef ENTRY
#undef SPAWN
#undef PACKET
#undef FADE
#undef FADEGT
#undef COLORFADE
#undef WARMCOLOR
#undef OUTSIDE

} // namespace th105
