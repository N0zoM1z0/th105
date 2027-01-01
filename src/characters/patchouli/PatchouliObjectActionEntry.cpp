#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/patchouli/PatchouliPlus.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

// 0x0052D200: initial state of each PatchouliObject action.
void PatchouliObject::finalize_action()
{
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
    if (current_action == PatchouliObjectShot4B || current_action == PatchouliObjectShotC)
        state_3 = g_shot_elements[owner_character->player_index] + 1;
    switch (current_action) {
    case PatchouliObjectShot4B:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1)
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        if (sequence_index == 2)
            attack_state.remaining_hits = 3;
        return;
    case PatchouliObjectShotC:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            rate_0 = 0.7f;
        if (sequence_index == 6)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 8) {
            rate_0 = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 9) {
            attack_state.remaining_hits = 6;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 10) {
            SCALE_RANDOMLY(50, 0.01f, 1.0);
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 11)
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        return;
    case PatchouliObjectSummerRed: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = PatchouliLevelSummerRed;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 6) {
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(PatchouliObjectSummerRed, 1, 3);
        }
        if (sequence_index == 0 || sequence_index == 1 || sequence_index == 6)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 5) {
            SCALE_RANDOMLY_INLINE(70, 0.01f, 0.8f);
            spin_0 = 3.0 - random_float(6);
        }
        return;
    }
    case PatchouliObjectSummerFlame:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = PatchouliLevelSummerFlame;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_0 = random_float(10) - 5.0;
        }
        return;
    case PatchouliObjectWinterElement:
        growth_0 = 0.5f;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = PatchouliLevelWinterElement;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_y = 1.75f;
            attack_state.remaining_hits = 3;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
            velocity_y = 60;
            attack_state.remaining_hits = 3;
            attack_state.collision_result = 0;
        }
        if (sequence_index == 3)
            rotation_x = 85;
        if (sequence_index == 5) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(50, 0.01f, 1.0);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case PatchouliObjectCondensedBubble:
        attack_state.skill_index = PatchouliLevelCondensedBubble;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 3) {
            scale_y = scale_x = 0.1f;
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_0 = velocity_x;
            velocity_1 = velocity_y;
            velocity_x = 0;
            velocity_y = 0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(75, 0.01f, 1.0);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 5 || sequence_index == 6) {
            SCALE_RANDOMLY_INLINE(30, 0.01f, 0.9f);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
        }
        return;
    case PatchouliObjectSpringWind:
        spin_0 = random_float(10) + 5.0;
        attack_state.skill_index = PatchouliLevelSpringWind;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            rotation_x = random_float(80) + 50.0;
            rotation_y = random_float(80) - 40.0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        return;
    case PatchouliObjectFlashOfSpring:
        attack_state.skill_index = PatchouliLevelFlashOfSpring;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            color_alpha = 0;
            scale_y = scale_x = 3;
        }
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 3)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5) {
            SCALE_RANDOMLY_INLINE(100, 0.01f, 0.5);
        }
        if (sequence_index == 7) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(50, 0.01f, 1.0);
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
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = PatchouliLevelAutumnEdge;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            color_alpha = 0;
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 40;
            params[SpawnParamVariant] = 2;
            SPAWN_UNPARENTED(PatchouliObjectAutumnEdge, 1, 3);
        }
        if (sequence_index == 2) {
            color_alpha = 0;
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            attack_state.remaining_hits = 1;
        }
        return;
    }
    case PatchouliObjectAutumnBlade: {
        float params[3];
        attack_state.skill_index = PatchouliLevelAutumnBlade;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 3;
            if (owner_character->skill_levels[PatchouliLevelAutumnBlade] >= 2)
                attack_state.remaining_hits = 4;
            if (owner_character->skill_levels[PatchouliLevelAutumnBlade] >= 4)
                attack_state.remaining_hits = 5;
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_PARENTED(PatchouliObjectAutumnBlade, 1, 3);
        }
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case PatchouliObjectUnlistedSkillSlot4: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = PatchouliLevelSlot3Form2;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_y = 5;
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED(PatchouliObjectUnlistedSkillSlot4, 1, 3);
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 3;
            aux_sprite->scale_y = 2;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
        }
        return;
    }
    case PatchouliObjectDoyouSpear: {
        float params[4];
        attack_state.skill_index = PatchouliLevelDoyouSpear;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
            velocity_y = 60;
            attack_state.remaining_hits = 1;
            params[SpawnParamSpeed] = 15;
            params[SpawnParamVariant] = 3;
            params[SpawnParamDelay3] = 0;
            for (float n = 0; n < 6; n += 1.0) {
                params[SpawnParamHeading] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) +
                    n * 60.0;
                SPAWN_UNPARENTED(PatchouliObjectDoyouSpear, 1, 4);
            }
        }
        if (sequence_index == 2) {
            spin_0 = random_float(10) - 5.0;
            attack_state.remaining_hits = 1;
            rotation_z = random_float(360);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(25, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(60, 0.01f, 0.7f);
        }
        if (sequence_index == 4) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(10, 0.1f, 0.5);
        }
        if (sequence_index == 5) {
            spin_0 = random_float(14) - 7.0;
            rotation_z = random_float(360);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(100, 0.01f, 0.5);
        }
        return;
    }
    case PatchouliObjectEmeraldCity: {
        float params[3];
        attack_state.skill_index = PatchouliLevelEmeraldCity;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y + 320.0;
            aux_sprite->scale_x = 2;
            aux_sprite->scale_y = 2;
            aux_sprite->facing = facing;
            velocity_y = 80;
            params[SpawnParamSpeed] = 15;
            params[SpawnParamVariant] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                params[SpawnParamHeading] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) +
                    n * 60.0;
                spawn_unparented_related_object(PatchouliObjectEmeraldCity, position_x,
                                                position_y + 320.0, facing, 1, params, 3);
            }
        }
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(60, 0.01f, 0.7f);
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(60, 0.01f, 0.7f);
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = position_y + 480.0;
            aux_sprite->scale_x = 3;
            aux_sprite->scale_y = 3;
            aux_sprite->facing = facing;
            velocity_y = 80;
            params[SpawnParamSpeed] = 15;
            params[SpawnParamVariant] = 1;
            for (float n = 0; n < 6; n += 1.0) {
                params[SpawnParamHeading] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(40) - 20)) +
                    n * 60.0;
                spawn_unparented_related_object(PatchouliObjectEmeraldCity, position_x,
                                                position_y + 480.0, facing, 1, params, 3);
            }
        }
        return;
    }
    // No move creates this object.
    case 822:
        attack_state.remaining_hits = 3;
        replace_auxiliary_sprite(990);
        aux_sprite->position_x = position_x;
        aux_sprite->position_y = 0;
        aux_sprite->facing = facing;
        return;
    // No move creates this object.
    case 823:
        attack_state.remaining_hits = 1;
        scale_y = scale_x = 2;
        return;
    case PatchouliObjectMelee: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 5) {
            scale_y = scale_x = 0.2f;
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            attack_state.remaining_hits = 4;
        }
        if (sequence_index == 7 && spawn_params[SpawnParamSelector1] == 1)
            scale_y = scale_x = 1.5f;
        if (sequence_index == 8) {
            scale_y = scale_x = 0.2f;
            count_1 = 0;
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            attack_state.remaining_hits = 0;
        }
        if (sequence_index == 9)
            flag_0 = 1;
        if (sequence_index == 10) {
            flag_0 = 1;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSelector1] = 0;
            params[SpawnParamVariant] = 11;
            SPAWN_UNPARENTED(PatchouliObjectMelee, 1, 3);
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
            spin_0 = random_float(10) + 5.0;
            rotation_x = random_float(80) + 50.0;
            rotation_y = random_float(80) - 40.0;
            rotation_z = random_float(360);
        }
        return;
    }
    case PatchouliObjectStElmoPillarA:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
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
            rate_0 = 0.5f;
        if (sequence_index == 4) {
            SCALE_RANDOMLY(10, 0.1f, 0.25);
            delay_0 = selector_random_roll(40);
        }
        if (sequence_index == 5) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 6) {
            SCALE_RANDOMLY(10, 0.1f, 0.75);
            rotation_z = random_float(360);
        }
        return;
    case PatchouliObjectNoachianDeluge:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 3) {
            rate_0 = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        return;
    case PatchouliObjectElementalHarvester:
        scale_y = scale_x = 0;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3) {
            SCALE_RANDOMLY(75, 0.01f, 0.75);
            rotation_z = random_float(360);
            spin_0 = random_float(10) + 10.0;
        }
        return;
    case PatchouliObjectRoyalFlare:
        rotation_z = spawn_params[SpawnParamHeading];
        ignores_time_stop = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            ease_0 = 1;
        if (sequence_index == 4) {
            scale_y = 0;
            if (spawn_params[SpawnParamSelector1] == 0) {
                spin_2 = 2;
                float product = random_float(5) * 0.1f;
                ease_0 = product + 0.5;
                ease_1 = 1;
            }
            if (spawn_params[SpawnParamSelector1] == 1) {
                spin_2 = -4;
                float product = random_float(2) * 0.1f;
                ease_0 = product + 0.2f;
                ease_1 = 1;
            }
        }
        if (sequence_index == 6)
            SCALE_RANDOMLY(10, 0.1f, 0.5);
        if (sequence_index == 7)
            SCALE_RANDOMLY(125, 0.01f, 0.75);
        return;
    case PatchouliObjectSilentSelene: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            ease_0 = 1;
            scale_y = scale_x = 0;
            ignores_time_stop = 1;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_PARENTED(PatchouliObjectSilentSelene, -1, 3);
            params[SpawnParamVariant] = 2;
            SPAWN_PARENTED(PatchouliObjectSilentSelene, -1, 3);
            rotation_x = 75;
        }
        if (sequence_index == 1) {
            color_alpha = 0;
            ease_0 = 1;
            ignores_time_stop = 1;
            scale_y = scale_x = 0;
            rotation_x = 75;
        }
        if (sequence_index == 2) {
            ignores_time_stop = 1;
            ease_0 = 1;
            scale_y = scale_x = 0;
            rotation_x = 75;
        }
        if (sequence_index == 3) {
            color_alpha = 0;
            spin_0 = 1;
            color_green = 0;
            color_red = 0;
            SCALE_RANDOMLY(20, 0.1f, 1.0);
            spin_0 = random_float(4) + 2.0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                spin_0 *= -1.0;
            rotation_x = 75;
        }
        if (sequence_index == 4) {
            if (parent_object) {
                position_x =
                    lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * facing +
                    parent_object->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] * 0.2f +
                    parent_object->position_y;
            }
            scale_y = 0.01f;
            scale_x = 0.01f;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            attack_state.remaining_hits = 99;
            SPAWN_PARENTED(PatchouliObjectSilentSelene, draw_layer, 3);
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED(PatchouliObjectSilentSelene, draw_layer, 3);
        }
        if (sequence_index == 5 || sequence_index == 6)
            scale_y = scale_x = 0.1f;
        if (sequence_index == 7)
            SCALE_RANDOMLY(125, 0.01f, 0.75);
        if (sequence_index == 8) {
            rotation_x = 75;
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 9) {
            color_alpha = spawn_params[SpawnParamColor1];
            color_red = spawn_params[SpawnParamColor1];
            color_green = spawn_params[SpawnParamColor1];
            color_blue = spawn_params[SpawnParamColor1];
            scale_y = scale_x = spawn_params[SpawnParamScale3];
            rotation_x = 75;
        }
        return;
    }
    case Patchouli::ELEMENT_ORB:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 4) {
            unread_float_0 = position_x;
            unread_float_1 = position_y;
            ease_2 = 1;
        }
        if (sequence_index >= 5 && sequence_index <= 9) {
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index >= 15 && sequence_index <= 19)
            attack_state.remaining_hits = 1;
        return;
    case PatchouliObjectJellyfishPrincess:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            scale_y = scale_x = 0.1f;
        if (sequence_index == 2 || sequence_index == 4) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(75, 0.01f, 1.0);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 3) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_y = scale_x = 0.1f;
        }
        if (sequence_index == 5) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            SCALE_RANDOMLY_INLINE(20, 0.01f, 0.9f);
        }
        return;
    case PatchouliObjectSatelliteHimawari:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 1) {
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            speed_2 = 8;
            replace_secondary_animation(992 + (sequence_index == 1), 20, 20, 1,
                                        RenderBlendAdditive);
        }
        if (sequence_index == 2 || sequence_index == 3)
            ease_0 = 1;
        if (sequence_index == 4 || sequence_index == 5)
            attack_state.remaining_hits = 1;
        if (sequence_index == 6 || sequence_index == 7)
            SCALE_RANDOMLY(5, 0.1f, 1.0);
        if (sequence_index == 8 || sequence_index == 9)
            ease_0 = 1;
        if (sequence_index == 10 || sequence_index == 11)
            SCALE_RANDOMLY(10, 0.1f, 0.5);
        return;
    case PatchouliObjectPhotosynthesis:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            color_alpha = 0;
            ease_0 = 1;
        }
        return;
    // No move creates this object.
    case 861:
        ignores_time_stop = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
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
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 2) {
            attack_state.remaining_hits = 1;
            rotation_z = random_float(360);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_0 = random_float(10) - 5.0;
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                delay_3 = 90;
                break;
            case DifficultyHard:
                delay_3 = 85;
                break;
            case DifficultyNormal:
                delay_3 = 75;
                break;
            case DifficultyEasy:
                delay_3 = 60;
                break;
            }
        }
        if (sequence_index == 1 || sequence_index == 3) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            spin_0 = random_float(10) - 5.0;
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.75);
        }
        if (sequence_index == 4 || sequence_index == 5) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            spin_0 = random_float(10) - 5.0;
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        return;
    case PatchouliObjectJellyfishPrincessChild:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            scale_y = scale_x = 0.1f;
        if (sequence_index == 2 || sequence_index == 4) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(75, 0.01f, 1.0);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 3) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_y = scale_x = 0.1f;
        }
        if (sequence_index == 5) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            SCALE_RANDOMLY_INLINE(20, 0.01f, 0.9f);
        }
        return;
    case PatchouliStoryObjectSunshineReflector:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            rotation_y = 90;
        if (sequence_index == 7 || sequence_index == 8) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(6, 0.1f, 0.75);
        }
        if (sequence_index == 9 || sequence_index == 10) {
            rotation_z = random_float(360);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(6, 0.1f, 0.75);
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
