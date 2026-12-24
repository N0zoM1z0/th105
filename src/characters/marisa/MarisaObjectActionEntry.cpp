#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "engine/Mt19937.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/marisa/MarisaActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

__forceinline static float modulo_float(unsigned n)
{
    return mt19937_next_u32() % n;
}

} // namespace th105

// 0x004C8050: initial state of each MarisaObject action.
void MarisaObject::finalize_action()
{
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
    case MarisaObjectShotB:
        scale_y = scale_x = 2;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index > 1 && sequence_index < 6)
            scale_y = scale_x = 1;
        if (sequence_index == 7) {
            scale_y = scale_x = random_float(200) * 0.01f + 2.0;
            rotation_z = random_float(360);
            float const magnitude = random_float(15) * 0.1f + 10.0;
            spawn_params[SpawnParamSpeed] = magnitude;
        }
        return;
    case MarisaObjectShotC:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            replace_secondary_animation(989, 20, 6, 2, RenderBlendAdditive);
        if (sequence_index == 1)
            replace_secondary_animation(989, 20, 6, 2, RenderBlendAdditive);
        if (sequence_index == 2) {
            unsigned const roll = selector_random_roll(80);
            rotation_z = roll + spawn_params[SpawnParamHeading] - 40.0;
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 3;
        if (sequence_index == 4)
            attack_state.remaining_hits = 5;
        if (sequence_index == 5) {
            scale_y = scale_x = random_float(200) * 0.01f + 2.0;
            rotation_z = random_float(360);
            float const magnitude = random_float(15) * 0.1f + 10.0;
            spawn_params[SpawnParamSpeed] = magnitude;
            unsigned const heading = selector_random_roll(360);
            spawn_params[SpawnParamHeading] = heading;
        }
        return;
    case MarisaObjectShot2C:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = 6;
            velocity_y = 12.5f;
        }
        if (sequence_index == 2) {
            spin_0 = random_float(10) - 5.0;
            scale_y = scale_x = random_float(200) * 0.01f + 1.0;
            rotation_z = random_float(360);
            float const magnitude = random_float(15) * 0.1f + 15.0;
            spawn_params[SpawnParamSpeed] = magnitude;
            unsigned const heading = selector_random_roll(360);
            spawn_params[SpawnParamHeading] = heading;
        }
        if (sequence_index == 3) {
            spin_0 = random_float(10) - 5.0;
            scale_y = scale_x = random_float(200) * 0.01f + 1.0;
            rotation_z = random_float(360);
            float const magnitude = random_float(15) * 0.1f + 15.0;
            spawn_params[SpawnParamSpeed] = magnitude;
            unsigned const heading = selector_random_roll(360);
            spawn_params[SpawnParamHeading] = heading;
        }
        return;
    case MarisaObjectShot6C:
        center_x = -40;
        attack_state.remaining_hits = 10;
        return;
    case MarisaObjectMeleeA:
        attack_state.remaining_hits = 1;
        return;
    // No move creates this object.
    case 809:
        scale_x = spawn_params[SpawnParamScale1];
        scale_y = spawn_params[SpawnParamScale1];
        color_alpha = 128;
        select_sequence(spawn_params[SpawnParamVariant]);
        rotation_z = spawn_params[SpawnParamHeading];
        return;
    case MarisaObjectWitchLeyLineA:
        rotation_z = random_float(360);
        select_sequence(spawn_params[SpawnParamVariant]);
        scale_y = scale_x = random_float(50) * 0.01f + 0.5;
        return;
    case MarisaObjectRadialStrike: {
        float params[4];
        attack_state.skill_index = MarisaLevelRadialStrike;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            growth_0 = 5;
            attack_state.remaining_hits = 1;
            for (int n = 0; n < 16; ++n) {
                params[SpawnParamHeading] = 80.0 - random_float(160);
                params[SpawnParamSpeed] = random_float(250) * 0.1f + 10.0;
                params[SpawnParamVariant] = 3;
                params[SpawnParamDuration3] = random_float(45);
                SPAWN_UNPARENTED(MarisaObjectRadialStrike, 1, 4);
            }
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            params[SpawnParamDuration3] = 0;
            SPAWN_UNPARENTED(MarisaObjectRadialStrike, 1, 4);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 2)
            growth_0 = 1;
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(100) * 0.04f + 1.0;
            growth_0 = random_float(20) - 10.0;
            unread_float_1 = random_float(20) + 5.0;
        }
        if (sequence_index == 4)
            growth_0 = 1;
        if (sequence_index == 5) {
            scale_y = scale_x = modulo_float(100) * 0.01f + 1.0;
            rotation_z = modulo_float(360);
        }
        return;
    }
    case MarisaObjectUpSweep:
        attack_state.skill_index = MarisaLevelUpSweep;
        attack_state.remaining_hits = 4;
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case MarisaObjectStellarMissile:
        attack_state.skill_index = MarisaLevelStellarMissile;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1 || sequence_index == 6)
            attack_state.remaining_hits = 6;
        if (sequence_index == 5) {
            scale_y = scale_x = modulo_float(100) * 0.01f + 1.0;
            rotation_z = modulo_float(360);
        }
        return;
    case MarisaObjectGroundStardust: {
        float params[3];
        attack_state.skill_index = MarisaLevelGroundStardust;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_y = 10;
            velocity_x = spawn_params[SpawnParamVelocityX0];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(MarisaObjectGroundStardust, -1, 3);
        }
        if (sequence_index == 1) {
            velocity_y = -25;
            velocity_x = 5;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(MarisaObjectGroundStardust, -1, 3);
        }
        if (sequence_index == 5) {
            scale_y = scale_x = modulo_float(100) * 0.01f + 1.0;
            rotation_z = modulo_float(360);
        }
        return;
    }
    case MarisaObjectDevildomTorchB: {
        float params[1];
        attack_state.skill_index = MarisaLevelDevildomTorch;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant0]);
        if (sequence_index <= 2) {
            velocity_x = 6;
            velocity_y = 4.5f;
        }
        if (sequence_index == 5) {
            velocity_y = spawn_params[SpawnParamVelocityY1];
            params[SpawnParamVariant0] = 7;
            SPAWN_UNPARENTED(MarisaObjectDevildomTorchB, 1, 1);
            params[SpawnParamVariant0] = 8;
            SPAWN_UNPARENTED(MarisaObjectDevildomTorchB, -1, 1);
        }
        if (sequence_index == 6)
            velocity_y = 0;
        return;
    }
    case MarisaObjectUnlistedSkillSlot3: {
        float params[3];
        attack_state.skill_index = MarisaLevelSlot2Form2;
        select_sequence(spawn_params[SpawnParamVariant]);
        graze_count = 0;
        if (sequence_index <= 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 12;
            SPAWN_PARENTED(MarisaObjectUnlistedSkillSlot3, -1, 3);
        } else {
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(MarisaObjectUnlistedSkillSlot3, -1, 3);
            params[SpawnParamVariant] = 8;
            SPAWN_PARENTED(MarisaObjectUnlistedSkillSlot3, -1, 3);
        }
        return;
    }
    case MarisaObjectMeteonicDebris:
        attack_state.skill_index = MarisaLevelMeteonicDebris;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 3)
            replace_secondary_animation(sequence_index + 991, 20, 6, 2, RenderBlendAdditive);
        work_short_0 = 0;
        return;
    case MarisaObjectNarrowSpark:
        attack_state.skill_index = MarisaLevelNarrowSpark;
        attack_state.remaining_hits = 15;
        select_sequence(spawn_params[SpawnParamVariant]);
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
    case MarisaObjectGreenSpread:
        alpha_1 = 255;
        attack_state.skill_index = MarisaLevelGreenSpread;
        select_sequence(spawn_params[SpawnParamVariant]);
        attack_state.collision_result = 0;
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            scale_x = 0;
            scale_y = 0;
        }
        if (sequence_index == 5) {
            float product = random_float(150) * 0.01f;
            scale_y = scale_x = product + 1.0;
        }
        return;
    case MarisaObjectMeleeB:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    case MarisaObjectWitchLeyLineB:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            scale_y = scale_x = 2;
        if (sequence_index == 3 || sequence_index == 4 || sequence_index == 5) {
            attack_state.skill_index = MarisaLevelBaskySweeper;
            attack_state.remaining_hits = 5;
        }
        return;
    case MarisaObjectMasterSpark:
        attack_state.remaining_hits = 1;
        scale_x = 3;
        scale_y = 1.5f;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            scale_y = scale_x = 2;
        return;
    case MarisaObjectUnlistedSpell201:
        scale_x = 10;
        scale_y = 0;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            scale_y = scale_x = 2;
        return;
    case MarisaObjectFinalSpark:
        scale_x = 4;
        scale_y = 0;
        rotation_z = -30;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            scale_y = scale_x = 3;
        if (sequence_index == 5) {
            scale_x = 1;
            scale_y = 1;
            rotation_x = modulo_float(20) - 50.0;
            rotation_y = modulo_float(20) + 50.0;
            rotation_z = modulo_float(360);
        }
        return;
    case MarisaObjectDragonMeteor:
        scale_x = 4;
        scale_y = 0;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 4) {
            replace_auxiliary_sprite(995);
            aux_sprite->scale_x = 22;
            aux_sprite->scale_y = 22;
            aux_sprite->position_x = 640;
            aux_sprite->position_y = 0;
            aux_sprite->facing = facing;
        }
        if (sequence_index == 2)
            scale_y = scale_x = 3;
        if (sequence_index == 5) {
            scale_x = 1;
            scale_y = 1;
            rotation_x = facing * spawn_params[SpawnParamHeading];
            rotation_y = modulo_float(20) + 50.0;
            rotation_z = modulo_float(360);
        }
        if (sequence_index == 10) {
            ignores_time_stop = 1;
            ease_0 = 1;
            scale_x = 0;
            scale_y = 0;
            rotation_x = 75;
        }
        if (sequence_index == 11) {
            ignores_time_stop = 1;
            scale_y = scale_x = spawn_params[SpawnParamScale1];
            rotation_x = 75;
        }
        return;
    case MarisaObjectDragonMeteorCastEffect:
        scale_x = 10;
        attack_state.remaining_hits = 1;
        scale_y = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        return;
    case MarisaObjectMasterSparkCastEffect:
        scale_x = 2;
        attack_state.remaining_hits = 1;
        scale_y = 1;
        return;
    // No move creates this object.
    case 856:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 6) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
        }
        return;
    case MarisaObjectStardustReverie:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case MarisaObjectBlazingStar:
        ignores_time_stop = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 4) {
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
        }
        if (sequence_index == 5)
            rotation_z = modulo_float(360);
        return;
    case MarisaObjectMeteonicShower: {
        float params[4];
        if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
            spin_0 = 8;
        else
            spin_0 = -8;
        select_sequence(spawn_params[SpawnParamVariant]);
        set_sequence_frame(spawn_params[SpawnParamFrame3]);
        if (sequence_index < 4 && frame_index == 0) {
            rotation_z = random_float(360);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            params[SpawnParamFrame3] = sequence_index;
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            owner_character->spawn_owned_object_via_manager(MarisaObjectMeteonicShower, position_x,
                                                            position_y, facing, 1, params, 4);
        }
        if (sequence_index < 4 && frame_index == 1)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case MarisaObjectLuminousStrike: {
        float params[4];
        select_sequence(spawn_params[SpawnParamVariant]);
        set_sequence_frame(spawn_params[SpawnParamFrame3]);
        if (sequence_index == 0) {
            rate_0 = 5;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            params[SpawnParamFrame3] = 0;
            attack_state.remaining_hits = 6;
            SPAWN_UNPARENTED(MarisaObjectLuminousStrike, 1, 4);
            params[SpawnParamVariant] = 4;
            params[SpawnParamFrame3] = 0;
            SPAWN_PARENTED(MarisaObjectLuminousStrike, 1, 4);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(100) * 0.01f + 0.5;
            unsigned const heading = selector_random_roll(360);
            spawn_params[SpawnParamHeading] = heading;
            unsigned const magnitude = selector_random_roll(30) + 10;
            spawn_params[SpawnParamSpeed] = magnitude;
            rate_0 = random_float(20) - 10.0;
            unread_float_1 = random_float(20) + 5.0;
        }
        if (sequence_index == 4)
            rate_0 = 5;
        return;
    }
    case MarisaObjectUnlistedSpell210:
        select_sequence(spawn_params[SpawnParamVariant]);
        set_sequence_frame(spawn_params[SpawnParamFrame3]);
        if (sequence_index < 4 && frame_index == 0) {
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
            attack_state.collision_result = 0;
            flag_0 = 0;
        }
        if (sequence_index < 4 && frame_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(100) * 0.01f + 0.5;
        }
        if (sequence_index == 5)
            growth_0 = 0.75f;
        return;
    case MarisaObjectUnlistedSpell212: {
        float params[4];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_y = 10;
            velocity_x =
                ((owner_character->attack_state.opponent->position_x - position_x) / 50.0) * facing;
        }
        if (sequence_index == 1) {
            velocity_y = -25;
            velocity_x = 5;
        }
        if (sequence_index == 3) {
            attack_state.collision_result = 0;
            growth_0 = 1;
            attack_state.remaining_hits = 1;
            for (int n = 0; n < 3; ++n) {
                params[SpawnParamHeading] = -modulo_float(180);
                params[SpawnParamSpeed] = modulo_float(50) * 0.1f + 15.0;
                params[SpawnParamVariant] = 5;
                params[SpawnParamDuration3] = random_float(15);
                if (params[SpawnParamHeading] < 0)
                    side_0 = 1;
                else
                    side_0 = -1;
                spawn_unparented_related_object(MarisaObjectUnlistedSpell212,
                                                (facing * sequence_time * 20) + position_x,
                                                position_y, facing, side_0, params, 4);
            }
        }
        if (sequence_index == 4)
            growth_0 = 1;
        if (sequence_index == 5) {
            scale_y = scale_x = modulo_float(100) * 0.01f + 1.0;
            rotation_z = modulo_float(360);
        }
        return;
    }
    case Marisa::ORBITER_OBJECT:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 8) {
            double const heading = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            rotation_z = heading;
        }
        if (sequence_index == 19) {
            scale_x = 2;
            attack_state.remaining_hits = 1;
            if (parent_object)
                rotation_z = lookup_orientation_sine_quantized_abs(
                                 -parent_object->spawn_params[SpawnParamHeading] -
                                 owner_character->orbit_angle) *
                             -4.0;
            scale_y = 0.1f;
        }
        return;
    case MarisaObjectFruitfulMasterSpark: {
        float params[4];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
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
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(MarisaObjectFruitfulMasterSpark, 1, 3);
            params[SpawnParamSpeed] = 5;
            params[SpawnParamVariant] = 9;
            params[SpawnParamGrowth3] = 0.2f;
            SPAWN_PARENTED(MarisaObjectFruitfulMasterSpark, 1, 4);
            params[SpawnParamSpeed] = 15;
            params[SpawnParamGrowth3] = 0.4f;
            SPAWN_PARENTED(MarisaObjectFruitfulMasterSpark, 1, 4);
        }
        if (sequence_index == 12)
            scale_y = scale_x = random_float(5) * 0.1f + 0.5;
        return;
    }
    case MarisaStoryObjectPolarisUnique: {
        float params[4];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 3) {
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
            target_x_0 = attack_state.opponent->position_x;
            target_y_1 = attack_state.opponent->position_y + 100.0;
            replace_secondary_animation(sequence_index + 991, 30, 10, 1, RenderBlendAdditive);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 4;
            params[SpawnParamUnread3] = 0;
            SPAWN_UNPARENTED(MarisaStoryObjectPolarisUnique, 1, 4);
            spin_2 = random_float(10) - 5.0;
        }
        if (sequence_index == 12) {
            switch (g_battle_difficulty) {
            case DifficultyLunatic:
                count_1 = 240;
                break;
            case DifficultyHard:
                count_1 = 180;
                break;
            case DifficultyEasy:
            case DifficultyNormal:
                count_1 = 120;
                break;
            }
        }
        if (sequence_index == 13) {
            attack_state.remaining_hits = 0;
            scale_y = scale_x = 0.1f;
        }
        if (sequence_index >= 14 && sequence_index <= 17) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(50) * 0.01f + 0.75;
        }
        if (sequence_index == 18)
            attack_state.remaining_hits = 1;
        return;
    }
    case MarisaStoryObjectOrrerysUniverse:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 8) {
            double const heading = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            rotation_z = heading;
        }
        if (sequence_index >= 11 && sequence_index <= 14) {
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index >= 15 && sequence_index <= 18)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 19) {
            scale_x = 2;
            attack_state.remaining_hits = 0;
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = 0.1f;
        }
        return;
    // No move creates this object.
    case 902:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            scale_y = scale_x = modulo_float(100) * 0.01f + 1.0;
            rotation_z = modulo_float(360);
        }
        return;
    // No move creates this object.
    case 910: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            velocity_x = 0;
            velocity_y = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            SPAWN_PARENTED(910, 1, 3);
        }
        if (sequence_index == 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_PARENTED(910, 1, 3);
        }
        if (sequence_index == 4)
            attack_state.remaining_hits = 15;
        if (sequence_index == 5) {
            center_x = 0;
            center_y = 95;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 6) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 7;
            SPAWN_PARENTED(910, 1, 3);
        }
        if (sequence_index == 8) {
            color_red = 0;
            color_green = 48;
        }
        return;
    }
    // No move creates this object.
    case 912:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        set_sequence_frame(spawn_params[SpawnParamFrame3]);
        work_short_0 = 0;
        return;
    // No move creates this object.
    case 913:
        color_alpha = 255;
        scale_x = 1;
        color_red = 255;
        color_green = 255;
        scale_y = 1;
        color_blue = 255;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        set_sequence_frame(spawn_params[SpawnParamFrame3]);
        if (sequence_index <= 3) {
            scale_x = 0.5f;
            scale_y = 0.5f;
            unread_float_0 = random_float(1) * 16.0 - 8.0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case MarisaStoryObjectFruitfulMasterSpark: {
        float params[4];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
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
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_PARENTED(MarisaStoryObjectFruitfulMasterSpark, 1, 3);
            params[SpawnParamSpeed] = 5;
            params[SpawnParamVariant] = 9;
            params[SpawnParamGrowth3] = 0.2f;
            SPAWN_PARENTED(MarisaStoryObjectFruitfulMasterSpark, 1, 4);
            params[SpawnParamSpeed] = 15;
            params[SpawnParamGrowth3] = 0.4f;
            SPAWN_PARENTED(MarisaStoryObjectFruitfulMasterSpark, 1, 4);
        }
        if (sequence_index == 12)
            scale_y = scale_x = random_float(5) * 0.1f + 0.5;
        return;
    }
    case MarisaStoryObjectFruitfulMasterSparkChild:
        rotation_z = random_float(360);
        select_sequence(spawn_params[SpawnParamVariant]);
        attack_state.remaining_hits = 1;
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        scale_y = scale_x = random_float(50) * 0.01f + 0.75;
        return;
    // No move creates this object.
    case 989: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamOffsetY1] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_PARENTED(989, 1, 3);
            color_red = 0;
            color_green = 0;
            color_blue = 0;
        }
        if (sequence_index == 1)
            color_alpha = 0;
        return;
    }
    case FighterObjectParticle:
        start_common_particle();
        return;
    case MarisaObjectSparkCharge:
        screen_space = 0;
        return;
    case FighterObjectGuardBarrier:
        rotation_z = 0;
        rotation_y = 60;
        return;
    case FighterObjectStoryCarrier:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 4) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;
    }
}
