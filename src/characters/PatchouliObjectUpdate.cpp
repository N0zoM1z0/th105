// Complete JP1.06a PatchouliObject update candidate, 00520890.
#include "characters/PatchouliObjectUpdate.hpp"

namespace th105 {

#define D(x) static_cast<double>(x)
#define F(x) static_cast<float>(x)
#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))
#define MOVE() do { x_ec = facing_104 * velocity_x_f4 + x_ec; y_f0 = velocity_y_f8 + y_f0; } while (0)
#define STEP() do { if (advance_frame()) { retire(); return; } } while (0)

void PatchouliObjectUpdateView::update_action_state()
{
    switch (action_id_13c) {
    case 800:
        {
            if (x_ec > 1380.0f) {
                retire();
                return;
            }
            if (x_ec < -100.0 || y_f0 > 1240.0 || y_f0 < -240.0 || field_180 == 5) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) replace_secondary(991, 10.0f, 10, 1, 2);
            switch (sequence_index_13e) {
            case 0:
                if (frame_index_140 <= 1) {
                    if (emit_repeated(0, 0, 5)) {
                        retire();
                        return;
                    }
                    turn_heading(0.0f, 0.5f, 100.0f);
                    motion_004 . set_components(params_340[0], static_cast<float>(word_364*static_cast<double>(0.1f)+params_340[1]));
                    scale_x_11c = static_cast<float>((motion_004 . selector_random_range(0, 4)-2)*0.05+1.0);
                    scale_y_120 = scale_x_11c;
                    advance_six(3);
                    advance_phase(3);
                    if (field_180 != 0 && frame_index_140 == 1) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        select_frame(2);
                        release_secondary();
                        for (int count = 0;count < 6;++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(70)*static_cast<double>(0.1f))+8.0);
                            packet[2] = 1.0f;
                            spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        return;
                    }
                }
                if (frame_index_140 == 2) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c *= 0.99f;
                    scale_y_120 = 0.99f*scale_y_120;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        color_a_113 = 0;
                        retire();
                        return;
                    }
                }
                word_364 += 2;
                MOVE();
                break;
            case 1:
                {
                    scale_x_11c *= 0.95f;
                    scale_y_120 = 0.95f*scale_y_120;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        color_a_113 = 0;
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 2:
                {
                    rotation_12c += 12.5;
                    if (advance_six(5)) byte_184 = 0;
                    params_340[1] -= 0.75;
                    if (params_340[1] <= 2.0f) params_340[1] = 2.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (field_180 != 0 && ++word_364 >= 5) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                    if (byte_184 <= 0) {
                        scale_x_11c *= 0.9f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            color_a_113 = 0;
                            retire();
                            return;
                        }
                    } else {
                        if (emit_repeated(0, 0, 5)) {
                            retire();
                            return;
                        }
                        if (time_counter_144 >= 60) byte_184 = 0;
                        if (time_counter_144%10 == 0) {
                            float packet[3] = {
                                rotation_12c, 0.2f, 3.0f
                            }
                            ;
                            spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    }
                    MOVE();
                    break;
                }
            case 3:
                scale_x_11c += 0.1f;
                scale_y_120 = scale_x_11c;
                rotation_12c += 12.5;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    color_a_113 = 0;
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 801:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 0, 4)) {
                        retire();
                        return;
                    }
                    field_370 += static_cast<double>(0.3f);
                    turn_heading(0.0f, 2.0f, 100.0f);
                    rotation_12c = params_340[0];
                    motion_004 . set_components(params_340[0], params_340[1]+field_370);
                    advance_six(0);
                    advance_phase(2);
                    if (frame_timer_142 >= 180 || field_180 != 0) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        select_sequence(3);
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    break;
                }
            case 2:
                scale_x_11c = field_370+scale_x_11c;
                scale_y_120 = scale_x_11c;
                field_370 *= static_cast<double>(0.8f);
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_b_110 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                scale_x_11c -= static_cast<double>(0.02f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                    color_g_111 -= 15;
                    color_b_110 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 25) {
                    color_a_113 -= 25;
                    color_g_111 -= 25;
                    color_b_110 -= 25;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                {
                    rotation_12c = params_340[0];
                    motion_004 . set_components(params_340[0], params_340[1]+field_370);
                    double nextY;
                    if (field_180 != 0 || (nextY = static_cast<double>(velocity_y_f8)+y_f0, stage_surface_height() >= nextY)) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        select_sequence(3);
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    break;
                }
            case 6:
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 0, 4)) {
                        retire();
                        return;
                    }
                    advance_six(3);
                    if (field_180 != 0) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        select_frame(1);
                        scale_x_11c = 2.0f;
                        scale_y_120 = 2.0f;
                        float packet[3];
                        packet[2] = 8.0f;
                        for (int count = 0;count < 3;++count) {
                            packet[0] = RF(360);
                            float speed = static_cast<float>(RF(20)*static_cast<double>(0.1f));
                            packet[1] = static_cast<float>(speed+4.0);
                            spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        return;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c *= 0.99f;
                    scale_y_120 = 0.99f*scale_y_120;
                    if (color_a_113 >= 30) {
                        color_a_113 -= 30;
                    } else {
                        color_a_113 = 0;
                        retire();
                        return;
                    }
                }
                break;
            case 7:
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 30) {
                    color_a_113 -= 30;
                    color_g_111 -= 30;
                    color_r_112 -= 30;
                } else {
                    retire();
                    return;
                }
                break;
            case 8:
                scale_x_11c = field_370+scale_x_11c;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.3f);
                field_370 -= static_cast<double>(0.3f);
                if (field_370 < 0.05f) field_370 = 0.05f;
                if (time_counter_144 >= 30) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 9:
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                velocity_x_f4 -= 0.25;
                if (velocity_x_f4 < 1.0f) velocity_x_f4 = 1.0f;
                velocity_y_f8 += static_cast<double>(0.2f);
                if (velocity_y_f8 > 2.0f) velocity_y_f8 = 2.0f;
                if (time_counter_144 >= 60 || byte_184 <= 0) {
                    retire();
                    return;
                }
                if (field_180 != 0 && ++word_364 >= 5) {
                    word_364 = 0;
                    field_180 = 0;
                }
                if (time_counter_144%2 == 0) {
                    float packet[3];
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(static_cast<double>(RF(5))+5.0);
                    packet[2] = 10.0f;
                    spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                break;
            case 10:
                {
                    rotation_12c = field_370+rotation_12c;
                    field_374 += static_cast<double>(0.1f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 += field_374;
                    if (time_counter_144 >= 10) {
                        if (color_a_113 >= 8) {
                            color_a_113 -= 8;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            }
            MOVE();
            STEP();
            return;
        }
    case 810:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%6 == 0) {
                    float packet[3];
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f));
                    packet[2] = 5.0f;
                    spawn_unparented(810, static_cast<float>(static_cast<double>(RF(100))+x_ec-50.0), static_cast<float>(static_cast<double>(RF(100))+y_f0-50.0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                advance_six(0);
                advance_phase(10);
                double currentY;
                if (field_180 != 0 || (currentY = y_f0, stage_surface_height() >= currentY)) {
                    owner_348->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                advance_phase(3);
                double currentY;
                if (field_180 != 0 || (currentY = y_f0, stage_surface_height() >= currentY)) {
                    owner_348->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 2) {
                scale_x_11c -= static_cast<double>(0.01f);
                scale_y_120 -= static_cast<double>(0.01f);
                if (time_counter_144 > 10) {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    if (color_b_110 > 20) {
                        color_b_110 -= 20;
                        color_g_111 -= 20;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c = static_cast<float>(lookup_orientation_cosine(3*time_counter_144)*static_cast<double>(0.1f)+scale_x_11c);
                scale_y_120 = scale_x_11c;
                if (color_g_111 > 10) {
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                }
                if (time_counter_144 > 10) {
                    if (color_a_113 > 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 5) {
                rotation_12c = field_370+rotation_12c;
                field_370 *= static_cast<double>(0.92f);
                scale_x_11c += static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                velocity_y_f8 += static_cast<double>(0.1f);
            }
            if (sequence_index_13e == 6) {
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                if (owner_348->byte_604 <= 3) {
                    if (time_counter_144%6 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f));
                        packet[2] = 5.0f;
                        spawn_unparented(810, static_cast<float>(static_cast<double>(RF(100))+x_ec-50.0), static_cast<float>(static_cast<double>(RF(100))+y_f0-50.0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                } else if (time_counter_144%5 == 0) {
                    float packet[3];
                    packet[0] = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6.0))*70.0-rotation_12c);
                    packet[1] = 15.0f;
                    packet[2] = 7.0f;
                    spawn_unparented(810, x_ec, static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6.0))*50.0+y_f0), static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)), 1, packet, 3);
                    packet[0] = -packet[0]-rotation_12c;
                    packet[1] = 15.0f;
                    packet[2] = 7.0f;
                    spawn_unparented(810, x_ec, static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(-static_cast<float>(time_counter_144))*6.0f)*50.0+y_f0), static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)), 1, packet, 3);
                }
                advance_six(0);
                advance_phase(10);
                double currentY;
                if (field_180 != 0 || (currentY = y_f0, stage_surface_height() >= currentY)) {
                    owner_348->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 7) {
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.95f);
                if (time_counter_144 >= 15) {
                    byte_184 = 0;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case 811:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                int lower = static_cast<int>(scale_x_11c*-20.0);
                publish_bounds_descriptor(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                if (emit_repeated(0, 0, 2)) {
                    retire();
                    return;
                }
                velocity_x_f4 -= 0.25;
                if (velocity_x_f4 < 1.0f) velocity_x_f4 = 1.0f;
                velocity_y_f8 += static_cast<double>(0.2f);
                if (velocity_y_f8 > 4.0f) velocity_y_f8 = 4.0f;
                rotation_12c = field_370+rotation_12c;
                field_370 *= static_cast<double>(0.95f);
                if (time_counter_144 < 45 && byte_184 > 0) {
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                } else {
                    byte_184 = 0;
                    if (color_g_111 >= 10) {
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        if (color_a_113 < 10) {
                            retire();
                            return;
                        }
                        color_a_113 -= 10;
                    }
                }
                MOVE();
            }
            STEP();
            return;
        }
    case 815:
        {
            if (sequence_index_13e == 0) {
                if (velocity_y_f8 > 0.0f) {
                    velocity_y_f8 -= 2.0;
                    if (velocity_y_f8 < 0.0f) velocity_y_f8 = 0.0f;
                }
                if (emit_repeated(0, 0, 0)) {
                    next_sequence_block();
                    byte_184 = 0;
                }
                if (time_counter_144%15 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 3.0f;
                    spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, packet, 3);
                }
                advance_six(0);
                if (field_180 != 0 && byte_184 > 0 && ++word_366 > 15) {
                    word_366 = 0;
                    field_180 = 0;
                }
                if (time_counter_144 > 10*(owner_348->byte_605+5) || ((owner_348->action_id_13c == 520 || owner_348->action_id_13c == 521) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0)) {
                    next_sequence_block();
                    byte_184 = 0;
                }
            }
            if (sequence_index_13e == 1) {
                scale_x_11c *= static_cast<double>(0.95f);
                velocity_y_f8 = -2.0f;
                if (color_a_113 < 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += static_cast<double>(0.05f);
                if (field_370 > 0.0f) field_370 -= static_cast<double>(0.1f);
                if (field_370 <= 0.0f) {
                    field_370 = 0.0f;
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                double scale = scale_y_120;
                float rounded = static_cast<float>(scale+field_370);
                scale_y_120 = static_cast<float>(rounded*static_cast<double>(0.98f));
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += static_cast<double>(0.025f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 4) {
                if (emit_repeated(0, 0, 0)) {
                    retire();
                    return;
                }
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (time_counter_144%10 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, packet, 3);
                }
                if (time_counter_144 > params_340[1]) {
                    owner_348->dispatch_character_wave_handle(5);
                    float packet[3] = {
                        0.0f, 0.0f, 0.0f
                    }
                    ;
                    spawn_unparented(815, x_ec, static_cast<float>(stage_surface_height()-800.0), static_cast<unsigned char>(facing_104), -1, packet, 3);
                    for (int count = 0;count < 6;++count) {
                        packet[0] = static_cast<float>(-60.0-static_cast<double>(RF(60)));
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented(815, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 5) {
                velocity_x_f4 *= static_cast<double>(0.95f);
                velocity_y_f8 -= static_cast<double>(0.35f);
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_r_112 -= 5;
                    color_g_111 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            MOVE();
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case 816:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    velocity_x_f4 = field_370;
                    velocity_y_f8 = static_cast<float>(lookup_orientation_sine(2*time_counter_144)*2.0+field_374);
                    field_370 *= static_cast<double>(0.98f);
                    field_374 = static_cast<float>(static_cast<double>(0.98f)*field_374);
                    if (frame_index_140 == 0) {
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                    }
                    if (frame_index_140 == 1 && ++word_36c >= 180) {
                        owner_348->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        if (owner_348->byte_60a >= 2) {
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RF(40))+index*60.0);
                                packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                                packet[2] = 5.0f;
                                spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                        }
                        retire();
                        return;
                    }
                    if (word_174 < 0) {
                        owner_348->dispatch_character_wave_handle(13);
                        next_sequence_block();
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        return;
                    }
                    break;
                }
            case 1:
            case 4:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                {
                    velocity_x_f4 = field_370;
                    velocity_y_f8 = static_cast<float>(lookup_orientation_sine(2*time_counter_144)*2.0+field_374);
                    field_370 *= static_cast<double>(0.98f);
                    field_374 = static_cast<float>(static_cast<double>(0.98f)*field_374);
                    if (frame_index_140 == 0) {
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                    }
                    if (frame_index_140 == 1 && ++word_36c >= 180) {
                        owner_348->dispatch_character_wave_handle(13);
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                            packet[2] = 2.0f;
                            spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(40))+index*45.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                            packet[2] = 6.0f;
                            spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    if (word_174 < 0) {
                        owner_348->dispatch_character_wave_handle(13);
                        next_sequence_block();
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        return;
                    }
                    break;
                }
            case 5:
                {
                    if (frame_index_140 == 0) {
                        if (emit_repeated(0, 0, 4)) {
                            retire();
                            return;
                        }
                        if (owner_348->word_174 <= 0 || field_180 != 0) {
                            next_sequence_frame();
                            return;
                        }
                    }
                    if (frame_index_140 == 1) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        scale_x_11c += static_cast<double>(0.2f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    motion_004 . set_components(params_340[0], params_340[1]);
                    params_340[1] *= static_cast<double>(0.9f);
                    if (params_340[1] < 3.0f) params_340[1] = 3.0f;
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 6:
                {
                    if (frame_index_140 == 0) {
                        if (emit_repeated(0, 0, 4)) {
                            retire();
                            return;
                        }
                        if (owner_348->word_174 <= 0 || field_180 != 0) {
                            next_sequence_frame();
                            return;
                        }
                    }
                    if (frame_index_140 == 1) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        scale_x_11c += static_cast<double>(0.2f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    motion_004 . set_components(params_340[0], params_340[1]);
                    params_340[1] *= static_cast<double>(0.9f);
                    if (params_340[1] < 6.0f) params_340[1] = 6.0f;
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            }
            x_ec = static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);
            y_f0 = velocity_y_f8+y_f0;
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                owner_348->dispatch_character_wave_handle(13);
                float packet[3];
                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                    packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                    packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                {
                    retire();
                    return;
                }
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) {
                owner_348->dispatch_character_wave_handle(13);
                float packet[3];
                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                    packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                    packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented(816, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                retire();
            }
            return;
        }
    case 820:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 += static_cast<double>(0.01f);
                if (color_a_113 > 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                velocity_y_f8 *= 0.25;
            }
            if (sequence_index_13e == 1) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (field_370 < 0.5f) field_370 = 0.5f;
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.03f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 2) {
                advance_six(6);
                if (byte_184 <= 0 || time_counter_144 >= 60) {
                    byte_184 = 0;
                    next_sequence_block();
                    params_340[1] = 2.0f;
                    motion_004 . set_components(params_340[0], 2.0f);
                    return;
                }
                params_340[1] *= static_cast<double>(0.95f);
                if (params_340[1] <= 2.0f) params_340[1] = 2.0f;
                motion_004 . set_components(params_340[0], params_340[1]);
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) retire();
            return;
        }
    case 821:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    position_relative_to_owner(100, 110);
                    rotation_12c += 5.0;
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RF(360), 15.0f, 2.0f
                        }
                        ;
                        spawn_parented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%20 == 0) {
                        float packet[3] = {
                            static_cast<float>(time_counter_144), 0.0f, 1.0f
                        }
                        ;
                        spawn_parented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    short action = owner_348->action_id_13c;
                    if (action == 545 || action == 546) {
                        if (owner_348->sequence_index_13e == 3) {
                            float packet[3] = {
                                0.2f, 0.0f, 4.0f
                            }
                            ;
                            spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            {
                                retire();
                                return;
                            }
                        }
                    } else {
                        float packet[3] = {
                            0.2f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        {
                            retire();
                            return;
                        }
                    }
                    if (owner_348->sequence_index_13e == 2) {
                        float packet[3] = {
                            0.2f, 5.0f, 4.0f
                        }
                        ;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = 0.4f;
                        packet[1] = 7.0f;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = 0.6f;
                        packet[1] = 9.0f;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = 0.0f;
                        packet[1] = 100.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        owner_348->dispatch_character_wave_handle(15);
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*45.0);
                            packet[1] = 15.0f;
                            packet[2] = 7.0f;
                            if (packet[0] <= 180.0f) spawn_unparented(821, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            else spawn_unparented(821, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    x_ec = related_34c->x_ec;
                    y_f0 = related_34c->y_f0;
                    rotation_12c -= 5.0;
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 245) color_a_113 += 10;
                    if (scale_x_11c < 0.1f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                motion_004 . set_components(params_340[0], params_340[1]);
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 3:
                {
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (emit_repeated(0, 3, 7)) {
                        retire();
                        return;
                    }
                    float packet[3] = {
                        RF(360), 2.0f, 5.0f
                    }
                    ;
                    spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = RF(360);
                    packet[1] = 1.0f;
                    spawn_unparented(821, x_ec-50*facing_104, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    if (owner_348->byte_60b >= 3 && (field_180 == 4 || field_180 == 8)) {
                        float burst[3] = {
                            0.0f, 0.5f, 6.0f
                        }
                        ;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        burst[0] = 40.0f;
                        burst[1] = 15.0f;
                        if (owner_348->byte_60b >= 4) burst[1] = 30.0f;
                        burst[2] = 8.0f;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        for (float index = 0.0f;index < 3.0f;index += 1.0) {
                            burst[1] = 3.0f;
                            burst[2] = 9.0f;
                            spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        }
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            burst[0] = static_cast<float>(static_cast<double>(RF(20))+index*45.0);
                            burst[1] = 15.0f;
                            burst[2] = 7.0f;
                            if (burst[0] <= 180.0f) spawn_unparented(821, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, burst, 3);
                            else spawn_unparented(821, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    if (field_180 != 0) {
                        float burst[3] = {
                            0.0f, 0.5f, 6.0f
                        }
                        ;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        for (float index = 0.0f;index < 8.0f;index += 1.0) {
                            burst[0] = static_cast<float>(static_cast<double>(RF(20))+index*45.0);
                            burst[1] = 15.0f;
                            burst[2] = 7.0f;
                            if (burst[0] <= 180.0f) spawn_unparented(821, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), 1, burst, 3);
                            else spawn_unparented(821, x_ec, stage_surface_height(), static_cast<unsigned char>(facing_104), -1, burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    x_ec = static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            case 4:
                {
                    motion_004 . set_components(0.0f, params_340[1]);
                    scale_x_11c = params_340[0]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_340[0] *= static_cast<double>(0.9f);
                    params_340[1] = static_cast<float>(static_cast<double>(0.9f)*params_340[1]);
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 5:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.98f);
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 6:
                {
                    rotation_12c += 20.0;
                    scale_x_11c = params_340[1]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_340[1] *= static_cast<double>(0.9f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    MOVE();
                    break;
                }
            case 7:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.95f);
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                break;
            case 8:
                {
                    float dir = facing_104;
                    x_ec = dir*params_340[1]+x_ec;
                    params_340[1] *= static_cast<double>(0.85f);
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    if (frame_index_140 >= 1) {
                        retire();
                        return;
                    }
                    if (time_counter_144 >= params_340[0]) {
                        next_sequence_frame();
                        return;
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            0.0f, 3.0f, 9.0f
                        }
                        ;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    advance_six(0);
                    advance_phase(0);
                    break;
                }
            case 9:
                {
                    scale_x_11c = static_cast<float>(4.0-params_340[1]);
                    scale_y_120 = scale_x_11c;
                    params_340[1] *= static_cast<double>(0.95f);
                    rotation_12c -= 27.0;
                    if (time_counter_144 >= 5) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 825:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 0, 0)) word_364 = 2;
                    short action = owner_348->action_id_13c;
                    if ((action != 560 && action != 561) || owner_348->word_730 == 2) word_364 = 2;
                    if (word_364 <= 1) {
                        x_ec = owner_348->x_ec+field_370;
                        y_f0 = owner_348->y_f0+field_374;
                    }
                    if (word_364 == 0) {
                        if (color_a_113 <= 235) color_a_113 += 20;
                        else {
                            color_a_113 = 255;
                            word_364 = 1;
                        }
                    }
                    if (word_364 == 1) {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (word_364 == 2) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                scale_x_11c += static_cast<double>(0.15f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                {
                    if (emit_repeated(0, 1, 2)) {
                        retire();
                        return;
                    }
                    short action = owner_348->action_id_13c;
                    if (action == 560 || action == 561) {
                        if (owner_348->word_730 == 2) {
                            float packet[3] = {
                                params_340[0], 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented(825, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            next_sequence_block();
                            color_a_113 = 255;
                            return;
                        }
                    } else word_364 = 2;
                    if (word_364 <= 1) {
                        x_ec = owner_348->x_ec+field_370;
                        y_f0 = owner_348->y_f0+field_374;
                    }
                    if (word_364 == 0) {
                        if (color_a_113 <= 235) color_a_113 += 20;
                        else color_a_113 = 255;
                    }
                    if (word_364 == 1) {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (word_364 == 2) {
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 3:
                {
                    advance_six(0);
                    if (emit_repeated(0, 1, 2)) {
                        retire();
                        return;
                    }
                    if (byte_184 <= 0) {
                        scale_y_120 *= static_cast<double>(0.9f);
                        scale_x_11c += static_cast<double>(0.1f);
                        if (color_a_113 >= 15) {
                            color_a_113 -= 15;
                        } else {
                            retire();
                            return;
                        }
                        params_340[1] *= static_cast<double>(0.95f);
                    } else {
                        float packet[3] = {
                            params_340[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(825, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                    }
                    motion_004 . set_components(params_340[0], static_cast<float>((lookup_orientation_cosine_quantized_abs(params_340[0])*0.5+0.5)*params_340[1]));
                    if (word_364 == 0) {
                        if (field_180 == 1 || field_180 == 7 || field_180 == 2) {
                            if (owner_348->byte_607 >= 4) {
                                owner_348->word_7b0 = 2;
                                word_364 = 1;
                            }
                        }
                        if (word_364 == 0 && owner_348->word_7b0 != 0) {
                            select_sequence(5);
                            byte_184 = 0;
                            field_180 = 0;
                            velocity_x_f4 = 0.0f;
                            velocity_y_f8 = 0.0f;
                            return;
                        }
                    }
                    MOVE();
                    break;
                }
            case 4:
                scale_x_11c += static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                if (frame_index_140 == 0) rotation_12c += 35.0;
                else {
                    motion_004 . set_components(field_378, field_374);
                    field_374 += 2.0;
                    float packet[3] = {
                        field_378, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented(825, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                }
                MOVE();
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (sequence_index_13e == 5 && frame_timer_142 == 0 && frame_index_140 == 1) {
                float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                field_378 = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                rotation_12c = field_378;
                field_374 = 20.0f;
                byte_184 = 1;
                field_180 = 0;
            }
            return;
        }
    case 826:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c += 60.0;
                    if (emit_repeated(0, 1, 5)) {
                        retire();
                        return;
                    }
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            rotation_12c, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(826, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                    }
                    if (y_f0 <= 0.0f && velocity_y_f8 < 0.0f) velocity_y_f8 = -velocity_y_f8;
                    advance_six(0);
                    if (byte_184 <= 0) {
                        retire();
                        return;
                    }
                    if (field_180 != 0) field_180 = 0;
                    MOVE();
                }
                break;
            case 1:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    x_ec = related_34c->x_ec;
                    y_f0 = related_34c->y_f0;
                    rotation_12c = related_34c->rotation_12c;
                }
                break;
            case 2:
                {
                    rotation_12c += 60.0;
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    if (color_r_112 >= 25) {
                        color_r_112 -= 25;
                        color_g_111 -= 25;
                    } else {
                        if (color_a_113 >= 25) {
                            color_a_113 -= 25;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 827:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                velocity_y_f8 -= static_cast<double>(0.1f);
                if (velocity_y_f8 <= 0.0f) velocity_y_f8 = 0.0f;
                if (emit_repeated(0, 0, 5)) {
                    retire();
                    return;
                }
                field_370 += 3.0;
                if (field_370 > 90.0f) field_370 = 90.0f;
                rotation_12c = static_cast<float>(lookup_orientation_cosine_quantized_abs(field_370)*360.0+params_340[0]);
                if (time_counter_144 >= 60) {
                    velocity_y_f8 = 0.0f;
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 1) {
                motion_004 . set_components(params_340[0], params_340[1]);
                aux_154->x_e8 = x_ec;
                aux_154->y_ec = stage_surface_height();
                advance_six(0);
                double currentY = y_f0;
                if (stage_surface_height() >= currentY) {
                    velocity_y_f8 = 0.0f;
                    velocity_x_f4 = 0.0f;
                    next_sequence_block();
                    return;
                }
                if (emit_repeated(0, 0, 5)) {
                    retire();
                    return;
                }
                params_340[1] += 1.0;
                rotation_12c = params_340[0];
                motion_004 . set_components(params_340[0], params_340[1]);
                if (field_180 != 0 && field_180 == 6) {
                    ++byte_184;
                    field_180 = 0;
                }
            }
            if (sequence_index_13e == 2) {
                aux_154->x_e8 = x_ec;
                aux_154->y_ec = stage_surface_height();
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (!related_34c) {
                    retire();
                    return;
                }
                x_ec = static_cast<float>(static_cast<double>(related_34c->facing_104)*related_34c->velocity_x_f4+related_34c->x_ec);
                y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
                rotation_12c = related_34c->rotation_12c;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            STEP();
            return;
        }
    case 830:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(0, 1, 5)) {
                    retire();
                    return;
                }
                if (y_f0 >= 1300.0f) {
                    if (params_340[3] <= 0.0f) {
                        next_sequence_block();
                        y_f0 = 1300.0f;
                        rotation_12c = 0.0f;
                        velocity_y_f8 = -20.0f;
                        release_auxiliary();
                        return;
                    }
                    params_340[3] -= 1.0;
                }
            }
            if (sequence_index_13e == 1) {
                velocity_y_f8 -= 0.75;
                if (emit_repeated(0, 1, 5)) {
                    retire();
                    return;
                }
                advance_six(0);
                double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                if (stage_surface_height()+50.0 >= nextY || field_180 != 0) {
                    owner_348->dispatch_character_wave_handle(10);
                    for (float index = 0.0f;index < 4.0f;index += 1.0) {
                        float packet[3];
                        packet[0] = static_cast<float>(static_cast<double>(RF(10))-(index*40.0+20.0)-5.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented(830, x_ec, static_cast<float>(y_f0-50.0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                if (static_cast<unsigned>(selector_random_roll(100)) <= 5) {
                    float packet[3];
                    packet[0] = 0.0f;
                    packet[1] = static_cast<float>(3.0-RF(60)*static_cast<double>(0.1f));
                    packet[2] = 4.0f;
                    spawn_unparented(830, static_cast<float>(static_cast<double>(RF(100))+x_ec-50.0), static_cast<float>(static_cast<double>(RF(150))+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
            }
            if (sequence_index_13e == 2) {
                velocity_y_f8 -= static_cast<double>(0.85f);
                rotation_12c = field_370+rotation_12c;
                velocity_x_f4 *= static_cast<double>(0.95f);
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending()) || byte_184 <= 0) {
                    for (float index = 0.0f;index < 4.0f;index += 1.0) {
                        float packet[3];
                        packet[0] = static_cast<float>(static_cast<double>(RF(10))-(index*40.0+20.0)-5.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 5.0f;
                        spawn_unparented(830, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 += static_cast<double>(0.01f);
                if (color_a_113 > 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                velocity_y_f8 *= 0.25;
            }
            if (sequence_index_13e == 4) {
                rotation_12c = params_340[1]+rotation_12c;
                params_340[1] *= static_cast<double>(0.98f);
                scale_x_11c -= static_cast<double>(0.005f);
                scale_y_120 -= static_cast<double>(0.005f);
                if (color_a_113 > 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_y_f8 -= static_cast<double>(0.05f);
            }
            if (sequence_index_13e == 5) {
                velocity_x_f4 = static_cast<float>(static_cast<double>(0.98f)*velocity_x_f4);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                velocity_y_f8 -= 0.5;
                rotation_12c = field_370+rotation_12c;
                if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                    retire();
                    return;
                }
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case 831:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (y_f0 >= aux_154->y_ec-200.0) params_340[1] *= 0.5;
                    if (y_f0 >= aux_154->y_ec) params_340[1] = 0.0f;
                    if (params_340[1] <= 10.0f) byte_184 = 0;
                    else {
                        float packet[3] = {
                            RF(360), 1.0f, 2.0f
                        }
                        ;
                        double centerX = x_ec+100.0;
                        spawn_unparented(831, static_cast<float>(centerX-static_cast<double>(RF(200))), static_cast<float>(static_cast<double>(RF(200))+(static_cast<double>(y_f0)+150.0)), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    advance_six(0);
                    advance_phase(0);
                    if (time_counter_144 >= 50) {
                        rotation_12c -= field_370;
                        field_370 += static_cast<double>(0.01f);
                        velocity_y_f8 -= static_cast<double>(0.05f);
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    } else motion_004 . set_components(params_340[0], params_340[1]);
                    MOVE();
                    break;
                }
            case 1:
                {
                    motion_004 . set_components(params_340[0], params_340[1]);
                    params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    rotation_12c = field_370+rotation_12c;
                    scale_x_11c += static_cast<double>(0.02f);
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144 >= 0) {
                        if (color_a_113 > 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.995f);
                MOVE();
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.001f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 0) {
                    if (color_a_113 > 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                {
                    if (y_f0 >= aux_154->y_ec-150.0) params_340[1] *= 0.5;
                    if (y_f0 >= aux_154->y_ec) params_340[1] = 0.0f;
                    if (params_340[1] <= 10.0f) byte_184 = 0;
                    else {
                        float packet[3] = {
                            RF(360), 1.0f, 2.0f
                        }
                        ;
                        double centerX = x_ec+100.0;
                        spawn_unparented(831, static_cast<float>(centerX-static_cast<double>(RF(200))), static_cast<float>(static_cast<double>(RF(200))+(static_cast<double>(y_f0)+150.0)), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    advance_six(0);
                    advance_phase(0);
                    if (time_counter_144 >= 50) {
                        rotation_12c -= field_370;
                        field_370 += static_cast<double>(0.01f);
                        velocity_y_f8 -= static_cast<double>(0.05f);
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    } else motion_004 . set_components(params_340[0], params_340[1]);
                    MOVE();
                    break;
                }
            }
            STEP();
            return;
        }
    case 848:
        {
            {
                int collision = field_180;
                if (collision == 5) {
                    retire();
                    return;
                }
                switch (sequence_index_13e) {
                case 0:
                    {
                        short action = owner_348->action_id_13c;
                        if ((action != 301 && action != 696 && action != 418) || owner_348->sequence_index_13e != 0 || owner_348->frame_index_140 < 1) {
                            retire();
                            return;
                        }
                        x_ec = owner_348->x_ec;
                        y_f0 = owner_348->y_f0;
                        break;
                    }
                case 1:
                    {
                        if (owner_348->action_id_13c != 301 || owner_348->sequence_index_13e != 1 || owner_348->frame_index_140 < 1) {
                            retire();
                            return;
                        }
                        x_ec = owner_348->x_ec;
                        y_f0 = owner_348->y_f0;
                        break;
                    }
                case 5:
                    {
                        if (owner_348->action_id_13c != 307 || owner_348->frame_index_140 < 5 || owner_348->frame_index_140 > 12) {
                            retire();
                            return;
                        }
                        owner_348->field_180 = collision;
                        if (field_180 != 0 && byte_184 > 0 && ++word_366 >= 8) {
                            word_366 = 0;
                            field_180 = 0;
                        }
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                        motion_004 . set_components(params_340[0], params_340[1]);
                        params_340[1] -= 3.0;
                        if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                        field_370 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_370);
                        field_374 = velocity_y_f8+field_374;
                        x_ec = owner_348->x_ec+field_370;
                        y_f0 = owner_348->y_f0+field_374;
                        break;
                    }
                case 6:
                    {
                        word_364 = 1;
                        short action = owner_348->action_id_13c;
                        if (action == 305 && owner_348->frame_index_140 >= 5 && owner_348->frame_index_140 <= 12) {
                            facing_104 = owner_348->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(110*facing_104)+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+86.0);
                        } else if (action == 306 && owner_348->frame_index_140 >= 2 && owner_348->frame_index_140 <= 8) {
                            facing_104 = owner_348->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(63*facing_104)+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+53.0);
                        } else {
                            retire();
                            return;
                        }
                        break;
                    }
                case 7:
                    {
                        if (owner_348->action_id_13c != 308) {
                            retire();
                            return;
                        }
                        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 >= 3 && owner_348->frame_index_140 <= 5) {
                            facing_104 = owner_348->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(40*facing_104)+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+47.0);
                        } else if (owner_348->sequence_index_13e == 1 && owner_348->frame_index_140 >= 1 && owner_348->frame_index_140 <= 3) {
                            facing_104 = owner_348->facing_104;
                            x_ec = static_cast<float>(static_cast<double>(40*facing_104)+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+47.0);
                        } else {
                            retire();
                            return;
                        }
                        break;
                    }
                case 8:
                    {
                        if (owner_348->action_id_13c != 408 || owner_348->frame_index_140 < 4 || owner_348->frame_index_140 > 12) {
                            retire();
                            return;
                        }
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                        motion_004 . set_components(params_340[0], params_340[1]);
                        params_340[1] -= 3.0;
                        if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                        field_370 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_370);
                        field_374 = velocity_y_f8+field_374;
                        x_ec = owner_348->x_ec+field_370;
                        y_f0 = owner_348->y_f0+field_374;
                        if (owner_348->word_186 > 0) return;
                        break;
                    }
                case 9:
                    {
                        if (owner_348->action_id_13c != 320 || owner_348->frame_index_140 > 11 || owner_348->frame_index_140 < 1) {
                            retire();
                            return;
                        }
                        position_relative_to_owner(122, 133);
                        if (owner_348->word_186 > 0) return;
                        break;
                    }
                case 10:
                    rotation_12c += 10.0;
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144 >= 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 11:
                    rotation_12c -= 10.0;
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                    break;
                case 12:
                    {
                        if (owner_348->action_id_13c != 309) {
                            retire();
                            return;
                        }
                        if (owner_348->sequence_index_13e >= 2) {
                            byte_184 = 0;
                            params_340[0] = 90.0f;
                            params_340[1] = 15.0f;
                            if (owner_348->frame_timer_142 >= 1) {
                                retire();
                                return;
                            }
                        } else {
                            owner_348->field_180 = collision;
                            if (time_counter_144 >= 3) {
                                if (time_counter_144 == 3) byte_184 = 1;
                                if (time_counter_144%5 == 0) {
                                    float packet[3] = {
                                        0.0f, 0.0f, 13.0f
                                    }
                                    ;
                                    spawn_unparented(848, x_ec, static_cast<float>(y_f0+90.0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                            }
                        }
                        motion_004 . set_components(params_340[0], params_340[1]);
                        field_370 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_370);
                        field_374 = velocity_y_f8+field_374;
                        params_340[1] *= static_cast<double>(0.6f);
                        position_relative_to_owner(static_cast<int>(field_370)+34, static_cast<int>(field_374)+122);
                        break;
                    }
                case 13:
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    if (field_370 < 0.5f) field_370 = 0.5f;
                    rotation_12c = field_370+rotation_12c;
                    scale_x_11c += static_cast<double>(0.03f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
                if (advance_frame()) {
                    retire();
                    return;
                }
                if (frame_index_140 == 0 && frame_timer_142 == 0 && word_364 == 0) retire();
                return;
            }
        }
    case 850:
        {
            switch (sequence_index_13e) {
            case 0:
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 += static_cast<double>(0.1f);
                if (scale_x_11c > 2.0f) scale_x_11c = 2.0f;
                if (scale_y_120 > 2.0f) scale_y_120 = 2.0f;
                if (owner_348->action_id_13c != 600) {
                    retire();
                    return;
                }
                position_relative_to_owner(-55, 230);
                if (owner_348->frame_index_140 == 8) {
                    next_sequence_block();
                    float groundX = static_cast<float>(target_170->x_ec-lookup_orientation_ratio_quantized_abs(-20)*target_170->y_f0*(-facing_104));
                    float dx = static_cast<float>((groundX-static_cast<double>(x_ec))*facing_104);
                    float angle = -atan2_degrees(-y_f0, dx);
                    params_340[0] = angle;
                    if (angle >= 60.0f) params_340[0] = 60.0f;
                    if (params_340[0] <= 10.0f) params_340[0] = 10.0f;
                }
                break;
            case 1:
                {
                    motion_004 . set_components(params_340[0], 40.0f);
                    float packet[3] = {
                        0.0f, 0.0f, 6.0f
                    }
                    ;
                    double centerY = y_f0+40.0;
                    double centerX = x_ec+40.0;
                    spawn_unparented(850, static_cast<float>(centerX-static_cast<double>(RF(80))), static_cast<float>(centerY-static_cast<double>(RF(80))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    double currentY = y_f0;
                    if (stage_surface_height() >= currentY) {
                        owner_348->dispatch_character_wave_handle(51);
                        publish_battle_layout_scalar(10.0f);
                        float burst[3] = {
                            15.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(850, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        burst[0] = 0.0f;
                        burst[1] = 0.0f;
                        burst[2] = 3.0f;
                        spawn_unparented(850, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        for (int count = 0;count < 16;++count) {
                            burst[0] = RF(360);
                            burst[1] = static_cast<float>(static_cast<double>(RF(25))+5.0);
                            burst[2] = 4.0f;
                            spawn_unparented(850, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        }
                        for (int angle = 0;angle < 360;angle += 45) {
                            burst[0] = static_cast<float>(static_cast<unsigned>(angle+selector_random_roll(40)));
                            burst[1] = 22.0f;
                            burst[2] = 5.0f;
                            spawn_unparented(850, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    x_ec = static_cast<float>(velocity_x_f4*static_cast<double>(facing_104)+x_ec);
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            case 2:
                advance_six(0);
                advance_phase(5);
                break;
            case 3:
                scale_x_11c = field_370+scale_x_11c;
                scale_y_120 = scale_x_11c;
                field_370 *= static_cast<double>(0.9f);
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                if (time_counter_144 >= word_364) {
                    if (color_a_113 >= 8) {
                        color_a_113 -= 8;
                        color_g_111 -= 8;
                        color_b_110 -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.95f);
                MOVE();
                break;
            case 5:
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.9f);
                rotation_12c = field_370+rotation_12c;
                field_370 *= static_cast<double>(0.97f);
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                break;
            case 6:
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                scale_x_11c += static_cast<double>(0.02f);
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.3f);
                y_f0 = velocity_y_f8+y_f0;
                break;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case 851:
        {
            {
                int collision = field_180;
                if (collision == 5) {
                    retire();
                    return;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                    retire();
                    return;
                }
                switch (sequence_index_13e) {
                case 1:
                    {
                        if (frame_index_140 == 0 && collision != 0) {
                            advance_six(0);
                            if (static_cast<unsigned char>(byte_184) == 0 || field_180 != 0) {
                                velocity_x_f4 = 0.0f;
                                velocity_y_f8 = 0.0f;
                                select_frame(1);
                                scale_x_11c = 2.0f;
                                scale_y_120 = 2.0f;
                                float packet[3];
                                packet[2] = 3.0f;
                                for (int count = 0;count < 2;++count) {
                                    packet[0] = RF(360);
                                    float speed = static_cast<float>(RF(20)*static_cast<double>(0.1f));
                                    packet[1] = static_cast<float>(speed+4.0);
                                    spawn_unparented(851, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                return;
                            }
                        }
                        if (frame_index_140 == 1) {
                            scale_x_11c *= 0.99f;
                            scale_y_120 = 0.99f*scale_y_120;
                            if (color_a_113 >= 30) {
                                color_a_113 -= 30;
                            } else {
                                color_a_113 = 0;
                                retire();
                                return;
                            }
                        }
                    }
                    break;
                case 2:
                    {
                        scale_x_11c += static_cast<double>(0.01f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 30) {
                            color_a_113 -= 30;
                            color_g_111 -= 30;
                            color_r_112 -= 30;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 3:
                    {
                        scale_x_11c = field_370+scale_x_11c;
                        scale_y_120 = scale_x_11c;
                        velocity_y_f8 -= static_cast<double>(0.3f);
                        field_370 -= static_cast<double>(0.3f);
                        if (field_370 < 0.05f) field_370 = 0.05f;
                        if (time_counter_144 >= 10) {
                            if (color_a_113 >= 15) {
                                color_a_113 -= 15;
                            } else {
                                retire();
                                return;
                            }
                        }
                    }
                    break;
                }
                MOVE();
                STEP();
                return;
            }
        }
    case 852:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                rotation_12c -= 15.0;
                if (word_364 == 0) {
                    scale_x_11c += static_cast<double>(0.1f);
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (owner_348->action_id_13c == 602 && owner_348->sequence_index_13e == 1) {
                        x_ec = owner_348->x_ec;
                        y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                    } else word_364 = 1;
                }
                if (word_364 == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                rotation_12c += 15.0;
                if (word_364 == 0) {
                    scale_x_11c += static_cast<double>(0.1f);
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (owner_348->action_id_13c == 602 && owner_348->sequence_index_13e == 1) {
                        x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(time_counter_144*6.0-params_340[0]))*150.0*static_cast<double>(facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*6.0-params_340[0]))*150.0+(owner_348->y_f0+100.0));
                    } else word_364 = 1;
                }
                if (word_364 == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                rotation_12c -= 20.0;
                if (word_364 == 0) {
                    scale_x_11c += static_cast<double>(0.1f);
                    if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                    scale_y_120 = scale_x_11c;
                    if (owner_348->action_id_13c == 602 && owner_348->sequence_index_13e == 1) {
                        x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(-params_340[0]-time_counter_144*9.0))*params_340[1]*static_cast<double>(facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(-params_340[0]-time_counter_144*9.0))*params_340[1]+(owner_348->y_f0+100.0));
                    } else word_364 = 1;
                }
                if (word_364 == 1) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                rotation_12c -= field_370;
                field_370 *= static_cast<double>(0.98f);
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            }
            STEP();
            return;
        }
    case 853:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    x_ec = static_cast<float>(static_cast<double>(20*owner_348->facing_104)+owner_348->x_ec);
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RF(360), 12.0f, 5.0f
                        }
                        ;
                        spawn_unparented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%3 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(200))+60.0);
                        packet[2] = 6.0f;
                        spawn_parented(853, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*packet[1]*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*packet[1]+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    y_f0 += 0.5;
                    if (owner_348->action_id_13c != 603) {
                        retire();
                        return;
                    }
                    if (owner_348->sequence_index_13e == 1) {
                        owner_348->dispatch_character_wave_handle(54);
                        next_sequence_block();
                        byte_184 = 99;
                        field_180 = 0;
                        float packet[3];
                        for (float index = 0.0f;index < 3.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(40))+index*120.0);
                            packet[1] = 0.0f;
                            packet[2] = 4.0f;
                            spawn_parented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(45))+index*90.0+160.0);
                            packet[1] = 1.0f;
                            packet[2] = 4.0f;
                            spawn_parented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    }
                    break;
                }
            case 1:
                if (word_364 == 0) {
                    scale_x_11c = static_cast<float>((1.0-field_370)*25.0+1.0);
                    scale_y_120 = scale_x_11c;
                    field_370 *= static_cast<double>(0.95f);
                    int lower = static_cast<int>(scale_x_11c*-70.0);
                    publish_bounds_descriptor(lower, static_cast<int>(scale_x_11c*70.0), static_cast<int>(scale_x_11c*70.0), lower, 0, 0, 0);
                    advance_six(0);
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(40))+20.0);
                        packet[2] = 2.0f;
                        spawn_unparented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                        packet[2] = 7.0f;
                        spawn_unparented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(853, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (field_180 != 0 && ++word_366 >= 3) {
                        word_366 = 0;
                        field_180 = 0;
                    }
                    if (color_a_113 >= 196) {
                        color_a_113 -= 8;
                        color_g_111 -= 8;
                        color_b_110 -= 8;
                    } else {
                        color_a_113 = 196;
                        color_g_111 = 196;
                        color_b_110 = 196;
                    }
                    if (owner_348->action_id_13c == 603 && owner_348->sequence_index_13e == 1) x_ec = static_cast<float>(static_cast<double>(20*owner_348->facing_104)+owner_348->x_ec);
                    else word_364 = 1;
                }
                if (word_364 == 1) {
                    byte_184 = 0;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                motion_004 . set_components(params_340[0], params_340[1]);
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 *= static_cast<double>(0.99f);
                if (time_counter_144 >= 15) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 3:
                scale_x_11c += 1.0;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                rotation_12c = field_378+rotation_12c;
                if (word_364 == 0) {
                    scale_y_120 = static_cast<float>((1.0-field_374)*field_370);
                    field_374 *= static_cast<double>(0.9f);
                    if (!related_34c) word_364 = 1;
                    else {
                        x_ec = related_34c->x_ec;
                        y_f0 = related_34c->y_f0;
                        if (related_34c->word_364 == 1) word_364 = 1;
                    }
                }
                if (word_364 == 1) {
                    field_378 *= static_cast<double>(0.98f);
                    scale_y_120 *= static_cast<double>(0.85f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                motion_004 . set_components(params_340[0], params_340[1]);
                if (time_counter_144 >= 15) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 6:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*static_cast<double>(facing_104)+related_34c->x_ec);
                    y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]+related_34c->y_f0);
                    params_340[1] *= static_cast<double>(0.95f);
                    if (word_364 == 0) {
                        if (color_a_113 <= 235) {
                            color_a_113 += 20;
                            color_g_111 += 20;
                            color_b_110 += 20;
                        } else {
                            color_a_113 = 255;
                            color_g_111 = 255;
                            color_b_110 = 255;
                        }
                        if (time_counter_144 >= 30) word_364 = 1;
                    }
                    if (word_364 == 1) {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                            color_g_111 -= 5;
                            color_b_110 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 7:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.9f);
                if (time_counter_144 >= 15) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case 854:
        {
            switch (sequence_index_13e) {
            case 0:
                rotation_12c -= 1.0;
                if (word_364 == 0) {
                    if (owner_348->action_id_13c != 604 || owner_348->sequence_index_13e >= 3) {
                        word_364 = 2;
                        return;
                    }
                    scale_x_11c = static_cast<float>((1.0-field_370)*2.0);
                    scale_y_120 = scale_x_11c;
                    field_370 *= static_cast<double>(0.97f);
                    if (field_370 <= 0.01f) field_370 = 0.0f;
                    position_relative_to_owner(0, 0);
                    short phase = owner_348->sequence_index_13e;
                    if (phase == 1 || phase == 2) {
                        if (time_counter_144%10 == 0) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<double>(RF(250))+50.0);
                            packet[2] = 4.0f;
                            if (word_366%2 == 0) {
                                if (packet[0] <= 180.0f) spawn_parented(854, x_ec, y_f0, 1, 1, packet, 3);
                                else spawn_parented(854, x_ec, y_f0, 1, -1, packet, 3);
                            } else {
                                if (packet[0] <= 180.0f) spawn_parented(854, x_ec, y_f0, -1, 1, packet, 3);
                                else spawn_parented(854, x_ec, y_f0, -1, -1, packet, 3);
                            }
                            owner_348->dispatch_character_wave_handle(56);
                            ++word_366;
                        }
                        if (time_counter_144%20 == 0) {
                            float packet[3] = {
                                RF(360), 0.0f, 3.0f
                            }
                            ;
                            if (word_368%2 == 0) spawn_parented(854, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            else spawn_parented(854, x_ec, y_f0, static_cast<unsigned char>(-static_cast<unsigned char>(facing_104)), 1, packet, 3);
                            ++word_368;
                        }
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
            case 1:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    rotation_12c = related_34c->rotation_12c;
                    if (related_34c->word_364 == 0) {
                        scale_x_11c = related_34c->scale_x_11c;
                        scale_y_120 = scale_x_11c;
                        position_relative_to_owner(0, 0);
                        color_a_113 = static_cast<unsigned char>(static_cast<int>(127.0-lookup_orientation_cosine_quantized_abs(static_cast<float>(4*time_counter_144))*127.0));
                    }
                    if (related_34c->word_364 == 2) {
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
            case 2:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    rotation_12c = -related_34c->rotation_12c;
                    if (related_34c->word_364 == 0) {
                        scale_x_11c = related_34c->scale_x_11c;
                        scale_y_120 = scale_x_11c;
                        position_relative_to_owner(0, 0);
                    }
                    if (related_34c->word_364 == 2) {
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
            case 3:
                if (related_34c) {
                    scale_x_11c = related_34c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    rotation_12c = field_370+rotation_12c;
                    if (word_364 == 0) {
                        if (color_a_113 <= 235) {
                            color_a_113 += 20;
                            color_g_111 += 20;
                            color_r_112 += 20;
                        } else {
                            color_a_113 = 255;
                            color_g_111 = 255;
                            color_r_112 = 255;
                            time_counter_144 = 0;
                            word_364 = 1;
                            return;
                        }
                    }
                    if (word_364 == 1 && time_counter_144 >= 40) word_364 = 2;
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
                } else {
                    rotation_12c = field_370+rotation_12c;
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
                if (related_34c) {
                    scale_y_120 += 2.0;
                    if (scale_y_120 >= 40.0f) scale_y_120 = 40.0f;
                    scale_x_11c += static_cast<double>(0.05f);
                    if (scale_x_11c >= 0.75f) scale_x_11c = 0.75f;
                    publish_bounds_descriptor(static_cast<int>(scale_x_11c*-30.0), static_cast<int>(scale_y_120*-32.0), static_cast<int>(scale_x_11c*30.0), 0, 0, 0, 0);
                    params_340[0] += 3.0;
                    x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*static_cast<double>(facing_104)+related_34c->x_ec);
                    double orbitY = lookup_orientation_sine_quantized_abs(-params_340[0]);
                    y_f0 = static_cast<float>(orbitY*params_340[1]*static_cast<double>(0.2f)+related_34c->y_f0);
                    byte_33c = (static_cast<int>(params_340[0])%360 <= 180) ? 1 : -1;
                    advance_six(0);
                    advance_phase(0);
                    if (field_180 != 0 && ++word_364 >= 6) {
                        word_364 = 0;
                        byte_184 = 1;
                        field_180 = 0;
                    }
                    if (time_counter_144 >= 60) {
                        byte_184 = 0;
                        scale_x_11c *= static_cast<double>(0.9f);
                        if (color_a_113 >= 6) {
                            color_a_113 -= 6;
                            color_g_111 -= 6;
                            color_r_112 -= 6;
                        } else {
                            retire();
                            return;
                        }
                    }
                } else {
                    byte_184 = 0;
                    scale_x_11c *= static_cast<double>(0.8f);
                    if (scale_x_11c < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (related_34c) {
                    x_ec = related_34c->x_ec;
                    y_f0 = related_34c->y_f0;
                    scale_x_11c = related_34c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    byte_33c = related_34c->byte_33c;
                } else {
                    byte_184 = 0;
                    scale_x_11c *= static_cast<double>(0.8f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                if (related_34c) {
                    if (time_counter_144%2 == 0 && y_f0 <= 960.0f) {
                        float packet[3];
                        packet[0] = RF(360);
                        float speed = static_cast<float>(RF(60)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+2.0);
                        packet[2] = 7.0f;
                        spawn_unparented(854, x_ec, y_f0, static_cast<unsigned char>(facing_104), byte_33c, packet, 3);
                    }
                    x_ec = related_34c->x_ec;
                    y_f0 = static_cast<float>(related_34c->scale_y_120*32.0+related_34c->y_f0);
                    scale_x_11c = related_34c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    byte_33c = related_34c->byte_33c;
                } else {
                    byte_184 = 0;
                    scale_x_11c *= static_cast<double>(0.8f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c < 0.01f) {
                        retire();
                        return;
                    }
                }
                break;
            case 7:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.9f);
                MOVE();
                if (time_counter_144 >= 20) {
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
            case 8:
                {
                    position_relative_to_owner(0, 0);
                    scale_x_11c = params_340[1]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_340[1] *= static_cast<double>(0.96f);
                    if (params_340[1] <= 0.05f) params_340[1] = 0.05f;
                    rotation_12c += 2.0;
                    if (time_counter_144%8 == 0) {
                        float packet[4] = {
                            rotation_12c, static_cast<float>(color_a_113), 9.0f, scale_x_11c
                        }
                        ;
                        spawn_unparented(854, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    if (time_counter_144 >= 20) {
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
            case 9:
                rotation_12c -= 2.0;
                if (color_a_113 >= 7) {
                    color_a_113 -= 7;
                    color_g_111 -= 7;
                    color_r_112 -= 7;
                } else {
                    retire();
                    return;
                }
                y_f0 += 12.0;
                break;
            }
            STEP();
            return;
        }
    case 855:
        {
            if (advance_frame()) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
                {
                    params_340[0] += 2.0;
                    if (word_364 == 0) {
                        if (owner_348->word_7a4 <= 0) {
                            word_364 = 3;
                            return;
                        }
                        if (color_a_113 < 245) color_a_113 += 10;
                        else {
                            color_a_113 = 255;
                            word_364 = 1;
                        }
                        if (lookup_orientation_sine_quantized_abs(-params_340[0]) >= 0.0) byte_33c = -1;
                        else byte_33c = 1;
                        params_340[1] = static_cast<float>(150.0-field_378*150.0);
                        field_378 *= static_cast<double>(0.98f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-params_340[0]);
                        x_ec = static_cast<float>(orbitX*params_340[1]*static_cast<double>(facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]*static_cast<double>(0.2f)+(owner_348->y_f0+100.0));
                    }
                    if (word_364 == 1) {
                        if (owner_348->word_7a4 <= 0) {
                            word_364 = 3;
                            return;
                        }
                        if (lookup_orientation_sine_quantized_abs(-params_340[0]) >= 0.0) byte_33c = -1;
                        else byte_33c = 1;
                        params_340[1] = static_cast<float>(150.0-field_378*150.0);
                        field_378 *= static_cast<double>(0.95f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-params_340[0]);
                        x_ec = static_cast<float>(orbitX*params_340[1]*static_cast<double>(facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]*static_cast<double>(0.2f)+(owner_348->y_f0+100.0));
                        if ((sequence_index_13e == 0 && owner_348->action_id_13c >= 500 && owner_348->action_id_13c <= 519)
                            || (sequence_index_13e == 1 && owner_348->action_id_13c >= 520 && owner_348->action_id_13c <= 539)
                            || (sequence_index_13e == 2 && owner_348->action_id_13c >= 540 && owner_348->action_id_13c <= 559)
                            || (sequence_index_13e == 3 && owner_348->action_id_13c >= 560 && owner_348->action_id_13c <= 579)
                            || (sequence_index_13e == 4 && owner_348->action_id_13c >= 580 && owner_348->action_id_13c <= 599)) {
                            float packet[3];
                            for (int count = 0;count < 8;++count) {
                                packet[0] = RF(360);
                                packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                                packet[2] = static_cast<float>(sequence_index_13e+5.0);
                                spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            packet[0] = 0.0f;
                            packet[1] = 0.25f;
                            packet[2] = static_cast<float>(sequence_index_13e+10.0);
                            for (float index = 0.0f;index < 8.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*45.0);
                                packet[1] = 35.0f;
                                packet[2] = static_cast<float>(sequence_index_13e+15.0);
                                spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            owner_348->dispatch_character_wave_handle(60);
                            color_a_113 = 0;
                            word_366 = 0;
                            word_364 = 2;
                        }
                    }
                    if (word_364 == 2) {
                        if (owner_348->word_7a4 <= 0) {
                            word_364 = 3;
                            return;
                        }
                        if (++word_366 >= 210) {
                            word_366 = 0;
                            float packet[3];
                            for (int count = 0;count < 8;++count) {
                                packet[0] = RF(360);
                                packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                                packet[2] = static_cast<float>(sequence_index_13e+5.0);
                                spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            packet[0] = 0.0f;
                            packet[1] = 0.25f;
                            packet[2] = static_cast<float>(sequence_index_13e+10.0);
                            spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            color_a_113 = 255;
                            word_364 = 1;
                        }
                        if (lookup_orientation_sine_quantized_abs(-params_340[0]) >= 0.0) byte_33c = -1;
                        else byte_33c = 1;
                        params_340[1] = static_cast<float>(100.0-field_378*100.0);
                        field_378 *= static_cast<double>(0.95f);
                        double orbitX = lookup_orientation_cosine_quantized_abs(-params_340[0]);
                        x_ec = static_cast<float>(orbitX*params_340[1]*static_cast<double>(facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0])*params_340[1]*static_cast<double>(0.2f)+(owner_348->y_f0+100.0));
                    }
                    if (word_364 == 3) {
                        float packet[3];
                        for (int count = 0;count < 8;++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                            packet[2] = static_cast<float>(sequence_index_13e+5.0);
                            spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        packet[0] = 0.0f;
                        packet[1] = 0.5f;
                        packet[2] = static_cast<float>(sequence_index_13e+10.0);
                        spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        retire();
                        return;
                    }
                    break;
                }
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.95f);
                if (time_counter_144 >= 5) {
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 7) {
                        color_a_113 -= 7;
                    } else {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 10:
            case 11:
            case 12:
            case 13:
            case 14:
                {
                    scale_x_11c = params_340[1]+scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    params_340[1] *= static_cast<double>(0.95f);
                    if (params_340[1] < 0.05f) params_340[1] = 0.05f;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 15:
            case 16:
            case 17:
            case 18:
            case 19:
                if (owner_348->word_174 <= 0) word_364 = 2;
                if (word_364 == 0) {
                    params_340[1] *= static_cast<double>(0.8f);
                    turn_heading(0.0f, 0.25f, 100.0f);
                    if (params_340[1] <= 0.1f) {
                        params_340[1] = 0.0f;
                        word_364 = 1;
                        turn_heading(0.0f, 360.0f, 100.0f);
                        if (sequence_index_13e == 15) replace_secondary(994, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 16) replace_secondary(991, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 17) replace_secondary(993, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 18) replace_secondary(992, 10.0f, 15, 1, 2);
                        if (sequence_index_13e == 19) replace_secondary(995, 10.0f, 15, 1, 2);
                    }
                }
                if (word_364 == 1) {
                    params_340[1] += 0.75;
                    if (params_340[1] >= 30.0f) params_340[1] = 30.0f;
                    turn_heading(0.0f, 0.5f, 100.0f);
                    if (byte_184 <= 0) word_364 = 2;
                    if (x_ec > 1480.0f || x_ec < -200.0 || y_f0 > 1000.0 || y_f0 < -300.0) {
                        retire();
                        return;
                    }
                }
                if (word_364 == 2) {
                    float packet[3];
                    for (int count = 0;count < 4;++count) {
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(15))+10.0);
                        packet[2] = static_cast<float>(sequence_index_13e+-10.0);
                        spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    packet[0] = 0.0f;
                    packet[1] = 0.25f;
                    packet[2] = static_cast<float>(sequence_index_13e-5.0);
                    spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    retire();
                    return;
                } else {
                    motion_004 . set_components(params_340[0], params_340[1]);
                    MOVE();
                }
                break;
            }
            return;
        }
    case 856:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    owner_348->word_4a8 = 3;
                    owner_348->word_4ac = 3;
                    x_ec = owner_348->x_ec;
                    y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                    if (owner_348->word_174 <= 0 || target_170->word_174 <= 0 || time_counter_144 >= 600) {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(856, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        select_sequence(2);
                        return;
                    }
                    short action = owner_348->action_id_13c;
                    if (action < 600 || target_170->action_id_13c > 689 || (action == 606 && owner_348->sequence_index_13e >= 1)) {
                        if (frame_index_140 == 0) {
                            scale_x_11c += static_cast<double>(0.1f);
                            if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                            scale_y_120 = scale_x_11c;
                        }
                        if (frame_index_140 == 1) {
                            scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*12.0))*field_370+1.0);
                            scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*12.0+90.0))*field_370+1.0);
                            scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0))*static_cast<double>(0.1f)+scale_x_11c);
                            scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0+90.0))*static_cast<double>(0.1f)+scale_y_120);
                            if (field_370 > 0.0f) {
                                field_370 -= static_cast<double>(0.025f);
                                if (field_370 < 0.0f) field_370 = 0.0f;
                            }
                            if (word_366 != word_174) {
                                word_366 = word_174;
                                field_370 = 0.3f;
                            }
                            if (static_cast<double>(word_174) < -3000.0) {
                                owner_348->dispatch_character_wave_handle(13);
                                next_sequence_block();
                                float packet[3];
                                for (float index = 0.0f;index < 12.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(856, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                return;
                            }
                        }
                    } else {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(856, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        select_sequence(2);
                        return;
                    }
                    break;
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    owner_348->word_7a6 = 360;
                    retire();
                    return;
                }
                break;
            case 2:
            case 4:
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                if (word_364 == 0) {
                    advance_six(0);
                    advance_phase(3);
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.5;
                        if (scale_x_11c > 1.0f) {
                            scale_x_11c = 1.0f;
                            byte_184 = 1;
                        }
                        scale_y_120 = scale_x_11c;
                    }
                    if (owner_348->word_174 <= 0 || field_180 != 0) {
                        word_364 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    }
                    if (x_ec < 0.0f || x_ec > 1280.0 || y_f0 < 0.0f || y_f0 > 900.0) {
                        word_364 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case 3:
                            for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RF(360));
                                packet[1] = static_cast<float>(static_cast<double>(RF(10))+5.0);
                                packet[2] = 5.0f;
                                spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            break;
                        case 2:
                            for (float index = 0.0f;index < 2.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RF(360));
                                packet[1] = static_cast<float>(static_cast<double>(RF(5))+4.0);
                                packet[2] = 5.0f;
                                spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            break;
                        }
                    }
                }
                if (word_364 == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (word_364 == 0 && (owner_348->word_174 <= 0 || field_180 != 0 || time_counter_144 >= 120)) {
                    word_364 = 1;
                    float packet[3];
                    for (float index = 0.0f;index < 3.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(60))+index*90.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                        packet[2] = 4.0f;
                        spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                }
                if (word_364 == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                {
                    params_340[1] *= static_cast<double>(0.9f);
                    if (params_340[1] < 2.0f) params_340[1] = 2.0f;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0) {
                    retire();
                    return;
                }
                break;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case 857:
        {
            switch (sequence_index_13e) {
            case 0:
            case 1:
                {
                    x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(-params_340[0])*params_340[1]*static_cast<double>(facing_104)+field_370);
                    y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(-params_340[0])*(params_340[1]*static_cast<double>(0.15f))+field_374);
                    double scale = 2.0-lookup_orientation_cosine_quantized_abs(static_cast<float>(6*time_counter_144));
                    scale_x_11c = static_cast<float>(scale);
                    scale_y_120 = scale_x_11c;
                    params_340[0] -= 3.0;
                    params_340[1] = static_cast<float>(field_378+static_cast<double>(1.7f)+params_340[1]);
                    field_374 += 2.0;
                    field_378 *= static_cast<double>(0.95f);
                    int phaseAge = time_counter_144%60;
                    if (phaseAge == 30 || phaseAge == 33 || phaseAge == 36 || phaseAge == 39 || phaseAge == 42 || phaseAge == 45) {
                        float packet[3] = {
                            0.0f, static_cast<float>(7.0-(static_cast<double>(time_counter_144%60)-30.0)*static_cast<double>(0.2f)), static_cast<float>((sequence_index_13e == 1)+4.0)
                        }
                        ;
                        spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        owner_348->dispatch_character_wave_handle(0);
                    }
                    phaseAge = time_counter_144%60;
                    if (phaseAge == 30 || phaseAge == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f+static_cast<float>(sequence_index_13e == 1)
                        }
                        ;
                        spawn_parented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (target_170->word_174 > 0 && owner_348->word_174 > 0 && time_counter_144 < 360) break;
                    float packet[3] = {
                        0.0f, 0.0f, static_cast<float>((sequence_index_13e == 1)+8.0)
                    }
                    ;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    for (int count = 0;count < 12;++count) {
                        packet[0] = RF(360);
                        float speed = static_cast<float>(RF(50)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+5.0);
                        packet[2] = static_cast<float>((sequence_index_13e == 1)+10.0);
                        spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 2:
            case 3:
                if (related_34c) {
                    x_ec = related_34c->x_ec;
                    y_f0 = related_34c->y_f0;
                }
                scale_x_11c = static_cast<float>(2.0-field_370);
                scale_y_120 = scale_x_11c;
                field_370 *= static_cast<double>(0.98f);
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
            case 5:
                {
                    y_f0 -= params_340[1];
                    advance_six(3);
                    if (!(y_f0 <= 0.0f) && byte_184 > 0 && time_counter_144 < 600) break;
                    float packet[3] = {
                        0.0f, 0.0f, static_cast<float>((sequence_index_13e == 5)+6.0)
                    }
                    ;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    for (int count = 0;count < 4;++count) {
                        packet[0] = RF(360);
                        float speed = static_cast<float>(RF(40)*static_cast<double>(0.1f));
                        packet[1] = static_cast<float>(speed+3.0);
                        packet[2] = static_cast<float>((sequence_index_13e == 5)+10.0);
                        spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 6:
            case 7:
                scale_x_11c *= static_cast<double>(0.7f);
                scale_y_120 = scale_x_11c;
                if (scale_x_11c <= 0.5f) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 8:
            case 9:
                scale_x_11c = static_cast<float>(2.5-field_370*1.5);
                scale_y_120 = scale_x_11c;
                field_370 *= static_cast<double>(0.94f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 10:
            case 11:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.9f);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case 860:
        {
            if (sequence_index_13e == 0) {
                if (word_364 == 0) {
                    scale_x_11c = static_cast<float>(1.0-field_370*0.75);
                    field_370 *= static_cast<double>(0.92f);
                    if (color_a_113 <= 250) color_a_113 += 5;
                    else {
                        color_a_113 = 255;
                        scale_x_11c = 1.0f;
                        word_364 = 1;
                    }
                }
                if (word_364 == 1) {
                    field_374 += 1.0;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_370)*static_cast<double>(0.1f)+1.0);
                    ++word_366;
                    if (target_170->word_174 <= 0) {
                        word_364 = 2;
                        return;
                    }
                    PatchouliUpdateFighterView *owner = owner_348;
                    if (owner->word_174 <= 0 || word_366 >= 480 || (owner->action_id_13c >= 600 && owner->action_id_13c <= 699 && (owner->action_id_13c != 610 || owner->sequence_index_13e == 0))) {
                        word_364 = 2;
                        return;
                    }
                    if (absolute_scalar_float(owner->x_ec-x_ec) <= 100.0f) owner->word_482 += 10;
                }
                if (word_364 == 2) {
                    scale_x_11c *= static_cast<double>(0.97f);
                    if (color_a_113 >= 5) {
                        color_a_113 -= 5;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            STEP();
            return;
        }
    case 861:
        {
            if (sequence_index_13e == 0) {
                scale_x_11c += 1.0;
                scale_y_120 += 1.0;
                if (frame_timer_142 > 0) {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 += 1.0;
                rotation_12c = static_cast<float>(params_340[1]*0.5+rotation_12c);
                if (color_g_111 > 2) {
                    color_b_110 -= 2;
                    color_g_111 -= 2;
                }
                if (frame_timer_142 > 10) {
                    if (color_a_113 > 2) {
                        color_a_113 -= 2;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 890:
        {
            if (owner_348->action_id_13c != 600) {
                retire();
                return;
            }
            position_relative_to_owner(66, 67);
            if (owner_348->frame_index_140 >= 13) {
                retire();
                return;
            }
            STEP();
            return;
        }
    case 900:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                if (x_ec > 1580.0f || x_ec < -300.0 || y_f0 > 1000.0) {
                    retire();
                    return;
                }
                if (word_364 == 0) {
                    int lower = static_cast<int>(scale_x_11c*-20.0);
                    publish_bounds_descriptor(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                    if (owner_348->word_174 <= 0) {
                        word_364 = 2;
                        return;
                    }
                    field_374 += static_cast<double>(0.2f);
                    if (field_374 > 2.0f) field_374 = 2.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 += field_374;
                    params_340[1] *= static_cast<double>(0.98f);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.95f);
                    advance_six(0);
                    advance_phase(3);
                    if (time_counter_144 >= word_36a || byte_184 <= 0) {
                        word_364 = 2;
                        return;
                    }
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    double currentY = y_f0;
                    if (stage_surface_height() >= currentY) {
                        for (int count = 0;count < 3;++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(30)*static_cast<double>(0.1f)+params_340[1]);
                            packet[2] = 1.0f;
                            spawn_unparented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (word_364 == 2) {
                    velocity_x_f4 *= static_cast<double>(0.9f);
                    velocity_y_f8 = static_cast<float>(static_cast<double>(0.9f)*velocity_y_f8);
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.95f);
                    byte_184 = 0;
                    if (color_g_111 >= 10) {
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                MOVE();
                break;
            case 1:
                {
                    field_374 += static_cast<double>(0.2f);
                    if (field_374 > 2.0f) field_374 = 2.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 += field_374;
                    params_340[1] *= static_cast<double>(0.92f);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.95f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 2:
                if (x_ec > 1580.0f || x_ec < -300.0 || y_f0 > 1000.0) {
                    retire();
                    return;
                }
                if (word_364 == 0) {
                    int lower = static_cast<int>(scale_x_11c*-20.0);
                    publish_bounds_descriptor(lower, static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*20.0), lower, 0, 0, 0);
                    if (owner_348->word_174 <= 0) {
                        word_364 = 2;
                        return;
                    }
                    field_374 += static_cast<double>(0.2f);
                    if (field_374 > 2.0f) field_374 = 2.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 += field_374;
                    params_340[1] *= static_cast<double>(0.98f);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.95f);
                    advance_six(0);
                    advance_phase(3);
                    if (time_counter_144 >= 75 || byte_184 <= 0) {
                        word_364 = 2;
                        return;
                    }
                    scale_x_11c += static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    double currentY = y_f0;
                    if (stage_surface_height() >= currentY) {
                        for (int count = 0;count < 3;++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(30)*static_cast<double>(0.1f)+params_340[1]);
                            packet[2] = 3.0f;
                            spawn_unparented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                }
                if (word_364 == 2) {
                    velocity_x_f4 *= static_cast<double>(0.9f);
                    velocity_y_f8 = static_cast<float>(static_cast<double>(0.9f)*velocity_y_f8);
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.95f);
                    byte_184 = 0;
                    if (color_g_111 >= 10) {
                        color_g_111 -= 10;
                        color_r_112 -= 10;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                }
                MOVE();
                break;
            case 3:
                {
                    field_374 += static_cast<double>(0.2f);
                    if (field_374 > 2.0f) field_374 = 2.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 += field_374;
                    params_340[1] *= static_cast<double>(0.92f);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.95f);
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 4:
            case 5:
                velocity_x_f4 *= static_cast<double>(0.95f);
                velocity_y_f8 *= static_cast<double>(0.95f);
                rotation_12c = field_370+rotation_12c;
                field_370 = static_cast<float>(static_cast<double>(0.95f)*field_370);
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                MOVE();
                break;
            }
            STEP();
            return;
        }
    case 910:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    owner_348->word_4a8 = 3;
                    owner_348->word_4ac = 3;
                    x_ec = owner_348->x_ec;
                    y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                    if (owner_348->word_174 <= 0) {
                        float packet[3];
                        for (float index = 0.0f;index < 12.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 2.0f;
                            spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    }
                    if (frame_index_140 == 0) {
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c > 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                    }
                    if (frame_index_140 == 1) {
                        scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*12.0))*field_370+1.0);
                        scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*12.0+90.0))*field_370+1.0);
                        scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0))*static_cast<double>(0.1f)+scale_x_11c);
                        scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(time_counter_144*3.0+90.0))*static_cast<double>(0.1f)+scale_y_120);
                        if (field_370 > 0.0f) {
                            field_370 -= static_cast<double>(0.025f);
                            if (field_370 < 0.0f) field_370 = 0.0f;
                        }
                        if (word_366 != word_174) {
                            word_366 = word_174;
                            field_370 = 0.3f;
                        }
                        int count;
                        float threshold;
                        switch (g_battle_difficulty) {
                        case 3:
                            count = 6;
                            threshold = -4000.0f;
                            break;
                        case 2:
                            count = 4;
                            threshold = -2750.0f;
                            break;
                        case 1:
                            count = 2;
                            threshold = -1200.0f;
                            break;
                        case 0:
                            count = 1;
                            threshold = -600.0f;
                            break;
                        }
                        if (word_174 < -500*word_368) {
                            ++word_368;
                            for (int i = 0;i < count;++i) {
                                float packet[3];
                                packet[0] = RF(360);
                                packet[1] = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                                packet[2] = 3.0f;
                                spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                        }
                        if (word_174 < threshold) {
                            owner_348->dispatch_character_wave_handle(13);
                            next_sequence_block();
                            float packet[3];
                            for (float index = 0.0f;index < 12.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RF(20))+index*30.0);
                                packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                                packet[2] = 2.0f;
                                spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                        } else {
                            if (frame_index_140 != 1) break;
                            ++time_counter_144;
                        }
                        return;
                    }
                    break;
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    owner_348->word_7a6 = 360;
                    retire();
                    return;
                }
                break;
            case 2:
            case 4:
                if (time_counter_144 >= 20) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                velocity_y_f8 -= 0.25;
                velocity_x_f4 *= static_cast<double>(0.98f);
                break;
            case 3:
                if (word_364 == 0) {
                    advance_six(0);
                    advance_phase(3);
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.5;
                        if (scale_x_11c > 1.0f) {
                            scale_x_11c = 1.0f;
                            byte_184 = 1;
                        }
                        scale_y_120 = scale_x_11c;
                    }
                    if (owner_348->word_174 <= 0 || field_180 != 0) {
                        word_364 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    }
                    if (x_ec < 0.0f || x_ec > 1280.0 || y_f0 < 0.0f || y_f0 > 900.0) {
                        word_364 = 1;
                        float packet[3];
                        for (float index = 0.0f;index < 4.0f;index += 1.0) {
                            packet[0] = static_cast<float>(static_cast<double>(RF(60))+index*90.0);
                            packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                            packet[2] = 4.0f;
                            spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case 3:
                            for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RF(360));
                                packet[1] = static_cast<float>(static_cast<double>(RF(10))+5.0);
                                packet[2] = 5.0f;
                                spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            break;
                        case 2:
                            for (float index = 0.0f;index < 2.0f;index += 1.0) {
                                packet[0] = static_cast<float>(RF(360));
                                packet[1] = static_cast<float>(static_cast<double>(RF(5))+4.0);
                                packet[2] = 5.0f;
                                spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            break;
                        }
                    }
                }
                if (word_364 == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                if (word_364 == 0 && (owner_348->word_174 <= 0 || field_180 != 0 || time_counter_144 >= 120)) {
                    word_364 = 1;
                    float packet[3];
                    for (float index = 0.0f;index < 3.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(60))+index*90.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+3.0);
                        packet[2] = 4.0f;
                        spawn_unparented(910, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*60.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*60.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                }
                if (word_364 == 1) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.2f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                {
                    params_340[1] *= static_cast<double>(0.9f);
                    if (params_340[1] < 2.0f) params_340[1] = 2.0f;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1000.0 || y_f0 < -200.0) {
                    retire();
                    return;
                }
                break;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case 920:
        {
            switch (sequence_index_13e) {
            case 0:
                if (word_364 == 0) {
                    angle_128 *= static_cast<double>(0.8f);
                    if (angle_128 <= 1.0f) {
                        angle_128 = 0.0f;
                        word_364 = 1;
                        float packet[3];
                        if (params_340[3] == 0.0f) {
                            packet[0] = 0.0f;
                            packet[1] = 0.0f;
                            packet[2] = 1.0f;
                            spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                        } else {
                            packet[0] = 0.0f;
                            packet[1] = 0.0f;
                            packet[2] = 2.0f;
                            spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                        }
                    }
                    if (owner_348->word_174 <= 0) {
                        word_364 = 1;
                        return;
                    }
                }
                if (word_364 == 1) {
                    byte_33c = 1;
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 20) {
                        color_a_113 -= 20;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 1:
                if (word_364 == 0) {
                    if (time_counter_144 >= 90 || owner_348->word_174 <= 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[2] = 9.0f;
                        for (int count = 0;count < 6;++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(10)*static_cast<double>(0.1f)+10.0);
                            spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        owner_348->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                    if (word_174 < 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        float count, speed;
                        switch (g_battle_difficulty) {
                        case 3:
                            count = 4.0f;
                            speed = 15.0f;
                            break;
                        case 2:
                            count = 4.0f;
                            speed = 12.0f;
                            break;
                        case 1:
                            count = 4.0f;
                            speed = 9.0f;
                            break;
                        case 0:
                            count = 4.0f;
                            speed = 6.0f;
                            break;
                        }
                        packet[2] = 7.0f;
                        double limit = count;
                        for (int index = 0;index < limit;++index) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f)+speed);
                            spawn_unparented(920, static_cast<float>(static_cast<double>(RF(200))+x_ec-100.0), static_cast<float>(static_cast<double>(RF(200))+y_f0-100.0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        owner_348->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                }
                break;
            case 2:
                if (word_364 == 0) {
                    if (time_counter_144 >= 90) {
                        float packet[3] = {
                            0.0f, 0.0f, 5.0f
                        }
                        ;
                        spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        float count, speed;
                        switch (g_battle_difficulty) {
                        case 3:
                            count = 4.0f;
                            speed = 15.0f;
                            break;
                        case 2:
                            count = 4.0f;
                            speed = 12.0f;
                            break;
                        case 1:
                            count = 4.0f;
                            speed = 9.0f;
                            break;
                        case 0:
                            count = 4.0f;
                            speed = 6.0f;
                            break;
                        }
                        packet[2] = 8.0f;
                        double limit = count;
                        for (int index = 0;index < limit;++index) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f)+speed);
                            spawn_unparented(920, static_cast<float>(static_cast<double>(RF(200))+x_ec-100.0), static_cast<float>(static_cast<double>(RF(200))+y_f0-100.0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        owner_348->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                    if (word_174 < 0 || owner_348->word_174 <= 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 5.0f
                        }
                        ;
                        spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[2] = 10.0f;
                        for (int count = 0;count < 6;++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<double>(RF(10))+10.0);
                            spawn_unparented(920, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        owner_348->dispatch_character_wave_handle(62);
                        {
                            retire();
                            return;
                        }
                    }
                }
                break;
            case 3:
            case 5:
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
            case 6:
                scale_x_11c += static_cast<double>(0.3f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
            case 8:
                if (word_364 <= 2) {
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (owner_348->word_174 <= 0) {
                        byte_184 = 0;
                        scale_x_11c *= 3.0;
                        scale_y_120 = static_cast<float>(3.0*scale_y_120);
                        word_364 = 3;
                        return;
                    }
                }
                if (word_364 == 0) {
                    params_340[1] *= static_cast<double>(0.9f);
                    if (params_340[1] <= 0.1f) {
                        params_340[1] = 0.0f;
                        word_364 = 1;
                        return;
                    }
                }
                if (word_364 == 1 && ++word_366 >= 10) {
                    word_364 = 2;
                    byte_184 = 1;
                    turn_heading(0.0f, 360.0f, 100.0f);
                    params_340[0] = static_cast<float>(static_cast<double>(RF(30))-15.0+params_340[0]);
                    rotation_12c = params_340[0];
                    field_378 = 0.3f;
                    return;
                }
                if (word_364 == 2) {
                    params_340[1] += 0.75;
                    scale_x_11c = field_378 + scale_x_11c;
                    field_378 = static_cast<float>(static_cast<double>(0.9f)*field_378);
                    scale_y_120 *= static_cast<double>(0.95f);
                    if (scale_y_120 < 0.25f) scale_y_120 = 0.25f;
                    advance_six(1);
                    if (field_180 != 0) {
                        byte_184 = 0;
                        scale_x_11c *= 3.0;
                        scale_y_120 = static_cast<float>(3.0*scale_y_120);
                        word_364 = 3;
                        return;
                    }
                }
                if (word_364 == 3) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c = static_cast<float>(static_cast<double>(0.9f)*scale_x_11c);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 960.0 || y_f0 < -200.0f) {
                    retire();
                    return;
                }
                break;
            case 9:
            case 10:
                {
                    params_340[1] *= static_cast<double>(0.95f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= static_cast<double>(0.9f);
                    scale_x_11c *= static_cast<double>(0.99f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            }
            MOVE();
            STEP();
            return;
        }
    case 980:
        {
            update_ping_pong_motion();
            STEP();
            return;
        }
    case 998:
        {
            rotation_12c += 1.0;
            if (sequence_index_13e == 0) {
                if (owner_348->action_id_13c > 153) {
                    if (owner_348->action_id_13c < 158) {
                        x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+60.0);
                    }
                }
                if (owner_348->action_id_13c > 149) {
                    if (owner_348->action_id_13c < 154) {
                        x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+94.0);
                    }
                }
                if (owner_348->action_id_13c == 158) {
                    x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                }
                if (owner_348->action_id_13c < 150 || owner_348->action_id_13c > 158) {
                    next_sequence_block();
                    owner_348->byte_751 = 0;
                }
            }
            if (sequence_index_13e == 1) {
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            STEP();
            return;
        }
    default:
        advance_frame();
        return;
    }
}
}
