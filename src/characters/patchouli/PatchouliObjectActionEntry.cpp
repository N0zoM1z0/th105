// JP1.06a 0x0052D200: PatchouliObject primary slot +0x3C action entry initializer.
// See docs/PATCHOULI_OBJECT_ENTRY_2026_10_24.md.
#include "characters/FighterCommandBits.hpp"
#include "characters/patchouli/PatchouliObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliActions.hpp"

using namespace th105;

namespace th105 {

#define SELECT() select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]))
#define MOVE() set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed])
#define SPAWN(a, l, c)                                                                           \
    spawn_parented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                  l, payload, c)
#define UNSPAWN(a, l, c)                                                                           \
    spawn_unparented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                    l, payload, c)
#define SCALE(n, factor, base)                                                             \
    scale_y = scale_x = static_cast<float>(random_float(n) * static_cast<double>(factor) + \
                                           static_cast<double>(base))
#define ROUND_SCALE(n, factor, base)                                                 \
    {                                                                                \
        float const product = random_float(n) * static_cast<double>(factor);         \
        scale_y = scale_x = static_cast<float>(product + static_cast<double>(base)); \
    }

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

} // namespace th105

void PatchouliObject::finalize_action() {
    velocity_x = 0;
    velocity_y = 0;
    work_float_0 = 0;
    work_float_1 = 0;
    work_float_2 = 0;
    graze_count = 0;
    work_float_3 = 0;
    clash_count = 0;
    work_float_4 = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    switch (current_action) {
    case PatchouliObjectShot4B:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1)
            ROUND_SCALE(50, 0.01f, 1.0);
        if (sequence_index == 2)
            attack_state.remaining_hits = 3;
        return;
    case PatchouliObjectShotC:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 2)
            work_float_0 = 0.7f;
        if (sequence_index == 6)
            MOVE();
        if (sequence_index == 8) {
            work_float_0 = 0.5f;
            MOVE();
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 9) {
            attack_state.remaining_hits = 6;
            MOVE();
        }
        if (sequence_index == 10) {
            ROUND_SCALE(50, 0.01f, 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 11)
            ROUND_SCALE(50, 0.01f, 1.0);
        return;
    case PatchouliObjectSummerRed: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 0;
        SELECT();
        if (sequence_index == 0 || sequence_index == 6) {
            payload[0] = spawn_params[SpawnParamHeading];
            payload[1] = 0;
            payload[2] = 4;
            UNSPAWN(PatchouliObjectSummerRed, 1, 3);
        }
        if (sequence_index == 0 || sequence_index == 1 || sequence_index == 6)
            MOVE();
        if (sequence_index == 5) {
            SCALE(70, 0.01f, 0.8f);
            work_float_0 = 3.0 - random_float(6);
        }
        return;
    }
    case PatchouliObjectSummerFlame:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 5;
        SELECT();
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            MOVE();
            work_float_0 = random_float(10) - 5.0;
        }
        return;
    case PatchouliObjectWinterElement:
        work_float_0 = 0.5f;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 1;
        SELECT();
        if (sequence_index == 0) {
            scale_y = 1.75f;
            attack_state.remaining_hits = 3;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = static_cast<unsigned char>(facing);
            velocity_y = 60;
            attack_state.remaining_hits = 3;
            attack_state.collision_result = 0;
        }
        if (sequence_index == 3)
            rotation_x = 85;
        if (sequence_index == 5) {
            rotation_z = random_float(360);
            SCALE(50, 0.01f, 1.0);
            MOVE();
        }
        return;
    case PatchouliObjectCondensedBubble:
        attack_state.skill_index = 6;
        SELECT();
        if (sequence_index == 0 || sequence_index == 3) {
            scale_y = scale_x = 0.1f;
            attack_state.remaining_hits = 1;
            MOVE();
            work_float_0 = velocity_x;
            work_float_1 = velocity_y;
            velocity_x = 0;
            velocity_y = 0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE(75, 0.01f, 1.0);
            MOVE();
        }
        if (sequence_index == 5 || sequence_index == 6) {
            SCALE(30, 0.01f, 0.9f);
            MOVE();
            attack_state.remaining_hits = 1;
        }
        return;
    case PatchouliObjectSpringWind:
        work_float_0 = random_float(10) + 5.0;
        attack_state.skill_index = 2;
        SELECT();
        if (sequence_index == 1) {
            rotation_x = random_float(80) + 50.0;
            rotation_y = random_float(80) - 40.0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        return;
    case PatchouliObjectFlashOfSpring:
        attack_state.skill_index = 7;
        SELECT();
        if (sequence_index == 1) {
            color_alpha = 0;
            scale_y = scale_x = 3;
        }
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 3)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5) {
            SCALE(100, 0.01f, 0.5);
        }
        if (sequence_index == 7) {
            rotation_z = random_float(360);
            SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 8)
            attack_state.remaining_hits = 1;
        if (sequence_index == 9) {
            rotation_z = random_float(360);
            rotation_y = random_float(150) - 75.0;
            rotation_x = random_float(150) - 75.0;
        }
        return;
    case PatchouliObjectAutumnEdge: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 3;
        SELECT();
        if (sequence_index == 0) {
            color_alpha = 0;
            work_float_0 = position_x - owner_character->position_x;
            work_float_1 = position_y - owner_character->position_y;
            payload[0] = spawn_params[SpawnParamHeading];
            payload[1] = 40;
            payload[2] = 2;
            UNSPAWN(PatchouliObjectAutumnEdge, 1, 3);
        }
        if (sequence_index == 2) {
            color_alpha = 0;
            work_float_0 = position_x - owner_character->position_x;
            work_float_1 = position_y - owner_character->position_y;
            attack_state.remaining_hits = 1;
        }
        return;
    }
    case PatchouliObjectAutumnBlade: {
        float payload[3];
        attack_state.skill_index = 8;
        SELECT();
        if (sequence_index == 0) {
            MOVE();
            attack_state.remaining_hits = 3;
            if (owner_character->skill_levels[8] >= 2)
                attack_state.remaining_hits = 4;
            if (owner_character->skill_levels[8] >= 4)
                attack_state.remaining_hits = 5;
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(PatchouliObjectAutumnBlade, 1, 3);
        }
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case PatchouliObjectUnlistedSkillSlot4: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 13;
        SELECT();
        if (sequence_index == 0) {
            velocity_y = 5;
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 1;
            SPAWN(PatchouliObjectUnlistedSkillSlot4, 1, 3);
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 3;
            aux_sprite->scale_y = 2;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = static_cast<unsigned char>(facing);
        }
        return;
    }
    case PatchouliObjectDoyouSpear: {
        float payload[4];
        attack_state.skill_index = 4;
        SELECT();
        if (sequence_index == 0) {
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = static_cast<unsigned char>(facing);
            velocity_y = 60;
            attack_state.remaining_hits = 1;
            payload[1] = 15;
            payload[2] = 3;
            payload[3] = 0;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                UNSPAWN(PatchouliObjectDoyouSpear, 1, 4);
            }
        }
        if (sequence_index == 2) {
            work_float_0 = random_float(10) - 5.0;
            attack_state.remaining_hits = 1;
            rotation_z = random_float(360);
            MOVE();
            SCALE(25, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
        }
        if (sequence_index == 4) {
            rotation_z = random_float(360);
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 5) {
            work_float_0 = random_float(14) - 7.0;
            rotation_z = random_float(360);
            MOVE();
            SCALE(100, 0.01f, 0.5);
        }
        return;
    }
    case PatchouliObjectEmeraldCity: {
        float payload[3];
        attack_state.skill_index = 9;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = static_cast<float>(position_y + 320.0);
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            velocity_y = 80;
            payload[1] = 15;
            payload[2] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                spawn_unparented_related_object(PatchouliObjectEmeraldCity, position_x,
                                                static_cast<float>(position_y + 320.0),
                                                static_cast<unsigned char>(facing), 1,
                                                payload, 3);
            }
        }
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            ROUND_SCALE(60, 0.01f, 0.7f);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = static_cast<float>(position_y + 480.0);
            aux_sprite->scale_x = 3;
            aux_sprite->scale_y = 3;
            aux_sprite->facing = static_cast<unsigned char>(facing);
            velocity_y = 80;
            payload[1] = 15;
            payload[2] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) + n * 60.0;
                spawn_unparented_related_object(PatchouliObjectEmeraldCity, position_x,
                                                static_cast<float>(position_y + 480.0),
                                                static_cast<unsigned char>(facing), 1,
                                                payload, 3);
            }
        }
        return;
    }
    case 822:
        attack_state.remaining_hits = 3;
        replace_auxiliary_sprite(990);
        aux_sprite->position_x = position_x;
        aux_sprite->position_y = 0;
        aux_sprite->facing = static_cast<unsigned char>(facing);
        return;
    case 823:
        attack_state.remaining_hits = 1;
        scale_y = scale_x = 2;
        return;
    case PatchouliObjectMelee: {
        float payload[3];
        SELECT();
        if (sequence_index == 5) {
            scale_y = scale_x = 0.2f;
            work_float_0 = position_x - owner_character->position_x;
            work_float_1 = position_y - owner_character->position_y;
            attack_state.remaining_hits = 4;
        }
        if (sequence_index == 7 && spawn_params[1] == 1)
            scale_y = scale_x = 1.5f;
        if (sequence_index == 8) {
            scale_y = scale_x = 0.2f;
            work_short_1 = 0;
            work_float_0 = position_x - owner_character->position_x;
            work_float_1 = position_y - owner_character->position_y;
            attack_state.remaining_hits = 0;
        }
        if (sequence_index == 9)
            flag_0 = 1;
        if (sequence_index == 10) {
            flag_0 = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 11;
            UNSPAWN(PatchouliObjectMelee, 1, 3);
        }
        if (sequence_index == 11) {
            flag_0 = 1;
            rotation_y = 70;
        }
        if (sequence_index == 12) {
            attack_state.remaining_hits = 0;
            flag_0 = 1;
        }
        if (sequence_index == 13) {
            flag_0 = 1;
            work_float_0 = random_float(10) + 5.0;
            rotation_x = random_float(80) + 50.0;
            rotation_y = random_float(80) - 40.0;
            rotation_z = random_float(360);
        }
        return;
    }
    case PatchouliObjectStElmoPillarA:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            ignores_time_stop = 1;
            scale_y = scale_x = 0;
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 3)
            work_float_0 = 0.5f;
        if (sequence_index == 4) {
            ROUND_SCALE(10, 0.1f, 0.25);
            work_short_0 = selector_random_roll(40);
        }
        if (sequence_index == 5) {
            MOVE();
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 6) {
            ROUND_SCALE(10, 0.1f, 0.75);
            rotation_z = random_float(360);
        }
        return;
    case PatchouliObjectNoachianDeluge:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 1)
            MOVE();
        if (sequence_index == 3) {
            work_float_0 = 0.5f;
            MOVE();
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        return;
    case PatchouliObjectElementalHarvester:
        scale_y = scale_x = 0;
        SELECT();
        if (sequence_index == 3) {
            ROUND_SCALE(75, 0.01f, 0.75);
            rotation_z = random_float(360);
            work_float_0 = random_float(10) + 10.0;
        }
        return;
    case PatchouliObjectRoyalFlare:
        rotation_z = spawn_params[SpawnParamHeading];
        ignores_time_stop = 1;
        SELECT();
        if (sequence_index == 0)
            work_float_0 = 1;
        if (sequence_index == 4) {
            scale_y = 0;
            if (spawn_params[1] == 0) {
                work_float_2 = 2;
                float product = random_float(5) * static_cast<double>(0.1f);
                work_float_0 = product + 0.5;
                work_float_1 = 1;
            }
            if (spawn_params[1] == 1) {
                work_float_2 = -4;
                float product = random_float(2) * static_cast<double>(0.1f);
                work_float_0 = product + static_cast<double>(0.2f);
                work_float_1 = 1;
            }
        }
        if (sequence_index == 6)
            ROUND_SCALE(10, 0.1f, 0.5);
        if (sequence_index == 7)
            ROUND_SCALE(125, 0.01f, 0.75);
        return;
    case PatchouliObjectSilentSelene: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            work_float_0 = 1;
            scale_y = scale_x = 0;
            ignores_time_stop = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(PatchouliObjectSilentSelene, -1, 3);
            payload[2] = 2;
            SPAWN(PatchouliObjectSilentSelene, -1, 3);
            rotation_x = 75;
        }
        if (sequence_index == 1) {
            color_alpha = 0;
            work_float_0 = 1;
            ignores_time_stop = 1;
            scale_y = scale_x = 0;
            rotation_x = 75;
        }
        if (sequence_index == 2) {
            ignores_time_stop = 1;
            work_float_0 = 1;
            scale_y = scale_x = 0;
            rotation_x = 75;
        }
        if (sequence_index == 3) {
            color_alpha = 0;
            work_float_0 = 1;
            color_green = 0;
            color_red = 0;
            ROUND_SCALE(20, 0.1f, 1.0);
            work_float_0 = random_float(4) + 2.0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                work_float_0 = work_float_0 * -1.0;
            rotation_x = 75;
        }
        if (sequence_index == 4) {
            if (parent_object) {
                position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 spawn_params[1] * facing +
                             parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                 spawn_params[1] * static_cast<double>(0.2f) +
                             parent_object->position_y;
            }
            scale_y = 0.01f;
            scale_x = 0.01f;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            attack_state.remaining_hits = 99;
            SPAWN(PatchouliObjectSilentSelene, draw_layer, 3);
            payload[2] = 6;
            SPAWN(PatchouliObjectSilentSelene, draw_layer, 3);
        }
        if (sequence_index == 5 || sequence_index == 6)
            scale_y = scale_x = 0.1f;
        if (sequence_index == 7)
            ROUND_SCALE(125, 0.01f, 0.75);
        if (sequence_index == 8) {
            rotation_x = 75;
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 9) {
            color_alpha = static_cast<unsigned char>(spawn_params[1]);
            color_red = static_cast<unsigned char>(spawn_params[1]);
            color_green = static_cast<unsigned char>(spawn_params[1]);
            color_blue = static_cast<unsigned char>(spawn_params[1]);
            scale_y = scale_x = spawn_params[3];
            rotation_x = 75;
        }
        return;
    }
    case Patchouli::ELEMENT_ORB:
        SELECT();
        if (sequence_index <= 4) {
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            work_float_2 = 1;
        }
        if (sequence_index >= 5 && sequence_index <= 9) {
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index >= 15 && sequence_index <= 19)
            attack_state.remaining_hits = 1;
        return;
    case PatchouliObjectJellyfishPrincess:
        SELECT();
        if (sequence_index == 0)
            scale_y = scale_x = 0.1f;
        if (sequence_index == 2 || sequence_index == 4) {
            rotation_z = random_float(360);
            SCALE(75, 0.01f, 1.0);
            MOVE();
        }
        if (sequence_index == 3) {
            MOVE();
            scale_y = scale_x = 0.1f;
        }
        if (sequence_index == 5) {
            MOVE();
            attack_state.remaining_hits = 1;
            SCALE(20, 0.01f, 0.9f);
        }
        return;
    case PatchouliObjectSatelliteHimawari:
        SELECT();
        if (sequence_index == 0 || sequence_index == 1) {
            work_float_0 = position_x;
            saved_y_1 = position_y;
            work_float_2 = 8;
            replace_secondary_animation(static_cast<unsigned short>(992 + (sequence_index == 1)), 20, 20, 1, 2);
        }
        if (sequence_index == 2 || sequence_index == 3)
            work_float_0 = 1;
        if (sequence_index == 4 || sequence_index == 5)
            attack_state.remaining_hits = 1;
        if (sequence_index == 6 || sequence_index == 7)
            ROUND_SCALE(5, 0.1f, 1.0);
        if (sequence_index == 8 || sequence_index == 9)
            work_float_0 = 1;
        if (sequence_index == 10 || sequence_index == 11)
            ROUND_SCALE(10, 0.1f, 0.5);
        return;
    case PatchouliObjectPhotosynthesis:
        SELECT();
        if (sequence_index == 0) {
            color_alpha = 0;
            work_float_0 = 1;
        }
        return;
    case 861:
        ignores_time_stop = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            rotation_x = random_float(180) - 90.0;
            rotation_y = random_float(180) - 90.0;
            rotation_z = random_float(180) - 90.0;
        }
        return;
    case PatchouliObjectStElmoPillarB:
        ignores_time_stop = 1;
        return;
    case PatchouliStoryObjectAkibaSummer:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0 || sequence_index == 2) {
            attack_state.remaining_hits = 1;
            rotation_z = random_float(360);
            MOVE();
            work_float_0 = random_float(10) - 5.0;
            switch (g_battle_difficulty) {
            case DifficultyLunatic: work_short_3 = 90; break;
            case DifficultyHard: work_short_3 = 85; break;
            case DifficultyNormal: work_short_3 = 75; break;
            case DifficultyEasy: work_short_3 = 60; break;
            }
        }
        if (sequence_index == 1 || sequence_index == 3) {
            MOVE();
            rotation_z = random_float(360);
            work_float_0 = random_float(10) - 5.0;
            SCALE(10, 0.1f, 0.75);
        }
        if (sequence_index == 4 || sequence_index == 5) {
            MOVE();
            rotation_z = random_float(360);
            work_float_0 = random_float(10) - 5.0;
            SCALE(10, 0.1f, 0.5);
        }
        return;
    case PatchouliObjectJellyfishPrincessChild:
        SELECT();
        if (sequence_index == 0)
            scale_y = scale_x = 0.1f;
        if (sequence_index == 2 || sequence_index == 4) {
            rotation_z = random_float(360);
            SCALE(75, 0.01f, 1.0);
            MOVE();
        }
        if (sequence_index == 3) {
            MOVE();
            scale_y = scale_x = 0.1f;
        }
        if (sequence_index == 5) {
            MOVE();
            attack_state.remaining_hits = 1;
            SCALE(20, 0.01f, 0.9f);
        }
        return;
    case PatchouliStoryObjectSunshineReflector:
        SELECT();
        if (sequence_index == 0)
            rotation_y = 90;
        if (sequence_index == 7 || sequence_index == 8) {
            MOVE();
            SCALE(6, 0.1f, 0.75);
        }
        if (sequence_index == 9 || sequence_index == 10) {
            rotation_z = random_float(360);
            MOVE();
            SCALE(6, 0.1f, 0.75);
        }
        return;
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectGuardBarrier:
        rotation_z = 0;
        rotation_y = 60;
        return;
    }
}

namespace th105 {

#undef ROUND_SCALE
#undef SCALE
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th105
