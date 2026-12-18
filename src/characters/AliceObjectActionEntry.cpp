// JP1.06a AliceObject slot+3C @ 0x0050C1C0. Numeric states and offset views
// precede naming; complete callable and emitted metadata are compared together.
#include "AliceObjectActionEntry.hpp"
#include "engine/AngleAtan2.hpp"
#include <math.h>
namespace th105 {
#define MOTION reinterpret_cast<AliceEntryMotionView *>(reinterpret_cast<unsigned char *>(this)+4)
#define SELECT() select_sequence(static_cast<int>(parameters_340[2]))
#define MOVE() MOTION->set_components(parameters_340[0],parameters_340[1])
#define SPAWN(a,l,c) spawn_parented(a,position_x,position_y,facing,l,reinterpret_cast<const unsigned *>(payload),c)
#define UNSPAWN(a,l,c) spawn_unparented(a,position_x,position_y,facing,l,reinterpret_cast<const unsigned *>(payload),c)
#define AIM() { \
 field_12c=-atan2_degrees(static_cast<float>(opponent->position_y+100.0-position_y),static_cast<float>(opponent->position_x-position_x)); \
 field_370=(linked_object_34c->position_x-position_x)*(linked_object_34c->position_x-position_x); \
 field_374=(linked_object_34c->position_y-position_y)*(linked_object_34c->position_y-position_y); \
 float const distance=static_cast<float>(sqrt(field_374+field_370)); field_378=distance; scale_x=field_378*0.00390625; \
}
__forceinline static float random_float(int n) { return static_cast<float>(static_cast<unsigned>(selector_random_roll(n))); }
void AliceObjectEntryView::initialize_action_entry()
{
    velocity_x = 0;
    velocity_y = 0;
    field_370 = 0;
    field_374 = 0;
    field_378 = 0;
    field_384 = 0;
    field_37c = 0;
    field_386 = 0;
    field_380 = 0;
    remaining_hits = 0;
    field_364 = 0;
    field_366 = 0;
    field_368 = 0;
    field_36a = 0;
    field_36c = 0;
    switch (current_action) {
    case 800:
        remaining_hits = 1;
        field_12c = parameters_340[0];
        SELECT();
        return;

    case 801: {
        float payload[3];
        if (parameters_340[2] >= 2)
            SELECT();
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 10;
        }
        if (sequence_index == 7) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(803, 1, 3);
        }
        if (sequence_index == 10) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 12;
            remaining_hits = 8;
            SPAWN(801, 1, 3);
            for (float n = 0; n <= 3; n += 1.0) {
                payload[0] = 0;
                payload[1] = n * 90.0;
                payload[2] = 11;
                SPAWN(801, 1, 3);
            }
        }
        if (sequence_index == 11) {
            field_12c = parameters_340[1];
            scale_x = 1;
            scale_y = 0;
        }
        if (sequence_index == 12) {
            scale_x = 0;
            scale_y = 0;
        }
        return;
    }

    case 802:
        velocity_x = 40;
        velocity_y = 10;
        return;

    case 803: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(803, 1, 3);
        }
        if (sequence_index == 6 && linked_object_34c)
            AIM();
        return;
    }

    case 804:
        remaining_hits = 1;
        SELECT();
        if (sequence_index >= 7) {
            field_364 = selector_random_roll(15) + 5;
            float product = random_float(15)*static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(product + 0.5);
        }
        return;

    case 805: {
        float payload[3];
        if (parameters_340[2] >= 2)
            SELECT();
        if (sequence_index == 0) {
            velocity_x = 40;
            velocity_y = 0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(805, 1, 3);
        }
        if (sequence_index == 7 && linked_object_34c)
            AIM();
        return;
    }

    case 806:
        remaining_hits = 1;
        field_12c = parameters_340[0];
        SELECT();
        return;

    case 807:
        scale_x = 4;
        scale_y = 0.1f;
        field_12c = parameters_340[0];
        SELECT();
        field_364 = 0;
        return;

    case 810: {
        float payload[3];
        skill_index = 0;
        SELECT();
        if (sequence_index == 0) {
            remaining_hits = 4;
            if ((*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_348) + 0x604)) >= 2)
                remaining_hits = 5;
            if ((*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_348) + 0x604)) >= 4)
                ++remaining_hits;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(810, 1, 3);
        }
        if (sequence_index == 4 && linked_object_34c)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            field_12c = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case 811: {
        float payload[3];
        remaining_hits = 1;
        skill_index = 4;
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(811, 1, 3);
        }
        if (sequence_index == 2 && linked_object_34c)
            AIM();
        if (sequence_index == 3) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            field_12c = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case 815: {
        float payload[3];
        skill_index = 1;
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0)
            MOVE();
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(815, 1, 3);
            payload[2] = 4;
            UNSPAWN(815, 1, 3);
        }
        if (sequence_index == 4)
            field_12c = random_float(360);
        return;
    }

    case 816: {
        float payload[3];
        skill_index = 5;
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = parameters_340[0];
            velocity_y = parameters_340[1];
            remaining_hits = (*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_348) + 0x609)) >= 4;
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(816, 1, 3);
            payload[2] = 4;
            UNSPAWN(816, 1, 3);
        }
        if (sequence_index == 4)
            field_12c = random_float(360);
        return;
    }

    case 817: {
        float payload[3];
        skill_index = 9;
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0 || sequence_index == 9) {
            render_to_battle = 1;
            velocity_x = parameters_340[0];
            velocity_y = parameters_340[1];
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(817, 1, 3);
            payload[2] = 4;
            UNSPAWN(817, 1, 3);
        }
        if (sequence_index == 4)
            field_12c = random_float(360);
        return;
    }

    case 820: {
        float payload[4];
        skill_index = 2;
        SELECT();
        if (sequence_index == 0) {
            remaining_hits = 1;
            velocity_x = parameters_340[0];
            velocity_y = parameters_340[1];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            payload[3] = 0;
            SPAWN(820, 1, 4);
        }
        if (sequence_index == 6 && linked_object_34c)
            AIM();
        return;
    }

    case 821: {
        float payload[3];
        skill_index = 6;
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = -2;
            velocity_y = 0;
        }
        if (sequence_index == 4) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            spawn_unparented(821, static_cast<float>(position_x-static_cast<signed char>(facing) * 140), position_y, facing, 1, reinterpret_cast<const unsigned *>(payload), 3);
        }
        return;
    }

    case 825: {
        float payload[3];
        skill_index = 3;
        SELECT();
        if (sequence_index == 0) {
            remaining_hits = 4;
            if ((*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_348) + 0x607)) >= 2)
                remaining_hits = 5;
            if ((*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_348) + 0x607)) >= 4)
                ++remaining_hits;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN(810, 1, 3);
        }
        if (sequence_index == 4 && linked_object_34c)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            field_12c = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case 827:
        skill_index = 11;
        SELECT();
        if (sequence_index == 0 || sequence_index == 3 || sequence_index == 5 || sequence_index == 6)
            remaining_hits = 1;
        if (sequence_index == 2 || sequence_index == 4)
            field_370 = 0.4f;
        return;

    case 830:
        field_374 = 20;
        remaining_hits = 1;
        return;

    case 831: {
        float payload[3];
        skill_index = 7;
        remaining_hits = 1;
        collision_result = 0;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(831, 1, 3);
        }
        if (sequence_index == 6) {
            remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case 834: {
        float payload[3];
        remaining_hits = 1;
        skill_index = 7;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(834, 1, 3);
        }
        if (sequence_index == 6) {
            remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case 849: {
        float payload[3];
        SELECT();
        if (sequence_index == 1) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_index == 5 || sequence_index == 13)
            field_12c = parameters_340[0];
        if (sequence_index == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_index == 8) {
            for (int n = 0; n < 6; ++n) {
                payload[0] = n * 60.0 + 30.0;
                payload[1] = 0;
                payload[2] = 6;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(849, 1, 3);
                else
                    SPAWN(849, -1, 3);
            }
        }
        if (sequence_index == 10 && linked_object_34c)
            AIM();
        if (sequence_index == 11) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
            remaining_hits = 1;
            collision_result = 0;
            field_12c = parameters_340[0];
        }
        if (sequence_index == 14) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_index == 16) {
            for (int n = 0; n < 6; ++n) {
                payload[0] = n * 60.0 + 30.0;
                payload[1] = 0;
                payload[2] = 14;
                if (!(payload[0] <= 90.0) && !(payload[0] >= 270.0))
                    SPAWN(849, 1, 3);
                else
                    SPAWN(849, -1, 3);
            }
        }
        if (sequence_index == 19) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 10;
            SPAWN(849, 1, 3);
        }
        if (sequence_index == 22) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            field_12c = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case 850: {
        float payload[3];
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            float const dx = opponent->position_x-position_x;
            float const magnitude = static_cast<float>(fabs(static_cast<double>(dx)));
            velocity_x = magnitude / 42.0;
            if (velocity_x < 2)
                velocity_x = 2;
            velocity_y = 20;
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(850, -1, 3);
            payload[2] = 4;
            UNSPAWN(850, 1, 3);
            for (int angle = 0; angle < 360; angle += 45) {
                payload[0] = angle;
                payload[1] = 30;
                payload[2] = 5;
                UNSPAWN(850, 1, 3);
            }
        }
        if (sequence_index == 5)
            field_12c = random_float(360);
        return;
    }

    case 851: {
        float payload[4];
        field_378 = 20;
        field_37c = 100;
        SELECT();
        if (sequence_index == 0) {
            field_370 = position_x;
            field_374 = position_y;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(851, 1, 4);
        }
        if (sequence_index == 4 && linked_object_34c)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2;
            rotation_x = 70;
        }
        return;
    }

    case 852: {
        float payload[3];
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(852, 1, 3);
        }
        if (sequence_index == 6) {
            owner_348->dispatch_character_wave_handle(23);
            scale_x = 50;
            remaining_hits = 0;
            scale_y = 0.1f;
        }
        if (sequence_index == 7)
            rotation_y = 70;
        return;
    }

    case 853: {
        float payload[3];
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            float const dx = opponent->position_x-position_x;
            float const magnitude = static_cast<float>(fabs(static_cast<double>(dx)));
            velocity_x = magnitude / 22.0;
            if (velocity_x < 2)
                velocity_x = 2;
            velocity_y = 20;
        }
        if (sequence_index == 2) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            UNSPAWN(853, -1, 3);
            payload[2] = 4;
            UNSPAWN(853, 1, 3);
            for (int angle = 0; angle < 360; angle += 30) {
                payload[0] = angle;
                payload[1] = 40;
                payload[2] = 5;
                UNSPAWN(853, 1, 3);
            }
        }
        if (sequence_index == 5)
            field_12c = random_float(360);
        return;
    }

    case 854: {
        float payload[4];
        field_378 = 30;
        SELECT();
        if (sequence_index == 0) {
            field_370 = position_x;
            field_374 = position_y;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            payload[3] = 0;
            SPAWN(851, 1, 4);
        }
        if (sequence_index == 4 && linked_object_34c)
            AIM();
        if (sequence_index == 5) {
            scale_y = scale_x = 2;
            rotation_x = 70;
            field_12c = 0;
        }
        if (sequence_index == 6) {
            scale_y = scale_x = 2.5f;
            rotation_x = 70;
            field_12c = 0;
        }
        return;
    }

    case 855: {
        float payload[3];
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN(855, 1, 3);
        }
        if (sequence_index == 6) {
            owner_348->dispatch_character_wave_handle(27);
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case 856: {
        float payload[4];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(856, 1, 3);
        }
        if (sequence_index == 7 && linked_object_34c)
            AIM();
        if (sequence_index == 8) {
            field_370 = (static_cast<int>(parameters_340[3])%2) * 4 - 2.0;
            collision_result = 0;
            remaining_hits = 0;
            scale_x = 4;
            scale_y = 0.1f;
            field_12c = parameters_340[0];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 9;
            payload[3] = 0;
            SPAWN(856, 1, 4);
        }
        return;
    }

    case 857: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            SPAWN(857, -1, 3);
        }
        if (sequence_index == 3) {
            field_370 = 1;
            scale_y = scale_x = 0.25f;
        }
        if (sequence_index == 2) {
            field_12c = parameters_340[0];
            scale_y = 0;
            scale_x = 1.5f;
        }
        return;
    }

    case 858: {
        float payload[3];
        SELECT();
        if (sequence_index == 1) {
            velocity_x = 10;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 20;
            SPAWN(858, -1, 3);
            payload[2] = 24;
            SPAWN(858, -1, 3);
        }
        if (sequence_index == 21 || sequence_index == 22) {
            field_12c = parameters_340[0];
            MOVE();
        }
        if (sequence_index == 23) {
            scale_y = scale_x = 2.5f;
            rotation_x = random_float(5) + 70.0;
            field_12c = random_float(360);
            color_alpha = 0;
        }
        if (sequence_index >= 26 && sequence_index <= 32) {
            remaining_hits = 1;
            field_12c = parameters_340[0];
        }
        if (sequence_index == 33) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 34;
            SPAWN(858, 1, 3);
        }
        if (sequence_index == 34) {
            owner_348->dispatch_character_wave_handle(23);
            remaining_hits = 0;
            scale_x = 50;
            scale_y = 0.1f;
        }
        return;
    }

    case 859:
        SELECT();
        if (sequence_index == 6)
            scale_y = scale_x = static_cast<float>(random_float(10)*static_cast<double>(0.1f) + 0.5);
        return;

    case 900: {
        float payload[3];
        skill_index = 1;
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0)
            MOVE();
        if (sequence_index == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(900, 1, 3);
            payload[2] = 5;
            UNSPAWN(900, 1, 3);
        }
        if (sequence_index == 5)
            field_12c = random_float(360);
        return;
    }

    case 901: {
        float payload[3];
        remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(901, 1, 3);
        }
        if (sequence_index == 2 && linked_object_34c)
            AIM();
        if (sequence_index == 3 || sequence_index == 4) {
            scale_y = scale_x = 2;
            rotation_x = random_float(5) + 70.0;
            field_12c = random_float(360);
            color_alpha = 0;
        }
        return;
    }

    case 902:
        SELECT();
        if (sequence_index == 0) {
            remaining_hits = 1;
            field_12c = parameters_340[0];
            MOTION->set_components(parameters_340[0], 10);
            field_370 = position_x;
            field_374 = position_y;
        }
        if (sequence_index == 5)
            field_12c = parameters_340[0];
        return;

    case 903: {
        float payload[3];
        remaining_hits = 1;
        field_12c = parameters_340[0];
        SELECT();
        if (sequence_index <= 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 7.0;
            UNSPAWN(903, 1, 3);
            scale_y = 0.5f;
            scale_x = 3;
        }
        return;
    }

    case 980:
        continue_action_980();
        return;
        // Explicit no-op state has its own observed switch-table entry.

    case 998:
        return;

    case 999:
        SELECT();
        if (sequence_index == 0) {
            velocity_x = parameters_340[0];
            velocity_y = parameters_340[1];
        }
        return;
    }
}
#undef AIM
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT
#undef MOTION
}
