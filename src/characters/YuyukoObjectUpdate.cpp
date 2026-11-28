// Complete manual JP1.06a56F700 source hypothesis; not canonically exact.
// Evidence: docs/YUYUKO_OBJECT_UPDATE_2026_10_25.md.
#include "characters/YuyukoObjectUpdate.hpp"
namespace th105 {
#define D(v) static_cast<double>(v)
#define RND(n) static_cast<float>(static_cast<unsigned>(selector_random_roll(n)))
#define MOVE() motion_004.set_components(params_340[0],params_340[1])
#define STEP() do {x_ec+=facing_104*velocity_x_f4;y_f0+=velocity_y_f8;}while(0)
#define SCALE(v) scale_y_120=scale_x_11c=static_cast<float>(v)
#define FADE(t,d) do {if(color_a_113>=t)color_a_113-=d;else{retire();return;}}while(0)
#define COLORFADE(t,d) do {if(color_a_113>=t){color_a_113-=d;color_r_112-=d;color_g_111-=d;}else{retire();return;}}while(0)
#define ENTRY(n) (time_counter_144==0 && frame_timer_142==0 && frame_index_140==0 && sequence_index_13e==n)
#define OUTSIDE(xh,xl,yh,yl) (x_ec>xh || x_ec<xl || y_f0>yh || y_f0<yl)
#define PACKET(p,a,b,c) do{p[0]=a;p[1]=b;p[2]=c;}while(0)
#define SPAWN(a,l,p) spawn_unparented(a,x_ec,y_f0,static_cast<unsigned char>(facing_104),l,reinterpret_cast<const unsigned *>(p),3)
void YuyukoObjectUpdateView::update_action_state()
{
    float p12[3], p24[3], p36[3], p48[3], p60[3], p72[3], p84[3], p96[3], p108[3], p120[3], p132[3], p144[3], p156[3], p168[3], p180[3], p192[3], p204[3], p216[3], p228[3], p240[3], p252[3], p264[3], p276[3], p288[3], p300[3], p312[3], p324[3], p336[3], p348[3], p360[3], p372[3], p384[3], p396[3], p408[3], p420[3], p432[3], p444[3], p456[3], p468[3], p480[3], p492[3], p504[3], p516[3], p528[3], p540[3], p552[3];
    switch (action_id_13c) {
    case 800:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            if (field_180 != 0 || time_counter_144 >= 120) {
                retire();
                int count = 4;
                do {
                    PACKET(p288, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(800, 1, p288);
                } while (--count != 0);
                return;
            }
            if (scale_x_11c < 1.0) {
                scale_x_11c += D(0.02f);
                if (scale_x_11c > 1.0) scale_x_11c = 1;
                scale_y_120 = scale_x_11c;
            } else SCALE(scale_x_11c+D(0.01f));
            params_340[1] += D(0.2f);
            MOVE();
            rotation_12c = params_340[0];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
            break;
        case 12:
        case 13:
        case 14:
        case 15:
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            if (field_180 != 0 || time_counter_144 >= 60) {
                retire();
                int count = 3;
                do {
                    PACKET(p456, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e-8));
                    SPAWN(800, 1, p456);
                } while (--count != 0);
                return;
            }
            params_340[1] *= D(0.92f);
            MOVE();
            rotation_12c = params_340[0];
            break;
        case 16:
        case 17:
        case 18:
        case 19:
            SCALE(scale_x_11c*D(0.98f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 801:
        switch (sequence_index_13e) {
        case 0:
            SCALE(scale_x_11c-D(0.03f));
            FADE(15, 15);
            break;
        case 1:
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            if (time_counter_144 == 0) replace_secondary(990, 20, 10, 1, 2);
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*D(0.1f)+D(0.8f));
            velocity_x_f4 += D(0.3f);
            if (y_f0 > owner_348->target_170->y_f0+100.0) {
                velocity_y_f8 -= D(0.3f);
                if (velocity_y_f8 < -8.0f) velocity_y_f8 = -8;
            } else {
                velocity_y_f8 += D(0.3f);
                if (velocity_y_f8 > 8.0f) velocity_y_f8 = 8;
            }
            advance_six(5);
            if (field_180 != 0) {
                retire();
                return;
            }
            break;
        case 2:
            FADE(13, 13);
            MOVE();
            velocity_y_f8 += field_370;
            field_370 += D(0.2f);
            break;
        case 3:
            if (emit_repeated(0, 3, 5)) {
                retire();
                return;
            }
            if (word_364 <= 1) {
                SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*10.0)*D(0.1f)+D(0.9f));
                if (byte_184 == 0 || time_counter_144 >= 150 || ((owner_348->action_id_13c == 411 || owner_348->action_id_13c == 415) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0)) word_364 = 2;
            }
            advance_six(0);
            if (field_180 != 0 && ++word_366 >= 4 && byte_184 > 0) {
                word_366 = 0;
                field_180 = 0;
            }
            if (time_counter_144%5 == 0) {
                PACKET(p120, 0, 0, 4);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(801, (RND(70)-35.0)+x_ec, (RND(70)-35.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p120), 3);
            }
            if (word_364 == 0) {
                params_340[1] -= 0.5;
                if (params_340[1] <= 0.0) {
                    params_340[1] = 0;
                    word_364 = 1;
                }
            }
            if (word_364 == 1) {
                turn_heading(0, 10, 100);
                params_340[1] += D(0.05f);
                if (params_340[1] >= 3.0f) params_340[1] = 3;
            }
            if (word_364 == 2) {
                byte_184 = 0;
                velocity_y_f8 = velocity_x_f4 = 0;
                SCALE(scale_x_11c*D(0.9f));
                FADE(15, 15);
            }
            MOVE();
            break;
        case 4:
            FADE(10, 10);
            SCALE(scale_x_11c*D(0.97f));
            velocity_y_f8 += 0.5;
            break;
        case 5:
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            if (time_counter_144 == 0) replace_secondary(990, 20, 10, 1, 2);
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*D(0.1f)+D(0.8f));
            advance_six(5);
            if (field_180 != 0) {
                retire();
                return;
            }
            params_340[1] *= D(0.98f);
            MOVE();
            field_370 += D(0.1f);
            velocity_y_f8 += field_370;
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 810:
        if (field_180 == 5) {
            retire();
            return;
        }
        if (sequence_index_13e <= 3) {
            if (emit_repeated(0, 0, 3)) {
                retire();
                return;
            }
            if (field_180 != 0 || time_counter_144 >= 180) {
                retire();
                int count = 3;
                do {
                    PACKET(p432, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(810, 1, p432);
                } while (--count != 0);
                return;
            }
            params_340[1] += D(0.2f);
            MOVE();
            rotation_12c = params_340[0];
        }
        if (sequence_index_13e >= 4 && sequence_index_13e <= 7) {
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
        }
        if (sequence_index_13e >= 8 && sequence_index_13e <= 11) {
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
        }
        if (sequence_index_13e == 12) {
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            if (time_counter_144%3 == 0) {
                PACKET(p216, 0, 0, 13);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(810, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p216), 3);
            }
            if (x_ec >= g_update_right || x_ec <= g_update_left || y_f0 >= g_update_top) {
                retire();
                owner_348->dispatch_character_wave_handle(11);
                field_374 = -atan2_degrees((target_170->y_f0+100.0)-y_f0, facing_104*(target_170->x_ec-x_ec));
                float pattern = RND(4);
                int offset = 0;
                do {
                    PACKET(p408, (static_cast<float>(offset)+field_374)-15.0, 0, pattern);
                    SPAWN(810, 1, p408);
                    offset += 15;
                } while (offset < 45);
                return;
            }
            MOVE();
        }
        if (sequence_index_13e == 13) {
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
            velocity_y_f8 -= D(0.1f);
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 811:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (emit_repeated(0, 1, 4)) {
                retire();
                return;
            }
            if (word_364 == 0) {
                if (y_f0 <= stage_surface_height()) {
                    word_364 = 1;
                    params_340[1] = 0;
                }
                if (time_counter_144%5 == 0) {
                    PACKET(p24, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(811, 1, p24);
                }
                if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                    word_364 = 1;
                    params_340[1] = 0;
                }
                MOVE();
            } else {
            if (word_366 == 0) {
                word_366 = 1;
                ++related_34c->word_366;
                int count = 8;
                do {
                    PACKET(p384, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(811, 1, p384);
                } while (--count != 0);
            }
            velocity_y_f8 = velocity_x_f4 = 0;
            SCALE(scale_x_11c*D(0.95f));
            if (scale_x_11c <= 0.3f) FADE(12, 12);
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            publish_bounds(static_cast<int>(scale_x_11c*-32.0), 10, 0, -10, static_cast<short>(static_cast<int>(rotation_12c)), 0, 0);
            if (related_34c == 0) {
                retire();
                return;
            }
            advance_six(20);
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            scale_x_11c = sqrt_float_value(square_float_value(y_f0-field_374)+square_float_value(x_ec-field_370))*0.03125;
            rotation_12c = -atan2_degrees(y_f0-field_374, facing_104*(x_ec-field_370));
            scale_y_120 = 1;
            if (byte_184 <= 0) related_34c->word_364 = 1;
            if (related_34c->word_364 == 1) {
                byte_184 = 0;
                FADE(10, 10);
            }
            break;
        case 12:
            if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                int count = 4;
                do {
                    emit_fighter_effect_433cc0(201, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                } while (--count != 0);
                {
                    retire();
                    return;
                }
            }
            if (time_counter_144%3 == 0) {
                PACKET(p192, 0, 0, 13);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(811, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p192), 3);
            }
            if (!(x_ec >= g_update_right || x_ec <= g_update_left || y_f0 >= g_update_top)) {
                MOVE();
                break;
            }
            retire();
            owner_348->dispatch_character_wave_handle(15);
            PACKET(p360, params_340[0], 0, 14);
            SPAWN(811, 1, p360);
            return;
        case 13:
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
            velocity_y_f8 -= D(0.1f);
            break;
        case 14:
            if (word_364 == 0 && ((owner_348->action_id_13c >= 50 && owner_348->action_id_13c <= 149) || word_366 >= word_36c)) word_364 = 1;
            if (word_364 >= 1) {
                ++word_364;
                SCALE(scale_x_11c*D(0.98f));
                if (word_364 >= 15) FADE(10, 10);
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 812:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (emit_repeated(0, 1, 0)) {
                retire();
                return;
            }
            params_340[1] *= D(0.97f);
            MOVE();
            velocity_y_f8 *= 0.25;
            if (time_counter_144 >= 90) {
                p540[0] = 0;
                p540[1] = 0;
                p540[2] = owner_348->byte_60c >= 4 ? 5.0f : owner_348->byte_60c >= 3 ? 4.0f : 1.0f;
                SPAWN(812, 1, p540);
                int count = 2;
                do {
                    PACKET(p540, RND(360), RND(50)*D(0.1f)+5.0, 2);
                    SPAWN(812, 1, p540);
                } while (--count != 0);
                count = 2;
                do {
                    PACKET(p540, RND(360), RND(150)*D(0.1f)+5.0, 3);
                    SPAWN(812, 1, p540);
                } while (--count != 0);
                {
                    retire();
                    return;
                }
            }
            break;
        case 1:
            advance_six(0);
            if (time_counter_144 >= 2) byte_184 = 0;
            SCALE(scale_x_11c*D(0.8f));
            if (time_counter_144 >= 10) FADE(6, 6);
            break;
        case 2:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 3:
            params_340[1] *= D(0.9f);
            MOVE();
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 4:
            advance_six(0);
            if (time_counter_144 >= 4) {
                byte_184 = 0;
                SCALE(scale_x_11c*D(0.8f));
            }
            if (time_counter_144 >= 30) FADE(6, 6);
            break;
        case 5:
            advance_six(0);
            if (time_counter_144 >= 10) {
                byte_184 = 0;
                SCALE(scale_x_11c*D(0.8f));
            }
            if (time_counter_144 >= 30) FADE(6, 6);
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 815:
        byte_17c = 1;
        if (sequence_index_13e == 0) {
            if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                retire();
                return;
            }
            if (owner_348->action_id_13c == 520 || owner_348->action_id_13c == 521 || owner_348->action_id_13c == 522 || owner_348->action_id_13c == 523) {
                if (owner_348->frame_index_140 >= 1 && owner_348->frame_index_140 <= 16 && word_364 == 0) {
                    x_ec = facing_104*95+owner_348->x_ec;
                    y_f0 = owner_348->y_f0+145.0;
                } else {
                    word_364 = 1;
                    if (word_366 < 10) {
                        SCALE(scale_x_11c*D(0.9f));
                        ++word_366;
                    } else {
                        SCALE(scale_x_11c+D(0.01f));
                        if (color_a_113 > 15) {
                            color_a_113 -= 15;
                            color_b_110 -= 15;
                            color_g_111 -= 15;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
            } else {
                word_364 = 1;
                if (word_366 < 10) {
                    SCALE(scale_x_11c*D(0.9f));
                    ++word_366;
                } else {
                    SCALE(scale_x_11c+D(0.01f));
                    if (color_a_113 > 15) {
                        color_a_113 -= 15;
                        color_b_110 -= 15;
                        color_g_111 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            }
        }
        if (sequence_index_13e == 1) {
            if (frame_index_140 <= 1) {
                    if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                    float n = 0;
                    do {
                        emit_fighter_effect_433cc0(201, facing_104*(n*130.0*lookup_orientation_cosine_quantized_abs(rotation_12c))+x_ec, lookup_orientation_sine_quantized_abs(rotation_12c)*130.0+y_f0, static_cast<unsigned char>(facing_104), 1);
                        n += 1.0;
                    } while (n < 12.0f);
                    {
                        retire();
                        return;
                    }
                }
                if (owner_348->action_id_13c != 520 && owner_348->action_id_13c != 521 && owner_348->action_id_13c != 522 && owner_348->action_id_13c != 523) {
                    time_counter_144 = 0;
                    set_sequence_frame(2);
                    return;
                }
                x_ec = facing_104*95+owner_348->x_ec;
                y_f0 = 145.0+owner_348->y_f0;
                if (owner_348->frame_index_140 >= 15 || owner_348->frame_index_140 == 0) {
                    time_counter_144 = 0;
                    set_sequence_frame(2);
                    return;
                }
                field_370 += 3.0;
                if (field_370 > 90.0f) field_370 = 90;
                rotation_12c = lookup_orientation_sine_quantized_abs(field_370)*params_340[0];
                if (frame_index_140 >= 1) {
                    field_374 += 9.0;
                    if (field_374 > 90.0f) field_374 = 90;
                    scale_y_120 = lookup_orientation_sine_quantized_abs(field_374)*2.0;
                    if (field_180 == 6) {
                        ++byte_184;
                        field_180 = 0;
                    }
                    if (field_180 != 0 && ++word_364 >= 10) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                }
            } else {
                scale_y_120 *= D(0.85f);
                if (time_counter_144 >= 20) {
                    retire();
                    return;
                }
            }
        }
        if (advance_frame()) retire();
        return;
    case 816:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (emit_repeated(0, 0, 2)) {
                retire();
                return;
            }
            if (field_180 != 0 || time_counter_144 >= 180) {
                retire();
                int count = 3;
                do {
                    PACKET(p96, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(816, 1, p96);
                } while (--count != 0);
                return;
            }
            params_340[1] -= D(0.02f);
            if (params_340[1] < 2.0f) params_340[1] = 2;
            MOVE();
            rotation_12c = params_340[0];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
            color_a_113 = related_34c->color_a_113;
            break;
        case 12:
            if (emit_repeated(0, 3, 4)) {
                retire();
                return;
            }
            if (word_364 == 0) {
                if (scale_x_11c >= 6.0f) scale_x_11c += D(0.02f);
                else scale_x_11c += 0.25;
            } else scale_x_11c *= D(0.92f);
            scale_y_120 = scale_x_11c;
            advance_six(0);
            if (advance_phase(1)) {
                word_364 = 1;
                byte_184 = 0;
            }
            if (byte_184 < 0) {
                SCALE(scale_x_11c*D(0.95f));
                FADE(10, 10);
            } else {
                if (time_counter_144%2 == 0) {
                    PACKET(p552, 0, scale_x_11c, 15);
                    SPAWN(816, 1, p552);
                }
                if (owner_348->byte_609 <= 2) {
                    if (time_counter_144%3 == 0) {
                        PACKET(p552, lookup_orientation_sine_quantized_abs(time_counter_144*27.0)*45.0+180.0, 4, 16);
                        spawn_unparented(816, facing_104*(scale_x_11c*100.0)+x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p552), 3);
                        PACKET(p552, lookup_orientation_sine_quantized_abs(time_counter_144*27.0+180.0)*45.0+180.0, 4, 16);
                        spawn_unparented(816, facing_104*(scale_x_11c*100.0)+x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p552), 3);
                    }
                } else if (owner_348->byte_609 <= 3) {
                    if (time_counter_144%2 == 0) {
                        PACKET(p552, lookup_orientation_sine_quantized_abs(time_counter_144*27.0)*45.0+180.0, 7, 16);
                        spawn_unparented(816, facing_104*(scale_x_11c*100.0)+x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p552), 3);
                        PACKET(p552, lookup_orientation_sine_quantized_abs(time_counter_144*27.0+180.0)*45.0+180.0, 7, 16);
                        spawn_unparented(816, facing_104*(scale_x_11c*100.0)+x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p552), 3);
                    }
                } else {
                    PACKET(p552, lookup_orientation_sine_quantized_abs(time_counter_144*27.0)*45.0+180.0, 10, 16);
                    spawn_unparented(816, facing_104*(scale_x_11c*100.0)+x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p552), 3);
                    PACKET(p552, lookup_orientation_sine_quantized_abs(time_counter_144*27.0+180.0)*45.0+180.0, 10, 16);
                    spawn_unparented(816, facing_104*(scale_x_11c*100.0)+x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p552), 3);
                }
            }
            publish_bounds(0, static_cast<int>(scale_y_120*5.0), static_cast<int>(scale_x_11c*100.0), static_cast<int>(scale_y_120*-5.0), static_cast<short>(static_cast<int>(rotation_12c)), 0, 0);
            break;
        case 13:
            SCALE(scale_x_11c*D(0.9f));
            if (scale_x_11c <= D(0.2f)) FADE(10, 10);
            break;
        case 14:
            SCALE(scale_x_11c+params_340[1]);
            params_340[1] *= D(0.85f);
            if (params_340[1] <= D(0.05f)) params_340[1] = 0.05f;
            if (time_counter_144 >= 10) FADE(10, 10);
            break;
        case 15:
            scale_x_11c += D(0.15f);
            scale_y_120 *= D(0.9f);
            FADE(20, 20);
            break;
        case 16:
            if (word_364 == 0) {
                if (emit_repeated(0, 0, 2)) {
                    retire();
                    return;
                }
                if (color_a_113 <= 235) color_a_113 += 20;
                else {
                    color_a_113 = 255;
                    word_364 = 1;
                    byte_184 = 1;
                }
            }
            if (word_364 >= 1) {
                ++word_364;
                params_340[1] *= D(0.9f);
                if (byte_184 <= 0 || word_364 >= 10) {
                    byte_184 = 0;
                    FADE(10, 10);
                } else if (emit_repeated(0, 0, 2)) {
                    retire();
                    return;
                }
            }
            if (params_340[1] < 1.0) params_340[1] = 1;
            MOVE();
            break;
        }
        if (OUTSIDE(1880.0, -600.0f, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 820:
        byte_17c = 2;
        if (sequence_index_13e == 0) {
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            ++word_36c;
            params_340[1] = 150.0+lookup_orientation_cosine(time_counter_144*9)*150.0;
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]*facing_104+field_370;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]+field_374;
            if (time_counter_144 >= 10) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 1) {
            if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                int count = 4;
                do {
                    emit_fighter_effect_433cc0(201, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                } while (--count != 0);
                {
                    retire();
                    return;
                }
            }
            field_378 *= D(0.94f);
            field_370 += facing_104*(field_378*7.5);
            field_374 += field_378*15.0;
            ++word_36c;
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]*facing_104+field_370;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]+field_374;
            if (time_counter_144%3 == 0) {
                PACKET(p336, 0, 0, 3);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(820, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p336), 3);
            }
            advance_six(0);
            if (field_180 != 0 && ++word_364 >= 20) {
                word_364 = 0;
                field_180 = 0;
            }
            if (owner_348->byte_606 >= 4) {
                if (time_counter_144 >= 90) {
                    next_sequence_block();
                    return;
                }
            } else if (time_counter_144 >= 60) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 2) {
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
        }
        if (sequence_index_13e == 3) {
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
            velocity_y_f8 += D(0.1f);
        }
        if (sequence_index_13e == 4) {
            if (emit_repeated(0, 0, 4)) {
                retire();
                return;
            }
            ++word_36c;
            params_340[1] = 150.0+lookup_orientation_cosine(time_counter_144*9)*150.0;
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]*facing_104+field_370;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]+field_374;
            if (time_counter_144 >= 10) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 5) {
            if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                int count = 4;
                do {
                    emit_fighter_effect_433cc0(201, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                } while (--count != 0);
                {
                    retire();
                    return;
                }
            }
            ++word_36c;
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]*facing_104+field_370;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c*4)+params_340[0])*params_340[1]+field_374;
            if (time_counter_144%3 == 0) {
                PACKET(p168, 0, 0, 3);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(820, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p168), 3);
            }
            advance_six(0);
            if (field_180 != 0 && ++word_364 >= 20) {
                word_364 = 0;
                field_180 = 0;
            }
            if (owner_348->action_id_13c != 540 || owner_348->sequence_index_13e == 0 || owner_348->sequence_index_13e == 3) {
                select_sequence(2);
                return;
            }
            if (owner_348->byte_606 >= 4) {
                if (time_counter_144 >= 90) {
                    select_sequence(2);
                    return;
                }
            } else if (time_counter_144 >= 60) {
                select_sequence(2);
                return;
            }
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 821:
        switch (sequence_index_13e) {
        case 0:
            {
                if ((owner_348->action_id_13c == 545 || owner_348->action_id_13c == 546 || owner_348->action_id_13c == 547 || owner_348->action_id_13c == 548) && owner_348->sequence_index_13e < 3) {
                    if (time_counter_144%4 == 0) {
                        PACKET(p312, RND(360), RND(125)+50.0, 3);
                        spawn_parented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p312), 3);
                    }
                    if (time_counter_144%6 == 0 && field_370 < 5.0f) {
                        PACKET(p48, (params_340[0]+144.0)-field_370*72.0, 6, 1);
                        spawn_parented(821, owner_348->facing_104*55+owner_348->x_ec, owner_348->y_f0+180.0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p48), 3);
                        field_370 += 1.0;
                    }
                    if (owner_348->facing_104*owner_348->field_6b4 > 0) {
                        velocity_x_f4 += 0.25;
                        if (velocity_x_f4 > 10.0f) velocity_x_f4 = 10;
                    }
                    if (owner_348->facing_104*owner_348->field_6b4 < 0) {
                        velocity_x_f4 -= 0.25;
                        if (velocity_x_f4 < -10.0f) velocity_x_f4 = -10;
                    }
                    if (owner_348->field_6b8 > 0) {
                        velocity_y_f8 -= 0.25;
                        if (velocity_y_f8 < -10.0f) velocity_y_f8 = -10;
                    }
                    if (owner_348->field_6b8 < 0) {
                        velocity_y_f8 += 0.25;
                        if (velocity_y_f8 > 10.0f) velocity_y_f8 = 10;
                    }
                    if (owner_348->field_6b4 == 0) {
                        if (velocity_x_f4 > 0.0) {
                            velocity_x_f4 -= 0.25;
                            if (velocity_x_f4 < 0.0) velocity_x_f4 = 0;
                        }
                        if (velocity_x_f4 < 0.0) {
                            velocity_x_f4 += 0.25;
                            if (velocity_x_f4 > 0.0) velocity_x_f4 = 0;
                        }
                    }
                    if (owner_348->field_6b8 == 0) {
                        if (velocity_y_f8 > 0.0) {
                            velocity_y_f8 -= 0.25;
                            if (velocity_y_f8 < 0.0) velocity_y_f8 = 0;
                        }
                        if (velocity_y_f8 < 0.0) {
                            velocity_y_f8 += 0.25;
                            if (velocity_y_f8 > 0.0) velocity_y_f8 = 0;
                        }
                    }
                } else word_364 = 1;
                if (word_364 == 0) SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*3.0)*D(0.2f)+D(0.8f));
                else {
                    SCALE(scale_x_11c*D(0.9f));
                    FADE(25, 25);
                }
            }
            break;
        case 1:
            {
                if (emit_repeated(0, 0, 4)) {
                    retire();
                    return;
                }
                if (time_counter_144 == 0) replace_secondary(990, 15, 60, 1, 2);
                advance_six(20);
                if (byte_184 <= 0) {
                    velocity_x_f4 *= D(0.95f);
                    velocity_y_f8 *= D(0.95f);
                    SCALE(scale_x_11c*D(0.95f));
                    if (scale_x_11c < D(0.1f)) {
                        retire();
                        return;
                    }
                    velocity_x_f4 *= D(0.98f);
                    velocity_y_f8 *= D(0.98f);
                    field_370 -= 25.0;
                    if (field_370 < 0.0) field_370 = 0;
                    set_secondary_alpha(static_cast<unsigned char>(field_370));
                } else if (related_34c != 0) {
                    if (facing_104*(x_ec-related_34c->x_ec) < 0.0) {
                        velocity_x_f4 += D(0.2f);
                        if (velocity_x_f4 > 6.0f) velocity_x_f4 = 6;
                    }
                    if (facing_104*(x_ec-related_34c->x_ec) > 0.0) {
                        velocity_x_f4 -= D(0.2f);
                        if (velocity_x_f4 < -6.0f) velocity_x_f4 = -6;
                    }
                    if (y_f0-related_34c->y_f0 > 0.0) {
                        velocity_y_f8 -= D(0.2f);
                        if (velocity_y_f8 < -6.0f) velocity_y_f8 = -6;
                    }
                    if (y_f0-related_34c->y_f0 < 0.0) {
                        velocity_y_f8 += D(0.2f);
                        if (velocity_y_f8 > 6.0f) velocity_y_f8 = 6;
                    }
                } else {
                    if (++word_364 >= 10) byte_184 = 0;
                    velocity_x_f4 *= D(0.98f);
                    velocity_y_f8 *= D(0.98f);
                }
            }
            break;
        case 3:
            {
                if (related_34c != 0) {
                    x_ec = lookup_orientation_cosine_quantized_abs(params_340[0])*params_340[1]+related_34c->x_ec;
                    y_f0 = lookup_orientation_sine_quantized_abs(params_340[0])*params_340[1]+related_34c->y_f0;
                    params_340[1] *= D(0.95f);
                    FADE(5, 5);
                } else FADE(35, 35);
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 825:
        byte_17c = 3;
        switch (sequence_index_13e) {
        case 1:
            {
                rotation_12c += field_370;
                velocity_x_f4 *= D(0.97f);
                velocity_y_f8 -= D(0.15f);
                SCALE(scale_x_11c-D(0.01f));
                if (time_counter_144 >= 15) FADE(10, 10);
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        if (ENTRY(1)) retire();
        return;
    case 826:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            {
                SCALE(scale_x_11c*D(0.6f));
                if (time_counter_144 >= 10) retire();
            }
            break;
        case 1:
        case 2:
        case 3:
        case 4:
            {
                rotation_12c += field_370;
                velocity_x_f4 *= D(0.97f);
                velocity_y_f8 -= D(0.15f);
                SCALE(scale_x_11c-D(0.01f));
                if (time_counter_144 >= 15) FADE(10, 10);
            }
            break;
        }
        if (x_ec > 1380.0f) {
            retire();
            return;
        }
        if (x_ec < -100.0) {
            retire();
            return;
        }
        if (y_f0 > 1060.0f) {
            retire();
            return;
        }
        if (y_f0 < -100.0) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 848:
        switch (sequence_index_13e) {
        case 1:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 300) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 2:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 303) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 3:
            position_relative(30, 120);
            if (owner_348->action_id_13c != 301 && owner_348->action_id_13c != 320) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 4:
            position_relative(20, 100);
            if (owner_348->action_id_13c != 302 && owner_348->action_id_13c != 408 && owner_348->action_id_13c != 696) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 5:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 304) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 6:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 306) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 7:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 307 && owner_348->action_id_13c != 418) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 8:
            position_relative(0, 0);
            if (owner_348->action_id_13c != 308) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        case 10:
            if (word_364 == 0) {
                if (time_counter_144%2 == 0) {
                    PACKET(p480, 0, 0, 11);
                    unsigned int facing = static_cast<unsigned char>(facing_104);
                    spawn_unparented(848, (RND(60)+x_ec)-30.0, (RND(60)+y_f0)-30.0, facing, 1, reinterpret_cast<const unsigned*>(p480), 3);
                }
                facing_104 = static_cast<unsigned char>(owner_348->facing_104);
                velocity_x_f4 -= 2.0;
                velocity_y_f8 += D(0.2f);
                if (velocity_x_f4 < 0.0) velocity_x_f4 = 0;
                if (velocity_y_f8 > 0.0) velocity_y_f8 = 0;
                field_370 += facing_104*velocity_x_f4;
                field_374 += velocity_y_f8;
                x_ec = owner_348->x_ec+field_370;
                y_f0 = owner_348->y_f0+field_374;
                if (owner_348->action_id_13c != 305) word_364 = 1;
            } else {
                SCALE(scale_x_11c*D(0.9f));
                if (++word_364 > 15) {
                    retire();
                    return;
                }
            }
            break;
        case 11:
            velocity_y_f8 += D(0.35f);
            SCALE(scale_x_11c*D(0.98f));
            FADE(12, 12);
            y_f0 += velocity_y_f8;
            break;
        case 12:
            position_relative(30, 120);
            if (owner_348->action_id_13c != 321) {
                retire();
                return;
            }
            if (owner_348->frame_index_140 == 0) {
                retire();
                return;
            }
            break;
        }
        if (owner_348->word_186 != 0) return;
        if (advance_frame() || ENTRY(12)) {
            retire();
            return;
        }
        if (sequence_index_13e <= 9 && frame_index_140 == 0 && frame_timer_142 == 0) retire();
        return;
    case 850:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (time_counter_144 >= 90) {
                retire();
                int count = 3;
                do {
                    PACKET(p144, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(850, 1, p144);
                } while (--count != 0);
                return;
            }
            params_340[0] += field_370;
            field_370 *= D(0.99f);
            params_340[1] *= D(0.99f);
            MOVE();
            rotation_12c = params_340[0];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 851:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 1:
            {
                if (x_ec > 1480.0f || x_ec < -200.0) {
                    retire();
                    return;
                }
                if (byte_184 > 0) {
                    velocity_x_f4 += D(0.05f);
                    velocity_y_f8 = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3))*D(field_374)+lookup_orientation_sine_quantized_abs(-params_340[0])*5.0;
                }
                advance_six(10);
                if (byte_184 <= 0) {
                    PACKET(p72, 360, RND(7)+7.0, 2);
                    SPAWN(851, 1, p72);
                    {
                        retire();
                        return;
                    }
                }
            }
            break;
        case 2:
            {
                FADE(13, 13);
                MOVE();
                velocity_y_f8 += field_370;
                field_370 += D(0.2f);
            }
            break;
        case 4:
            {
                if (word_364 == 0) {
                    SCALE(1.0-field_370);
                    field_370 *= D(0.85f);
                    if (field_370 <= 0.005f) {
                        field_370 = 0;
                        word_364 = 1;
                    }
                }
                if (word_364 == 2) SCALE(scale_x_11c*D(0.8f));
                if (word_364 <= 1) {
                    if ((owner_348->action_id_13c == 601 || owner_348->action_id_13c == 651) && owner_348->sequence_index_13e == 1) position_relative(105, 146);
                    else word_364 = 2;
                    if (time_counter_144%5 == 0) {
                        PACKET(p264, 30.0-RND(60), static_cast<float>(RND(40)*D(0.1f))+2.0, 1);
                        SPAWN(851, 1, p264);
                    }
                }
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 852:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (x_ec > 1480.0f || x_ec < -200.0) {
                retire();
                return;
            }
            if (time_counter_144%2 == 0) {
                PACKET(p240, RND(360), RND(10), 1);
                SPAWN(852, 1, p240);
            }
            advance_six(0);
            if (field_180 == 1 || field_180 == 7) {
                x_ec = target_170->x_ec;
                y_f0 = target_170->y_f0+100.0;
                color_a_113 = 0;
                byte_33c = -1;
                select_sequence(4);
                owner_348->dispatch_character_wave_handle(53);
                return;
            }
            if (byte_184 <= 0) {
                PACKET(p468, 360, RND(7)+7.0, 2);
                SPAWN(852, 1, p468);
                {
                    retire();
                    return;
                }
            }
            MOVE();
            break;
        case 1:
            FADE(13, 13);
            MOVE();
            field_370 += D(0.2f);
            velocity_y_f8 += field_374;
            break;
        case 2:
            FADE(13, 13);
            MOVE();
            velocity_y_f8 += field_370;
            field_370 += D(0.2f);
            break;
        case 3:
            field_370 += field_374;
            if (related_34c != 0) {
                x_ec = lookup_orientation_cosine_quantized_abs(-field_370)*params_340[0]*facing_104+target_170->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-field_370)*params_340[0]*D(0.2f)+target_170->y_f0)+params_340[1];
                if (field_370 >= 0.0) {
                    int angle = static_cast<int>(field_370)%360;
                    if (angle >= 180) byte_33c = -1;
                    else if (angle >= 0) byte_33c = 1;
                } else {
                    int angle = static_cast<int>(field_370)%360;
                    byte_33c = angle < -180 ? 1 : -1;
                }
                if (time_counter_144 < word_364 && related_34c->word_364 != 1) {
                    if (color_a_113 <= 245) color_a_113 += 10;
                    else color_a_113 = 255;
                } else FADE(5, 5);
            } else FADE(5, 5);
            break;
        case 4:
            x_ec = target_170->x_ec;
            y_f0 = target_170->y_f0+100.0;
            scale_x_11c = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6))*0.25+1.0;
            scale_y_120 = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6+45))*0.25+1.0;
            if (word_364 == 0) {
                if (target_170->word_174 <= 0) word_364 = 1;
                if (target_170->word_174 >= 7) target_170->word_174 -= 6;
                else if (target_170->word_174 > 0)target_170->word_174 = 1;
                if (color_a_113 <= 235) color_a_113 += 20;
                else color_a_113 = 255;
                if (target_170->word_174 <= 1 || emit_repeated(0, 0, 0) || time_counter_144 >= 300 || (owner_348->action_id_13c >= 600 && owner_348->action_id_13c <= 689 && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0)) word_364 = 1;
                if (time_counter_144%15 == 0) {
                    PACKET(p444, RND(175)+100.0, RND(150)+50.0, 3);
                    spawn_parented(852, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p444), 3);
                }
            }
            if (word_364 == 1) {
                scale_x_11c *= D(0.98f);
                scale_x_11c = scale_y_120;
                FADE(5, 5);
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 853:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (time_counter_144 >= 90) {
                params_340[1] += D(0.3f);
                if (byte_184 <= 0) {
                    retire();
                    int count = 3;
                    do {
                        PACKET(p420, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                        SPAWN(853, 1, p420);
                    } while (--count != 0);
                    return;
                }
                if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
                    retire();
                    return;
                }
            } else {
                params_340[0] += field_370;
                field_370 *= D(0.99f);
                params_340[1] *= D(0.99f);
            }
            MOVE();
            rotation_12c = params_340[0];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 854:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 1:
            if (y_f0 > 1000.0) {
                retire();
                return;
            }
            if (byte_184 > 0) {
                velocity_y_f8 += D(0.05f);
                velocity_x_f4 = facing_104*(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3))*D(field_374)+lookup_orientation_cosine_quantized_abs(-params_340[0])*5.0);
            }
            advance_six(10);
            break;
        case 2:
            FADE(13, 13);
            MOVE();
            velocity_y_f8 += field_370;
            field_370 += D(0.2f);
            break;
        case 3:
            MOVE();
            params_340[1] -= 0.5;
            if (params_340[1] < 0.5f) params_340[1] = 0.5f;
            velocity_y_f8 *= D(0.2f);
            rotation_12c += field_374;
            SCALE(scale_x_11c+D(0.02f));
            if (time_counter_144 >= 0) {
                if (color_a_113 > 5) color_a_113 -= 5;
                else {
                    retire();
                    return;
                }
            }
            break;
        case 4:
            if (word_364 == 0) {
                SCALE(1.0-field_370);
                field_370 *= D(0.85f);
                if (field_370 <= 0.005f) {
                    field_370 = 0;
                    word_364 = 1;
                }
            }
            if (word_364 == 2) SCALE(scale_x_11c*D(0.8f));
            if (word_364 <= 1) {
                if (++word_366 >= 210 || emit_repeated(0, 0, 0)) {
                    word_364 = 2;
                    return;
                }
                if (owner_348->word_174 <= 0 || target_170->word_174 <= 0) word_364 = 2;
                if (time_counter_144%4 == 0 && time_counter_144 >= 20) {
                    PACKET(p516, -60.0-RND(60), static_cast<float>(RND(120)*D(0.1f))+10.0, 1);
                    unsigned int facing = static_cast<unsigned char>(facing_104);
                    spawn_unparented(854, (x_ec+100.0)-RND(200), y_f0, facing, 1, reinterpret_cast<const unsigned*>(p516), 3);
                    PACKET(p516, static_cast<float>(static_cast<unsigned>(selector_random_roll(6)+time_counter_144*5)), 25, 3);
                    if (p516[0] >= 0.0 && p516[0] <= 180.0f) SPAWN(854, 1, p516);
                    else SPAWN(854, -1, p516);
                }
            }
            if (x_ec > target_170->x_ec) velocity_x_f4 -= facing_104*D(0.1f);
            if (x_ec < target_170->x_ec) velocity_x_f4 += facing_104*D(0.1f);
            if (velocity_x_f4 > 2.0f) velocity_x_f4 = 2;
            if (velocity_x_f4 < -2.0f) velocity_x_f4 = -2;
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 855:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (x_ec > 1480.0f || x_ec < -200.0) {
                retire();
                return;
            }
            if (time_counter_144%2 == 0) {
                PACKET(p396, RND(360), RND(10), 1);
                SPAWN(855, 1, p396);
            }
            advance_six(0);
            if (field_180 == 1 || field_180 == 7) {
                x_ec = target_170->x_ec;
                y_f0 = target_170->y_f0+100.0;
                color_a_113 = 0;
                byte_33c = -1;
                select_sequence(4);
                owner_348->dispatch_character_wave_handle(53);
                float n = 0;
                do {
                    PACKET(p348, n*45.0, n*40.0+40.0, 3);
                    spawn_parented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, reinterpret_cast<const unsigned*>(p348), 3);
                    n += 1.0;
                } while (n < 8.0f);
                return;
            }
            if (byte_184 <= 0) {
                PACKET(p372, 360, RND(7)+7.0, 2);
                SPAWN(855, 1, p372);
                {
                    retire();
                    return;
                }
            }
            MOVE();
            break;
        case 1:
            FADE(13, 13);
            MOVE();
            field_370 += D(0.2f);
            velocity_y_f8 += field_374;
            break;
        case 2:
            FADE(13, 13);
            MOVE();
            velocity_y_f8 += field_370;
            field_370 += D(0.2f);
            break;
        case 3:
            params_340[0] += 2.0;
            if (related_34c != 0) {
                field_378 *= D(0.95f);
                field_374 = 200.0-field_378;
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*field_374*facing_104+target_170->x_ec;
                y_f0 = (lookup_orientation_sine_quantized_abs(-params_340[0])*field_374*D(0.2f)+target_170->y_f0)+100.0;
                if (params_340[0] >= 0.0) {
                    int angle = static_cast<int>(params_340[0])%360;
                    if (angle >= 180) byte_33c = -1;
                    else if (angle >= 0) byte_33c = 1;
                } else {
                    int angle = static_cast<int>(params_340[0])%360;
                    byte_33c = angle < -180 ? 1 : -1;
                }
                if (time_counter_144 >= params_340[1] || related_34c->word_364 == 1) {
                    int count = 6;
                    do {
                        PACKET(p504, RND(360), RND(50)*D(0.1f)+5.0, 5);
                        SPAWN(855, 1, p504);
                    } while (--count != 0);
                    count = 8;
                    do {
                        PACKET(p504, RND(360), RND(125)*D(0.1f)+5.0, 6);
                        SPAWN(855, 1, p504);
                    } while (--count != 0);
                    {
                        retire();
                        return;
                    }
                }
                if (color_a_113 <= 245) color_a_113 += 10;
                else color_a_113 = 255;
            } else FADE(5, 5);
            break;
        case 4:
            x_ec = target_170->x_ec;
            y_f0 = target_170->y_f0+100.0;
            scale_x_11c = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6))*0.25+1.0;
            scale_y_120 = lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6+45))*0.25+1.0;
            if (word_364 == 0) {
                if (color_a_113 <= 235) color_a_113 += 20;
                else color_a_113 = 255;
                if (time_counter_144 >= 360) {
                    owner_348->dispatch_character_wave_handle(54);
                    PACKET(p528, 0, 0, 7);
                    SPAWN(855, 1, p528);
                    p528[2] = 8;
                    SPAWN(855, 1, p528);
                    int count = 16;
                    do {
                        PACKET(p528, RND(360), RND(25)+7.0, 9);
                        SPAWN(855, 1, p528);
                    } while (--count != 0);
                    {
                        retire();
                        return;
                    }
                }
                if (target_170->word_174 <= 0 || emit_repeated(0, 0, 0)) word_364 = 1;
            }
            if (word_364 == 1) {
                scale_x_11c *= D(0.98f);
                scale_x_11c = scale_y_120;
                FADE(5, 5);
            }
            break;
        case 5:
            rotation_12c += field_370;
            field_370 *= D(0.95f);
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 6:
            params_340[1] *= D(0.95f);
            MOVE();
            if (time_counter_144 >= 15) {
                SCALE(scale_x_11c*D(0.98f));
                FADE(10, 10);
            }
            break;
        case 7:
            if (time_counter_144 >= 2) byte_184 = 0;
            SCALE(scale_x_11c-D(0.005f));
            if (time_counter_144 >= 20) FADE(2, 2);
            break;
        case 8:
            SCALE(scale_x_11c+D(0.2f));
            FADE(15, 15);
            break;
        case 9:
            rotation_12c += field_370;
            field_370 *= D(0.95f);
            params_340[1] *= D(0.8f);
            velocity_y_f8 += field_374;
            if (time_counter_144 >= 60) {
                field_374 -= D(0.01f);
                FADE(2, 2);
            }
            break;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 856:
        if (field_180 == 5) {
            retire();
            return;
        }
        if (sequence_index_13e <= 3) {
            if (owner_348->word_174 <= 0) {
                retire();
                int count = 3;
                do {
                    PACKET(p324, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(856, 1, p324);
                } while (--count != 0);
                return;
            }
            if (field_180 != 0 || time_counter_144 >= 180) {
                retire();
                int count = 3;
                do {
                    PACKET(p300, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(856, 1, p300);
                } while (--count != 0);
                return;
            }
            params_340[1] += D(0.2f);
            MOVE();
            rotation_12c = params_340[0];
        }
        if (sequence_index_13e >= 4 && sequence_index_13e <= 7) {
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
        }
        if (sequence_index_13e >= 8 && sequence_index_13e <= 11) {
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
        }
        if (sequence_index_13e == 12) {
            if (owner_348->word_174 <= 0) {
                retire();
                return;
            }
            if (time_counter_144%3 == 0) {
                PACKET(p276, 0, 0, 13);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(856, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p276), 3);
            }
            if (x_ec >= g_update_right || x_ec <= g_update_left || y_f0 >= g_update_top) {
                retire();
                owner_348->dispatch_character_wave_handle(11);
                field_374 = -atan2_degrees((target_170->y_f0+100.0)-y_f0, facing_104*(target_170->x_ec-x_ec));
                float pattern = RND(4);
                int n = 0;
                do {
                    PACKET(p252, (static_cast<float>(n)+field_374)-15.0, 0, pattern);
                    SPAWN(856, 1, p252);
                    n += 15;
                } while (n < 45);
                return;
            }
            MOVE();
        }
        if (sequence_index_13e == 13) {
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
            velocity_y_f8 -= D(0.1f);
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 857:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (owner_348->word_174 <= 0) {
                retire();
                return;
            }
            if (field_180 != 0 || time_counter_144 >= 180) {
                retire();
                int count = 3;
                do {
                    PACKET(p228, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(857, 1, p228);
                } while (--count != 0);
                return;
            }
            params_340[1] -= D(0.02f);
            if (params_340[1] < 2.0f) params_340[1] = 2;
            MOVE();
            rotation_12c = params_340[0];
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
            break;
        case 12:
            if (word_364 == 0) {
                if (owner_348->word_174 <= 0) {
                    byte_184 = 0;
                    word_364 = 1;
                }
                scale_x_11c += 0.5;
                if (scale_x_11c >= 10.0f) scale_x_11c = 10;
                scale_y_120 = scale_x_11c;
                advance_six(0);
                advance_phase(3);
                publish_bounds(0, static_cast<int>(scale_y_120*5.0), static_cast<int>(scale_x_11c*100.0), static_cast<int>(scale_y_120*-5.0), static_cast<short>(static_cast<int>(rotation_12c)), 0, 0);
            }
            if (word_364 == 1) {
                scale_x_11c *= D(0.98f);
                scale_y_120 *= D(0.85f);
                FADE(10, 10);
            }
            break;
        case 13:
            SCALE(scale_x_11c*D(0.98f));
            if (scale_x_11c <= 0.55f) FADE(10, 10);
            break;
        case 14:
            if ((owner_348->action_id_13c == 607 || owner_348->action_id_13c == 657) && owner_348->sequence_index_13e <= 1) {
                if (word_364 == 0) {
                    scale_y_120 += D(0.1f);
                    if (scale_y_120 >= 1.0) {
                        scale_y_120 = 1;
                        if (time_counter_144 >= 20) word_364 = 1;
                    }
                }
                if (word_364 == 1) {
                    scale_x_11c = (1.0-field_370)*D(0.9f)+D(0.1f);
                    field_370 *= D(0.9f);
                }
                position_relative(-20, 0);
            } else word_364 = 2;
            if (word_364 == 2) {
                scale_x_11c *= D(0.9f);
                FADE(10, 10);
            }
            break;
        case 15:
            SCALE(scale_x_11c+params_340[1]);
            params_340[1] *= D(0.85f);
            if (params_340[1] <= D(0.05f)) params_340[1] = 0.05f;
            if (time_counter_144 >= 10) FADE(10, 10);
            break;
        }
        if (OUTSIDE(1880.0, -600.0f, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 858:
        if (sequence_index_13e == 1) {
            if (word_364 == 0) {
                if (color_a_113 <= 250) color_a_113 += 5;
                else {
                    color_a_113 = 255;
                    byte_184 = 1;
                    word_364 = 1;
                }
            } else {
                advance_six(0);
                if (time_counter_144%3 == 0) {
                    PACKET(p204, 0, 0, 3);
                    unsigned int facing = static_cast<unsigned char>(facing_104);
                    spawn_unparented(858, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p204), 3);
                }
                if (field_180 != 0 && ++word_366 >= 10) {
                    word_366 = 0;
                    field_180 = 0;
                    byte_184 = 1;
                }
            }
            params_340[1] -= 2.0;
            if (owner_348->word_174 <= 0 || target_170->word_174 <= 0) {
                next_sequence_block();
                return;
            }
            ++word_36c;
            x_ec = lookup_orientation_cosine_quantized_abs(static_cast<float>(word_36c*6)+params_340[0])*params_340[1]*facing_104+field_370;
            y_f0 = lookup_orientation_sine_quantized_abs(static_cast<float>(word_36c*6)+params_340[0])*params_340[1]+field_374;
            if (params_340[1] <= 100.0) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index_13e == 2) {
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
        }
        if (sequence_index_13e == 3) {
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
            velocity_y_f8 += D(0.1f);
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 900:
        {
            switch (sequence_index_13e) {
            case 0:
                if (word_364 == 0) {
                    if (color_a_113 <= 245) color_a_113 += 10;
                    else {
                        color_a_113 = 255;
                        word_364 = 1;
                        byte_184 = 1;
                    }
                }
                advance_six(0);
                advance_phase(0);
                if (owner_348->word_174 <= 0) {
                    select_sequence(2);
                    return;
                }
                params_340[0] -= 2.0;
                params_340[1] -= 3.0;
                if (params_340[1] <= 150.0f) {
                    if (g_match_identifier == 0) {
                        select_sequence(2);
                        word_364 = 0;
                        return;
                    }
                    params_340[1] = 150;
                    byte_184 = 1;
                    next_sequence_block();
                    field_37c = -atan2_degrees((target_170->y_f0+100.0)-field_374, facing_104*(target_170->x_ec-field_370));
                }
                {
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]+field_370;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+field_374;
                }
                if (time_counter_144%6 == 0) {
                    PACKET(p180, 0, 0, 3);
                    unsigned int facing = static_cast<unsigned char>(facing_104);
                    spawn_unparented(900, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p180), 3);
                }
                break;
            case 1:
                advance_six(0);
                advance_phase(0);
                if (field_180 != 0 && ++word_364 >= 10) {
                    byte_184 = 1;
                    word_364 = 0;
                    field_180 = 0;
                }
                if (owner_348->word_174 <= 0) {
                    select_sequence(2);
                    return;
                }
                field_380 += 0.5;
                if (field_380 >= 5.0f) field_380 = 5;
                motion_004 . set_components(field_37c, field_380);
                field_370 += facing_104*velocity_x_f4;
                field_374 += velocity_y_f8;
                {
                    params_340[0] -= 4.0;
                    x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]+field_370;
                    y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+field_374;
                }
                if (time_counter_144 >= 300) {
                    select_sequence(2);
                    return;
                }
                if (time_counter_144%6 == 0) {
                    PACKET(p156, 0, 0, 3);
                    unsigned int facing = static_cast<unsigned char>(facing_104);
                    spawn_unparented(900, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p156), 3);
                }
                break;
            case 2:
                velocity_y_f8 = velocity_x_f4 = 0;
                FADE(13, 13);
                SCALE(scale_x_11c*D(0.96f));
                break;
            case 3:
                FADE(13, 13);
                SCALE(scale_x_11c*D(0.94f));
                velocity_y_f8 += D(0.1f);
                break;
            case 4:
                if (word_364 == 0) {
                    if (color_a_113 <= 245) color_a_113 += 10;
                    else {
                        color_a_113 = 255;
                        word_364 = 1;
                    }
                }
                if (word_364 == 1 && (owner_348->action_id_13c != 710 || owner_348->sequence_index_13e > 1)) word_364 = 2;
                if (word_364 == 2) {
                    SCALE(scale_x_11c*D(0.95f));
                    FADE(13, 13);
                } else position_relative(50, 170);
                break;
            case 5:
                FADE(15, 15);
                SCALE(scale_x_11c+D(0.2f));
                break;
            }
            STEP();
            if (advance_frame()) retire();
            return;
        }
    case 901:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->word_174 <= 0 || word_174 <= -700) {
                PACKET(p108, 0, 0, 5);
                SPAWN(901, 1, p108);
                retire();
                return;
            }
            if (time_counter_144%7 == 0) {
                PACKET(p132, 0, 0, 3);
                unsigned int facing = static_cast<unsigned char>(facing_104);
                spawn_unparented(901, (RND(50)-25.0)+x_ec, (RND(50)-25.0)+y_f0, facing, -1, reinterpret_cast<const unsigned*>(p132), 3);
            }
            if (x_ec >= g_update_right || x_ec <= g_update_left || y_f0 >= g_update_top || y_f0 <= 0.0) {
                if (x_ec >= g_update_right || x_ec <= g_update_left) velocity_x_f4 = -velocity_x_f4;
                if (y_f0 >= g_update_top || y_f0 <= 0.0) velocity_y_f8 = -velocity_y_f8;
                params_340[0] = -atan2_degrees(velocity_y_f8, velocity_x_f4);
                owner_348->dispatch_character_wave_handle(11);
                int n = 0;
                do {
                    PACKET(p492, (static_cast<float>(n)+params_340[0])-15.0, RND(50)*D(0.1f), 0);
                    SPAWN(902, 1, p492);
                    n += 15;
                } while (n < 45);
                p492[2] = 5;
                SPAWN(901, 1, p492);
                p492[2] = 4;
                SPAWN(901, 1, p492);
                retire();
                return;
            }
            MOVE();
            params_340[1] += D(0.05f);
            break;
        case 2:
            velocity_y_f8 = velocity_x_f4 = 0;
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.96f));
            break;
        case 3:
            FADE(13, 13);
            SCALE(scale_x_11c*D(0.94f));
            velocity_y_f8 -= D(0.1f);
            break;
        case 4:
            FADE(10, 10);
            SCALE(scale_x_11c*D(0.98f));
            break;
        case 5:
            FADE(20, 20);
            SCALE(scale_x_11c+D(0.3f));
            break;
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 902:
        if (field_180 == 5) {
            retire();
            return;
        }
        if (sequence_index_13e <= 3) {
            if (owner_348->word_174 <= 0) {
                int count = 3;
                do {
                    PACKET(p84, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(902, 1, p84);
                } while (--count != 0);
                {
                    retire();
                    return;
                }
            }
            if (field_180 != 0) {
                retire();
                int count = 3;
                do {
                    PACKET(p60, RND(360), RND(50)*D(0.1f)+5.0, static_cast<float>(sequence_index_13e+4));
                    SPAWN(902, 1, p60);
                } while (--count != 0);
                return;
            }
            params_340[1] += D(0.05f);
            MOVE();
            rotation_12c = params_340[0];
        }
        if (sequence_index_13e >= 4 && sequence_index_13e <= 7) {
            rotation_12c += field_370;
            velocity_x_f4 *= D(0.97f);
            velocity_y_f8 -= D(0.15f);
            SCALE(scale_x_11c-D(0.01f));
            if (time_counter_144 >= 15) FADE(10, 10);
        }
        if (sequence_index_13e >= 8 && sequence_index_13e <= 11) {
            velocity_y_f8 = velocity_x_f4 = 0;
            if (related_34c == 0) {
                retire();
                return;
            }
            x_ec = facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
            y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
            SCALE(lookup_orientation_sine_quantized_abs(time_counter_144*6.0)*0.5+1.0);
        }
        if (OUTSIDE(1380.0f, -100.0, 1060.0f, -100.0)) {
            retire();
            return;
        }
        STEP();
        if (advance_frame()) retire();
        return;
    case 920:
        switch (sequence_index_13e) {
        case 0:
            {
                if (owner_348->word_174 <= 0) {
                    select_sequence(2);
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*facing_104+field_370;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+field_374;
                params_340[1] -= 3.0;
                if (params_340[1] < 100.0) params_340[1] = 100;
                params_340[0] += 4.0;
                if (color_a_113 <= 251) color_a_113 += 4;
                else {
                    color_a_113 = 255;
                    byte_184 = 1;
                    next_sequence_block();
                    return;
                }
            }
            break;
        case 1:
            {
                if (owner_348->word_174 <= 0) {
                    select_sequence(2);
                    velocity_y_f8 = velocity_x_f4 = 0;
                    return;
                }
                if (time_counter_144%10 == 0) {
                    PACKET(p36, RND(360), RND(50)*D(0.1f)+5.0, 4);
                    SPAWN(800, 1, p36);
                }
                advance_six(0);
                advance_phase(0);
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*facing_104+field_370;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+field_374;
                params_340[1] -= 3.0;
                if (params_340[1] < 100.0) params_340[1] = 100;
                params_340[0] += 4.0;
                if (time_counter_144 >= 120) {
                    next_sequence_block();
                    return;
                }
            }
            break;
        case 2:
            {
                SCALE(scale_x_11c*D(0.99f));
                FADE(10, 10);
            }
            break;
        }
        if (advance_frame()) retire();
        return;
    case 922:
        if (field_180 == 5) {
            retire();
            return;
        }
        switch (sequence_index_13e) {
        case 0:
            if (owner_348->action_id_13c != 731) {
                retire();
                return;
            }
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0;
            if (word_364 == 0) {
                scale_x_11c = (1.0-field_374)*D(0.95f)+D(0.05f);
                scale_y_120 = (1.0-field_370)*D(0.95f)+D(0.05f);
                if (field_370 > 0.0) field_370 *= D(0.9f);
                if (time_counter_144 >= 20) field_370 = 0;
                if (time_counter_144 >= 30 && field_374 > 0.0) field_374 *= D(0.9f);
            }
            if (time_counter_144%120 == 60) {
                field_374 = 0;
                PACKET(p12, 0, 0, 1);
                SPAWN(922, -1, p12);
            }
            break;
        case 1:
            if (owner_348->action_id_13c != 731) {
                retire();
                return;
            }
            x_ec = owner_348->x_ec;
            y_f0 = owner_348->y_f0;
            SCALE(scale_x_11c+field_370);
            field_370 *= D(0.95f);
            FADE(6, 6);
            break;
        case 2:
            if (owner_348->action_id_13c != 731 || owner_348->sequence_index_13e != 0) {
                retire();
                return;
            }
            SCALE(scale_x_11c+D(0.01f));
            break;
        case 3:
            {
                x_ec = lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*facing_104;
                y_f0 = lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+100.0;
                params_340[1] *= D(0.97f);
            }
            SCALE(scale_x_11c*D(0.99f));
            if (time_counter_144 >= 20) FADE(10, 10);
            break;
        case 4:
            SCALE(scale_x_11c+field_370);
            field_370 *= D(0.95f);
            if (time_counter_144 >= 20) FADE(10, 10);
            break;
        }
        if (advance_frame()) retire();
        return;
    case 980:
        update_ping_pong_motion();
        if (advance_frame()) retire();
        return;
    case 998:
        rotation_12c += 5.0;
        if (sequence_index_13e == 0) {
            if (owner_348->action_id_13c > 153 && owner_348->action_id_13c < 158) {
                x_ec = facing_104*57+owner_348->x_ec;
                y_f0 = owner_348->y_f0+60.0;
            }
            if (owner_348->action_id_13c > 149 && owner_348->action_id_13c < 154) {
                x_ec = facing_104*57+owner_348->x_ec;
                y_f0 = owner_348->y_f0+94.0;
            }
            if (owner_348->action_id_13c == 158) {
                x_ec = facing_104*57+owner_348->x_ec;
                y_f0 = owner_348->y_f0+100.0;
            }
            if (owner_348->action_id_13c < 150 || owner_348->action_id_13c > 158) {
                next_sequence_block();
                owner_348->byte_751 = 0;
            }
        }
        if (sequence_index_13e == 1) FADE(10, 10);
        if (advance_frame()) retire();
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
#undef COLORFADE
#undef ENTRY
#undef OUTSIDE
#undef PACKET
#undef SPAWN

} // namespace th105
