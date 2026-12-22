#include "characters/marisa/MarisaObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

// JP1.06a 0x004C8050: MarisaObject primary slot +0x3C action entry initializer.
// Evidence: docs/MARISA_OBJECT_ENTRY_2026_10_24.md.
namespace th105 {

#define SELECT() select_sequence(static_cast<int>(spawn_params[2]))
#define FRAME() set_sequence_frame(static_cast<int>(spawn_params[3]))
#define MOVE() set_velocity_polar(spawn_params[0], spawn_params[1])
#define SPAWN(a, l, c)                                                                           \
    spawn_parented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                  l, reinterpret_cast<const unsigned *>(payload), c)
#define UNSPAWN(a, l, c)                                                                           \
    spawn_unparented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                    l, reinterpret_cast<const unsigned *>(payload), c)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

__forceinline static float modulo_float(unsigned n) {
    return static_cast<float>(mt19937_next_u32() % n);
}

} // namespace th105

void MarisaObject::finalize_action() {
    velocity_x = 0;
    velocity_y = 0;
    work_float_0 = 0;
    work_float_1 = 0;
    work_float_2 = 0;
    work_float_3 = 0;
    graze_count = 0;
    work_float_4 = 0;
    clash_count = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    switch (current_action) {
    case 800:
        scale_y = scale_x = 2;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index > 1 && sequence_index < 6)
            scale_y = scale_x = 1;
        if (sequence_index == 7) {
            scale_y = scale_x = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 2.0);
            rotation_z = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 10.0);
            spawn_params[1] = magnitude;
        }
        return;
    case 801:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0)
            replace_secondary_animation(989, 20, 6, 2, 2);
        if (sequence_index == 1)
            replace_secondary_animation(989, 20, 6, 2, 2);
        if (sequence_index == 2) {
            unsigned const roll = selector_random_roll(80);
            rotation_z = static_cast<float>(static_cast<float>(roll) + spawn_params[0] - 40.0);
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 3;
        if (sequence_index == 4)
            attack_state.remaining_hits = 5;
        if (sequence_index == 5) {
            scale_y = scale_x = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 2.0);
            rotation_z = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 10.0);
            spawn_params[1] = magnitude;
            unsigned const heading = selector_random_roll(360);
            spawn_params[0] = static_cast<float>(heading);
        }
        return;
    case 802:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = 6;
            velocity_y = 12.5f;
        }
        if (sequence_index == 2) {
            work_float_0 = static_cast<float>(random_float(10) - 5.0);
            scale_y = scale_x = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 1.0);
            rotation_z = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 15.0);
            spawn_params[1] = magnitude;
            unsigned const heading = selector_random_roll(360);
            spawn_params[0] = static_cast<float>(heading);
        }
        if (sequence_index == 3) {
            work_float_0 = static_cast<float>(random_float(10) - 5.0);
            scale_y = scale_x = static_cast<float>(random_float(200) * static_cast<double>(0.01f) + 1.0);
            rotation_z = random_float(360);
            float const magnitude = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 15.0);
            spawn_params[1] = magnitude;
            unsigned const heading = selector_random_roll(360);
            spawn_params[0] = static_cast<float>(heading);
        }
        return;
    case 803:
        center_x = -40;
        attack_state.remaining_hits = 10;
        return;
    case 804:
        attack_state.remaining_hits = 1;
        return;
    case 809:
        scale_x = spawn_params[1];
        scale_y = spawn_params[1];
        color_alpha = 128;
        SELECT();
        rotation_z = spawn_params[0];
        return;
    case 810:
        rotation_z = random_float(360);
        SELECT();
        scale_y = scale_x = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.5);
        return;
    case 811: {
        float payload[4];
        attack_state.skill_index = 4;
        SELECT();
        if (sequence_index == 0) {
            work_float_0 = 5;
            attack_state.remaining_hits = 1;
            for (int n = 0; n < 16; ++n) {
                payload[0] = static_cast<float>(80.0 - random_float(160));
                payload[1] = static_cast<float>(random_float(250) * static_cast<double>(0.1f) + 10.0);
                payload[2] = 3;
                payload[3] = random_float(45);
                UNSPAWN(811, 1, 4);
            }
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            UNSPAWN(811, 1, 4);
            MOVE();
            rotation_z = spawn_params[0];
        }
        if (sequence_index == 2)
            work_float_0 = 1;
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(100) * static_cast<double>(0.04f) + 1.0);
            work_float_0 = static_cast<float>(random_float(20) - 10.0);
            work_float_1 = static_cast<float>(random_float(20) + 5.0);
        }
        if (sequence_index == 4)
            work_float_0 = 1;
        if (sequence_index == 5) {
            scale_y = scale_x = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_z = modulo_float(360);
        }
        return;
    }
    case 812:
        attack_state.skill_index = 8;
        attack_state.remaining_hits = 4;
        SELECT();
        return;
    case 817:
        attack_state.skill_index = 9;
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        if (sequence_index == 1 || sequence_index == 6)
            attack_state.remaining_hits = 6;
        if (sequence_index == 5) {
            scale_y = scale_x = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_z = modulo_float(360);
        }
        return;
    case 820: {
        float payload[3];
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_y = 10;
            velocity_x = spawn_params[0];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(820, -1, 3);
        }
        if (sequence_index == 1) {
            velocity_y = -25;
            velocity_x = 5;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(820, -1, 3);
        }
        if (sequence_index == 5) {
            scale_y = scale_x = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_z = modulo_float(360);
        }
        return;
    }
    case 821: {
        float payload[1];
        attack_state.skill_index = 6;
        attack_state.remaining_hits = 1;
        select_sequence(static_cast<int>(spawn_params[0]));
        if (sequence_index <= 2) {
            velocity_x = 6;
            velocity_y = 4.5f;
        }
        if (sequence_index == 5) {
            velocity_y = spawn_params[1];
            payload[0] = 7;
            UNSPAWN(821, 1, 1);
            payload[0] = 8;
            UNSPAWN(821, -1, 1);
        }
        if (sequence_index == 6)
            velocity_y = 0;
        return;
    }
    case 822: {
        float payload[3];
        attack_state.skill_index = 10;
        SELECT();
        graze_count = 0;
        if (sequence_index <= 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 12;
            SPAWN(822, -1, 3);
        } else {
            rotation_z = spawn_params[0];
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            payload[0] = spawn_params[0];
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(822, -1, 3);
            payload[2] = 8;
            SPAWN(822, -1, 3);
        }
        return;
    }
    case 825:
        attack_state.skill_index = 3;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index <= 3)
            replace_secondary_animation(sequence_index + 991, 20, 6, 2, 2);
        work_short_0 = 0;
        return;
    case 826:
        attack_state.skill_index = 7;
        attack_state.remaining_hits = 15;
        SELECT();
        if (sequence_index == 0) {
            center_x = -60;
            center_y = 0;
            scale_y = 1.2f;
        }
        if (sequence_index == 6) {
            center_x = -60;
            center_y = 0;
            scale_y = 1.8f;
        }
        return;
    case 827:
        work_float_1 = 255;
        attack_state.skill_index = 11;
        SELECT();
        attack_state.collision_result = 0;
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            scale_x = 0;
            scale_y = 0;
        }
        if (sequence_index == 5) {
            float product = static_cast<float>(random_float(150) * static_cast<double>(0.01f));
            scale_y = scale_x = static_cast<float>(product + 1.0);
        }
        return;
    case 848:
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 2) {
            rotation_z = spawn_params[0];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                work_float_1 = 1;
            else
                work_float_1 = -1;
        }
        return;
    case 849:
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 2)
            scale_y = scale_x = 2;
        if (sequence_index == 3 || sequence_index == 4 || sequence_index == 5) {
            attack_state.skill_index = 5;
            attack_state.remaining_hits = 5;
        }
        return;
    case 850:
        attack_state.remaining_hits = 1;
        scale_x = 3;
        scale_y = 1.5f;
        SELECT();
        if (sequence_index == 2)
            scale_y = scale_x = 2;
        return;
    case 851:
        scale_x = 10;
        scale_y = 0;
        SELECT();
        if (sequence_index == 2)
            scale_y = scale_x = 2;
        return;
    case 852:
        scale_x = 4;
        scale_y = 0;
        rotation_z = -30;
        SELECT();
        if (sequence_index == 2)
            scale_y = scale_x = 3;
        if (sequence_index == 5) {
            scale_x = 1;
            scale_y = 1;
            rotation_x = static_cast<float>(modulo_float(20) - 50.0);
            rotation_y = static_cast<float>(modulo_float(20) + 50.0);
            rotation_z = modulo_float(360);
        }
        return;
    case 853:
        scale_x = 4;
        scale_y = 0;
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 0 || sequence_index == 4) {
            replace_auxiliary_sprite(995);
            aux_sprite->scale_x = 22;
            aux_sprite->scale_y = 22;
            aux_sprite->position_x = 640;
            aux_sprite->position_y = 0;
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        if (sequence_index == 2)
            scale_y = scale_x = 3;
        if (sequence_index == 5) {
            scale_x = 1;
            scale_y = 1;
            rotation_x = facing * spawn_params[0];
            rotation_y = static_cast<float>(modulo_float(20) + 50.0);
            rotation_z = modulo_float(360);
        }
        if (sequence_index == 10) {
            ignores_time_stop = 1;
            work_float_0 = 1;
            scale_x = 0;
            scale_y = 0;
            rotation_x = 75;
        }
        if (sequence_index == 11) {
            ignores_time_stop = 1;
            scale_y = scale_x = spawn_params[1];
            rotation_x = 75;
        }
        return;
    case 854:
        scale_x = 10;
        attack_state.remaining_hits = 1;
        scale_y = 1;
        rotation_z = spawn_params[0];
        return;
    case 855:
        scale_x = 2;
        attack_state.remaining_hits = 1;
        scale_y = 1;
        return;
    case 856:
        SELECT();
        if (sequence_index == 6) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
        }
        return;
    case 857:
        rotation_z = spawn_params[0];
        SELECT();
        return;
    case 858:
        ignores_time_stop = 1;
        SELECT();
        if (sequence_index == 4) {
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (sequence_index == 5)
            rotation_z = modulo_float(360);
        return;
    case 859: {
        float payload[4];
        if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
            work_float_0 = 8;
        else
            work_float_0 = -8;
        SELECT();
        FRAME();
        if (sequence_index < 4 && frame_index == 0) {
            rotation_z = random_float(360);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = sequence_index;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            owner_character->spawn_owned_object_via_manager(
                859, position_x, position_y, static_cast<unsigned char>(facing), 1,
                reinterpret_cast<const unsigned *>(payload), 4);
        }
        if (sequence_index < 4 && frame_index == 1)
            rotation_z = spawn_params[0];
        return;
    }
    case 860: {
        float payload[4];
        SELECT();
        FRAME();
        if (sequence_index == 0) {
            work_float_0 = 5;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            payload[3] = 0;
            attack_state.remaining_hits = 6;
            UNSPAWN(860, 1, 4);
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(860, 1, 4);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(100) * static_cast<double>(0.01f) + 0.5);
            unsigned const heading = selector_random_roll(360);
            spawn_params[0] = static_cast<float>(heading);
            unsigned const magnitude = selector_random_roll(30) + 10;
            spawn_params[1] = static_cast<float>(magnitude);
            work_float_0 = static_cast<float>(random_float(20) - 10.0);
            work_float_1 = static_cast<float>(random_float(20) + 5.0);
        }
        if (sequence_index == 4)
            work_float_0 = 5;
        return;
    }
    case 861:
        SELECT();
        FRAME();
        if (sequence_index < 4 && frame_index == 0) {
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            work_short_0 = 0;
        }
        if (sequence_index < 4 && frame_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(100) * static_cast<double>(0.01f) + 0.5);
        }
        if (sequence_index == 5)
            work_float_0 = 0.75f;
        return;
    case 863: {
        float payload[4];
        SELECT();
        if (sequence_index == 0) {
            velocity_y = 10;
            velocity_x = static_cast<float>(((owner_character->attack_state.opponent->position_x - position_x) / 50.0) * facing);
        }
        if (sequence_index == 1) {
            velocity_y = -25;
            velocity_x = 5;
        }
        if (sequence_index == 3) {
            attack_state.collision_result = 0;
            work_float_0 = 1;
            attack_state.remaining_hits = 1;
            for (int n = 0; n < 3; ++n) {
                payload[0] = -modulo_float(180);
                payload[1] = static_cast<float>(modulo_float(50) * static_cast<double>(0.1f) + 15.0);
                payload[2] = 5;
                payload[3] = random_float(15);
                if (payload[0] < 0)
                    work_short_0 = 1;
                else
                    work_short_0 = -1;
                spawn_unparented_related_object(
                    863,
                    static_cast<float>(static_cast<int>(facing * sequence_time * 20) + position_x),
                    position_y, static_cast<unsigned char>(facing),
                    static_cast<unsigned char>(work_short_0),
                    reinterpret_cast<const unsigned *>(payload), 4);
            }
        }
        if (sequence_index == 4)
            work_float_0 = 1;
        if (sequence_index == 5) {
            scale_y = scale_x = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_z = modulo_float(360);
        }
        return;
    }
    case Marisa::ORBITER_OBJECT:
        SELECT();
        if (sequence_index == 8) {
            double const heading = spawn_params[0];
            attack_state.remaining_hits = 1;
            rotation_z = static_cast<float>(heading);
        }
        if (sequence_index == 19) {
            scale_x = 2;
            attack_state.remaining_hits = 1;
            if (parent_object)
                rotation_z = static_cast<float>(
                    lookup_orientation_sine_quantized_abs(static_cast<float>(
                        -parent_object->spawn_params[0] - owner_character->orbit_angle)) *
                    -4.0);
            scale_y = 0.1f;
        }
        return;
    case 869: {
        float payload[4];
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 1 || sequence_index == 3 || sequence_index == 5)
            scale_x = 10;
        if (sequence_index == 2)
            scale_x = 10;
        if (sequence_index == 4)
            scale_x = 6;
        if (sequence_index == 6)
            scale_x = 4;
        if (sequence_index == 10) {
            scale_x = 10;
            scale_y = 0;
        }
        if (sequence_index == 11) {
            payload[0] = spawn_params[0];
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(869, 1, 3);
            payload[1] = 5;
            payload[2] = 9;
            payload[3] = 0.2f;
            SPAWN(869, 1, 4);
            payload[1] = 15;
            payload[3] = 0.4f;
            SPAWN(869, 1, 4);
        }
        if (sequence_index == 12)
            scale_y = scale_x = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 0.5);
        return;
    }
    case 900: {
        float payload[4];
        SELECT();
        if (sequence_index <= 3) {
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
            work_float_0 = attack_state.opponent->position_x;
            work_float_1 = static_cast<float>(attack_state.opponent->position_y + 100.0);
            replace_secondary_animation(sequence_index + 991, 30, 10, 1, 2);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = static_cast<float>(sequence_index + 4);
            payload[3] = 0;
            UNSPAWN(900, 1, 4);
            work_float_2 = static_cast<float>(random_float(10) - 5.0);
        }
        if (sequence_index == 12) {
            switch (g_battle_difficulty) {
            case 3: work_short_1 = 240; break;
            case 2: work_short_1 = 180; break;
            case 0: case 1: work_short_1 = 120; break;
            }
        }
        if (sequence_index == 13) {
            attack_state.remaining_hits = 0;
            scale_y = scale_x = 0.1f;
        }
        if (sequence_index >= 14 && sequence_index <= 17) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
        }
        if (sequence_index == 18)
            attack_state.remaining_hits = 1;
        return;
    }
    case 901:
        SELECT();
        if (sequence_index == 8) {
            double const heading = spawn_params[0];
            attack_state.remaining_hits = 1;
            rotation_z = static_cast<float>(heading);
        }
        if (sequence_index >= 11 && sequence_index <= 14) {
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index >= 15 && sequence_index <= 18)
            rotation_z = spawn_params[0];
        if (sequence_index == 19) {
            scale_x = 2;
            attack_state.remaining_hits = 0;
            rotation_z = spawn_params[0];
            scale_y = 0.1f;
        }
        return;
    case 902:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 1) {
            scale_y = scale_x = static_cast<float>(modulo_float(100) * static_cast<double>(0.01f) + 1.0);
            rotation_z = modulo_float(360);
        }
        return;
    case 910: {
        float payload[3];
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 1) {
            velocity_x = 0;
            velocity_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(910, 1, 3);
        }
        if (sequence_index == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(910, 1, 3);
        }
        if (sequence_index == 4)
            attack_state.remaining_hits = 15;
        if (sequence_index == 5) {
            center_x = 0;
            center_y = 95;
            rotation_z = spawn_params[0];
        }
        if (sequence_index == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(910, 1, 3);
        }
        if (sequence_index == 8) {
            color_red = 0;
            color_green = 48;
        }
        return;
    }
    case 912:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[0];
        SELECT();
        FRAME();
        work_short_0 = 0;
        return;
    case 913:
        color_alpha = 255;
        scale_x = 1;
        color_red = 255;
        color_green = 255;
        scale_y = 1;
        color_blue = 255;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        rotation_z = spawn_params[0];
        SELECT();
        FRAME();
        if (sequence_index <= 3) {
            scale_x = 0.5f;
            scale_y = 0.5f;
            work_float_0 = static_cast<float>(random_float(1) * 16.0 - 8.0);
            MOVE();
        }
        return;
    case 920: {
        float payload[4];
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 1 || sequence_index == 3 || sequence_index == 5)
            scale_x = 10;
        if (sequence_index == 2)
            scale_x = 10;
        if (sequence_index == 4)
            scale_x = 6;
        if (sequence_index == 6)
            scale_x = 4;
        if (sequence_index == 10) {
            scale_x = 10;
            scale_y = 0;
        }
        if (sequence_index == 11) {
            payload[0] = spawn_params[0];
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(920, 1, 3);
            payload[1] = 5;
            payload[2] = 9;
            payload[3] = 0.2f;
            SPAWN(920, 1, 4);
            payload[1] = 15;
            payload[3] = 0.4f;
            SPAWN(920, 1, 4);
        }
        if (sequence_index == 12)
            scale_y = scale_x = static_cast<float>(random_float(5) * static_cast<double>(0.1f) + 0.5);
        return;
    }
    case 921:
        rotation_z = random_float(360);
        SELECT();
        attack_state.remaining_hits = 1;
        MOVE();
        scale_y = scale_x = static_cast<float>(random_float(50) * static_cast<double>(0.01f) + 0.75);
        return;
    case 989: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[0];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(989, 1, 3);
            color_red = 0;
            color_green = 0;
            color_blue = 0;
        }
        if (sequence_index == 1)
            color_alpha = 0;
        return;
    }
    case 980:
        start_common_particle();
        return;
    case 990:
        screen_space = 0;
        return;
    case 998:
        rotation_z = 0;
        rotation_y = 60;
        return;
    case 999:
        SELECT();
        if (sequence_index == 4) {
            velocity_x = spawn_params[0];
            velocity_y = spawn_params[1];
        }
        return;
    }
}

namespace th105 {

#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef FRAME
#undef SELECT

} // namespace th105
