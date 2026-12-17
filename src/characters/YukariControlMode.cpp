#include "YukariControlMode.hpp"

namespace th105 {

#define R(n) static_cast<unsigned>(selector_random_roll(n))
#define READY (action_13c == 700 || action_13c == 0)
#define FRONT (*reinterpret_cast<YukariControlSequenceView *>(sequence_55c)->at(0))

void YukariControlModeView::update_control_mode()
{
    float params[3];
    --word_768;
    command_724 = 0;
    command_728 = 0;
    control_6b4 = 0;
    control_6b8 = 0;
    control_6bc = 0;
    control_6c0 = 0;
    control_6c4 = 0;
    control_6c8 = 0;
    control_6cc = 0;
    control_6d0 = 0;

    if (action_13c > 49 && action_13c < 150) {
        word_76c = 0;
        word_76a = 0;
        word_766 = 0;
        word_768 = 0;
        word_764 = 0;
    }
    if (action_13c <= 199) {
        word_76c = 0;
        word_764 = 0;
    }
    if (sequence_state_55a < 1)
        return;

    switch (FRONT) {
    case 0:
    case 1:
    case 2:
    case 3:
        if (word_76a == 0 && READY) {
            set_action(770);
            word_76a = 1;
            return;
        }
        if (word_76a == 1) {
            if (opponent_170->health_174 > 0) {
                if (READY) {
                    face_opponent_and_flip_horizontal_velocity();
                    set_action(710);
                    word_76a = 1;
                    return;
                }
            } else {
                word_76a = 1;
            }
        }
        return;

    case 4:
    case 5:
    case 6:
    case 7:
        if (word_76a == 0 && READY) {
            set_action(770);
            word_76a = 1;
            return;
        }
        if (word_76a == 1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(720);
            word_76a = 2;
            return;
        }
        if (word_76a == 2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            set_action(721);
            word_76a = 1;
            return;
        }
        return;

    case 8:
    case 9:
    case 10:
    case 11:
        if (word_76a >= 1) {
            --word_7c0;
            if (word_7c0 <= 0 &&
                (action_13c == 700 || action_13c == 705 || action_13c == 706 ||
                 (action_13c >= 701 && action_13c <= 703 && sequence_13e > 0) ||
                 action_13c == 704)) {
                face_opponent_and_flip_horizontal_velocity();
                set_action(730);
                return;
            }
        }
        if (word_7be > 0) {
            if (owner_168->health_174 <= 0)
                word_7be = 0;
            int period;
            switch (g_battle_difficulty) {
            case 3: period = 6; break;
            case 2: period = 8; break;
            case 1: period = 9; break;
            case 0: period = 10; break;
            }
            if (word_7be % period == 0) {
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 0.0f;
                spawn_owned_object_via_manager(
                    920,
                    static_cast<float>(x_ec + (100.0 - static_cast<float>(R(300))) * static_cast<float>(facing_104)),
                    static_cast<float>((y_f0 + 300.0) - static_cast<float>(R(400))),
                    static_cast<unsigned char>(facing_104),
                    -1,
                    reinterpret_cast<int>(params),
                    3);
            }
            --word_7be;
        }
        if (word_76a == 0 && READY) {
            set_action(770);
            word_76a = 1;
            return;
        }
        if (word_76a == 1) {
            if (opponent_170->health_174 > 0 && READY) {
                face_opponent_and_flip_horizontal_velocity();
                if (facing_104 == 1) {
                    if (x_ec < 180.0f) {
                        set_action(705);
                        field_778 = 5.0f;
                        word_768 = static_cast<short>(selector_random_roll(30) + 30);
                        return;
                    } else {
                        if (R(100) > 50) {
                            set_action(705);
                            field_778 = 4.0f;
                            word_768 = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        } else {
                            set_action(706);
                            field_77c = -4.0f;
                            word_768 = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        }
                    }
                } else {
                    if (x_ec > 1100.0f) {
                        set_action(705);
                        field_778 = 5.0f;
                        word_768 = static_cast<short>(selector_random_roll(30) + 30);
                        return;
                    } else {
                        if (R(100) > 50) {
                            set_action(705);
                            field_778 = 4.0f;
                            word_768 = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        } else {
                            set_action(706);
                            field_77c = -4.0f;
                            word_768 = static_cast<short>(selector_random_roll(30) + 30);
                            return;
                        }
                    }
                }
            } else {
                if ((action_13c == 705 || action_13c == 706) && word_768 <= 0) {
                    word_76a = 2;
                    set_action(700);
                    return;
                }
            }
        }
        if (word_76a == 2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            word_76c = static_cast<short>(selector_random_roll(3));
            if (word_76c == 0) {
                if ((x_ec >= 640.0f && facing_104 == 1) || (x_ec <= 640.0f && facing_104 == -1)) {
                    field_780 = -static_cast<float>(R(3)) - 6.0;
                    field_784 = static_cast<float>(R(4)) + 8.0;
                    field_788 = 0.2f;
                    set_action(703);
                    word_76a = 1;
                    return;
                } else {
                    field_784 = static_cast<float>(R(4)) + 8.0;
                    field_788 = 0.2f;
                    field_780 = static_cast<float>(R(3)) + 6.0;
                    set_action(702);
                    word_76a = 1;
                    return;
                }
            }
            if (word_76c == 1) {
                field_784 = static_cast<float>(R(4)) + 8.0;
                field_788 = 0.2f;
                field_780 = static_cast<float>(R(3)) + 6.0;
                set_action(702);
                word_76a = 1;
                return;
            }
            if (word_76c == 2) {
                if (x_ec <= 640.0f) {
                    facing_104 = 1;
                    field_780 = static_cast<float>(R(3)) + 6.0;
                    field_784 = static_cast<float>(R(4)) + 8.0;
                    field_788 = 0.2f;
                    word_76a = 1;
                    set_action(702);
                } else {
                    facing_104 = -1;
                    field_780 = static_cast<float>(R(3)) + 6.0;
                    field_784 = static_cast<float>(R(4)) + 8.0;
                    field_788 = 0.2f;
                    word_76a = 1;
                    set_action(702);
                }
                word_76a = 1;
                return;
            }
        }
        return;

    case 12:
    case 13:
    case 14:
    case 15:
        if (health_174 <= max_health_176 * static_cast<double>(0.33f)) {
            if (word_7c2 <= 0) {
                switch (g_battle_difficulty) {
                case 3: word_7c2 = 60; break;
                case 2: word_7c2 = 65; break;
                case 1:
                case 0: word_7c2 = 70; break;
                }
                params[0] = 0.0f;
                params[1] = 0.0f;
                params[2] = 0.0f;
                spawn_owned_object_via_manager(
                    930,
                    opponent_170->x_ec,
                    static_cast<float>(opponent_170->y_f0 + 100.0),
                    static_cast<unsigned char>(facing_104),
                    1,
                    reinterpret_cast<int>(params),
                    3);
            }
            --word_7c2;
        }
        if (word_7c4 > 0) {
            if (word_7c4 % 10 == 0) {
                dispatch_character_wave_handle(22);
                float burst[3];
                burst[0] = 0.0f;
                burst[1] = 40.0f;
                burst[2] = 1.0f;
                if (word_7c6 == 0) {
                    spawn_owned_object_via_manager(
                        930,
                        static_cast<float>((facing_104 == -1) * 1280.0),
                        static_cast<float>(y_f0 + 100.0),
                        static_cast<unsigned char>(facing_104),
                        1,
                        reinterpret_cast<int>(burst),
                        3);
                } else {
                    double off = word_7c6 * 75.0;
                    spawn_owned_object_via_manager(
                        930,
                        static_cast<float>((facing_104 == -1) * 1280.0),
                        static_cast<float>(off + (y_f0 + 100.0)),
                        static_cast<unsigned char>(facing_104),
                        1,
                        reinterpret_cast<int>(burst),
                        3);
                    spawn_owned_object_via_manager(
                        930,
                        static_cast<float>((facing_104 == -1) * 1280.0),
                        static_cast<float>((y_f0 + 100.0) - word_7c6 * 75.0),
                        static_cast<unsigned char>(facing_104),
                        1,
                        reinterpret_cast<int>(burst),
                        3);
                }
                ++word_7c6;
            }
            --word_7c4;
        }
        if (word_76a == 0 && READY) {
            set_action(770);
            word_76a = 1;
            return;
        }
        if (word_76a == 1 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            if (health_174 <= max_health_176 * static_cast<double>(0.33f)) {
                ++word_76e;
                word_76a = 2;
                set_action(741);
                return;
            }
            if (word_76e % 2 == 0) {
                word_76a = 2;
                ++word_76e;
                set_action(740);
                return;
            }
            word_76a = 2;
            ++word_76e;
            set_action(741);
            return;
        }
        if (word_76a == 2 && READY) {
            face_opponent_and_flip_horizontal_velocity();
            word_76c = static_cast<short>(selector_random_roll(3));
            if (word_76c == 0) {
                if ((x_ec >= 640.0f && facing_104 == 1) || (x_ec <= 640.0f && facing_104 == -1)) {
                    field_780 = -static_cast<float>(R(3)) - 6.0;
                    field_784 = static_cast<float>(R(4)) + 8.0;
                    field_788 = 0.3f;
                    set_action(703);
                    word_76a = 1;
                    return;
                } else {
                    field_784 = static_cast<float>(R(4)) + 8.0;
                    field_788 = 0.3f;
                    field_780 = static_cast<float>(R(3)) + 6.0;
                    set_action(702);
                    word_76a = 1;
                    return;
                }
            }
            if (word_76c == 1) {
                field_784 = static_cast<float>(R(4)) + 8.0;
                field_788 = 0.3f;
                field_780 = static_cast<float>(R(3)) + 6.0;
                set_action(702);
                word_76a = 1;
                return;
            }
            if (word_76c == 2) {
                if (x_ec <= 640.0f) {
                    facing_104 = 1;
                    field_780 = static_cast<float>(R(3)) + 6.0;
                    field_784 = static_cast<float>(R(4)) + 8.0;
                } else {
                    facing_104 = -1;
                    field_780 = static_cast<float>(R(3)) + 6.0;
                    field_784 = static_cast<float>(R(4)) + 8.0;
                }
                word_76a = 1;
                field_788 = 0.3f;
                set_action(702);
                word_76a = 1;
                return;
            }
        }
        return;

    case 248:
    case 249:
    case 250:
    case 251:
    case 252:
    case 253:
    case 254:
    case 255:
        if (action_13c == 700)
            set_action(0);
        update_cpu_action_policy();
        return;

    case 16:
    case 17:
    case 18:
    case 19:
        if (action_13c == 750 && sequence_13e == 2) {
            if (word_7c8 % 300 == 0) {
                float count;
                switch (g_battle_difficulty) {
                case 3: count = 10.0f; break;
                case 2: count = 8.0f; break;
                case 1: count = 6.0f; break;
                case 0: count = 6.0f; break;
                }
                float const phase = static_cast<float>(R(360));
                for (float n = 0.0f; n < count; n += 1.0) {
                    params[0] = static_cast<float>(n * (360.0 / count) + phase);
                    params[1] = static_cast<float>(360.0 / count);
                    params[2] = 1.0f;
                    spawn_owned_object_via_manager(
                        940,
                        x_ec,
                        static_cast<float>(y_f0 + 100.0),
                        static_cast<unsigned char>(facing_104),
                        1,
                        reinterpret_cast<int>(params),
                        3);
                }
                params[2] = 5.0f;
                spawn_owned_object_via_manager(
                    940,
                    x_ec,
                    static_cast<float>(y_f0 + 100.0),
                    static_cast<unsigned char>(facing_104),
                    1,
                    reinterpret_cast<int>(params),
                    3);
                dispatch_character_wave_handle(53);
            }
            ++word_7c8;
        }
        if (word_76a == 0 && READY) {
            set_action(771);
            word_76a = 1;
            return;
        }
        return;
    }
}

#undef FRONT
#undef READY
#undef R

} // namespace th105
