// Complete JP1.06a SuikaObject update candidate, 005b0460.
#include "characters/SuikaObjectUpdate.hpp"

namespace th105 {

#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))
#define MOVE() do { x_ec = facing_104 * velocity_x_f4 + x_ec; y_f0 = velocity_y_f8 + y_f0; } while (0)

void SuikaObjectUpdateView::update_action_state()
{
    int &ownerMode = owner_348->field_4b8;
    switch (action_id_13c) {
    case 800:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(0, 0, 5)) {
                    retire();
                    return;
                }
                rotation_12c += 5.0;
                velocity_y_f8 -= 1.5;
                double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                if (stage_surface_height() >= nextY && velocity_y_f8 < 0.0f) {
                    velocity_y_f8 = -velocity_y_f8;
                    if (velocity_y_f8 > 30.0f) velocity_y_f8 = 30.0f;
                }
                advance_phase(3);
                advance_six(0);
                if (field_180 != 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 2.0f;
                    spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                scale_x_11c -= static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 8) {
                    retire();
                    return;
                }
                color_a_113 -= 8;
                color_r_112 -= 8;
                color_g_111 -= 8;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += static_cast<double>(0.06f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 12) {
                    retire();
                    return;
                }
                color_a_113 -= 12;
                color_r_112 -= 12;
                color_g_111 -= 12;
            }
            if (sequence_index_13e == 3) {
                if (emit_repeated(0, 2, 3)) {
                    retire();
                    return;
                }
                if (field_180 != 0) {
                    owner_348->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 5.0f;
                    for (int count = 6;count != 0;--count) {
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(10))+5.0);
                        spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    packet[2] = 6.0f;
                    spawn_unparented(800, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 4) {
                scale_x_11c *= static_cast<double>(0.95f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
                color_b_110 -= 15;
                color_g_111 -= 15;
            }
            if (sequence_index_13e == 5) {
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                rotation_12c = field_370+rotation_12c;
                params_340[1] -= 0.5;
                if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                motion_004 . set_components(params_340[0], params_340[1]);
                if (color_a_113 <= 8) {
                    retire();
                    return;
                }
                color_a_113 -= 8;
                color_b_110 -= 8;
                color_g_111 -= 8;
            }
            if (sequence_index_13e == 6) {
                scale_x_11c += static_cast<double>(0.15f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            if (sequence_index_13e == 7) {
                scale_x_11c += static_cast<double>(0.15f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
                color_b_110 -= 15;
                color_g_111 -= 15;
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
            return;
        }
    case 801:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(1, 3, 5)) {
                    retire();
                    return;
                }
                if (velocity_x_f4 > 2.5f) velocity_x_f4 -= 1.0;
                else velocity_x_f4 = 2.5f;
                velocity_y_f8 -= static_cast<double>(0.6f);
                float packet[3] = {
                    RF(360), 10.0f, 4.0f
                }
                ;
                spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                if (time_counter_144 >= 30) {
                    owner_348->dispatch_character_wave_handle(5);
                    float burst[3];
                    int angle = 0;
                    do {
                        burst[0] = static_cast<float>(angle);
                        burst[1] = 17.0f;
                        burst[2] = 1.0f;
                        spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                        angle += 20;
                    } while (angle < 360);
                    burst[2] = 3.0f;
                    spawn_unparented(801, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, burst, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                if (emit_repeated(0, 1, 0)) {
                    retire();
                    return;
                }
                if (params_340[1] > 2.0f) params_340[1] -= 1.0;
                motion_004 . set_components(params_340[0], params_340[1]);
                if (byte_184 <= 0 || time_counter_144 >= 60) {
                    byte_184 = 0;
                    scale_x_11c *= static_cast<double>(0.85f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.01f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += static_cast<double>(0.3f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            if (sequence_index_13e == 4) {
                params_340[1] *= static_cast<double>(0.95f);
                motion_004 . set_components(params_340[0], params_340[1]);
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            return;
        }
    case 810:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(1, 3, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 1.0f, 0.0f
                    }
                    ;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 2.0f;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                }
                if (time_counter_144 >= params_340[3]) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 1) {
                scale_x_11c -= static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
                color_b_110 -= 15;
                color_g_111 -= 15;
            }
            if (sequence_index_13e == 3) {
                params_340[1] *= static_cast<double>(0.95f);
                field_370 *= static_cast<double>(0.995f);
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_b_110 -= 10;
                color_g_111 -= 10;
                motion_004 . set_components(params_340[0], params_340[1]);
            }
            if (sequence_index_13e == 4) {
                if (emit_repeated(1, 3, 5)) {
                    retire();
                    return;
                }
                if (time_counter_144%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 5.0f, 0.0f
                    }
                    ;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 2.0f;
                    spawn_unparented(810, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                }
                if (time_counter_144 >= params_340[3]) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 5) {
                scale_x_11c -= static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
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
            return;
        }
    case 811:
        {
            {
                int collision = field_180;
                if (collision == 5) {
                    retire();
                    return;
                }
                if (sequence_index_13e == 0) {
                    if (collision == 6) {
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (field_180 == 4 && word_364 < 5) {
                        ++word_364;
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (time_counter_144 == 6 && owner_348->byte_605 >= 4) {
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(811, static_cast<float>(static_cast<double>(100*facing_104)+x_ec), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                }
                if (sequence_index_13e == 1) {
                    params_340[1] *= static_cast<double>(0.9f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                }
                if (sequence_index_13e == 2) {
                    scale_x_11c += static_cast<double>(0.4f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 30) {
                        retire();
                        return;
                    }
                    color_a_113 -= 30;
                    color_b_110 -= 30;
                    color_g_111 -= 30;
                }
                if (sequence_index_13e == 3) {
                    if (field_180 == 6) {
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (field_180 == 4 && word_364 < 5) {
                        ++word_364;
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (time_counter_144 == 6 && owner_348->byte_605 >= 4) {
                        float packet[3] = {
                            0.0f, 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(811, static_cast<float>(static_cast<double>(100*facing_104)+x_ec), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                }
                if (sequence_index_13e == 4) {
                    if (field_180 == 6) {
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (field_180 == 4 && word_364 < 5) {
                        ++word_364;
                        field_180 = 0;
                        ++byte_184;
                    }
                }
                if (advance_frame()) retire();
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                    retire();
                    return;
                }
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 4) {
                    retire();
                    return;
                }
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
                    retire();
                    return;
                }
                return;
            }
        }
    case 812:
        {
            {
                int collision = field_180;
                if (collision == 5) {
                    retire();
                    return;
                }
                if (sequence_index_13e == 0 || sequence_index_13e == 1) {
                    if (emit_repeated(0, 2, 0)) {
                        retire();
                        return;
                    }
                    if (velocity_y_f8 > 3.0f) field_370 = -0.1f;
                    if (velocity_y_f8 < -3.0f) field_370 = 0.1f;
                    velocity_y_f8 = field_370+velocity_y_f8;
                    if (word_174 < 0 || (collision = field_180) != 0) {
                        select_sequence(4);
                        velocity_x_f4 = -4.0f;
                        velocity_y_f8 = 10.0f;
                        acceleration_y_100 = 0.3f;
                        byte_184 = 0;
                        return;
                    }
                }
                unsigned short phase = static_cast<unsigned short>(sequence_index_13e);
                if (phase == 2 || phase == 3) {
                    if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                        for (int count = 2;count != 0;--count) emit_effect(201, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1);
                        retire();
                        return;
                    }
                    if (word_174 < 0 || collision != 0) {
                        select_sequence(4);
                        velocity_x_f4 = -4.0f;
                        velocity_y_f8 = 10.0f;
                        acceleration_y_100 = 0.3f;
                        byte_184 = 0;
                        return;
                    }
                    if (phase == 2) {
                        velocity_y_f8 -= static_cast<double>(0.3f);
                        double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                        if (stage_surface_height() >= nextY) {
                            y_f0 = stage_surface_height();
                            next_sequence_block();
                            velocity_y_f8 = 0.0f;
                            velocity_x_f4 = static_cast<float>(static_cast<double>(RF(4))+6.0);
                            return;
                        }
                    }
                    if (sequence_index_13e == 3) {
                        double currentY = y_f0;
                        if (stage_surface_height() > currentY || word_174 < 0 || field_180 != 0) {
                            select_sequence(4);
                            velocity_x_f4 = -4.0f;
                            velocity_y_f8 = 10.0f;
                            acceleration_y_100 = 0.3f;
                            byte_184 = 0;
                            return;
                        }
                        currentY = y_f0;
                        if (stage_surface_height() < currentY) {
                            select_sequence(2);
                            return;
                        }
                    }
                }
                phase = static_cast<unsigned short>(sequence_index_13e);
                if (phase == 4 || phase == 5) {
                    velocity_y_f8 -= 0.5;
                    if (velocity_y_f8 < 0.0f) {
                        double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                        if (stage_surface_height() >= nextY) {
                            y_f0 = stage_surface_height();
                            velocity_x_f4 = 0.0f;
                            velocity_y_f8 = 0.0f;
                            select_sequence(6);
                            return;
                        }
                    }
                }
                if (sequence_index_13e == 7) {
                    if (color_a_113 <= 30) {
                        retire();
                        return;
                    }
                    color_a_113 -= 30;
                    color_b_110 -= 30;
                    color_g_111 -= 30;
                }
                MOVE();
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                    retire();
                    return;
                }
                if (advance_frame()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case 813:
        {
            if (sequence_index_13e == 0) {
                if (emit_repeated(0, 2, 3)) {
                    retire();
                    return;
                }
                short action = owner_348->action_id_13c;
                if ((action == 560 || action == 561) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                    retire();
                    return;
                }
                velocity_x_f4 -= static_cast<double>(0.1f);
                if (velocity_x_f4 < 3.0f) velocity_x_f4 = 3.0f;
                rotation_12c += 40.0;
                velocity_y_f8 -= static_cast<double>(0.3f);
                if (time_counter_144 >= 40) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    word_366 = static_cast<short>(20*(owner_348->byte_607+3));
                    next_sequence_block();
                    owner_348->dispatch_character_wave_handle(15);
                    scale_x_11c = 0.0f;
                    scale_y_120 = 0.0f;
                }
            }
            if (sequence_index_13e == 1) {
                short action = owner_348->action_id_13c;
                if ((action == 560 || action == 561) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                    time_counter_144 = word_366+1;
                    return;
                }
                rotation_12c += 40.0;
                if (time_counter_144 <= word_366) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                    }
                    if (time_counter_144%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(813, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    field_370 += 0.25;
                    if (field_370 > 7.0f) field_370 = 7.0f;
                    if (x_ec > target_170->x_ec) owner_348->field_6ac = static_cast<float>(static_cast<double>(target_170->facing_104)*field_370+owner_348->field_6ac);
                    else owner_348->field_6ac = static_cast<float>(owner_348->field_6ac-static_cast<double>(target_170->facing_104)*field_370);
                } else {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 2) {
                rotation_12c += 40.0;
                scale_x_11c -= static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
            }
            if (sequence_index_13e == 3) {
                velocity_x_f4 -= static_cast<double>(0.1f);
                if (velocity_x_f4 < 3.0f) velocity_x_f4 = 3.0f;
                rotation_12c += 40.0;
                velocity_y_f8 -= static_cast<double>(0.3f);
                if (time_counter_144 >= 40) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    next_sequence_block();
                    owner_348->dispatch_character_wave_handle(15);
                    scale_x_11c = 0.0f;
                    scale_y_120 = 0.0f;
                }
            }
            if (sequence_index_13e == 4) {
                rotation_12c += 40.0;
                if (time_counter_144 > 120 || byte_184 <= 0) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                } else {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                    }
                    if (field_180 == 6) {
                        if (++word_364 > 4) {
                            field_180 = 0;
                            ++byte_184;
                            word_364 = 0;
                        } else if (byte_184 > 0) {
                            field_180 = 0;
                        }
                    }
                    if (field_180 == 4) field_180 = 0;
                    if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 10) {
                        field_180 = 0;
                        word_364 = 0;
                    }
                    if (time_counter_144%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(813, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    field_370 += 0.25;
                    if (field_370 > 7.0f) field_370 = 7.0f;
                    if (x_ec > target_170->x_ec) owner_348->field_6ac = static_cast<float>(static_cast<double>(target_170->facing_104)*field_370+owner_348->field_6ac);
                    else owner_348->field_6ac = static_cast<float>(owner_348->field_6ac-static_cast<double>(target_170->facing_104)*field_370);
                }
            }
            if (sequence_index_13e == 5) {
                rotation_12c += 40.0;
                scale_x_11c -= static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 815:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c += 40.0;
                    if (emit_repeated(1, 2, 2)) {
                        retire();
                        return;
                    }
                    if (time_counter_144%3 == 0) {
                        float packet[4] = {
                            0.0f, 0.0f, 5.0f, 1.0f
                        }
                        ;
                        spawn_unparented(815, static_cast<float>(static_cast<double>(RF(100))+x_ec-50.0), static_cast<float>(static_cast<double>(RF(100))+y_f0-50.0), static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    advance_six(5);
                    if (field_180 == 0) {
                        double currentY = y_f0;
                        if (!(stage_surface_height() >= currentY)) break;
                    }
                    owner_348->publish_battle_layout_scalar(4.0f);
                    owner_348->dispatch_character_wave_handle(12);
                    float packet[4] = {
                        0.0f, 0.0f, 3.0f, 1.0f
                    }
                    ;
                    spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 4.0f;
                    for (float index = 0.0f;index < 6.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(40))+(index*60.0-20.0));
                        packet[1] = static_cast<float>(static_cast<double>(RF(20))+10.0);
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                {
                    rotation_12c += 40.0;
                    if (emit_repeated(1, 2, 5)) {
                        retire();
                        return;
                    }
                    advance_six(10);
                    advance_phase(3);
                    if (time_counter_144%3 == 0) {
                        float packet[4] = {
                            0.0f, 0.0f, 5.0f, 1.5f
                        }
                        ;
                        spawn_unparented(815, static_cast<float>(static_cast<double>(RF(150))+x_ec-75.0), static_cast<float>(static_cast<double>(RF(150))+y_f0-75.0), static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    if (field_180 == 0) {
                        double currentY = y_f0;
                        if (!(stage_surface_height() >= currentY)) break;
                    }
                    owner_348->publish_battle_layout_scalar(4.0f);
                    owner_348->dispatch_character_wave_handle(12);
                    float packet[4] = {
                        0.0f, 0.0f, 3.0f, 1.5f
                    }
                    ;
                    spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 4.0f;
                    for (float index = 0.0f;index < 8.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(40))+(index*45.0-20.0));
                        packet[1] = static_cast<float>(static_cast<double>(RF(25))+10.0);
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 2:
                {
                    rotation_12c += 40.0;
                    if (emit_repeated(1, 3, 5)) {
                        retire();
                        return;
                    }
                    advance_six(0);
                    advance_phase(10);
                    if (time_counter_144%3 == 0) {
                        float packet[4] = {
                            0.0f, 0.0f, 5.0f, 2.0f
                        }
                        ;
                        spawn_unparented(815, static_cast<float>(static_cast<double>(RF(200))+x_ec-100.0), static_cast<float>(static_cast<double>(RF(200))+y_f0-100.0), static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    if (field_180 == 0) {
                        double currentY = y_f0;
                        if (!(stage_surface_height() >= currentY)) break;
                    }
                    owner_348->publish_battle_layout_scalar(4.0f);
                    owner_348->dispatch_character_wave_handle(12);
                    float packet[4] = {
                        0.0f, 0.0f, 3.0f, 2.0f
                    }
                    ;
                    spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 4.0f;
                    for (float index = 0.0f;index < 10.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(40))+(index*36.0-20.0));
                        packet[1] = static_cast<float>(static_cast<double>(RF(30))+10.0);
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 3:
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
                color_b_110 -= 15;
                color_g_111 -= 15;
                break;
            case 4:
                params_340[1] *= static_cast<double>(0.85f);
                field_370 *= static_cast<double>(0.995f);
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_b_110 -= 10;
                color_g_111 -= 10;
                motion_004 . set_components(params_340[0], params_340[1]);
                break;
            case 5:
                params_340[1] *= static_cast<double>(0.85f);
                field_370 *= static_cast<double>(0.995f);
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_b_110 -= 10;
                color_g_111 -= 10;
                velocity_y_f8 -= static_cast<double>(0.1f);
                break;
            case 6:
                {
                    params_340[1] -= 0.25;
                    if (params_340[1] <= 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (params_340[1] <= 6.0f) {
                        if (color_g_111 >= 15) {
                            color_g_111 -= 15;
                            color_b_110 -= 15;
                        } else {
                            color_g_111 = 0;
                            color_b_110 = 0;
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
            case 7:
                {
                    if (emit_repeated(0, 2, 5)) {
                        retire();
                        return;
                    }
                    short action = owner_348->action_id_13c;
                    if (action != 505 && action != 506 && action != 507 && action != 508) {
                        retire();
                        return;
                    }
                    x_ec = owner_348->x_ec-10*owner_348->facing_104;
                    y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(200))+50.0);
                        packet[2] = 10.0f;
                        spawn_parented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%8 == 0) {
                        float packet[3] = {
                            RF(360), 15.0f, 11.0f
                        }
                        ;
                        spawn_parented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144 >= 15*(3-(owner_348->byte_608 >= 4))) {
                        float packet[3] = {
                            0.0f, 0.0f, 12.0f
                        }
                        ;
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[2] = 13.0f;
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        next_sequence_block();
                        return;
                    }
                    if (owner_348->word_732 != 1) break;
                    float packet[3];
                    packet[1] = 30.0f;
                    packet[2] = 0.0f;
                    float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                    packet[0] = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                    if (packet[0] < 0.0f) packet[0] = 0.0f;
                    if (packet[0] > 60.0f) packet[0] = 60.0f;
                    spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    owner_348->dispatch_character_wave_handle(17);
                    {
                        retire();
                        return;
                    }
                }
            case 8:
                {
                    if (emit_repeated(0, 2, 5)) {
                        retire();
                        return;
                    }
                    short action = owner_348->action_id_13c;
                    if (action != 505 && action != 506 && action != 507 && action != 508) {
                        retire();
                        return;
                    }
                    x_ec = owner_348->x_ec-10*owner_348->facing_104;
                    y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(200))+75.0);
                        packet[2] = 10.0f;
                        spawn_parented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%4 == 0) {
                        float packet[3] = {
                            RF(360), 17.0f, 11.0f
                        }
                        ;
                        spawn_parented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144 >= 20*(3-(owner_348->byte_608 >= 4))) {
                        float packet[3] = {
                            0.0f, 0.0f, 12.0f
                        }
                        ;
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[2] = 13.0f;
                        spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        next_sequence_block();
                        return;
                    }
                    if (owner_348->word_732 != 1) break;
                    float packet[3];
                    packet[1] = 30.0f;
                    packet[2] = 1.0f;
                    float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                    packet[0] = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                    if (packet[0] < 0.0f) packet[0] = 0.0f;
                    if (packet[0] > 60.0f) packet[0] = 60.0f;
                    spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    owner_348->dispatch_character_wave_handle(17);
                    {
                        retire();
                        return;
                    }
                }
            case 9:
                {
                    if (emit_repeated(0, 2, 5)) {
                        retire();
                        return;
                    }
                    short action = owner_348->action_id_13c;
                    if (action != 505 && action != 506 && action != 507 && action != 508) {
                        retire();
                        return;
                    }
                    x_ec = owner_348->x_ec-10*owner_348->facing_104;
                    y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(200))+100.0);
                        packet[2] = 10.0f;
                        double centerY = y_f0+200.0;
                        double centerX = x_ec+200.0;
                        spawn_parented(815, static_cast<float>(centerX-static_cast<double>(RF(400))), static_cast<float>(centerY-static_cast<double>(RF(400))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3] = {
                            RF(360), 19.0f, 11.0f
                        }
                        ;
                        spawn_parented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (owner_348->word_732 != 1) break;
                    float packet[3];
                    packet[1] = 30.0f;
                    packet[2] = 2.0f;
                    float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                    packet[0] = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                    if (packet[0] < 0.0f) packet[0] = 0.0f;
                    if (packet[0] > 60.0f) packet[0] = 60.0f;
                    spawn_unparented(815, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    owner_348->dispatch_character_wave_handle(17);
                    {
                        retire();
                        return;
                    }
                }
            case 10:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    params_340[1] *= static_cast<double>(0.9f);
                    double x = lookup_orientation_cosine_quantized_abs(params_340[0]);
                    params_340 = params_340;
                    x_ec = static_cast<float>(x*params_340[1]+related_34c->x_ec);
                    y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(params_340[0])*params_340[1]+related_34c->y_f0);
                    if (color_g_111 >= 20) {
                        color_g_111 -= 20;
                        color_b_110 -= 20;
                    } else {
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 11:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    motion_004 . set_components(params_340[0], params_340[1]);
                    field_370 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_370);
                    field_374 += velocity_y_f8;
                    x_ec = related_34c->x_ec+field_370;
                    y_f0 = related_34c->y_f0+field_374;
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    scale_x_11c += static_cast<double>(0.1f);
                    if (color_g_111 >= 30) {
                        color_g_111 -= 30;
                        color_b_110 -= 30;
                    } else {
                        if (color_a_113 >= 20) {
                            color_a_113 -= 20;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 12:
                scale_x_11c -= static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_g_111 >= 128) {
                    color_g_111 += 128;
                    color_b_110 += 128;
                } else {
                    color_g_111 = 0;
                    color_b_110 = 0;
                    if (color_a_113 >= 80) {
                        color_a_113 -= 80;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 13:
                scale_x_11c += 0.5;
                scale_y_120 = scale_x_11c;
                if (color_g_111 >= 30) {
                    color_g_111 -= 30;
                    color_b_110 -= 30;
                } else {
                    color_g_111 = 0;
                    color_b_110 = 0;
                    if (color_a_113 >= 30) {
                        color_a_113 -= 30;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1460.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 816:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (emit_repeated(0, 0, 3)) {
                    retire();
                    return;
                }
                advance_six(5);
                advance_phase(3);
                if (word_364 == 0) {
                    if (field_180 != 0) {
                        word_364 = 1;
                        scale_x_11c = 3.0f;
                        scale_y_120 = 3.0f;
                        return;
                    }
                    if (time_counter_144%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(816, static_cast<float>(static_cast<double>(RF(50))-25.0+x_ec), static_cast<float>(static_cast<double>(RF(50))-25.0+y_f0), static_cast<unsigned char>(facing_104), -1, packet, 3);
                    }
                    if (time_counter_144 >= 90) {
                        word_364 = 1;
                        scale_x_11c = 3.0f;
                        scale_y_120 = 3.0f;
                        return;
                    }
                }
                if (word_364 == 1) {
                    scale_x_11c *= static_cast<double>(0.9f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.96f);
                if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                MOVE();
            }
            if (sequence_index_13e == 1) {
                if (color_a_113 < 13) {
                    retire();
                    return;
                }
                color_a_113 -= 13;
                scale_x_11c *= static_cast<double>(0.94f);
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.1f);
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
            }
            if (sequence_index_13e == 2) {
                params_340[1] *= static_cast<double>(0.9f);
                motion_004 . set_components(params_340[0], params_340[1]);
                if (color_a_113 < 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 817:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    x_ec = static_cast<float>(lookup_orientation_cosine_quantized_abs(params_340[0])*owner_348->field_73c+owner_348->x_ec);
                    y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(params_340[0])*owner_348->field_73c+owner_348->y_f0+100.0);
                    if (time_counter_144%8 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+5.0);
                        packet[2] = 1.0f;
                        spawn_unparented(817, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    if (owner_348->field_73c <= 0.0f) {
                        retire();
                        return;
                    }
                    break;
                }
            case 1:
            case 2:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.1f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 2) {
                        if (color_a_113 < 10) {
                            retire();
                            return;
                        }
                        color_a_113 -= 10;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                    break;
                }
            case 3:
                if (emit_repeated(0, 0, 4)) {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                {
                    params_340[1] -= 0.5;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                }
                if (time_counter_144 >= 60 || byte_184 <= 0) {
                    retire();
                    return;
                }
                if (time_counter_144%2 == 0) {
                    float packet[3];
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(static_cast<double>(RF(5))+2.0);
                    packet[2] = 4.0f;
                    spawn_unparented(817, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                MOVE();
                break;
            case 4:
                {
                    rotation_12c += field_370;
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 >= 0) {
                        if (color_a_113 < 8) {
                            retire();
                            return;
                        }
                        color_a_113 -= 8;
                    }
                    MOVE();
                    break;
                }
            case 5:
                {
                    rotation_12c += field_370;
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 <= 10) {
                        if (color_a_113 <= 220) color_a_113 += 30;
                        else color_a_113 = 255;
                    } else {
                        if (color_a_113 < 5) {
                            retire();
                            return;
                        }
                        color_a_113 -= 5;
                    }
                    MOVE();
                    break;
                }
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 818:
        {
            if (sequence_index_13e == 0) {
                if (emit_repeated(0, 2, 3)) {
                    retire();
                    return;
                }
                short action = owner_348->action_id_13c;
                if ((action == 565 || action == 566) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                    retire();
                    return;
                }
                velocity_x_f4 -= static_cast<double>(0.1f);
                if (velocity_x_f4 < 3.0f) velocity_x_f4 = 3.0f;
                rotation_12c += 40.0;
                velocity_y_f8 -= static_cast<double>(0.3f);
                if (time_counter_144 >= 40) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    next_sequence_block();
                    word_366 = 60;
                    owner_348->dispatch_character_wave_handle(25);
                    scale_x_11c = 0.0f;
                    scale_y_120 = 0.0f;
                }
            }
            if (sequence_index_13e == 1) {
                rotation_12c += 40.0;
                int duration = word_366;
                if (time_counter_144 <= duration) {
                    short action = owner_348->action_id_13c;
                    if ((action == 565 || action == 566) && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                        time_counter_144 = duration+1;
                        return;
                    }
                    if (emit_repeated(0, 2, 3)) {
                        retire();
                        return;
                    }
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                    }
                    if (time_counter_144%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(818, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    signed char level = owner_348->byte_60b;
                    if (level <= 2) {
                        if (time_counter_144%5 == 0) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(owner_348->byte_60b*1.5+13.0);
                            packet[2] = 7.0f;
                            spawn_unparented(818, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    } else if (level <= 3) {
                        if (time_counter_144%4 == 0) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(owner_348->byte_60b*1.5+13.0);
                            packet[2] = 7.0f;
                            spawn_unparented(818, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                    } else if (time_counter_144%3 == 0) {
                        float packet[3];
                        packet[0] = RF(360);
                        packet[1] = static_cast<float>(owner_348->byte_60b*1.5+13.0);
                        packet[2] = 7.0f;
                        spawn_unparented(818, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                } else {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 2) {
                rotation_12c -= 40.0;
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
            }
            if (sequence_index_13e == 3) {
                velocity_x_f4 -= static_cast<double>(0.1f);
                if (velocity_x_f4 < 3.0f) velocity_x_f4 = 3.0f;
                rotation_12c += 40.0;
                velocity_y_f8 -= static_cast<double>(0.3f);
                if (time_counter_144 >= 40) {
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 0.0f;
                    next_sequence_block();
                    owner_348->dispatch_character_wave_handle(15);
                    scale_x_11c = 0.0f;
                    scale_y_120 = 0.0f;
                }
            }
            if (sequence_index_13e == 4) {
                rotation_12c += 40.0;
                if (time_counter_144 > 120 || byte_184 <= 0) {
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                } else {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                    }
                    if (field_180 == 6) {
                        if (++word_364 > 4) {
                            field_180 = 0;
                            ++byte_184;
                            word_364 = 0;
                        } else if (byte_184 > 0) {
                            field_180 = 0;
                        }
                    }
                    if (field_180 == 4) field_180 = 0;
                    if (field_180 != 0 && byte_184 > 0 && ++word_364 >= 10) {
                        field_180 = 0;
                        word_364 = 0;
                    }
                    if (time_counter_144%10 == 0) {
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(818, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    field_370 += 0.25;
                    if (field_370 > 7.0f) field_370 = 7.0f;
                    if (x_ec > target_170->x_ec) owner_348->field_6ac = static_cast<float>(static_cast<double>(target_170->facing_104)*field_370+owner_348->field_6ac);
                    else owner_348->field_6ac = static_cast<float>(owner_348->field_6ac-static_cast<double>(target_170->facing_104)*field_370);
                }
            }
            if (sequence_index_13e == 5) {
                rotation_12c += 40.0;
                scale_x_11c -= static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
            }
            if (sequence_index_13e == 7) {
                if (byte_184 <= 0 || time_counter_144 >= 15) {
                    next_sequence_block();
                    return;
                }
                if (emit_repeated(0, 0, 3)) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 8) {
                scale_x_11c *= static_cast<double>(0.9f);
                scale_y_120 = scale_x_11c;
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                byte_184 = 0;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_r_112 -= 20;
                color_g_111 -= 20;
            }
            MOVE();
            if (advance_frame()) {
                retire();
                return;
            }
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
                    rotation_12c -= 2.0;
                    if (emit_repeated(1, 4, 4)) {
                        retire();
                        return;
                    }
                    advance_six(0);
                    advance_phase(1);
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RF(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = y_f0+100.0;
                        double centerX = x_ec+100.0;
                        spawn_unparented(821, static_cast<float>(centerX-static_cast<double>(RF(200))), static_cast<float>(centerY-static_cast<double>(RF(200))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    velocity_y_f8 -= static_cast<double>(0.8f);
                    double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                    if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                        x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                        y_f0 += velocity_y_f8;
                        break;
                    }
                    owner_348->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 7;
                    do {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = x_ec+100.0;
                        spawn_unparented(821, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f) spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        else spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                        count += 60;
                    } while (count < 360);
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = x_ec+100.0;
                    spawn_unparented(821, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 5.0f;
                    spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -50.0f;
                    packet[1] = 12.0f;
                    packet[2] = 6.0f;
                    spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -70.0f;
                    packet[1] = 13.0f;
                    spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -110.0f;
                    packet[1] = 13.0f;
                    spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -130.0f;
                    packet[1] = 12.0f;
                    spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    if (owner_348->byte_60d >= 4) {
                        packet[0] = -150.0f;
                        packet[1] = 11.0f;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = -30.0f;
                        packet[1] = 11.0f;
                        spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 3) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
            case 7:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.1f);
                field_370 -= static_cast<double>(0.3f);
                if (field_370 < 0.05f) field_370 = 0.05f;
                if (time_counter_144 >= 30) {
                    if (color_a_113 < 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 3:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.2f);
                field_370 -= static_cast<double>(0.3f);
                if (field_370 < 0.05f) field_370 = 0.05f;
                if (time_counter_144 >= 30) {
                    if (color_a_113 < 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 4:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.05f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 0) {
                        if (color_a_113 < 8) {
                            retire();
                            return;
                        }
                        color_a_113 -= 8;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 5:
            case 8:
                scale_x_11c += field_370;
                field_370 -= static_cast<double>(0.2f);
                if (field_370 <= 0.05f) field_370 = 0.05f;
                scale_y_120 = field_374+scale_y_120;
                field_374 -= static_cast<double>(0.1f);
                if (field_374 <= -0.025f) field_374 = -0.025f;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                if (emit_repeated(0, 0, 4)) {
                    retire();
                    return;
                }
                advance_six(3);
                advance_phase(1);
                if (byte_184 <= 0) {
                    float packet[3];
                    for (int count = 4;count != 0;--count) {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = y_f0+10.0;
                        double centerX = x_ec+10.0;
                        spawn_unparented(821, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    retire();
                    return;
                }
                if (time_counter_144%10 == 0) {
                    float packet[3] = {
                        RF(360), 0.0f, 7.0f
                    }
                    ;
                    double centerY = y_f0+20.0;
                    double centerX = x_ec+20.0;
                    spawn_unparented(821, static_cast<float>(centerX-static_cast<double>(RF(40))), static_cast<float>(centerY-static_cast<double>(RF(40))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                velocity_y_f8 -= 0.5;
                double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                    break;
                }
                owner_348->dispatch_character_wave_handle(24);
                float packet[3] = {
                    0.0f, 0.0f, 8.0f
                }
                ;
                spawn_unparented(821, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                for (int count = 4;count != 0;--count) {
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                    packet[2] = 3.0f;
                    double centerY = y_f0+10.0;
                    double centerX = x_ec+10.0;
                    spawn_unparented(821, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                retire();
                return;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 848:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 <= 15) position_relative_to_owner(0, 0);
                    if ((owner_348->action_id_13c == 302 && owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 < 8) || frame_index_140 >= 16) break;
                    select_frame(16);
                    return;
                }
            case 1:
                scale_x_11c *= static_cast<double>(0.95f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 12) {
                    if (color_a_113 >= 12) {
                        color_a_113 -= 12;
                        color_g_111 -= 12;
                        color_b_110 -= 12;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                scale_x_11c += static_cast<double>(0.1f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 12) {
                    if (color_a_113 >= 12) {
                        color_a_113 -= 12;
                        color_g_111 -= 12;
                        color_b_110 -= 12;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                {
                    if (frame_index_140 <= 15) position_relative_to_owner(0, 0);
                    if ((owner_348->action_id_13c == 302 && owner_348->sequence_index_13e == 1) || frame_index_140 >= 16) break;
                    select_frame(16);
                    return;
                }
            case 4:
                scale_x_11c *= static_cast<double>(0.9f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 0) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                        color_g_111 -= 15;
                        color_b_110 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 5:
                position_relative_to_owner(0, 0);
                {
                    short action = owner_348->action_id_13c;
                    if (action != 321 && action != 322) {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                position_relative_to_owner(0, 0);
                {
                    short action = owner_348->action_id_13c;
                    if (action != 304 && action != 418) {
                        retire();
                        return;
                    }
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            if (frame_index_140 == 0 && frame_timer_142 == 0 && time_counter_144 == 0) retire();
            return;
        }
    case 850:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (word_364 == 0) {
                        if (owner_348->action_id_13c == 600) {
                            if (owner_348->sequence_index_13e == 2) {
                                if (owner_348->frame_index_140 == 0) {
                                    x_ec = static_cast<float>(static_cast<double>(44*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+127.0);
                                }
                                if (owner_348->frame_index_140 == 1) {
                                    x_ec = static_cast<float>(static_cast<double>(47*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+99.0);
                                }
                                if (owner_348->frame_index_140 == 2) {
                                    x_ec = static_cast<float>(static_cast<double>(20*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+60.0);
                                }
                                if (owner_348->frame_index_140 == 3) {
                                    x_ec = owner_348->x_ec-28*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+56.0);
                                }
                                if (owner_348->frame_index_140 == 4) {
                                    x_ec = owner_348->x_ec-54*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                                }
                                if (owner_348->frame_index_140 == 5) {
                                    x_ec = owner_348->x_ec-43*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+141.0);
                                }
                                if (owner_348->frame_index_140 == 6) {
                                    x_ec = owner_348->x_ec-7*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+155.0);
                                }
                                if (time_counter_144%3 == 0 && owner_348->word_730 <= 50) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(20))+80.0);
                                    packet[2] = 1.0f;
                                    spawn_parented(850, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*960.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*960.0+y_f0), static_cast<unsigned char>(facing_104), -1, packet, 3);
                                }
                            }
                            if (owner_348->sequence_index_13e == 3) {
                                if (owner_348->frame_index_140 == 0) {
                                    x_ec = static_cast<float>(static_cast<double>(41*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+127.0);
                                }
                                if (owner_348->frame_index_140 == 1) {
                                    x_ec = static_cast<float>(static_cast<double>(80*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+89.0);
                                }
                                if (owner_348->frame_index_140 == 2) {
                                    word_344 = 0;
                                    word_364 = 1;
                                    owner_348->dispatch_character_wave_handle(51);
                                    float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                                    float angle = -atan2_degrees(static_cast<float>(target_170->y_f0-static_cast<double>(y_f0)+100.0), dx);
                                    params_340[0] = angle;
                                    if (angle >= 85.0f) params_340[0] = 85.0f;
                                    if (params_340[0] <= -35.0f) params_340[0] = -35.0f;
                                    params_340[1] = 50.0f;
                                    select_frame(1);
                                }
                            }
                        } else word_364 = 2;
                    }
                    if (word_364 == 1) {
                        motion_004 . set_components(params_340[0], params_340[1]);
                        MOVE();
                        double currentY = y_f0;
                        if (stage_surface_height() >= currentY || byte_184 <= 0) {
                            owner_348->publish_battle_layout_scalar(10.0f);
                            owner_348->dispatch_character_wave_handle(52);
                            {
                                retire();
                                return;
                            }
                        }
                    }
                    if (word_364 == 2) {
                        retire();
                        return;
                    }
                    if (advance_frame()) {
                        retire();
                        return;
                    }
                    return;
                }
                break;
            case 1:
                {
                    if (related_34c) {
                        if (word_364 == 0) {
                            double dySquared = square_float_value(y_f0-related_34c->y_f0);
                            if (square_float_value(x_ec-related_34c->x_ec)+dySquared <= 5625.0) {
                                field_370 = x_ec-related_34c->x_ec;
                                field_374 = y_f0-related_34c->y_f0;
                                word_364 = 1;
                            }
                            if (time_counter_144 >= 60) {
                                if (color_a_113 < 10) {
                                    retire();
                                    return;
                                }
                                color_a_113 -= 10;
                            }
                            MOVE();
                        }
                        if (word_364 == 1) {
                            x_ec = related_34c->x_ec+field_370;
                            y_f0 = related_34c->y_f0+field_374;
                        }
                    } else {
                        word_344 = 0;
                        if (word_366 == 0) {
                            word_366 = 1;
                            float speed = static_cast<float>(RF(200)*static_cast<double>(0.1f));
                            velocity_x_f4 = static_cast<float>(speed-10.0);
                            velocity_y_f8 = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                        }
                        velocity_y_f8 -= static_cast<double>(0.2f);
                        if (color_a_113 < 5) {
                            retire();
                            return;
                        }
                        color_a_113 -= 5;
                        x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                        y_f0 += velocity_y_f8;
                    }
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 851:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                if (owner_348->action_id_13c != 601 || owner_348->sequence_index_13e != 3 || owner_348->frame_index_140 != 2) {
                    retire();
                    return;
                }
                if (color_a_113 <= 245) {
                    color_a_113 += 10;
                    color_g_111 += 10;
                    color_r_112 += 10;
                } else {
                    color_a_113 = 255;
                    color_g_111 = 255;
                    color_r_112 = 255;
                }
                position_relative_to_owner(0, 0);
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 852:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 853:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (word_364 == 0) {
                        target_170->word_4a8 = 2;
                        target_170->word_4ac = 2;
                        if (owner_348->action_id_13c == 603) {
                            if (owner_348->sequence_index_13e == 4) {
                                if (owner_348->frame_index_140 == 0) {
                                    x_ec = static_cast<float>(static_cast<double>(95*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+175.0);
                                }
                                if (owner_348->frame_index_140 == 1) {
                                    x_ec = static_cast<float>(static_cast<double>(110*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+75.0);
                                }
                                if (owner_348->frame_index_140 == 2) {
                                    x_ec = static_cast<float>(static_cast<double>(60*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+10.0);
                                }
                                if (owner_348->frame_index_140 == 3) {
                                    x_ec = owner_348->x_ec-10*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0-30.0);
                                }
                                if (owner_348->frame_index_140 == 4) {
                                    x_ec = owner_348->x_ec-115*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+80.0);
                                }
                                if (owner_348->frame_index_140 == 5) {
                                    x_ec = owner_348->x_ec-90*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+165.0);
                                }
                                if (owner_348->frame_index_140 == 6) {
                                    x_ec = owner_348->x_ec-15*facing_104;
                                    y_f0 = static_cast<float>(owner_348->y_f0+210.0);
                                }
                                if (time_counter_144%3 == 0 && owner_348->word_730 <= 100) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(20))+80.0);
                                    packet[2] = 1.0f;
                                    spawn_parented(853, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*960.0*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*960.0+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                            }
                            if (owner_348->sequence_index_13e == 5) {
                                if (owner_348->frame_index_140 == 0) {
                                    x_ec = static_cast<float>(static_cast<double>(41*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+127.0);
                                }
                                if (owner_348->frame_index_140 == 1) {
                                    x_ec = static_cast<float>(static_cast<double>(80*facing_104)+owner_348->x_ec);
                                    y_f0 = static_cast<float>(owner_348->y_f0+89.0);
                                }
                                if (owner_348->frame_index_140 == 2) {
                                    word_364 = 1;
                                    owner_348->dispatch_character_wave_handle(51);
                                }
                            }
                        } else word_364 = 2;
                    }
                    if (word_364 == 1) {
                        target_170->word_4a8 = 2;
                        target_170->word_4ac = 2;
                        x_ec = target_170->x_ec;
                        y_f0 = static_cast<float>(target_170->y_f0+100.0);
                        if (target_170->action_id_13c != 88) {
                            if (ownerMode == 1 && owner_348->word_4b2 == 0)
                                forward_hit_quantity(6250, 700, 1, 1);
                            else
                                forward_hit_quantity(5000, 700, 1, 1);
                            owner_348->publish_battle_layout_scalar(10.0f);
                            owner_348->dispatch_character_wave_handle(52);
                            {
                                retire();
                                return;
                            }
                        }
                    }
                    if (word_364 == 2) {
                        retire();
                        return;
                    }
                    if (advance_frame()) {
                        retire();
                        return;
                    }
                    return;
                }
                break;
            case 1:
                {
                    if (related_34c) {
                        if (word_364 == 0) {
                            double dySquared = square_float_value(y_f0-related_34c->y_f0);
                            if (square_float_value(x_ec-related_34c->x_ec)+dySquared <= 10000.0) {
                                field_370 = x_ec-related_34c->x_ec;
                                field_374 = y_f0-related_34c->y_f0;
                                word_364 = 1;
                            }
                            if (time_counter_144 >= 60) {
                                if (color_a_113 < 10) {
                                    retire();
                                    return;
                                }
                                color_a_113 -= 10;
                            }
                            MOVE();
                        }
                        if (word_364 == 1) {
                            x_ec = related_34c->x_ec+field_370;
                            y_f0 = related_34c->y_f0+field_374;
                        }
                    } else {
                        word_344 = 0;
                        if (word_366 == 0) {
                            word_366 = 1;
                            float speed = static_cast<float>(RF(200)*static_cast<double>(0.1f));
                            velocity_x_f4 = static_cast<float>(speed-10.0);
                            velocity_y_f8 = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                        }
                        velocity_y_f8 -= static_cast<double>(0.2f);
                        if (color_a_113 < 5) {
                            retire();
                            return;
                        }
                        color_a_113 -= 5;
                        x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                        y_f0 += velocity_y_f8;
                    }
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 854:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (owner_348->action_id_13c != 604 || owner_348->sequence_index_13e != 3 || owner_348->frame_index_140 != 2) {
                        retire();
                        return;
                    }
                    if (color_a_113 <= 245) color_a_113 += 10;
                    else color_a_113 = 255;
                    position_relative_to_owner(0, 0);
                }
                break;
            case 1:
                {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 855:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                scale_x_11c += static_cast<double>(0.6f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 1:
                velocity_y_f8 -= 0.5;
                rotation_12c = field_370+rotation_12c;
                if (velocity_y_f8 < 0.0f) {
                    double nextY = static_cast<double>(y_f0)+velocity_y_f8;
                    if (stage_surface_height() >= nextY) velocity_y_f8 *= -0.75;
                }
                if (time_counter_144 >= word_364) {
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 2:
                {
                    params_340[1] *= static_cast<double>(0.95f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 < 4) {
                        retire();
                        return;
                    }
                    color_a_113 -= 4;
                    rotation_12c += field_370;
                    field_370 *= static_cast<double>(0.9f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    break;
                }
            case 3:
                if (frame_timer_142 == 0) {
                    if (byte_184 <= 0) {
                        field_180 = 0;
                        byte_184 = 1;
                    }
                    float packet[3] = {
                        0.0f, 0.0f, 4.0f
                    }
                    ;
                    spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    for (float index = 0.0f;index < 6.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(60))+(index*60.0-30.0));
                        packet[1] = 30.0f;
                        packet[2] = 2.0f;
                        if (packet[0] < 0.0f || packet[0] > 180.0f) word_364 = -1; else word_364 = 1;
                        spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), static_cast<signed char>(word_364), packet, 3);
                    }
                    for (float index = 0.0f;index < 6.0f;index += 1.0) {
                        packet[0] = static_cast<float>(static_cast<double>(RF(60))-120.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(10))+10.0);
                        packet[2] = 1.0f;
                        spawn_unparented(855, static_cast<float>(static_cast<double>(RF(300))+(static_cast<double>(x_ec)-150.0)), y_f0, static_cast<unsigned char>(facing_104), static_cast<signed char>(word_364), packet, 3);
                    }
                }
                if (x_ec > 1480.0f || x_ec < -200.0) {
                    retire();
                    return;
                }
                {
                    double currentY = y_f0;
                    if (stage_surface_height() != currentY) {
                        retire();
                        return;
                    }
                }
                MOVE();
                break;
            case 4:
                scale_x_11c += static_cast<double>(0.025f);
                scale_y_120 *= static_cast<double>(0.99f);
                if (color_a_113 < 6) {
                    retire();
                    return;
                }
                color_a_113 -= 6;
                break;
            case 5:
                motion_004 . set_components(params_340[0], params_340[1]);
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
                if (time_counter_144%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 6.0f, 0.0f
                    }
                    ;
                    spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 7.0f;
                    spawn_unparented(855, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                }
                if (time_counter_144 >= params_340[3]) {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 6:
                scale_x_11c -= static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
                break;
            case 7:
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
                color_b_110 -= 15;
                color_g_111 -= 15;
                break;
            case 8:
                params_340[1] *= static_cast<double>(0.95f);
                field_370 *= static_cast<double>(0.995f);
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_b_110 -= 10;
                color_g_111 -= 10;
                motion_004 . set_components(params_340[0], params_340[1]);
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 856:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                advance_six(0);
                scale_x_11c += static_cast<double>(0.3f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 1:
                advance_phase(0);
                turn_heading(0.0f, 360.0f, 100.0f);
                motion_004 . set_components(params_340[0], params_340[1]);
                if (time_counter_144 >= 300) {
                    retire();
                    return;
                }
                if (time_counter_144%2 == 0) {
                    float packet[3];
                    packet[0] = RF(360);
                    float speed = static_cast<float>(RF(60)*static_cast<double>(0.1f));
                    packet[1] = static_cast<float>(speed+0.5);
                    packet[2] = 2.0f;
                    field_370 = static_cast<float>(static_cast<double>(RF(50))+25.0);
                    spawn_unparented(856, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*field_370*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*field_370+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                MOVE();
                break;
            case 2:
                motion_004 . set_components(params_340[0], params_340[1]);
                {
                    params_340[1] -= static_cast<double>(0.1f);
                    if (params_340[1] <= 0.0f) params_340[1] = 0.0f;
                }
                if (word_364 == 0) {
                    if (color_a_113 <= 126) color_a_113 += 2;
                    else {
                        color_a_113 = 128;
                        word_364 = 1;
                    }
                }
                if (word_364 == 1) {
                    if (color_a_113 < 5) {
                        retire();
                        return;
                    }
                    color_a_113 -= 5;
                }
                MOVE();
                break;
            case 3:
                {
                    params_340[1] *= static_cast<double>(0.9f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4*0.25+x_ec);
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 857:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c -= 2.0;
                    advance_six(0);
                    advance_phase(5);
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RF(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = y_f0+100.0;
                        double centerX = x_ec+100.0;
                        spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(200))), static_cast<float>(centerY-static_cast<double>(RF(200))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    velocity_y_f8 -= static_cast<double>(0.8f);
                    double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                    if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                        x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                        y_f0 += velocity_y_f8;
                        break;
                    }
                    owner_348->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 7;
                    do {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = x_ec+100.0;
                        spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f) spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        else spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                        count += 60;
                    } while (count < 360);
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = x_ec+100.0;
                    spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 5.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[2] = 9.0f;
                    packet[0] = -80.0f;
                    packet[1] = 22.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -100.0f;
                    packet[1] = 22.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -60.0f;
                    packet[1] = 22.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -120.0f;
                    packet[1] = 22.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 3) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
            case 7:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.1f);
                field_370 -= static_cast<double>(0.3f);
                if (field_370 < 0.05f) field_370 = 0.05f;
                if (time_counter_144 >= 30) {
                    if (color_a_113 < 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 3:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.2f);
                field_370 -= static_cast<double>(0.3f);
                if (field_370 < 0.05f) field_370 = 0.05f;
                if (time_counter_144 >= 30) {
                    if (color_a_113 < 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 4:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.05f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 0) {
                        if (color_a_113 < 8) {
                            retire();
                            return;
                        }
                        color_a_113 -= 8;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 5:
            case 8:
            case 10:
                scale_x_11c += field_370;
                field_370 -= static_cast<double>(0.2f);
                if (field_370 <= 0.05f) field_370 = 0.05f;
                scale_y_120 = field_374+scale_y_120;
                field_374 -= static_cast<double>(0.1f);
                if (field_374 <= -0.025f) field_374 = -0.025f;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                {
                advance_six(3);
                advance_phase(1);
                if (byte_184 <= 0) {
                    float packet[3];
                    for (int count = 4;count != 0;--count) {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = y_f0+10.0;
                        double centerX = x_ec+10.0;
                        spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    retire();
                    return;
                }
                if (time_counter_144%10 == 0) {
                    float packet[3] = {
                        RF(360), 0.0f, 7.0f
                    }
                    ;
                    double centerY = y_f0+20.0;
                    double centerX = x_ec+20.0;
                    spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(40))), static_cast<float>(centerY-static_cast<double>(RF(40))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                velocity_y_f8 -= 0.25;
                double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                    break;
                }
                owner_348->dispatch_character_wave_handle(24);
                float packet[3] = {
                    0.0f, 0.0f, 8.0f
                }
                ;
                spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                for (int count = 4;count != 0;--count) {
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                    packet[2] = 3.0f;
                    double centerY = y_f0+10.0;
                    double centerX = x_ec+10.0;
                    spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                retire();
                return;
                }
            case 9:
                {
                    rotation_12c -= 2.0;
                    advance_six(0);
                    advance_phase(5);
                    if (time_counter_144%5 == 0) {
                        float packet[3] = {
                            RF(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = y_f0+100.0;
                        double centerX = x_ec+100.0;
                        spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(200))), static_cast<float>(centerY-static_cast<double>(RF(200))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    velocity_y_f8 -= 0.5;
                    double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                    if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                        x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                        y_f0 += velocity_y_f8;
                        break;
                    }
                    owner_348->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 7;
                    do {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = x_ec+100.0;
                        spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f) spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        else spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                        count += 60;
                    } while (count < 360);
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = x_ec+100.0;
                    spawn_unparented(857, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 10.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -70.0f;
                    packet[1] = 10.0f;
                    packet[2] = 6.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -80.0f;
                    packet[1] = 11.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -100.0f;
                    packet[1] = 11.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = -110.0f;
                    packet[1] = 10.0f;
                    spawn_unparented(857, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 858:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    params_340[1] *= static_cast<double>(0.9f);
                    rotation_12c += field_370;
                    field_370 *= static_cast<double>(0.98f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 < 5) {
                        retire();
                        return;
                    }
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    break;
                }
            case 1:
                scale_x_11c *= static_cast<double>(0.85f);
                scale_y_120 = scale_x_11c;
                if (scale_x_11c < 0.5f) {
                    if (color_a_113 < 50) {
                        retire();
                        return;
                    }
                    color_a_113 -= 50;
                    color_g_111 -= 50;
                    color_b_110 -= 50;
                }
                break;
            case 2:
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (scale_x_11c > 2.0f) {
                    if (color_a_113 < 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_b_110 -= 20;
                }
                break;
            case 3:
                if (time_counter_144%3 == 0) {
                    float packet[3] = {
                        RF(360), RF(5), 0.0f
                    }
                    ;
                    spawn_unparented(858, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                if (time_counter_144 >= 36) {
                    retire();
                    return;
                }
                {
                    params_340[1] *= static_cast<double>(0.9f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                }
                MOVE();
                break;
            case 4:
                if (color_a_113 < 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_g_111 -= 20;
                color_b_110 -= 20;
                motion_004 . set_components(params_340[0], params_340[1]);
                MOVE();
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 900:
        {
            {
                unsigned short entryPhase = static_cast<unsigned short>(sequence_index_13e);
                switch (static_cast<short>(entryPhase)) {
                case 0:
                    rotation_12c += 40.0;
                    if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 710 || owner_348->sequence_index_13e >= 2) word_364 = 1;
                    if (word_364 == 0) {
                        x_ec = owner_348->x_ec;
                        y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                        if (scale_x_11c < 1.0f) {
                            scale_x_11c += static_cast<double>(0.1f);
                            scale_y_120 = scale_x_11c;
                            if (scale_x_11c >= 1.0f) {
                                scale_x_11c = 1.0f;
                                scale_y_120 = 1.0f;
                                byte_184 = 1;
                            }
                        } else {
                            switch (g_battle_difficulty) {
                            case 3:
                                if (time_counter_144%2 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(900, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            case 2:
                                if (time_counter_144%4 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(900, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            case 1:
                                if (time_counter_144%10 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(900, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            case 0:
                                if (time_counter_144%20 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(15))+20.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(900, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            }
                        }
                        advance_six(0);
                        if (field_180 != 0 && ++word_366 >= 15) {
                            word_366 = 0;
                            byte_184 = 1;
                            field_180 = 0;
                        }
                        if (time_counter_144%10 == 0) {
                            float packet[3] = {
                                0.0f, 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented(900, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        field_370 += static_cast<double>(0.05f);
                        if (field_370 > 8.0f) field_370 = 8.0f;
                        if (x_ec > target_170->x_ec) owner_348->field_6ac = static_cast<float>(static_cast<double>(target_170->facing_104)*field_370+owner_348->field_6ac);
                        else owner_348->field_6ac = static_cast<float>(owner_348->field_6ac-static_cast<double>(target_170->facing_104)*field_370);
                    } else {
                        scale_x_11c -= static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                        if (scale_x_11c <= 0.0f) {
                            retire();
                            return;
                        }
                    }
                    break;
                case 1:
                    x_ec = owner_348->x_ec;
                    y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                    rotation_12c += 40.0;
                    scale_x_11c -= static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                    break;
                case 2:
                    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && entryPhase == 0) replace_secondary(990, 15.0f, 5, 1, 2);
                    if (time_counter_144 >= 60 || field_180 != 0 || owner_348->word_174 <= 0) {
                        next_sequence_block();
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        return;
                    }
                    {
                        if (owner_348->action_id_13c == 710 && owner_348->sequence_index_13e >= 2) word_364 = 1;
                    }
                    if (word_364 == 1) {
                        params_340[1] *= static_cast<double>(0.98f);
                        motion_004 . set_components(params_340[0], params_340[1]);
                        if (params_340[1] <= 0.1f) {
                            next_sequence_block();
                            velocity_x_f4 = 0.0f;
                            velocity_y_f8 = 0.0f;
                            return;
                        }
                    }
                    break;
                case 3:
                    scale_x_11c *= static_cast<double>(0.95f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    break;
                }
                MOVE();
                if (advance_frame()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case 901:
        {
            {
                unsigned short entryPhase = static_cast<unsigned short>(sequence_index_13e);
                switch (static_cast<short>(entryPhase)) {
                case 0:
                    rotation_12c -= 40.0;
                    if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 711 || owner_348->sequence_index_13e >= 2) word_364 = 1;
                    if (word_364 == 0) {
                        x_ec = owner_348->x_ec;
                        y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                        if (scale_x_11c < 1.0f) {
                            scale_x_11c += static_cast<double>(0.1f);
                            scale_y_120 = scale_x_11c;
                            if (scale_x_11c >= 1.0f) {
                                scale_x_11c = 1.0f;
                                scale_y_120 = 1.0f;
                                byte_184 = 1;
                            }
                        } else {
                            switch (g_battle_difficulty) {
                            case 3:
                                {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(901, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            case 2:
                                if (time_counter_144%3 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(901, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            case 1:
                                if (time_counter_144%7 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(901, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            case 0:
                                if (time_counter_144%12 == 0) {
                                    float packet[3];
                                    packet[0] = RF(360);
                                    packet[1] = static_cast<float>(static_cast<double>(RF(25))+15.0);
                                    packet[2] = 2.0f;
                                    spawn_unparented(901, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                break;
                            }
                        }
                        advance_six(0);
                        if (field_180 != 0 && ++word_366 >= 15) {
                            word_366 = 0;
                            byte_184 = 1;
                            field_180 = 0;
                        }
                        if (time_counter_144%10 == 0) {
                            float packet[3] = {
                                0.0f, 0.0f, 1.0f
                            }
                            ;
                            spawn_unparented(901, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        field_370 += 0.25;
                        if (field_370 > 5.0f) field_370 = 5.0f;
                        if (x_ec > target_170->x_ec) owner_348->field_6ac = static_cast<float>(owner_348->field_6ac-static_cast<double>(target_170->facing_104)*field_370);
                        else owner_348->field_6ac = static_cast<float>(static_cast<double>(target_170->facing_104)*field_370+owner_348->field_6ac);
                    } else {
                        scale_x_11c -= static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                        if (scale_x_11c <= 0.0f) {
                            retire();
                            return;
                        }
                    }
                    break;
                case 1:
                    x_ec = owner_348->x_ec;
                    y_f0 = static_cast<float>(owner_348->y_f0+100.0);
                    rotation_12c -= 40.0;
                    scale_x_11c += static_cast<double>(0.1f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 20) {
                        retire();
                        return;
                    }
                    color_a_113 -= 20;
                    break;
                case 2:
                    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && entryPhase == 0) replace_secondary(990, 15.0f, 5, 1, 2);
                    if (field_180 != 0 || owner_348->word_174 <= 0) {
                        next_sequence_block();
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        return;
                    }
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0 || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    break;
                case 3:
                    scale_x_11c *= static_cast<double>(0.95f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    break;
                }
                MOVE();
                if (advance_frame()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case 910:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c -= 2.0;
                    if (owner_348->word_174 <= 0) {
                        float packet[3];
                        for (int count = 5;count != 0;--count) {
                            packet[0] = -RF(180);
                            packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                            packet[2] = 3.0f;
                            double centerX = x_ec+100.0;
                            spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    advance_six(0);
                    advance_phase(0);
                    if (time_counter_144%10 == 0) {
                        float packet[3] = {
                            RF(360), 0.0f, 2.0f
                        }
                        ;
                        double centerY = y_f0+100.0;
                        double centerX = x_ec+100.0;
                        spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(200))), static_cast<float>(centerY-static_cast<double>(RF(200))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    velocity_y_f8 -= static_cast<double>(0.8f);
                    double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                    if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                        x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                        y_f0 += velocity_y_f8;
                        break;
                    }
                    owner_348->dispatch_character_wave_handle(24);
                    float packet[3];
                    int count = 4;
                    do {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                        packet[2] = 3.0f;
                        double centerX = x_ec+100.0;
                        spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    } while (--count);
                    do {
                        packet[0] = static_cast<float>(static_cast<double>(count)+30.0);
                        packet[1] = static_cast<float>(static_cast<double>(RF(5))+10.0);
                        packet[2] = 4.0f;
                        if (packet[0] >= 0.0f && packet[0] <= 180.0f) spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        else spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), -1, packet, 3);
                        count += 60;
                    } while (count < 180);
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+10.0);
                    packet[2] = 3.0f;
                    double centerX = x_ec+100.0;
                    spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(200))), y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    packet[0] = 0.0f;
                    packet[1] = 0.0f;
                    packet[2] = 5.0f;
                    spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    if (g_battle_difficulty == 1 || g_battle_difficulty == 2 || g_battle_difficulty == 3) {
                        packet[0] = -50.0f;
                        packet[1] = 12.0f;
                        packet[2] = 6.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = -70.0f;
                        packet[1] = 13.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = -110.0f;
                        packet[1] = 13.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        packet[0] = -130.0f;
                        packet[1] = 12.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
            case 1:
                scale_x_11c += static_cast<double>(0.2f);
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 3) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
            case 7:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.1f);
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
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 3:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                velocity_y_f8 -= static_cast<double>(0.2f);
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
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                y_f0 += velocity_y_f8;
                break;
            case 4:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.05f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.25;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 0) {
                        if (color_a_113 < 8) {
                            retire();
                            return;
                        }
                        color_a_113 -= 8;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*static_cast<double>(0.2f)+y_f0);
                    break;
                }
            case 5:
            case 8:
                scale_x_11c += field_370;
                field_370 -= static_cast<double>(0.2f);
                if (field_370 <= 0.05f) field_370 = 0.05f;
                scale_y_120 = field_374+scale_y_120;
                field_374 -= static_cast<double>(0.1f);
                if (field_374 <= -0.025f) field_374 = -0.025f;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 6:
                {
                if (owner_348->word_174 <= 0) {
                    float packet[3];
                    for (int count = 3;count != 0;--count) {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = y_f0+10.0;
                        double centerX = x_ec+10.0;
                        spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    retire();
                    return;
                }
                advance_six(5);
                advance_phase(1);
                if (byte_184 <= 0) {
                    float packet[3];
                    for (int count = 3;count != 0;--count) {
                        packet[0] = -RF(180);
                        packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                        packet[2] = 3.0f;
                        double centerY = y_f0+10.0;
                        double centerX = x_ec+10.0;
                        spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                    }
                    retire();
                    return;
                }
                if (time_counter_144%10 == 0) {
                    float packet[3] = {
                        RF(360), 0.0f, 7.0f
                    }
                    ;
                    double centerY = y_f0+20.0;
                    double centerX = x_ec+20.0;
                    spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(40))), static_cast<float>(centerY-static_cast<double>(RF(40))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                velocity_y_f8 -= 0.5;
                double nextY = static_cast<double>(velocity_y_f8)+y_f0;
                if (!(stage_surface_height() >= nextY) || time_counter_144 < 2) {
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                    break;
                }
                owner_348->dispatch_character_wave_handle(24);
                float packet[3] = {
                    0.0f, 0.0f, 8.0f
                }
                ;
                spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                for (int count = 3;count != 0;--count) {
                    packet[0] = -RF(180);
                    packet[1] = static_cast<float>(static_cast<double>(RF(3))+5.0);
                    packet[2] = 3.0f;
                    double centerY = y_f0+10.0;
                    double centerX = x_ec+10.0;
                    spawn_unparented(910, static_cast<float>(centerX-static_cast<double>(RF(20))), static_cast<float>(centerY-static_cast<double>(RF(20))), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                retire();
                return;
                }
            case 9:
                if (owner_348->word_174 <= 0 || x_ec < -100.0 || x_ec > 1380.0f) {
                    retire();
                    return;
                }
                motion_004 . set_components(0.0f, params_340[1]);
                if (time_counter_144%20 == 0) {
                    float packet[3];
                    switch (g_battle_difficulty) {
                    case 3:
                        packet[0] = static_cast<float>(static_cast<double>(RF(10))-95.0);
                        packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f)+25.0);
                        packet[2] = 0.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        break;
                    case 2:
                        packet[0] = static_cast<float>(static_cast<double>(RF(10))-95.0);
                        packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f)+20.0);
                        packet[2] = 0.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        break;
                    case 1:
                        packet[0] = static_cast<float>(static_cast<double>(RF(6))-93.0);
                        packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f)+15.0);
                        packet[2] = 0.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        break;
                    case 0:
                        packet[0] = -90.0f;
                        packet[1] = static_cast<float>(RF(50)*static_cast<double>(0.1f)+10.0);
                        packet[2] = 0.0f;
                        spawn_unparented(910, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        break;
                    }
                    owner_348->dispatch_character_wave_handle(23);
                    publish_battle_layout_scalar(3.0f);
                }
                x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 920:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    scale_x_11c += static_cast<double>(0.6f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 15) {
                        color_a_113 -= 15;
                    } else {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                    params_340[1] *= static_cast<double>(0.95f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 < 4) {
                        retire();
                        return;
                    }
                    color_a_113 -= 4;
                    rotation_12c += field_370;
                    field_370 *= static_cast<double>(0.9f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 921:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                switch (g_battle_difficulty) {
                case 1:
                    turn_heading(0.0f, 0.3f, 100.0f);
                    break;
                case 2:
                    turn_heading(0.0f, 0.6f, 100.0f);
                    break;
                case 3:
                    turn_heading(0.0f, 1.0f, 100.0f);
                    break;
                }
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
                if (time_counter_144%5 == 0) {
                    float packet[4] = {
                        0.0f, 0.0f, 1.0f, 0.0f
                    }
                    ;
                    spawn_unparented(921, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                    packet[2] = 2.0f;
                    spawn_unparented(921, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                }
                if (time_counter_144 >= params_340[3]) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 1) {
                scale_x_11c -= static_cast<double>(0.05f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 20) {
                    retire();
                    return;
                }
                color_a_113 -= 20;
                color_b_110 -= 20;
                color_g_111 -= 20;
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += static_cast<double>(0.4f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 15) {
                    retire();
                    return;
                }
                color_a_113 -= 15;
                color_b_110 -= 15;
                color_g_111 -= 15;
            }
            if (sequence_index_13e == 3) {
                params_340[1] *= static_cast<double>(0.95f);
                field_370 *= static_cast<double>(0.995f);
                rotation_12c = field_370+rotation_12c;
                scale_x_11c += static_cast<double>(0.01f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_b_110 -= 10;
                color_g_111 -= 10;
                motion_004 . set_components(params_340[0], params_340[1]);
            }
            if (sequence_index_13e == 4) {
                advance_six(5);
                if (field_180 != 0) {
                    next_sequence_block();
                    velocity_x_f4 = 0.0f;
                    velocity_y_f8 = 1.0f;
                }
            }
            if (sequence_index_13e == 5) {
                scale_x_11c *= static_cast<double>(0.92f);
                scale_y_120 = scale_x_11c;
                if (color_a_113 <= 10) {
                    retire();
                    return;
                }
                color_a_113 -= 10;
                color_b_110 -= 10;
                color_g_111 -= 10;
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
            return;
        }
    case 930:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.1f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] = static_cast<float>(static_cast<double>(0.95f)*params_340[1]);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 5) {
                        if (color_a_113 < 3) {
                            retire();
                            return;
                        }
                        color_a_113 -= 3;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                    break;
                }
            case 1:
                if (word_364 == 0) {
                    if (color_a_113 <= 220) color_a_113 += 35;
                    else {
                        color_a_113 = 255;
                        word_364 = 1;
                    }
                }
                if (word_364 >= 1) {
                    if (color_a_113 < 4) {
                        retire();
                        return;
                    }
                    color_a_113 -= 4;
                }
                scale_x_11c -= static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                rotation_12c += field_370;
                field_370 *= static_cast<double>(0.98f);
                scale_x_11c += static_cast<double>(0.005f);
                scale_y_120 = scale_x_11c;
                break;
            case 2:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.1f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] = static_cast<float>(static_cast<double>(0.95f)*params_340[1]);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 5) {
                        if (color_a_113 < 3) {
                            retire();
                            return;
                        }
                        color_a_113 -= 3;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                    break;
                }
            case 3:
                if (time_counter_144%3 == 0) {
                    float packet[3];
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(static_cast<double>(RF(7))+3.0);
                    packet[2] = 2.0f;
                    spawn_unparented(930, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*(packet[1]*5.0)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*(packet[1]*5.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                }
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= static_cast<double>(0.96f);
                if (time_counter_144 >= 45) {
                    retire();
                    return;
                }
                MOVE();
                break;
            case 4:
                if (word_364 <= 1 && owner_348->word_174 <= 0) {
                    scale_x_11c *= 2.0;
                    scale_y_120 = static_cast<float>(2.0*scale_y_120);
                    word_364 = 2;
                    color_a_113 = 255;
                    byte_184 = 0;
                }
                if (word_364 == 0) {
                    scale_x_11c -= static_cast<double>(0.02f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 252) {
                        color_a_113 = 255;
                        word_364 = 1;
                        byte_184 = 1;
                    } else color_a_113 += 3;
                }
                if (word_364 == 1) {
                    params_340[1] = 0.1f;
                    turn_heading(0.0f, 360.0f, 100.0f);
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (field_180 != 0) {
                        scale_x_11c *= 2.0;
                        scale_y_120 *= 2.0;
                        word_364 = 2;
                        byte_184 = 0;
                    }
                    ++word_366;
                    switch (g_battle_difficulty) {
                    case 3:
                        if (word_366 >= 300) {
                            word_364 = 2;
                            scale_x_11c *= 2.0;
                            scale_y_120 = static_cast<float>(2.0*scale_y_120);
                            byte_184 = 0;
                        }
                        break;
                    case 2:
                        if (word_366 >= 240) {
                            word_364 = 2;
                            scale_x_11c *= 2.0;
                            scale_y_120 = static_cast<float>(2.0*scale_y_120);
                            byte_184 = 0;
                        }
                        break;
                    case 1:
                        if (word_366 >= 180) {
                            word_364 = 2;
                            scale_x_11c *= 2.0;
                            scale_y_120 = static_cast<float>(2.0*scale_y_120);
                            byte_184 = 0;
                        }
                        break;
                    case 0:
                        if (word_366 >= 120) {
                            word_364 = 2;
                            scale_x_11c *= 2.0;
                            scale_y_120 = static_cast<float>(2.0*scale_y_120);
                            byte_184 = 0;
                        }
                        break;
                    }
                }
                if (word_364 == 2) {
                    scale_x_11c *= static_cast<double>(0.9f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 < 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                }
                MOVE();
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 940:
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
                        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1460.0 || y_f0 < -100.0) {
                            retire();
                            return;
                        }
                        rotation_12c += 40.0;
                        if (word_364 == 0) {
                            if (owner_348->word_174 <= 0) {
                                word_364 = 1;
                                return;
                            }
                            if (time_counter_144%4 == 0) {
                                float packet[4] = {
                                    0.0f, 0.0f, 5.0f, 1.0f
                                }
                                ;
                                spawn_unparented(940, static_cast<float>(static_cast<double>(RF(100))+x_ec-50.0), static_cast<float>(static_cast<double>(RF(100))+y_f0-50.0), static_cast<unsigned char>(facing_104), 1, packet, 4);
                            }
                            advance_six(0);
                            advance_phase(0);
                            if (field_180 != 0 && ++word_366 >= 10) {
                                word_366 = 0;
                                byte_184 = 1;
                                field_180 = 0;
                            }
                            double currentY = y_f0;
                            if (!(stage_surface_height() >= currentY || x_ec < 0.0f || x_ec > 1280.0f)) break;
                            owner_348->publish_battle_layout_scalar(4.0f);
                            owner_348->dispatch_character_wave_handle(12);
                            float packet[4] = {
                                0.0f, 0.0f, 14.0f, 90.0f
                            }
                            ;
                            if (g_battle_difficulty == 1) packet[3] = 150.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 15.0f;
                            packet[3] = 1.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 16.0f;
                            packet[3] = 1.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 4.0f;
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RF(40))+(index*60.0-20.0));
                                packet[1] = static_cast<float>(static_cast<double>(RF(20))+10.0);
                                spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            }
                            {
                                retire();
                                return;
                            }
                        } else {
                            byte_184 = 0;
                            if (color_a_113 >= 6) {
                                scale_x_11c *= static_cast<double>(0.99f);
                                scale_y_120 = scale_x_11c;
                                color_a_113 -= 6;
                                color_g_111 -= 5;
                                color_b_110 -= 5;
                            } else {
                                retire();
                                return;
                            }
                            break;
                        }
                    }
                case 1:
                    {
                        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1460.0 || y_f0 < -100.0) {
                            retire();
                            return;
                        }
                        rotation_12c += 40.0;
                        if (word_364 == 0) {
                            if (owner_348->word_174 <= 0) {
                                word_364 = 1;
                                return;
                            }
                            if (time_counter_144%4 == 0) {
                                float packet[4] = {
                                    0.0f, 0.0f, 5.0f, 1.0f
                                }
                                ;
                                spawn_unparented(940, static_cast<float>(static_cast<double>(RF(200))+x_ec-100.0), static_cast<float>(static_cast<double>(RF(200))+y_f0-100.0), static_cast<unsigned char>(facing_104), 1, packet, 4);
                            }
                            advance_six(0);
                            advance_phase(0);
                            if (field_180 != 0 && ++word_366 >= 10) {
                                word_366 = 0;
                                byte_184 = 1;
                                field_180 = 0;
                            }
                            double currentY = y_f0;
                            if (!(stage_surface_height() >= currentY || x_ec < 0.0f || x_ec > 1280.0f)) break;
                            owner_348->publish_battle_layout_scalar(4.0f);
                            owner_348->dispatch_character_wave_handle(12);
                            float packet[4] = {
                                0.0f, 0.0f, 14.0f, 180.0f
                            }
                            ;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 15.0f;
                            packet[3] = 1.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 16.0f;
                            packet[3] = 1.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 4.0f;
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RF(40))+(index*60.0-20.0));
                                packet[1] = static_cast<float>(static_cast<double>(RF(20))+10.0);
                                spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            }
                            {
                                retire();
                                return;
                            }
                        } else {
                            byte_184 = 0;
                            if (color_a_113 >= 6) {
                                scale_x_11c *= static_cast<double>(0.99f);
                                scale_y_120 = scale_x_11c;
                                color_a_113 -= 6;
                                color_g_111 -= 5;
                                color_b_110 -= 5;
                            } else {
                                retire();
                                return;
                            }
                            break;
                        }
                    }
                case 2:
                    {
                        if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1460.0 || y_f0 < -100.0) {
                            retire();
                            return;
                        }
                        rotation_12c += 40.0;
                        if (word_364 == 0) {
                            if (owner_348->word_174 <= 0) {
                                word_364 = 1;
                                return;
                            }
                            if (time_counter_144%4 == 0) {
                                float packet[4] = {
                                    0.0f, 0.0f, 5.0f, 1.0f
                                }
                                ;
                                spawn_unparented(940, static_cast<float>(static_cast<double>(RF(300))+x_ec-150.0), static_cast<float>(static_cast<double>(RF(300))+y_f0-150.0), static_cast<unsigned char>(facing_104), 1, packet, 4);
                            }
                            advance_six(0);
                            advance_phase(0);
                            if (field_180 != 0 && ++word_366 >= 10) {
                                word_366 = 0;
                                byte_184 = 1;
                                field_180 = 0;
                            }
                            double currentY = y_f0;
                            if (!(stage_surface_height() >= currentY || x_ec < 0.0f || x_ec > 1280.0f)) break;
                            owner_348->publish_battle_layout_scalar(4.0f);
                            owner_348->dispatch_character_wave_handle(12);
                            float packet[4] = {
                                0.0f, 0.0f, 14.0f, 210.0f
                            }
                            ;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 15.0f;
                            packet[3] = 1.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 16.0f;
                            packet[3] = 1.0f;
                            spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            packet[2] = 4.0f;
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(static_cast<double>(RF(40))+(index*60.0-20.0));
                                packet[1] = static_cast<float>(static_cast<double>(RF(20))+10.0);
                                spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 4);
                            }
                            {
                                retire();
                                return;
                            }
                        } else {
                            byte_184 = 0;
                            if (color_a_113 >= 6) {
                                scale_x_11c *= static_cast<double>(0.99f);
                                scale_y_120 = scale_x_11c;
                                color_a_113 -= 6;
                                color_g_111 -= 5;
                                color_b_110 -= 5;
                            } else {
                                retire();
                                return;
                            }
                            break;
                        }
                    }
                case 3:
                    scale_x_11c += static_cast<double>(0.4f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 15) {
                        retire();
                        return;
                    }
                    color_a_113 -= 15;
                    color_b_110 -= 15;
                    color_g_111 -= 15;
                    break;
                case 4:
                    params_340[1] *= static_cast<double>(0.85f);
                    field_370 *= static_cast<double>(0.995f);
                    rotation_12c = field_370+rotation_12c;
                    scale_x_11c += static_cast<double>(0.01f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    break;
                case 5:
                    params_340[1] *= static_cast<double>(0.85f);
                    field_370 *= static_cast<double>(0.995f);
                    rotation_12c = field_370+rotation_12c;
                    scale_x_11c += static_cast<double>(0.01f);
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 <= 10) {
                        retire();
                        return;
                    }
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                    velocity_y_f8 -= static_cast<double>(0.1f);
                    break;
                case 6:
                    {
                        params_340[1] -= 0.25;
                        if (params_340[1] <= 1.0f) params_340[1] = 1.0f;
                        motion_004 . set_components(params_340[0], params_340[1]);
                        if (params_340[1] <= 6.0f) {
                            if (color_g_111 >= 15) {
                                color_g_111 -= 15;
                                color_b_110 -= 15;
                            } else {
                                color_g_111 = 0;
                                color_b_110 = 0;
                                if (color_a_113 < 15) {
                                    retire();
                                    return;
                                }
                                color_a_113 -= 15;
                            }
                        }
                        break;
                    }
                case 7:
                    {
                        if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 751) {
                            retire();
                            return;
                        }
                        scale_x_11c += static_cast<double>(0.005f);
                        scale_y_120 = scale_x_11c;
                        x_ec = owner_348->x_ec-10*owner_348->facing_104;
                        y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                        if (time_counter_144%2 == 0) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<double>(RF(200))+50.0);
                            packet[2] = 10.0f;
                            spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        switch (g_battle_difficulty) {
                        case 0:
                            if (time_counter_144%4 == 0) {
                                float packet[3];
                                for (float index = 0.0f;index < 3.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(index*120.0+field_370);
                                    packet[1] = 30.0f;
                                    packet[2] = 17.0f;
                                    spawn_parented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                field_370 += 3.0;
                            }
                            break;
                        case 1:
                            if (time_counter_144%4 == 0) {
                                float packet[3];
                                for (float index = 0.0f;index < 4.0f;index += 1.0) {
                                    packet[0] = static_cast<float>(index*90.0+field_370);
                                    packet[1] = 30.0f;
                                    packet[2] = 17.0f;
                                    spawn_parented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                                }
                                field_370 += 3.0;
                            }
                            break;
                        }
                        if (time_counter_144%8 == 0) {
                            float packet[3] = {
                                RF(360), 15.0f, 11.0f
                            }
                            ;
                            spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        if (owner_348->sequence_index_13e != 2 || owner_348->frame_index_140 < 1) break;
                        float packet[3];
                        packet[1] = 7.0f;
                        packet[2] = 0.0f;
                        float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                        packet[0] = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                        spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        owner_348->dispatch_character_wave_handle(17);
                        {
                            retire();
                            return;
                        }
                    }
                case 8:
                    {
                        if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 751) {
                            retire();
                            return;
                        }
                        scale_x_11c += static_cast<double>(0.005f);
                        scale_y_120 = scale_x_11c;
                        x_ec = owner_348->x_ec-10*owner_348->facing_104;
                        y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                        if (time_counter_144%2 == 0) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<double>(RF(300))+200.0);
                            packet[2] = 10.0f;
                            spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        if (time_counter_144%4 == 0) {
                            float packet[3];
                            for (float index = 0.0f;index < 5.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*72.0+field_370);
                                packet[1] = 30.0f;
                                packet[2] = 17.0f;
                                spawn_parented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            field_370 += 3.0;
                        }
                        if (time_counter_144%8 == 0) {
                            float packet[3] = {
                                RF(360), 15.0f, 11.0f
                            }
                            ;
                            spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        if (owner_348->sequence_index_13e != 2 || owner_348->frame_index_140 < 1) break;
                        float packet[3];
                        packet[1] = 8.5f;
                        packet[2] = 1.0f;
                        float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                        packet[0] = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                        spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        owner_348->dispatch_character_wave_handle(17);
                        {
                            retire();
                            return;
                        }
                    }
                case 9:
                    {
                        if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 751) {
                            retire();
                            return;
                        }
                        scale_x_11c += static_cast<double>(0.005f);
                        scale_y_120 = scale_x_11c;
                        x_ec = owner_348->x_ec-10*owner_348->facing_104;
                        y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                        if (time_counter_144%2 == 0) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<double>(RF(200))+50.0);
                            packet[2] = 10.0f;
                            spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        if (time_counter_144%4 == 0) {
                            float packet[3];
                            for (float index = 0.0f;index < 6.0f;index += 1.0) {
                                packet[0] = static_cast<float>(index*60.0+field_370);
                                packet[1] = 30.0f;
                                packet[2] = 17.0f;
                                spawn_parented(940, static_cast<float>(lookup_orientation_cosine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)*static_cast<double>(facing_104)+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(180.0-packet[0]))*(packet[1]*60.0)+y_f0), static_cast<unsigned char>(facing_104), 1, packet, 3);
                            }
                            field_370 += 3.0;
                        }
                        if (time_counter_144%8 == 0) {
                            float packet[3] = {
                                RF(360), 15.0f, 11.0f
                            }
                            ;
                            spawn_parented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        }
                        if (owner_348->sequence_index_13e != 2 || owner_348->frame_index_140 < 1) break;
                        float packet[3];
                        packet[1] = 10.0f;
                        packet[2] = 2.0f;
                        float dx = static_cast<float>((target_170->x_ec-static_cast<double>(x_ec))*facing_104);
                        packet[0] = -atan2_degrees(static_cast<float>(target_170->y_f0+100.0-y_f0), dx);
                        spawn_unparented(940, x_ec, y_f0, static_cast<unsigned char>(facing_104), 1, packet, 3);
                        owner_348->dispatch_character_wave_handle(17);
                        {
                            retire();
                            return;
                        }
                    }
                case 10:
                    {
                        if (!related_34c) {
                            retire();
                            return;
                        }
                        params_340[1] *= static_cast<double>(0.9f);
                        double x = lookup_orientation_cosine_quantized_abs(params_340[0]);
                        params_340 = params_340;
                        x_ec = static_cast<float>(x*params_340[1]+related_34c->x_ec);
                        y_f0 = static_cast<float>(lookup_orientation_sine_quantized_abs(params_340[0])*params_340[1]+related_34c->y_f0);
                        if (color_g_111 >= 20) {
                            color_g_111 -= 20;
                            color_b_110 -= 20;
                        } else {
                            if (color_a_113 >= 20) {
                                color_a_113 -= 20;
                            } else {
                                retire();
                                return;
                            }
                        }
                        break;
                    }
                case 11:
                    {
                        if (!related_34c) {
                            retire();
                            return;
                        }
                        motion_004 . set_components(params_340[0], params_340[1]);
                        field_370 = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+field_370);
                        field_374 += velocity_y_f8;
                        x_ec = related_34c->x_ec+field_370;
                        y_f0 = related_34c->y_f0+field_374;
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        scale_x_11c += static_cast<double>(0.1f);
                        if (color_g_111 >= 30) {
                            color_g_111 -= 30;
                            color_b_110 -= 30;
                        } else {
                            if (color_a_113 >= 20) {
                                color_a_113 -= 20;
                            } else {
                                retire();
                                return;
                            }
                        }
                        break;
                    }
                case 12:
                    scale_x_11c -= static_cast<double>(0.05f);
                    scale_y_120 = scale_x_11c;
                    if (color_g_111 >= 128) {
                        color_g_111 += 128;
                        color_b_110 += 128;
                    } else {
                        color_g_111 = 0;
                        color_b_110 = 0;
                        if (color_a_113 < 80) {
                            retire();
                            return;
                        }
                        color_a_113 -= 80;
                    }
                    break;
                case 13:
                    scale_x_11c += 0.5;
                    scale_y_120 = scale_x_11c;
                    if (color_g_111 >= 30) {
                        color_g_111 -= 30;
                        color_b_110 -= 30;
                    } else {
                        color_g_111 = 0;
                        color_b_110 = 0;
                        if (color_a_113 < 30) {
                            retire();
                            return;
                        }
                        color_a_113 -= 30;
                    }
                    break;
                case 14:
                    if (owner_348->word_174 <= 0) word_364 = 1;
                    if (word_364 == 0) {
                        if (velocity_y_f8 > 0.0f) velocity_y_f8 = 0.0f;
                        scale_x_11c = static_cast<float>(field_370+static_cast<double>(0.005f)+scale_x_11c);
                        scale_y_120 = scale_x_11c;
                        field_370 *= static_cast<double>(0.85f);
                        publish_bounds_descriptor(static_cast<int>(-130.0*scale_x_11c), static_cast<int>(130.0*scale_y_120), static_cast<int>(scale_x_11c*130.0), static_cast<int>(scale_y_120*-130.0), 0, 0, 0);
                        advance_six(0);
                        advance_phase(0);
                        if (field_180 != 0 && ++word_366 >= 5) {
                            word_366 = 0;
                            field_180 = 0;
                            byte_184 = 1;
                        }
                        if (time_counter_144 >= params_340[3]) word_364 = 1;
                    } else {
                        byte_184 = 0;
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
                case 15:
                    scale_x_11c += 0.75;
                    scale_y_120 = scale_x_11c;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                case 16:
                    if (word_364 == 0) {
                        scale_x_11c += field_370;
                        scale_y_120 = scale_x_11c;
                        field_370 *= static_cast<double>(0.9f);
                        if (color_a_113 >= 245) color_a_113 += 10;
                        else {
                            color_a_113 = 255;
                            word_364 = 1;
                        }
                    } else {
                        scale_x_11c += static_cast<double>(0.005f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                case 17:
                    if (word_364 == 0) {
                        if (collision != 0 || owner_348->word_174 <= 0 || !related_34c || time_counter_144 >= 55) {
                            word_364 = 1;
                            scale_x_11c += scale_x_11c;
                            scale_y_120 = scale_x_11c;
                            velocity_x_f4 = 0.0f;
                            velocity_y_f8 = 0.0f;
                            byte_184 = 0;
                        }
                    } else {
                        scale_x_11c *= static_cast<double>(0.9f);
                        scale_y_120 = scale_x_11c;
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
                case 18:
                    rotation_12c -= 20.0;
                    if (word_364 == 0) {
                        if (owner_348->word_174 <= 0 || owner_348->action_id_13c != 751) word_364 = 2;
                        scale_x_11c += static_cast<double>(0.1f);
                        if (scale_x_11c >= 1.0f) scale_x_11c = 1.0f;
                        scale_y_120 = scale_x_11c;
                        x_ec = owner_348->x_ec-10*owner_348->facing_104;
                        y_f0 = static_cast<float>(owner_348->y_f0+250.0);
                        if (owner_348->sequence_index_13e == 2 && owner_348->frame_index_140 >= 1) word_364 = 1;
                    }
                    if (word_364 == 1) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (word_364 == 2) {
                        scale_x_11c += static_cast<double>(0.1f);
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
                MOVE();
                if (advance_frame()) {
                    retire();
                    return;
                }
                return;
            }
        }
    case 980:
        {
            update_ping_pong_motion();
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 998:
        {
            rotation_12c += 5.0;
            if (sequence_index_13e == 0) {
                if (owner_348->action_id_13c > 153 && owner_348->action_id_13c < 158) {
                    x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+60.0);
                }
                if (owner_348->action_id_13c > 149 && owner_348->action_id_13c < 154) {
                    x_ec = static_cast<float>(static_cast<double>(57*facing_104)+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+94.0);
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
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    case 999:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.1f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] = static_cast<float>(static_cast<double>(0.95f)*params_340[1]);
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 5) {
                        if (color_a_113 < 3) {
                            retire();
                            return;
                        }
                        color_a_113 -= 3;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                }
                break;
            case 1:
                {
                    rotation_12c += field_370;
                    field_374 += static_cast<double>(0.1f);
                    field_370 *= static_cast<double>(0.95f);
                    scale_x_11c += static_cast<double>(0.005f);
                    scale_y_120 = scale_x_11c;
                    params_340[1] = static_cast<float>(static_cast<double>(0.95f)*params_340[1]);
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    velocity_y_f8 = field_374+velocity_y_f8;
                    if (time_counter_144 >= 2) {
                        if (color_a_113 < 12) {
                            retire();
                            return;
                        }
                        color_a_113 -= 12;
                    }
                    x_ec = static_cast<float>(static_cast<double>(facing_104)*velocity_x_f4+x_ec);
                    y_f0 += velocity_y_f8;
                }
                break;
            }
            if (advance_frame()) {
                retire();
                return;
            }
            return;
        }
    default:
        advance_frame();
        return;
    }
}
}
