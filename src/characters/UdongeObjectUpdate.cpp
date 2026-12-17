// JP1.06a UdongeObject primary-vtable +0x28 action-state update (0x005D46C0).
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "characters/UdongeObjectUpdate.hpp"

namespace th105 {

#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define RF(n) static_cast<float>(R(n))

void UdongeObjectUpdateView::update_action_state()
{
    int count;
    switch (action_id_13c) {
    case 800:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 0, 3)) {
                        retire();
                        return;
                    }
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 3.0f) params_340[1] = 3.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    advance_phase(2);
                    if (time_counter_144 > 120 || field_180 != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented(800, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 1:
                scale_x_11c -= 0.1f;
                scale_y_120 -= 0.1f;
                break;
            case 2:
                {
                    scale_x_11c -= 0.01f;
                    scale_y_120 -= 0.01f;
                    if (scale_x_11c < 0.5 || time_counter_144 > 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x_11c <= 0.0 || color_a_113 <= 0) {
                        retire();
                        return;
                    }
                                        params_340[1] -= 1.25;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    facing_104 = related_34c->facing_104;
                                        x_ec = static_cast<float>(related_34c->facing_104*related_34c->velocity_x_f4+related_34c->x_ec);
                    y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
                    rotation_12c = related_34c->rotation_12c;
                    color_a_113 = related_34c->color_a_113;
                    break;
                }
            case 4:
                {
                    if (owner_348->word_7ae > 0) {
                        byte_184 = 1;
                        if (emit_repeated(0, 0, 3)) {
                            retire();
                            return;
                        }
                        if (color_a_113 < 245) color_a_113 += 10;
                        else color_a_113 = 255;
                    } else {
                        byte_184 = 0;
                        if (emit_repeated(0, 0, 0)) {
                            retire();
                            return;
                        }
                        if (color_a_113 > 138) color_a_113 -= 10;
                        else color_a_113 = 128;
                    }
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 3.0f) params_340[1] = 3.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 > 120 || field_180 != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented(800, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0) {
                if (frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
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
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0) replace_secondary(991, 15.0f, 10, 1, 2);
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                params_340[1] += 0.5;
                turn_heading(0.0f, 0.2f, 100.0f);
                                rotation_12c = params_340[0];
                motion_004 . set_components(params_340[0], params_340[1]);
                if (time_counter_144%4 == 0) {
                    float trail[3] = {
                        rotation_12c, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, trail, 3);
                }
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_six(0);
                if (field_180 != 0 || time_counter_144 >= 180) {
                    owner_348->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 1) {
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 4;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_180 != 0 && byte_184 > 0) {
                        if (++word_364 > 5) {
                            word_364 = 0;
                            field_180 = 0;
                        }
                    }
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += field_370;
                field_370 *= 0.85f;
                if (field_370 <= 0.02f) field_370 = 0.02f;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
                    if (color_a_113 >= 8) {
                        color_a_113 -= 8;
                    } else {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 3) {
                scale_x_11c += 0.04f;
                scale_y_120 += 0.04f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 4) {
                scale_x_11c += 0.01f;
                scale_y_120 += 0.01f;
                if (color_a_113 >= 40) {
                    color_a_113 -= 40;
                    color_b_110 -= 40;
                    color_g_111 -= 40;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 5) {
                rotation_12c = field_370+rotation_12c;
                field_370 *= 0.9f;
                scale_x_11c += field_374;
                scale_y_120 = scale_x_11c;
                field_374 *= 0.95f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 6) {
                rotation_12c -= field_370;
                field_370 = 0.95f*field_370;
                scale_x_11c += field_374;
                scale_y_120 = scale_x_11c;
                field_374 = 0.85f*field_374;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 7) {
                if (emit_repeated(0, 3, 5)) {
                    retire();
                    return;
                }
                params_340[1] += 0.25;
                turn_heading(0.0f, 1.0f, 100.0f);
                                rotation_12c = params_340[0];
                motion_004 . set_components(params_340[0], params_340[1]);
                if (time_counter_144%4 == 0) {
                    float trail[3] = {
                        rotation_12c, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, trail, 3);
                }
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_six(0);
                if (field_180 != 0 || time_counter_144 >= 180) {
                    owner_348->dispatch_character_wave_handle(2);
                    float packet[3] = {
                        0.0f, 0.0f, 12.0f
                    }
                    ;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 11.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 8) {
                if (owner_348->word_7ae > 0) {
                    byte_184 = 1;
                    if (emit_repeated(0, 1, 4)) {
                        retire();
                        return;
                    }
                    if (color_a_113 < 245) color_a_113 += 10;
                    else color_a_113 = 255;
                    if (time_counter_144%4 == 0) {
                        float trail[3] = {
                            rotation_12c, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, trail, 3);
                    }
                } else {
                    byte_184 = 0;
                    if (emit_repeated(0, 0, 0)) {
                        retire();
                        return;
                    }
                    if (color_a_113 > 138) color_a_113 -= 10;
                    else color_a_113 = 128;
                }
                params_340[1] += 0.5;
                turn_heading(0.0f, 0.2f, 100.0f);
                                rotation_12c = params_340[0];
                motion_004 . set_components(params_340[0], params_340[1]);
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_six(0);
                if (field_180 != 0 || time_counter_144 >= 180) {
                    owner_348->dispatch_character_wave_handle(4);
                    float packet[3] = {
                        0.0f, 0.0f, 10.0f
                    }
                    ;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 9) {
                if (owner_348->word_7ae > 0) {
                    byte_184 = 1;
                    if (emit_repeated(0, 1, 4)) {
                        retire();
                        return;
                    }
                    if (color_a_113 < 245) color_a_113 += 10;
                    else color_a_113 = 255;
                    if (time_counter_144%4 == 0) {
                        float trail[3] = {
                            rotation_12c, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, trail, 3);
                    }
                } else {
                    byte_184 = 0;
                    if (emit_repeated(0, 0, 0)) {
                        retire();
                        return;
                    }
                    if (color_a_113 > 138) color_a_113 -= 10;
                    else color_a_113 = 128;
                }
                params_340[1] += 0.25;
                turn_heading(0.0f, 1.0f, 100.0f);
                                rotation_12c = params_340[0];
                motion_004 . set_components(params_340[0], params_340[1]);
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_six(0);
                if (field_180 != 0 || time_counter_144 >= 180) {
                    owner_348->dispatch_character_wave_handle(2);
                    float packet[3] = {
                        0.0f, 0.0f, 12.0f
                    }
                    ;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 11.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 5.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    packet[2] = 6.0f;
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 10) {
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 4;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    if (field_180 == 6) {
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (field_180 != 0 && byte_184 > 0) {
                        if (++word_364 > 5) {
                            word_364 = 0;
                            field_180 = 0;
                        }
                    }
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (sequence_index_13e == 11) {
                if (time_counter_144 == 5 || time_counter_144 == 10) {
                    float packet[3] = {
                        0.0f, 0.0f, 12.0f
                    }
                    ;
                    spawn_unparented(801, static_cast<float>((x_ec+80.0)-RF(160)), static_cast<float>((y_f0+80.0)-RF(160)), facing_104, 1, packet, 3);
                }
                if (time_counter_144 == 10) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 12) {
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 3;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_180 != 0 && byte_184 > 0) {
                        if (++word_364 > 5) {
                            word_364 = 0;
                            field_180 = 0;
                        }
                    }
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 802:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e <= 1) {
                                                if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                    for (int offset = 80;offset < 305;offset += 15) emit_effect(201, static_cast<float>(RF(15)+(offset*facing_104+static_cast<double>(x_ec))), static_cast<float>(RF(60)+y_f0), facing_104, 1);
                    {
                        retire();
                        return;
                    }
                }
                if (owner_348->action_id_13c == 412) {
                    x_ec = owner_348->x_ec;
                    y_f0 = owner_348->y_f0;
                    advance_six(0);
                    if (sequence_index_13e == 1 && time_counter_144 >= 15) {
                        next_sequence_block();
                        return;
                    }
                } else {
                    _ReadWriteBarrier(); // TRANSITIONAL: the barrier becomes this successor's only head-merge DAG head, so case 802 keeps both receiver moves (docs/UDONGE_OBJECT_UPDATE_2026_10_28.md).
                    select_sequence(2);
                    return;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
            return;
        }
    case 810:
        {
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
                    turn_heading(0.0f, 0.4f, 100.0f);
                                        rotation_12c = params_340[0];
                    if (time_counter_144 == 0 || time_counter_144 == 5 || time_counter_144 == 10) {
                        float packet[3] = {
                            params_340[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_340[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(810, static_cast<float>(x_ec-lookup_orientation_cosine_quantized_abs(-params_340[0])*static_cast<float>(35*facing_104)), static_cast<float>(y_f0-lookup_orientation_sine_quantized_abs(-params_340[0])*35.0), facing_104, 1, packet, 3);
                    }
                    params_340[1] += 0.5;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (field_180 != 0 || time_counter_144 >= 179) {
                        owner_348->dispatch_character_wave_handle(6);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 8; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        packet[2] = 6.0f;
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 7.0f;
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 4;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_180 != 0) {
                        if (field_180 == 4 || field_180 == 8) word_364 = 5;
                        if (byte_184 > 0 && ++word_364 > 5) {
                            word_364 = 0;
                            field_180 = 0;
                        }
                    }
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 >= 15) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    // Both writes are present at5D68A2/5D68AE; do not silently repair the target's overwrite.
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                rotation_12c = field_370+rotation_12c;
                field_370 *= 0.9f;
                scale_x_11c += field_374;
                scale_y_120 = scale_x_11c;
                field_374 *= 0.95f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                rotation_12c -= field_370;
                field_370 *= 0.95f;
                scale_x_11c += field_374;
                scale_y_120 = scale_x_11c;
                field_374 *= 0.85f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0) {
                if (frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            }
            return;
        }
    case 811:
        {
            if (field_180 == 5) {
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
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 2.0f) params_340[1] = 2.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (field_180 != 0) {
                        owner_348->dispatch_character_wave_handle(16);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 2.0f;
                        spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 3);
                        {
                            retire();
                            return;
                        }
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_340[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 5.0f;
                        spawn_unparented(811, static_cast<float>(x_ec-lookup_orientation_cosine_quantized_abs(-params_340[0])*static_cast<float>(35*facing_104)), static_cast<float>(y_f0-lookup_orientation_sine_quantized_abs(-params_340[0])*35.0), facing_104, 1, packet, 3);
                    }
                    if (time_counter_144 >= 30) {
                        float packet[4];
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        packet[2] = 2.0f;
                        spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 6.0f;
                        spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 7.0f;
                        float base_angle = RF(360);
                        float index = 0.0f;
                        do {
                            packet[0] = static_cast<float>(RF(40)+static_cast<double>(base_angle)+index*45.0);
                            packet[1] = static_cast<float>(RF(150)*static_cast<double>(0.1f)+20.0);
                            packet[3] = static_cast<float>(index+index+10.0);
                            spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 4);
                            index += 1.0;
                        } while (index < 8.0f);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
            case 6:
                scale_x_11c *= 0.99f;
                scale_y_120 = scale_x_11c;
                if (frame_index_140 >= 1) {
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
            case 2:
                scale_x_11c += 0.3f;
                scale_y_120 += 0.3f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 4) {
                    retire();
                    return;
                }
                break;
            case 5:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 7:
                {
                                        params_340[1] *= 0.9f;
                    if (params_340[1] < 0.0f) params_340[1] = 0.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    params_340[3] -= 1.0;
                    if (params_340[3] <= 0.0f) {
                        owner_348->dispatch_character_wave_handle(16);
                        float packet[3];
                        packet[0] = 0.0f;
                        packet[1] = 0.0f;
                        if (owner_348->byte_608 <= 1) packet[2] = 8.0f;
                        else if (owner_348->byte_608 <= 3) packet[2] = 10.0f;
                        else packet[2] = 11.0f;
                        spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 9.0f;
                        for (count = 0; count < 4; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(RF(10)+10.0);
                            spawn_unparented(811, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 8:
            case 10:
            case 11:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 1;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = 0.1f*(time_counter_144%2);
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        next_sequence_frame();
                        return;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 9:
                {
                                        params_340[1] -= 1.0;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 >= 5) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 812:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (emit_repeated(0, 3, 8)) {
                        retire();
                        return;
                    }
                    if (time_counter_144 == 0 || time_counter_144 == 5 || time_counter_144 == 10) {
                        float packet[3] = {
                            params_340[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(810, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(rotation_12c+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 7.0f;
                        spawn_unparented(812, static_cast<float>(x_ec-lookup_orientation_cosine_quantized_abs(-params_340[0])*static_cast<float>(35*facing_104)), static_cast<float>(y_f0-lookup_orientation_sine_quantized_abs(-params_340[0])*35.0), facing_104, 1, packet, 3);
                    }
                    rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
                                        params_340[1] *= 0.95f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 < 45 && field_180 == 0) {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                        if (field_180 == 6) {
                            field_180 = 0;
                            ++byte_184;
                        }
                    } else {
                        owner_348->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 2.0f
                        }
                        ;
                        spawn_unparented(812, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 6.0f;
                        spawn_unparented(812, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 1.0f;
                        float count = static_cast<float>(owner_348->byte_60c+8.0);
                        for (float index = 0.0f; index < count; index += 1.0f) {
                            packet[0] = static_cast<float>(RF(40)+index*360.0/count);
                            packet[1] = static_cast<float>(RF(20)*static_cast<double>(0.1f)+8.0);
                            spawn_unparented(812, x_ec, y_f0, facing_104, 1, packet, 3);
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
                    if (emit_repeated(0, 0, 4)) {
                        retire();
                        return;
                    }
                    velocity_y_f8 -= 0.5;
                    rotation_12c = -atan2_degrees(velocity_y_f8, velocity_x_f4);
                                        double next_y = static_cast<double>(y_f0)+velocity_y_f8;
                    if (!(stage_surface_height() >= next_y) && field_180 == 0) {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                    } else {
                        owner_348->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(812, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 6.0f;
                        spawn_unparented(812, x_ec, y_f0, facing_104, 1, packet, 3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 2:
                if (frame_index_140 == 0) {
                    float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                    scale_x_11c = static_cast<float>(variation+1.0);
                    scale_y_120 = scale_x_11c;
                    if (field_180 == 6) {
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (field_180 != 0 && byte_184 > 0 && ++word_364 > 5) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 3:
                if (frame_index_140 == 0) {
                    float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                    scale_x_11c = static_cast<float>(variation+1.0);
                    scale_y_120 = scale_x_11c;
                    if (field_180 == 6) {
                        field_180 = 0;
                        ++byte_184;
                    }
                    if (field_180 != 0 && byte_184 > 0 && ++word_364 > 5) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                scale_x_11c += 0.2f;
                scale_y_120 += 0.2f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                        color_b_110 -= 10;
                        color_g_111 -= 10;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 815:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e <= 3) {
                                if (owner_348->action_id_13c == 520) {
                    x_ec = static_cast<float>(60*facing_104+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+108.0);
                }
                if (owner_348->action_id_13c == 521) {
                    x_ec = static_cast<float>(20*facing_104+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+145.0);
                }
            }
            if (sequence_index_13e <= 1) {
                                                if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150) {
                    for (count = 0;count < 40;++count) emit_effect(201, static_cast<float>(RF(15)+(static_cast<double>(30*count*facing_104)+x_ec)), y_f0, facing_104, 1);
                    {
                        retire();
                        return;
                    }
                }
                rotation_12c = params_340[1]+rotation_12c;
                                if (owner_348->action_id_13c != 520 && owner_348->action_id_13c != 521) {
                    select_sequence(2);
                    return;
                }
                if (field_180 == 6) {
                    field_180 = 0;
                    ++byte_184;
                }
                if (field_180 != 0 && ++word_364 > 3) {
                    word_364 = 0;
                    field_180 = 0;
                }
                if (time_counter_144 >= 30 || byte_184 <= 0) {
                    next_sequence_block();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (related_34c) {
                    if (related_34c->sequence_index_13e == 2) {
                        retire();
                        return;
                    }
                } else {
                    retire();
                    return;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) retire();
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
                    if (frame_index_140 == 0) {
                        if ((owner_348->action_id_13c == 525 || owner_348->action_id_13c == 526) && owner_348->sequence_index_13e <= 1) {
                            x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                        } else if ((owner_348->action_id_13c == 527 || owner_348->action_id_13c == 528) && owner_348->sequence_index_13e <= 1) {
                            x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+140.0);
                        } else {
                            next_sequence_frame();
                            return;
                        }
                        if (params_340[1] == 0.0f) rotation_12c = owner_348->field_7b0;
                        else rotation_12c = -owner_348->field_7b0;
                        if (owner_348->action_id_13c == 525 || owner_348->action_id_13c == 526) {
                            x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                        }
                        if (owner_348->action_id_13c == 527 || owner_348->action_id_13c == 528) {
                            x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+140.0);
                        }
                        scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(10*time_counter_144))*0.5+static_cast<double>(0.6f));
                    } else {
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
                }
            case 1:
                {
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    if (field_180 != 0 && ++word_364 >= 3) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                    if (time_counter_144%5 == 0) {
                        float packet[3] = { RF(360), 0.0f, 2.0f };
                        spawn_unparented(816, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (byte_184 <= 0 || time_counter_144 >= 30 || owner_348->action_id_13c < 525 || owner_348->action_id_13c > 528) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                rotation_12c += 20.0;
                scale_x_11c += 0.1f;
                scale_y_120 += 0.1f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_b_110 -= 20;
                    break;
                }
                retire();
                return;
            case 3:
                {
                    if ((owner_348->action_id_13c == 525 || owner_348->action_id_13c == 526) && owner_348->sequence_index_13e == 2) {
                        x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                        break;
                    }
                    if ((owner_348->action_id_13c != 527 && owner_348->action_id_13c != 528) || owner_348->sequence_index_13e != 2) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+140.0);
                    break;
                }
            case 4:
                {
                    if ((owner_348->action_id_13c == 525 || owner_348->action_id_13c == 526) && owner_348->sequence_index_13e <= 1) {
                        x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                    }
                    if ((owner_348->action_id_13c == 527 || owner_348->action_id_13c == 528) && owner_348->sequence_index_13e <= 1) {
                        x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+140.0);
                    }
                    rotation_12c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(3*time_counter_144))*(params_340[1]*owner_348->field_7b0));
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                        break;
                    }
                    retire();
                    return;
                }
            }
            if (advance_frame()) retire();
            return;
        }
    case 817:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                rotation_12c += 6.0;
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 3, 8)) {
                        retire();
                        return;
                    }
                    publish_bounds_descriptor(-20, static_cast<int>(scale_x_11c*50.0), 20, static_cast<int>(scale_x_11c*-50.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
                    scale_x_11c += 0.03f;
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144%10 == 0) {
                        float packet[4] = {
                            params_340[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        if (owner_348->byte_60d >= 4) packet[2] = 3.0f;
                        spawn_unparented(817, x_ec, y_f0, facing_104, 1, packet, 4);
                    }
                    advance_six(0);
                    advance_phase(3);
                    if (field_180 != 0) next_sequence_frame();
                }
                if (frame_index_140 == 1) {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
            }
            if (sequence_index_13e == 1) {
                rotation_12c += 6.0;
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 3, 8)) {
                        retire();
                        return;
                    }
                    publish_bounds_descriptor(static_cast<int>(scale_x_11c*-20.0), static_cast<int>(scale_x_11c*50.0), static_cast<int>(scale_x_11c*20.0), static_cast<int>(scale_x_11c*-50.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
                    scale_x_11c += 0.05f;
                    scale_y_120 = scale_x_11c;
                    if (time_counter_144%5 == 0) {
                        float packet[4] = {
                            params_340[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        if (owner_348->byte_60d >= 4) packet[2] = 3.0f;
                        spawn_unparented(817, x_ec, y_f0, facing_104, 1, packet, 4);
                    }
                    advance_six(0);
                    if (field_180 != 0) {
                        if (byte_184 <= 0) {
                            next_sequence_frame();
                        } else {
                            if (++word_364 > 6) {
                                word_364 = 0;
                                field_180 = 0;
                            }
                        }
                    }
                }
                if (frame_index_140 == 1) {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1580.0f || x_ec < -300.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
            }
            if (sequence_index_13e == 2) {
                motion_004 . set_components(params_340[0], params_340[1]);
                scale_x_11c += 0.1f;
                scale_y_120 += 0.1f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                rotation_12c += 6.0;
                if (frame_index_140 == 0) {
                    if (emit_repeated(0, 0, 0)) {
                        retire();
                        return;
                    }
                    publish_bounds_descriptor(-20, static_cast<int>(scale_x_11c*50.0), 20, static_cast<int>(scale_x_11c*-50.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
                    scale_x_11c += 0.03f;
                    scale_y_120 = scale_x_11c;
                    advance_six(0);
                    if (field_180 != 0 || time_counter_144 >= 30) {
                        next_sequence_frame();
                        byte_184 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                                        scale_x_11c += 0.03f;
                    scale_y_120 = scale_x_11c;
                    params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                    retire();
                    return;
                }
                motion_004 . set_components(params_340[0], params_340[1]);
            }
            {
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
                    if (advance_frame()) retire();
            return;
        }
    case 820:
        {
            {
                if (field_180 == 5) {
                    retire();
                    return;
                }
                                if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150 && sequence_index_13e <= 1) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 0) {
                    field_370 += 5.0;
                    if (field_370 > 90.0f) field_370 = 90.0f;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_370)*params_340[0]);
                    scale_y_120 = scale_x_11c;
                    if (field_370 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    double y_squared = square_float_value(static_cast<float>(y_f0-(target_170->y_f0+100.0)));
                    double distance_squared = square_float_value(x_ec-target_170->x_ec)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x_11c*100.0)) > distance_squared) {
                                                owner_348->word_7ac = static_cast<short>(5*((owner_348->byte_606 >= 1)+(owner_348->byte_606 >= 3)+2*(owner_348->byte_606 >= 4)+1));
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            params_340[0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(820, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (color_a_113 >= 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                    if (time_counter_144 >= params_340[1]) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 3) {
                    scale_x_11c += 0.02f;
                    scale_y_120 = scale_x_11c;
                    color_a_113 = static_cast<unsigned char>(static_cast<int>(lookup_orientation_sine_quantized_abs(static_cast<float>(6*time_counter_144))*255.0));
                    if (6*time_counter_144 >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case 821:
        {
            {
                if (field_180 == 5) {
                    retire();
                    return;
                }
                                if (owner_348->action_id_13c > 49 && owner_348->action_id_13c < 150 && sequence_index_13e <= 1) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 0) {
                    field_370 += 5.0;
                    if (field_370 > 90.0f) field_370 = 90.0f;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_370)*params_340[0]);
                    scale_y_120 = scale_x_11c;
                    if (field_370 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    double y_squared = square_float_value(static_cast<float>(y_f0-(target_170->y_f0+100.0)));
                    double distance_squared = square_float_value(x_ec-target_170->x_ec)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x_11c*100.0)) > distance_squared) {
                                                owner_348->word_7ae = static_cast<short>(20*(owner_348->byte_60a >= 4)+30*(owner_348->byte_60a >= 2)+15);
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            params_340[0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(821, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (color_a_113 >= 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                    if (time_counter_144 >= params_340[1]) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 3) {
                    scale_x_11c += 0.02f;
                    scale_y_120 = scale_x_11c;
                    color_a_113 = static_cast<unsigned char>(static_cast<int>(lookup_orientation_sine_quantized_abs(static_cast<float>(6*time_counter_144))*255.0));
                    if (6*time_counter_144 >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case 822:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (sequence_index_13e == 0) {
                                                if ((owner_348->action_id_13c != 550 && owner_348->action_id_13c != 551) || owner_348->sequence_index_13e > 1) {
                    retire();
                    return;
                }
                position_relative_to_owner(0, 120);
                if (time_counter_144%5 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented(822, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%8 == 0) {
                    float packet[3] = {
                        RF(360), 0.0f, 3.0f
                    }
                    ;
                    spawn_parented(822, x_ec, y_f0, static_cast<unsigned char>(1-2*(static_cast<unsigned>(selector_random_roll(100)) > 50u)), 1, packet, 3);
                }
                if (field_180 != 0 && ++word_364 >= 4) {
                    word_364 = 0;
                    field_180 = 0;
                }
            }
            if (sequence_index_13e == 1) {
                rotation_12c += 10.0;
                scale_x_11c += 0.2f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 25) {
                    color_a_113 -= 25;
                    color_g_111 -= 25;
                    color_b_110 -= 25;
                } else {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 2) {
                scale_x_11c += 0.02f;
                scale_y_120 = scale_x_11c;
                color_a_113 = static_cast<unsigned char>(static_cast<int>(lookup_orientation_sine_quantized_abs(static_cast<float>(6*time_counter_144))*255.0));
                if (6*time_counter_144 >= 180) {
                    retire();
                    return;
                }
            }
            if (sequence_index_13e == 3) {
                if (related_34c) {
                                        x_ec = related_34c->x_ec;
                    y_f0 = related_34c->y_f0;
                }
                rotation_12c += 2.0;
                scale_x_11c += 0.1f;
                scale_y_120 *= 0.95f;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                    color_g_111 -= 10;
                    color_b_110 -= 10;
                } else {
                    retire();
                    return;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case 825:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
            case 1:
                {
                                        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                                                if (owner_348->action_id_13c == 560 || owner_348->action_id_13c == 561) word_364 = 1;
                    }
                    if (word_364 == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 1 && frame_index_140 >= 18) {
                            if (color_a_113 >= 10) {
                                color_a_113 -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            return;
                        }
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
            case 3:
                {
                                        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                                                if (owner_348->action_id_13c == 560 || owner_348->action_id_13c == 561) word_364 = 1;
                    }
                    if (word_364 == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 3 && frame_index_140 >= 20) {
                            if (color_a_113 >= 10) {
                                color_a_113 -= 10;
                            } else {
                                retire();
                                return;
                            }
                        }
                        velocity_y_f8 -= acceleration_y_100;
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            return;
                        }
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
            case 5:
                {
                                        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                                                if (owner_348->action_id_13c == 560 || owner_348->action_id_13c == 561) word_364 = 1;
                    }
                    if (word_364 == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 5) {
                            if (word_36c == 3 || (word_36c >= 4 && word_366 >= 1)) word_364 = 1;
                        }
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 6:
            case 7:
                {
                                        if (owner_348->sequence_index_13e == 0 && owner_348->frame_index_140 == 0) {
                                                if (owner_348->action_id_13c == 560 || owner_348->action_id_13c == 561) word_364 = 1;
                    }
                    if (word_364 == 0) {
                        if (emit_repeated(0, 3, 5)) {
                            retire();
                            return;
                        }
                        if (sequence_index_13e == 7) {
                            if (word_36c == 3 || (word_36c >= 4 && word_366 >= 1)) word_364 = 1;
                        }
                        velocity_y_f8 -= acceleration_y_100;
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = y_f0+velocity_y_f8;
                    } else {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 8:
                {
                    if (emit_repeated(0, 0, 3)) {
                        retire();
                        return;
                    }
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 3.0f) params_340[1] = 3.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 > 120 || field_180 != 0) {
                        for (count = 0; count < 5; ++count) {
                            float packet[3] = {
                                RF(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10)), 2.0f
                            }
                            ;
                            spawn_unparented(800, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 9:
                {
                    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 0) replace_secondary(991, 15.0f, 10, 1, 2);
                    if (emit_repeated(0, 3, 5)) {
                        retire();
                        return;
                    }
                    params_340[1] += 0.25;
                    turn_heading(0.0f, 0.2f, 100.0f);
                                        rotation_12c = params_340[0];
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144%4 == 0) {
                        float packet[3] = {
                            rotation_12c, 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (field_180 != 0 || time_counter_144 >= 180) {
                        owner_348->dispatch_character_wave_handle(4);
                        float packet[3] = {
                            0.0f, 0.0f, 10.0f
                        }
                        ;
                        spawn_unparented(825, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 5.0f;
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 6.0f;
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                        spawn_unparented(801, x_ec, y_f0, facing_104, 1, packet, 3);
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 10:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 4;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_180 != 0 && byte_184 > 0 && ++word_364 > 5) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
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
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1 && word_36c >= 3) {
                select_sequence(4);
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) {
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 3) {
                velocity_x_f4 *= 0.2f;
                velocity_y_f8 = 0.2f*velocity_y_f8;
                acceleration_y_100 = 0.05f;
                if (word_36c >= 3) {
                    select_sequence(6);
                    return;
                }
            }
            if (sequence_index_13e == 1 && frame_timer_142 == 0) {
                if (frame_index_140 == 2 || frame_index_140 == 5 || frame_index_140 == 8 || frame_index_140 == 11 || frame_index_140 == 14 || frame_index_140 == 17) {
                    field_378 = 0.0f;
                    field_378 = static_cast<float>(RF(9)-4.0+field_378);
                    float packet[3] = {
                        field_378, 25.0f, 8.0f
                    }
                    ;
                    spawn_unparented(825, static_cast<float>(56*facing_104+x_ec), static_cast<float>(y_f0+106.0), facing_104, 1, packet, 3);
                    packet[2] = 1.0f;
                    spawn_unparented(800, static_cast<float>(56*facing_104+x_ec), static_cast<float>(y_f0+106.0), facing_104, 1, packet, 3);
                }
                if (word_36c == 0 && frame_timer_142 == 0 && frame_index_140 == 12) {
                    select_frame(18);
                    return;
                }
                if (word_36c == 1 && frame_timer_142 == 0 && frame_index_140 == 15) {
                    select_frame(18);
                    return;
                }
            }
            if (sequence_index_13e == 3 && frame_timer_142 == 0) {
                if (frame_index_140 == 4 || frame_index_140 == 7 || frame_index_140 == 10 || frame_index_140 == 13 || frame_index_140 == 16 || frame_index_140 == 19) {
                    field_378 = 30.0f;
                    field_378 = static_cast<float>(RF(9)-4.0+field_378);
                    float packet[3] = {
                        field_378, 25.0f, 8.0f
                    }
                    ;
                    spawn_unparented(825, static_cast<float>(56*facing_104+x_ec), static_cast<float>(y_f0+100.0), facing_104, 1, packet, 3);
                    packet[2] = 1.0f;
                    spawn_unparented(800, static_cast<float>(56*facing_104+x_ec), static_cast<float>(y_f0+100.0), facing_104, 1, packet, 3);
                }
                if ((word_36c == 0 && frame_timer_142 == 0 && frame_index_140 == 14) || (word_36c == 1 && frame_timer_142 == 0 && frame_index_140 == 17)) {
                    select_frame(20);
                    return;
                }
            }
            if (sequence_index_13e == 4 && frame_timer_142 == 0 && frame_index_140 == 4) {
                                field_378 = -atan2_degrees(target_170->y_f0-y_f0, static_cast<float>((target_170->x_ec-x_ec)*facing_104));
                if (field_378 < -10.0) field_378 = -10.0f;
                if (field_378 > 10.0) field_378 = 10.0f;
                float packet[3] = {
                    field_378, 5.0f, 9.0f
                }
                ;
                spawn_unparented(825, static_cast<float>(72*facing_104+x_ec), static_cast<float>(y_f0+95.0), facing_104, 1, packet, 3);
                packet[2] = 4.0f;
                spawn_unparented(801, static_cast<float>(72*facing_104+x_ec), static_cast<float>(y_f0+95.0), facing_104, 1, packet, 3);
                owner_348->dispatch_character_wave_handle(3);
            }
            if (sequence_index_13e == 5 && word_36c >= 4 && time_counter_144 >= 4 && word_366 == 0) {
                select_sequence(4);
                ++word_366;
                return;
            }
            if (sequence_index_13e == 6 && frame_timer_142 == 0 && frame_index_140 == 4) {
                                field_378 = -atan2_degrees(target_170->y_f0-y_f0, static_cast<float>((target_170->x_ec-x_ec)*facing_104));
                if (field_378 < 20.0) field_378 = 20.0f;
                if (field_378 > 50.0) field_378 = 50.0f;
                float packet[3] = {
                    field_378, 5.0f, 9.0f
                }
                ;
                spawn_unparented(825, static_cast<float>(64*facing_104+x_ec), static_cast<float>(y_f0+105.0), facing_104, 1, packet, 3);
                packet[2] = 4.0f;
                spawn_unparented(801, static_cast<float>(64*facing_104+x_ec), static_cast<float>(y_f0+105.0), facing_104, 1, packet, 3);
                owner_348->dispatch_character_wave_handle(3);
            }
            if (sequence_index_13e == 7 && word_36c >= 4 && time_counter_144 >= 4 && word_366 == 0) {
                select_sequence(6);
                ++word_366;
            }
            return;
        }
    case 826:
        {
            {
                if (field_180 == 5) {
                    retire();
                    return;
                }
                if (sequence_index_13e <= 3) {
                    if (emit_repeated(0, 1, 2)) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(owner_348->x_ec + lookup_orientation_cosine_quantized_abs(params_340[0])*(owner_348->field_73c*static_cast<double>(facing_104)));
                    y_f0 = static_cast<float>(owner_348->y_f0 + lookup_orientation_sine_quantized_abs(params_340[0])*(owner_348->field_73c*static_cast<double>(facing_104)));
                    if (sequence_index_13e == 1 && owner_348->word_730 == 1) next_sequence_block();
                    if (sequence_index_13e == 2 && owner_348->word_730 >= 20) next_sequence_block();
                                        if (sequence_index_13e == 3 && owner_348->field_73c == 0.0f) {
                        retire();
                        return;
                    }
                                        if (owner_348->action_id_13c < 565 || owner_348->action_id_13c > 568) {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 5) {
                    field_370 -= 0.1f;
                    if (field_370 < 0.01f) field_370 = 0.01f;
                    scale_x_11c += field_370;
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
                { if (advance_frame()) retire(); return; }
            }
        }
    case 848:
        {
            if (sequence_index_13e <= 2) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (color_a_113 > 15) color_a_113 -= 15;
                else retire();
            }
            if (sequence_index_13e == 3) {
                velocity_y_f8 -= 0.3f;
                if (color_a_113 > 15) color_a_113 -= 15;
                else retire();
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
            }
            if (sequence_index_13e == 4) {
                velocity_x_f4 = 0.0f;
                velocity_y_f8 = 0.0f;
                if (color_a_113 > 15) color_a_113 -= 15;
                else retire();
            }
            if (sequence_index_13e == 5 || sequence_index_13e == 6) {
                velocity_y_f8 -= 0.5;
                                double next_y = static_cast<double>(velocity_y_f8)+y_f0;
                if (stage_surface_height() >= next_y) {
                    velocity_y_f8 = 0.0f;
                    velocity_x_f4 = 0.0f;
                    y_f0 = stage_surface_height();
                    select_sequence(7);
                    return;
                }
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
            }
            if (sequence_index_13e >= 5 && sequence_index_13e <= 7) {
                if (color_a_113 > 10) color_a_113 -= 10;
                else retire();
                advance_frame();
            }
            if (sequence_index_13e >= 9 && sequence_index_13e <= 10) {
                if (sequence_index_13e == 10) {
                    if (color_a_113 > 10) color_a_113 -= 10;
                    else retire();
                }
                velocity_x_f4 = params_340[1];
                x_ec = velocity_x_f4*facing_104+x_ec;
                y_f0 = velocity_y_f8+y_f0;
                advance_frame();
            }
            return;
        }
    case 849:
        {
            switch (sequence_index_13e) {
            case 1:
            case 2:
                if (owner_348->action_id_13c != 301 && owner_348->action_id_13c != 321) {
                    retire();
                    return;
                }
                position_relative_to_owner(0, 0);
                if (sequence_index_13e == 2 && color_a_113 >= 12) {
                    color_a_113 -= 12;
                    color_g_111 -= 12;
                    color_b_110 -= 12;
                }
                if (advance_frame()) retire();
                return;
            case 3:
            case 4:
                if (owner_348->action_id_13c != 307) {
                    retire();
                    return;
                }
                position_relative_to_owner(0, 0);
                if (sequence_index_13e == 4 && color_a_113 >= 12) {
                    color_a_113 -= 12;
                    color_g_111 -= 12;
                    color_b_110 -= 12;
                }
                if (advance_frame()) retire();
                return;
            case 5:
            case 6:
                if (owner_348->action_id_13c != 305 && owner_348->action_id_13c != 322) {
                    retire();
                    return;
                }
                position_relative_to_owner(0, 0);
                if (sequence_index_13e == 6) {
                    if (color_a_113 >= 12) {
                        color_a_113 -= 12;
                        color_g_111 -= 12;
                        color_b_110 -= 12;
                    }
                    scale_x_11c *= 0.98f;
                    scale_y_120 = scale_x_11c;
                }
                if (advance_frame()) retire();
                return;
            case 7:
                if (owner_348->action_id_13c != 309) {
                    retire();
                    return;
                }
                position_relative_to_owner(0, 0);
                if (sequence_index_13e >= 2) {
                    if (color_a_113 >= 12) {
                        color_a_113 -= 12;
                        color_g_111 -= 12;
                        color_b_110 -= 12;
                    }
                    scale_x_11c *= 0.98f;
                    scale_y_120 = scale_x_11c;
                }
            default:
                if (advance_frame()) retire();
                return;
            }
        }
    case 850:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 == 0) {
                        publish_bounds_descriptor(static_cast<int>(scale_x_11c*-35.0), static_cast<int>(scale_x_11c*75.0), static_cast<int>(scale_x_11c*35.0), static_cast<int>(scale_x_11c*-75.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
                        scale_x_11c += 0.03f;
                        scale_y_120 = scale_x_11c;
                        advance_six(0);
                        if (field_180 != 0) {
                            if (byte_184 > 0) {
                                if (field_180 == 4 || field_180 == 8) word_364 = 4;
                                if (++word_364 >= 4) {
                                    word_364 = 0;
                                    field_180 = 0;
                                }
                            } else {
                                next_sequence_frame();
                                return;
                            }
                        }
                    }
                    if (frame_index_140 == 1) {
                                                params_340[1] -= 0.5;
                        if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    motion_004 . set_components(params_340[0], params_340[1]);
                }
                break;
            case 1:
                {
                    rotation_12c += 6.0;
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(related_34c->x_ec + lookup_orientation_cosine_quantized_abs(static_cast<float>(6*time_counter_144+params_340[0]))*static_cast<float>(2*time_counter_144)*static_cast<double>(0.3f)*facing_104);
                    y_f0 = static_cast<float>(related_34c->y_f0 + lookup_orientation_sine_quantized_abs(static_cast<float>(6*time_counter_144+params_340[0]))*static_cast<float>(2*time_counter_144));
                    scale_x_11c = related_34c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    if (related_34c->frame_index_140 == 1) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    } else if (time_counter_144%10 == 0) {
                        float packet[4] = {
                            params_340[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        spawn_unparented(850, x_ec, y_f0, facing_104, 1, packet, 4);
                    }
                }
                break;
            case 2:
                {
                    motion_004 . set_components(params_340[0], params_340[1]);
                    scale_x_11c += 0.1f;
                    scale_y_120 += 0.1f;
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
            }
            {
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
            { if (advance_frame()) retire(); return; }
        }
    case 852:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    rotation_12c = params_340[0];
                    if (time_counter_144%2 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_340[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(852, static_cast<float>(x_ec-lookup_orientation_cosine_quantized_abs(-params_340[0])*static_cast<float>(35*facing_104)), static_cast<float>(y_f0-lookup_orientation_sine_quantized_abs(-params_340[0])*35.0), facing_104, 1, packet, 3);
                    }
                                        params_340[1] *= 0.95f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    if (time_counter_144 >= params_340[3]) {
                        owner_348->dispatch_character_wave_handle(2);
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(852, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 4; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented(852, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    break;
                }
            case 1:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 1;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = 0.1f*(time_counter_144%2);
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    advance_phase(3);
                    if (time_counter_144 >= 120) {
                        next_sequence_frame();
                        return;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 >= 15) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 20) {
                        color_a_113 -= 20;
                        color_b_110 -= 20;
                        color_g_111 -= 20;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            }
            if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                retire();
                return;
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 853:
        {
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 == 0) {
                        publish_bounds_descriptor(static_cast<int>(scale_x_11c*-35.0), static_cast<int>(scale_x_11c*75.0), static_cast<int>(scale_x_11c*35.0), static_cast<int>(scale_x_11c*-75.0), static_cast<short>(static_cast<int>(params_340[0])), 0, 0);
                        scale_x_11c += 0.2f;
                        if (scale_x_11c >= 4.0f) scale_x_11c = 4.0f;
                        scale_y_120 = scale_x_11c;
                        advance_six(0);
                        if (field_180 != 0) {
                            if (byte_184 <= 0) {
                                next_sequence_frame();
                                return;
                            }
                            if (field_180 == 4 || field_180 == 8) word_364 = 4;
                            if (++word_364 >= 4) {
                                word_364 = 0;
                                field_180 = 0;
                            }
                        }
                    }
                    if (frame_index_140 == 1) {
                                                params_340[1] -= 0.5;
                        if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    motion_004 . set_components(params_340[0], params_340[1]);
                }
                break;
            case 1:
                {
                    rotation_12c += 12.0;
                    if (!related_34c) {
                        retire();
                        return;
                    }
                                        x_ec = related_34c->x_ec;
                    y_f0 = related_34c->y_f0;
                    scale_x_11c = related_34c->scale_x_11c;
                    scale_y_120 = scale_x_11c;
                    if (related_34c->frame_index_140 == 1) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                            color_g_111 -= 10;
                            color_b_110 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    } else if (time_counter_144%5 == 0) {
                        float packet[4] = {
                            params_340[0], 1.0f, 2.0f, scale_x_11c
                        }
                        ;
                        spawn_unparented(853, x_ec, y_f0, facing_104, 1, packet, 4);
                    }
                }
                break;
            case 2:
                {
                    motion_004 . set_components(params_340[0], params_340[1]);
                    scale_x_11c += 0.02f;
                    scale_y_120 += 0.02f;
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
            }
            {
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = velocity_y_f8+y_f0;
            }
            { if (advance_frame()) retire(); return; }
        }
    case 855:
        {
            if (sequence_index_13e <= 1) {
                scale_x_11c += 0.8f;
                scale_y_120 = scale_x_11c;
                if (frame_index_140 >= 2) {
                    if (color_a_113 >= 30) {
                        color_a_113 -= 30;
                        color_g_111 -= 30;
                        color_b_110 -= 30;
                    } else {
                        retire();
                        return;
                    }
                }
                                if (owner_348->action_id_13c == 605 && sequence_index_13e <= 1) {
                    x_ec = owner_348->x_ec;
                    y_f0 = static_cast<float>(owner_348->y_f0+130.0);
                }
                if (field_180 == 6) {
                    field_180 = 0;
                    ++byte_184;
                }
                if (field_180 == 4 && word_364 < 2) {
                    ++word_364;
                    ++byte_184;
                    field_180 = 0;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
            return;
        }
    case 856:
        {
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144%2 == 0) rotation_12c = RF(360);
                advance_six(0);
                break;
            case 1:
                rotation_12c = RF(360);
                scale_x_11c *= 0.85f;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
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
            case 2:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                field_370 *= 0.85f;
                if (field_370 <= 0.01f) field_370 = 0.01f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                rotation_12c = field_370+rotation_12c;
                field_370 *= 0.97f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_x_f4 += 0.25;
                velocity_y_f8 *= 0.98f;
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
                break;
            case 7:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= 0.95f;
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 8:
                {
                    motion_004 . set_components(params_340[0], params_340[1]);
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    rotation_12c = field_374+rotation_12c;
                    scale_x_11c += 0.02f;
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
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                float packet[3];
                for (count = 0; count < 10; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                    packet[2] = static_cast<float>(RF(4)+3.0);
                    spawn_unparented(856, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*(packet[1]*10.0)*facing_104+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*(packet[1]*10.0)+y_f0), facing_104, 1, packet, 3);
                }
                packet[2] = 7.0f;
                for (count = 0; count < 10; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(100)*static_cast<double>(0.1f)+6.0);
                    packet[2] = 7.0f;
                    spawn_unparented(856, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if ((field_180 == 1 || field_180 == 7) && target_170->byte_72c != 2) target_170->apply_deferred_counter_558(500);
            }
            return;
        }
    case 857:
        {
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144%2 == 0) rotation_12c = RF(360);
                advance_six(0);
                break;
            case 1:
                rotation_12c = RF(360);
                scale_x_11c *= 0.85f;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 10) {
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
            case 2:
                scale_x_11c += field_370;
                scale_y_120 = scale_x_11c;
                field_370 *= 0.85f;
                if (field_370 <= 0.01f) field_370 = 0.01f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                rotation_12c = field_370+rotation_12c;
                field_370 *= 0.97f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                    color_g_111 -= 5;
                    color_b_110 -= 5;
                } else {
                    retire();
                    return;
                }
                velocity_x_f4 += 0.35f;
                velocity_y_f8 *= 0.98f;
                x_ec = facing_104*velocity_x_f4+x_ec;
                y_f0 = y_f0+velocity_y_f8;
                break;
            case 7:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= 0.95f;
                if (color_a_113 >= 8) {
                    color_a_113 -= 8;
                    color_g_111 -= 8;
                    color_b_110 -= 8;
                } else {
                    retire();
                    return;
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 8:
                {
                    motion_004 . set_components(params_340[0], params_340[1]);
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    rotation_12c = field_374+rotation_12c;
                    scale_x_11c += 0.02f;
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
            case 9:
                {
                    if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 9) replace_secondary(991, 15.0f, 5, 1, 2);
                    motion_004 . set_components(params_340[0], params_340[1]);
                                        params_340[1] += 2.5;
                    if (params_340[1] >= 40.0f) params_340[1] = 40.0f;
                    float packet[3] = {
                        static_cast<float>(time_counter_144*10.0), 0.0f, 10.0f
                    }
                    ;
                    spawn_unparented(857, static_cast<float>(20*facing_104+x_ec), y_f0, facing_104, 1, packet, 3);
                    advance_six(0);
                    advance_phase(3);
                    if (field_180 != 0) {
                        float explosion[3] = {
                            0.0f, 0.0f, 0.0f
                        }
                        ;
                        spawn_unparented(857, x_ec, y_f0, facing_104, 1, explosion, 3);
                        owner_348->dispatch_character_wave_handle(55);
                        {
                            retire();
                            return;
                        }
                    }
                    if (x_ec < -100.0 || x_ec > 1380.0f || y_f0 < -200.0 || y_f0 > 1280.0) {
                        retire();
                        return;
                    }
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    break;
                }
            case 10:
                scale_x_11c += 0.1f;
                scale_y_120 = scale_x_11c;
                rotation_12c += 1.0;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 11:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 3) {
                    retire();
                    return;
                }
                break;
            case 12:
                motion_004 . set_components(params_340[0], params_340[1]);
                params_340[1] *= 0.95f;
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                scale_x_11c += 0.01f;
                scale_y_120 = 0.95f*scale_y_120;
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
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) {
                float packet[3];
                for (count = 0; count < 15; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(60)*static_cast<double>(0.1f)+4.0);
                    packet[2] = static_cast<float>(RF(5)+4.0);
                    spawn_unparented(856, static_cast<float>(lookup_orientation_cosine_quantized_abs(-packet[0])*(packet[1]*10.0)*facing_104+x_ec), static_cast<float>(lookup_orientation_sine_quantized_abs(-packet[0])*(packet[1]*10.0)+y_f0), facing_104, 1, packet, 3);
                }
                packet[2] = 7.0f;
                for (count = 0; count < 10; ++count) {
                    packet[0] = RF(360);
                    packet[1] = static_cast<float>(RF(100)*static_cast<double>(0.1f)+6.0);
                    packet[2] = 7.0f;
                    spawn_unparented(856, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if ((field_180 == 1 || field_180 == 7) && target_170->byte_72c != 2) {
                    target_170->apply_deferred_counter_558(500);
                    target_170->apply_deferred_counter_558(500);
                }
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
                                        double next_y = static_cast<double>(y_f0)+velocity_y_f8;
                    if (stage_surface_height() >= next_y) {
                        float packet[3] = {
                            0.0f, 0.0f, 1.0f
                        }
                        ;
                        spawn_unparented(858, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 3.0f;
                        spawn_unparented(858, 640.0f, -200.0f, facing_104, 1, packet, 3);
                        owner_348->dispatch_character_wave_handle(52);
                        {
                            retire();
                            return;
                        }
                    }
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = y_f0+velocity_y_f8;
                    break;
                }
            case 1:
                if (time_counter_144%3 == 0) {
                    float packet[3];
                    packet[0] = static_cast<float>(-70.0-RF(40));
                    packet[1] = static_cast<float>(RF(5)+10.0);
                    packet[2] = 2.0f;
                    spawn_unparented(858, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%30 == 0) owner_348->dispatch_character_wave_handle(53);
                if (target_170->word_174 <= 0 || time_counter_144 >= 600) {
                    retire();
                    return;
                }
                break;
            case 2:
                motion_004 . set_components(params_340[0], params_340[1]);
                scale_x_11c += 0.1f;
                scale_y_120 = scale_x_11c;
                rotation_12c = field_370+rotation_12c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 3:
                if (word_364 == 0) {
                    if (color_a_113 <= 250) color_a_113 += 5;
                    else color_a_113 = 255;
                                        if (target_170->y_f0 <= 200.0) {
                        if (target_170->word_174 >= 3) target_170->word_174 -= 2;
                    }
                    if (target_170->word_174 <= 0 || time_counter_144 >= 600) word_364 = 1;
                }
                if (word_364 == 1) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(static_cast<double>(time_counter_144)+time_counter_144))*0.1f+3.0);
                break;
            }
            { if (advance_frame()) retire(); return; }
        }
    case 859:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                if (time_counter_144 == 0) {
                    float packet[3] = {
                        0.0f, 0.0f, 2.0f
                    }
                    ;
                    spawn_unparented(859, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144 == 0 || time_counter_144 == 10 || time_counter_144 == 20) {
                    float packet[3] = {
                        0.0f, 0.0f, 1.0f
                    }
                    ;
                    spawn_unparented(859, x_ec, y_f0, facing_104, 1, packet, 3);
                }
                if (time_counter_144%5 == 0 && time_counter_144 >= 15) {
                    float packet[3] = {
                        0.0f, 0.0f, 3.0f
                    }
                    ;
                    spawn_unparented(859, static_cast<float>(RF(200)+(owner_348->x_ec-100.0)), static_cast<float>(RF(200)+(owner_348->y_f0+50.0)), facing_104, 1, packet, 3);
                }
                scale_x_11c *= 0.9f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 30) color_a_113 -= 30;
                else color_a_113 = 0;
                if (time_counter_144 >= 50) {
                    retire();
                    return;
                }
                break;
            case 1:
                rotation_12c += 5.0;
                scale_x_11c += 0.05f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 10) {
                    color_a_113 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 2:
                scale_x_11c += 0.2f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 15) {
                    color_a_113 -= 15;
                } else {
                    retire();
                    return;
                }
                break;
            case 3:
                scale_x_11c *= 0.9f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 30) {
                    color_a_113 -= 30;
                } else {
                    retire();
                    return;
                }
                break;
            case 4:
                position_relative_to_owner(0, static_cast<int>(field_370));
                field_370 += 8.0;
                if (color_a_113 >= 6) {
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_y_120 += 0.05f;
                scale_x_11c *= 0.995f;
                if (color_a_113 >= 6) {
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 6:
                if (time_counter_144 >= 2) byte_184 = 0;
                scale_x_11c *= 0.98f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 6) {
                    color_b_110 -= 6;
                    color_r_112 -= 6;
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
            case 8:
                scale_x_11c += 0.2f;
                scale_y_120 = scale_x_11c;
                if (color_a_113 >= 6) {
                    color_b_110 -= 6;
                    color_r_112 -= 6;
                    color_a_113 -= 6;
                } else {
                    retire();
                    return;
                }
                break;
            case 10:
                {
                                        params_340[1] *= 0.95f;
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= 0.99f;
                    scale_x_11c += 0.01f;
                    scale_y_120 = scale_x_11c;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 >= 6) {
                        color_b_110 -= 6;
                        color_r_112 -= 6;
                        color_a_113 -= 6;
                    } else {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case 900:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (owner_348->word_174 <= 0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 == 0) {
                        float packet[3] = {
                            params_340[0], 0.0f, 4.0f
                        }
                        ;
                        spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (time_counter_144%4 == 0) {
                        float packet[3];
                        packet[0] = static_cast<float>(RF(14)+(params_340[0]+180.0)-7.0);
                        packet[1] = 10.0f;
                        packet[2] = 3.0f;
                        spawn_unparented(900, static_cast<float>(x_ec-lookup_orientation_cosine_quantized_abs(-params_340[0])*static_cast<float>(35*facing_104)), static_cast<float>(y_f0-lookup_orientation_sine_quantized_abs(-params_340[0])*35.0), facing_104, 1, packet, 3);
                    }
                                        params_340[1] -= 1.0;
                    if (params_340[1] <= 4.0f) params_340[1] = 4.0f;
                    turn_heading(0.0f, 1.0f, 100.0f);
                    rotation_12c = params_340[0];
                    motion_004 . set_components(params_340[0], params_340[1]);
                    x_ec = velocity_x_f4*facing_104+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                    advance_six(0);
                    advance_phase(4);
                    if (word_174 <= -600) {
                        float packet[3] = { 0.0f, 0.0f, 6.0f };
                        spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 7.0f;
                        spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                        retire();
                        return;
                    } else {
                        if (field_180 == 0 && time_counter_144 < 300) break;
                        owner_348->dispatch_character_wave_handle(6);
                        float packet[3] = { 0.0f, 0.0f, 1.0f };
                        spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 2.0f;
                        for (count = 0; count < 3; ++count) {
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<float>(RF(50)*static_cast<double>(0.1f))+15.0);
                            spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        packet[2] = 6.0f;
                        spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                        packet[2] = 7.0f;
                        spawn_unparented(900, x_ec, y_f0, facing_104, 1, packet, 3);
                        retire();
                        return;
                    }
                }
            case 1:
                if (frame_index_140 == 0) {
                    if (scale_x_11c < 1.0f) {
                        scale_x_11c += 0.2f;
                        scale_y_120 += 0.2f;
                        if (scale_x_11c >= 1.0f) {
                            scale_x_11c = 1.0f;
                            scale_y_120 = 1.0f;
                            byte_184 = 4;
                            word_366 = 1;
                        }
                    }
                    if (word_366 == 1) {
                        float variation = static_cast<float>((time_counter_144%2)*static_cast<double>(0.1f));
                        scale_x_11c = static_cast<float>(variation+1.0);
                        scale_y_120 = scale_x_11c;
                    }
                    advance_six(0);
                    if (field_180 != 0) {
                        if (field_180 == 4 || field_180 == 8) word_364 = 5;
                        if (byte_184 > 0 && ++word_364 > 5) {
                            word_364 = 0;
                            field_180 = 0;
                        }
                    }
                    if (byte_184 == 0 && scale_x_11c >= 1.0f) {
                        frame_index_140 = 1;
                        frame_timer_142 = 0;
                    }
                }
                if (frame_index_140 == 1) {
                    scale_x_11c -= 0.1f;
                    scale_y_120 -= 0.1f;
                    if (scale_x_11c <= 0.0f) {
                        retire();
                        return;
                    }
                }
                break;
            case 2:
                {
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 0.5f) params_340[1] = 0.5f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (time_counter_144 >= 15) {
                        scale_x_11c *= 0.95f;
                        scale_y_120 = scale_x_11c;
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                                        params_340[1] -= 0.25;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    // Both writes are present at5D68A2/5D68AE; do not silently repair the target's overwrite.
                    scale_x_11c += 0.05f;
                    scale_x_11c = scale_y_120;
                    if (color_a_113 > 15) {
                        color_a_113 -= 15;
                        color_b_110 -= 15;
                        color_g_111 -= 15;
                    } else {
                        retire();
                        return;
                    }
                    break;
                }
            case 4:
                rotation_12c += 10.0;
                scale_x_11c += 0.25;
                scale_y_120 = scale_x_11c;
                if (color_a_113 > 10) {
                    color_a_113 -= 10;
                    color_b_110 -= 10;
                    color_g_111 -= 10;
                } else {
                    retire();
                    return;
                }
                break;
            case 5:
                scale_x_11c *= 0.5;
                scale_y_120 = scale_x_11c;
                if (time_counter_144 >= 2) {
                    retire();
                    return;
                }
                break;
            case 6:
                rotation_12c = field_370+rotation_12c;
                field_370 *= 0.9f;
                scale_x_11c += field_374;
                scale_y_120 = scale_x_11c;
                field_374 *= 0.95f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 7:
                rotation_12c -= field_370;
                field_370 *= 0.95f;
                scale_x_11c += field_374;
                scale_y_120 = scale_x_11c;
                field_374 *= 0.85f;
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 8:
                {
                                        params_340[1] *= 0.95f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (color_a_113 >= 4) {
                        color_a_113 -= 4;
                    } else {
                        retire();
                        return;
                    }
                    rotation_12c = field_370+rotation_12c;
                    field_370 *= 0.9f;
                    scale_x_11c += 0.005f;
                    scale_y_120 = scale_x_11c;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = static_cast<float>(velocity_y_f8*0.25+y_f0);
                    break;
                }
            }
            { if (advance_frame()) retire(); return; }
        }
    case 910:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 1:
                scale_x_11c -= 0.1f;
                scale_y_120 -= 0.1f;
                break;
            case 2:
                {
                    scale_x_11c -= 0.01f;
                    scale_y_120 -= 0.01f;
                    if (scale_x_11c < 0.5 || time_counter_144 > 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x_11c <= 0.0 || color_a_113 <= 0) {
                        retire();
                        return;
                    }
                                        params_340[1] -= 1.25;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 3:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    facing_104 = related_34c->facing_104;
                                        x_ec = static_cast<float>(related_34c->facing_104*related_34c->velocity_x_f4+related_34c->x_ec);
                    y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
                    rotation_12c = related_34c->rotation_12c;
                    color_a_113 = related_34c->color_a_113;
                    break;
                }
            case 4:
                {
                    if (owner_348->word_174 <= 0) {
                        retire();
                        return;
                    }
                    if (owner_348->word_7ae > 0) {
                        byte_184 = 1;
                        if (color_a_113 < 245) color_a_113 += 10;
                        else color_a_113 = 255;
                    } else {
                        byte_184 = 0;
                        if (color_a_113 > 68) color_a_113 -= 10;
                        else color_a_113 = 64;
                    }
                                        params_340[1] -= 0.5;
                    if (params_340[1] < 4.0f) params_340[1] = 4.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    if (time_counter_144 > 420 || field_180 != 0) {
                        for (count = 0; count < 3; ++count) {
                            float packet[3];
                            packet[0] = RF(360);
                            packet[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10));
                            packet[2] = 2.0f;
                            spawn_unparented(910, x_ec, y_f0, facing_104, 1, packet, 3);
                        }
                        {
                            retire();
                            return;
                        }
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0) {
                if (frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 1) retire();
                if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 2) retire();
            }
            return;
        }
    case 911:
        {
            {
                if (field_180 == 5) {
                    retire();
                    return;
                }
                if (owner_348->word_174 <= 0 && sequence_index_13e != 2) {
                    select_sequence(2);
                    return;
                }
                if (sequence_index_13e == 0) {
                    field_370 += 5.0;
                    if (field_370 > 90.0f) field_370 = 90.0f;
                    scale_x_11c = static_cast<float>(lookup_orientation_sine_quantized_abs(field_370)*params_340[0]);
                    scale_y_120 = scale_x_11c;
                    if (field_370 >= 90.0f) {
                        next_sequence_block();
                        return;
                    }
                }
                if (sequence_index_13e == 1) {
                    double y_squared = square_float_value(static_cast<float>(y_f0-(target_170->y_f0+100.0)));
                    double distance_squared = square_float_value(x_ec-target_170->x_ec)+y_squared;
                    if (square_float_value(static_cast<float>(scale_x_11c*100.0)) > distance_squared) {
                        owner_348->word_7ae = 3;
                    }
                    if (time_counter_144%15 == 0) {
                        float packet[3] = {
                            params_340[0], 0.0f, 3.0f
                        }
                        ;
                        spawn_unparented(911, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (color_a_113 >= 10) color_a_113 -= 10;
                    else color_a_113 = 0;
                    if (time_counter_144 >= params_340[1]) {
                        next_sequence_block();
                        return;
                    }
                    if (g_battle_difficulty != 0) {
                        motion_004 . set_components(field_374, 3.0f);
                        {
                            x_ec = facing_104*velocity_x_f4+x_ec;
                            y_f0 = velocity_y_f8+y_f0;
                        }
                    }
                }
                if (sequence_index_13e == 2) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (sequence_index_13e == 3) {
                    scale_x_11c += 0.02f;
                    scale_y_120 = scale_x_11c;
                    color_a_113 = static_cast<unsigned char>(static_cast<int>(lookup_orientation_sine_quantized_abs(static_cast<float>(6*time_counter_144))*255.0));
                    if (6*time_counter_144 >= 180) {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    case 912:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 0:
                {
                    if (frame_index_140 == 0) {
                        if (owner_348->action_id_13c == 726 && owner_348->sequence_index_13e <= 1) {
                            x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                            y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                            if (params_340[1] == 0.0f) rotation_12c = owner_348->field_7b0;
                            else rotation_12c = -owner_348->field_7b0;
                            scale_y_120 = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(10*time_counter_144))*0.5+static_cast<double>(0.6f));
                        } else {
                            next_sequence_frame();
                            return;
                        }
                    } else {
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
                }
            case 1:
                {
                    scale_x_11c = 1.0f;
                    scale_y_120 = 1.0f;
                    if (field_180 != 0 && ++word_364 >= 3) {
                        word_364 = 0;
                        field_180 = 0;
                    }
                    if (time_counter_144%5 == 0) {
                        float packet[3] = { RF(360), 0.0f, 2.0f };
                        spawn_unparented(816, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    if (byte_184 <= 0 || time_counter_144 >= 30 || owner_348->action_id_13c < 525 || owner_348->action_id_13c > 528) {
                        retire();
                        return;
                    }
                    break;
                }
            case 2:
                rotation_12c += 20.0;
                scale_x_11c += 0.1f;
                scale_y_120 += 0.1f;
                if (color_a_113 >= 20) {
                    color_a_113 -= 20;
                    color_g_111 -= 20;
                    color_b_110 -= 20;
                    break;
                }
                retire();
                return;
            case 3:
                {
                    if ((owner_348->action_id_13c == 525 || owner_348->action_id_13c == 526) && owner_348->sequence_index_13e == 2) {
                        x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                        break;
                    }
                    if ((owner_348->action_id_13c != 527 && owner_348->action_id_13c != 528) || owner_348->sequence_index_13e != 2) {
                        retire();
                        return;
                    }
                    x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                    y_f0 = static_cast<float>(owner_348->y_f0+140.0);
                    break;
                }
            case 4:
                {
                    if (owner_348->action_id_13c == 726 && owner_348->sequence_index_13e <= 1) {
                        x_ec = static_cast<float>(50*facing_104+owner_348->x_ec);
                        y_f0 = static_cast<float>(owner_348->y_f0+110.0);
                    }
                    rotation_12c = static_cast<float>(lookup_orientation_sine_quantized_abs(static_cast<float>(3*time_counter_144))*(params_340[1]*owner_348->field_7b0));
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                        color_g_111 -= 10;
                        color_b_110 -= 10;
                        break;
                    }
                    retire();
                    return;
                }
            }
            if (advance_frame()) retire();
            return;
        }
    case 920:
        {
            if (field_180 == 5) {
                retire();
                return;
            }
            switch (sequence_index_13e) {
            case 1:
                if (word_364 == 0) {
                    velocity_x_f4 -= 0.25;
                    if (velocity_x_f4 < 1.0f) velocity_x_f4 = 1.0f;
                    velocity_y_f8 -= 0.4f;
                    if (velocity_y_f8 < -3.0f) {
                        select_sequence(3);
                        return;
                    }
                    if (owner_348->word_174 <= 0) word_364 = 1;
                } else {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1220.0f && facing_104*static_cast<double>(velocity_x_f4) > 0.0) velocity_x_f4 = 0.0f;
                if (x_ec < 60.0 && facing_104*static_cast<double>(velocity_x_f4) < 0.0) velocity_x_f4 = 0.0f;
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 3:
            case 4:
                if (owner_348->word_174 <= 0) word_364 = 1;
                if (word_364 == 1) {
                    if (color_a_113 > 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                if (x_ec > 1220.0f && facing_104*static_cast<double>(velocity_x_f4) > 0.0) velocity_x_f4 = 0.0f;
                if (x_ec < 60.0 && facing_104*static_cast<double>(velocity_x_f4) < 0.0) velocity_x_f4 = 0.0f;
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 11:
                if (color_a_113 >= 5) {
                    color_a_113 -= 5;
                } else {
                    retire();
                    return;
                }
                break;
            case 12:
            case 13:
                {
                    if (word_364 == 0) {
                        if (owner_348->word_174 <= 0) word_364 = 1;
                        if (sequence_index_13e == 13) {
                            if (time_counter_144%5 == 0) {
                                float packet[3] = {
                                    field_374+field_370, 15.0f, 14.0f
                                }
                                ;
                                spawn_unparented(920, static_cast<float>(58*facing_104+x_ec), static_cast<float>(y_f0+110.0), facing_104, 1, packet, 3);
                            }
                            field_374 *= 0.95f;
                        }
                    } else {
                        if (color_a_113 >= 5) {
                            color_a_113 -= 5;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (x_ec > 1220.0f && facing_104*static_cast<double>(velocity_x_f4) > 0.0) velocity_x_f4 = 0.0f;
                    if (x_ec < 60.0 && facing_104*static_cast<double>(velocity_x_f4) < 0.0) velocity_x_f4 = 0.0f;
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = y_f0+velocity_y_f8;
                                        double next_y = static_cast<double>(y_f0)+velocity_y_f8;
                    if (stage_surface_height() >= next_y) {
                        velocity_x_f4 = 0.0f;
                        velocity_y_f8 = 0.0f;
                        y_f0 = stage_surface_height();
                        select_sequence(10);
                        return;
                    }
                    break;
                }
            case 14:
                if (owner_348->word_174 <= 0) {
                    retire();
                    return;
                }
                if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                    retire();
                    return;
                }
                if (g_battle_difficulty == 3) advance_six(0);
                if (field_180 != 0) {
                    for (count = 0; count < 2; ++count) {
                        float packet[3] = {
                            RF(360), static_cast<float>(static_cast<unsigned>(selector_random_roll(15)+10)), 16.0f
                        }
                        ;
                        spawn_unparented(920, x_ec, y_f0, facing_104, 1, packet, 3);
                    }
                    {
                        retire();
                        return;
                    }
                }
                {
                    x_ec = facing_104*velocity_x_f4+x_ec;
                    y_f0 = velocity_y_f8+y_f0;
                }
                break;
            case 15:
                scale_x_11c -= 0.1f;
                scale_y_120 -= 0.1f;
                break;
            case 16:
                {
                    scale_x_11c -= 0.01f;
                    scale_y_120 -= 0.01f;
                    if (scale_x_11c < 0.5 || time_counter_144 > 10) {
                        if (color_a_113 >= 10) {
                            color_a_113 -= 10;
                        } else {
                            retire();
                            return;
                        }
                    }
                    if (scale_x_11c <= 0.0 || color_a_113 <= 0) {
                        retire();
                        return;
                    }
                                        params_340[1] -= 1.25;
                    if (params_340[1] < 1.0f) params_340[1] = 1.0f;
                    motion_004 . set_components(params_340[0], params_340[1]);
                    if (x_ec > 1380.0f || x_ec < -100.0 || y_f0 > 1060.0f || y_f0 < -100.0) {
                        retire();
                        return;
                    }
                    {
                        x_ec = facing_104*velocity_x_f4+x_ec;
                        y_f0 = velocity_y_f8+y_f0;
                    }
                    break;
                }
            case 17:
                {
                    if (!related_34c) {
                        retire();
                        return;
                    }
                    facing_104 = related_34c->facing_104;
                                        x_ec = related_34c->facing_104*related_34c->velocity_x_f4+related_34c->x_ec;
                    y_f0 = related_34c->velocity_y_f8+related_34c->y_f0;
                    rotation_12c = related_34c->rotation_12c;
                    color_a_113 = related_34c->color_a_113;
                    break;
                }
            }
            if (advance_frame()) retire();
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 5) {
                select_sequence(12);
                if (facing_104 == 1 && x_ec > target_170->x_ec) {
                    facing_104 = -1;
                    velocity_x_f4 = -velocity_x_f4;
                }
                if (facing_104 == -1 && x_ec < target_170->x_ec) {
                    facing_104 = 1;
                    velocity_x_f4 = -velocity_x_f4;
                }
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 11 && params_340[3] == 1.0f) {
                owner_348->x_ec = x_ec;
                owner_348->y_f0 = y_f0;
                owner_348->set_action(700);
                owner_348->word_768 = 60;
                retire();
                return;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 13) {
                field_370 = static_cast<float>(50.0-RF(50));
                if (g_battle_difficulty == 2 || g_battle_difficulty == 3) field_374 = -30.0f;
                else field_374 = 0.0f;
            }
            if (time_counter_144 == 0 && frame_timer_142 == 0 && frame_index_140 == 0 && sequence_index_13e == 16) retire();
            return;
        }
    case 980:
        {
            update_ping_pong_motion();
            { if (advance_frame()) retire(); return; }
        }
    case 998:
        {
            {
                                if (owner_348->action_id_13c > 153 && owner_348->action_id_13c < 158) {
                    if (params_340[1] == 0.0f) position_relative_to_owner(30, 80);
                    else position_relative_to_owner(70, 80);
                }
                                if (owner_348->action_id_13c > 149 && owner_348->action_id_13c < 154) {
                    if (params_340[1] == 0.0f) position_relative_to_owner(20, 130);
                    else position_relative_to_owner(60, 130);
                }
                if (owner_348->action_id_13c == 158) {
                    if (params_340[1] == 0.0f) position_relative_to_owner(30, 150);
                    else position_relative_to_owner(70, 150);
                }
                scale_x_11c += 0.4f;
                if (scale_x_11c > 4.0f) scale_x_11c = 1.0f;
                scale_y_120 = scale_x_11c;
                if (word_364 == 0) {
                                        if (owner_348->action_id_13c < 150 || owner_348->action_id_13c > 158) {
                        word_364 = 1;
                        if (params_340[1] == 0.0f) owner_348->byte_751 = 0;
                    }
                }
                if (word_364 == 1) {
                    if (color_a_113 >= 10) {
                        color_a_113 -= 10;
                    } else {
                        retire();
                        return;
                    }
                }
                { if (advance_frame()) retire(); return; }
            }
        }
    default:
        advance_frame();
        return;
    }
}
}
