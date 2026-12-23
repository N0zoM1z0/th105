// 0x005DF0E0: initial state of each UdongeObject action.
#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/udonge/UdongeActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define SCALE_RANDOMLY_INLINE(n, factor, base) scale_y = scale_x = (random_float(n) * factor + base)
__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}
} // namespace th105

void UdongeObject::finalize_action()
{
    // This float shares its storage with the inner index and the result.
    float input_scale;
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
    case UdongeObjectShotB: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED(UdongeObjectShotB, -1, 3);
        }
        if (sequence_index == 1) {
            owner_character->dispatch_character_wave_handle(2);
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(20, 0.1f, 0.8f);
            for (int n = 0; n < 5; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<unsigned>(selector_random_roll(15) + 10);
                payload[2] = 2;
                SPAWN_UNPARENTED(UdongeObjectShotB, 1, 3);
            }
        }
        if (sequence_index == 2) {
            SCALE_RANDOMLY_INLINE(50, 0.01f, 0.5);
        }
        if (sequence_index == 3)
            scale_x = 2;
        if (sequence_index == 4) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 0;
            SPAWN_PARENTED(UdongeObjectShotB, -1, 3);
            color_alpha = 128;
        }
        return;
    }

    case UdongeObjectShotC:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 7)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1 || sequence_index == 10 || sequence_index == 12)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2)
            rate_0 = 0.4f;
        if (sequence_index == 3) {
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        if (sequence_index == 5 || sequence_index == 6) {
            rotation_z = random_float(360);
            rotation_x = 30.0 - random_float(60);
            rotation_y = 30.0 - random_float(60);
            rate_0 = random_float(8) + 4.0;
            float const product = random_float(8) * 0.01f;
            growth_1 = product + 0.04f;
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        return;

    case UdongeObjectShot2C:
        attack_state.remaining_hits = 1;
        return;

    case UdongeObjectMindExplosion:
        attack_state.skill_index = 0;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2) {
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<unsigned>(selector_random_roll(30) + 45);
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7 || sequence_index == 6) {
            rotation_z = random_float(360);
            rotation_x = 30.0 - random_float(60);
            rotation_y = 30.0 - random_float(60);
            rate_0 = random_float(8) + 4.0;
            float const product = random_float(15) * 0.01f;
            growth_1 = product + 0.1f;
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        return;

    case UdongeObjectMindBending:
        attack_state.skill_index = 4;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1 || sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<unsigned>(selector_random_roll(30) + 45);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        if (sequence_index == 8 || sequence_index == 10 || sequence_index == 11) {
            attack_state.remaining_hits = 1;
            scale_y = scale_x = 0.2f;
        }
        if (sequence_index == 9) {
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        return;

    case UdongeObjectMindDropping:
        attack_state.skill_index = 8;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            velocity_y *= 0.25;
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 1;
        if (sequence_index == 4) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<unsigned>(selector_random_roll(30) + 45);
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        return;

    case UdongeObjectIllusionaryBlast: {
        float payload[3];
        attack_state.skill_index = 1;
        attack_state.remaining_hits = 10;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 4;
            scale_y = 3;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN_PARENTED(UdongeObjectIllusionaryBlast, 1, 3);
        }
        return;
    }

    case UdongeObjectEyesightCleaning:
        attack_state.skill_index = 5;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 4)
            scale_x = 35;
        if (sequence_index == 1)
            attack_state.remaining_hits = 7;
        return;

    case UdongeObjectRippleVision:
        rotation_y = 60;
        attack_state.skill_index = 9;
        rotation_x = facing * spawn_params[SpawnParamTilt0];
        attack_state.skill_index = 9;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1)
            attack_state.remaining_hits = 3;
        if (sequence_index == 2) {
            scale_x = spawn_params[SpawnParamScale3];
            scale_y = spawn_params[SpawnParamScale3];
        }
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            goto apply_spawn_scales;
        }
        return;

    case UdongeObjectFieldUltraRed:
        attack_state.skill_index = 2;
        goto select_skill_sequence;

    case UdongeObjectFieldUltraViolet:
        attack_state.skill_index = 6;
    select_skill_sequence:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3) {
            input_scale = spawn_params[SpawnParamScale0] - 0.3f;
            goto heading_scale;
        }
        return;

    case UdongeObjectUnderSenseBreak:
        attack_state.skill_index = 10;
        rotation_z = random_float(360);
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 10;
        if (sequence_index == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                rotation_y = 180;
            SCALE_RANDOMLY_INLINE(60, 0.01f, 0.7f);
        }
        if (sequence_index == 3) {
            float const product1 = random_float(100) * 0.01f;
            scale_x = product1 + 0.5;
            float const product2 = random_float(50) * 0.01f;
            scale_y = product2 + 0.5;
        }
        return;

    case UdongeObjectDisbeliefAspect: {
        float payload[3];
        attack_state.skill_index = 3;
        rotation_z = spawn_params[SpawnParamHeading];
        acceleration_y = 0;
        level_4 = owner_character->skill_levels[UdongeLevelDisbeliefAspect];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            velocity_x = -4;
            velocity_y = 12.5f;
            acceleration_y = 0.45f;
        }
        if (sequence_index == 8) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED(UdongeObjectShotB, -1, 3);
        }
        if (sequence_index == 9)
            attack_state.remaining_hits = 1;
        if (sequence_index == 10)
            scale_y = scale_x = 0.2f;
        return;
    }

    case UdongeObjectDisorderEye:
        acceleration_y = 0;
        attack_state.skill_index = 7;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1)
            attack_state.remaining_hits = 1;
        if (sequence_index <= 4) {
            center_x = 0;
            center_y = 80;
        }
        if (sequence_index == 5)
            growth_0 = 0.71f;
        rotation_z = -spawn_params[SpawnParamHeading] * facing;
        return;

    case UdongeObjectMeleeA:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 2)
            set_sequence_frame(spawn_params[SpawnParamFrame1]);
        if (sequence_index == 3) {
            velocity_x = 12;
            velocity_y = 7;
        }
        if (sequence_index == 5) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;

    case UdongeObjectMeleeB:
        select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case UdongeObjectCorollaVision: {
        float payload[3];
        rotation_y = 60;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 5;
            payload[1] = 0;
            payload[2] = 1;
            for (float n = 0; n < 4; n += 1.0) {
                payload[0] = n * 90.0;
                SPAWN_PARENTED(UdongeObjectCorollaVision, 1, 3);
            }
        }
        if (sequence_index == 2) {
            scale_x = spawn_params[SpawnParamScale3];
            scale_y = spawn_params[SpawnParamScale3];
        }
        return;
    }

    case UdongeObjectMindStarmine:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2) {
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<unsigned>(selector_random_roll(30) + 45);
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;

    case UdongeObjectCrownVision: {
        float payload[3];
        rotation_y = 60;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[1] = 0;
            payload[2] = 1;
            payload[0] = 0;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED(UdongeObjectCrownVision, 1, 3);
        }
        if (sequence_index == 2) {
        apply_spawn_scales:
            scale_x = spawn_params[SpawnParamScale3];
            scale_y = spawn_params[SpawnParamScale3];
        }
        return;
    }

    case UdongeObjectLunaticRedEyes:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case UdongeObjectDemotivation: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            attack_state.remaining_hits = 1;
            SPAWN_UNPARENTED(UdongeObjectDemotivation, 1, 3);
        }
        if (sequence_index == 2)
            rate_0 = 0.3f;
        if (sequence_index >= 3 && sequence_index <= 6) {
            rotation_z = random_float(360);
            rate_0 = 3.0 - random_float(6);
            SCALE_RANDOMLY(10, 0.1f, 0.5);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 7) {
            SCALE_RANDOMLY(10, 0.1f, 0.5);
        }
        if (sequence_index == 8) {
            SCALE_RANDOMLY(4, 0.1f, 0.8f);
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    }

    case UdongeObjectDiscarder: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            attack_state.remaining_hits = 1;
            SPAWN_UNPARENTED(UdongeObjectDiscarder, 1, 3);
            for (int n = 0; n < 6; ++n) {
                payload[0] = random_float(360);
                payload[1] = 0;
                payload[2] = 12;
                SPAWN_UNPARENTED(UdongeObjectDiscarder, 1, 3);
            }
        }
        if (sequence_index == 2)
            rate_0 = 0.4f;
        if (sequence_index >= 3 && sequence_index <= 6) {
            rotation_z = random_float(360);
            rate_0 = 3.0 - random_float(6);
            SCALE_RANDOMLY(10, 0.1f, 0.5);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 7) {
            SCALE_RANDOMLY(10, 0.1f, 0.5);
        }
        if (sequence_index == 8) {
            SCALE_RANDOMLY(4, 0.1f, 0.8f);
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 9)
            attack_state.remaining_hits = 1;
        if (sequence_index == 10) {
            rotation_z = spawn_params[SpawnParamHeading];
            rotation_y = 75;
        }
        if (sequence_index == 11)
            rotation_z = random_float(360);
        if (sequence_index == 12) {
            rotation_z = spawn_params[SpawnParamHeading];
            float const product1 = random_float(5) * 0.1f;
            scale_x = product1 + 1.0;
            float const product2 = random_float(10) * 0.1f;
            scale_y = product2 + 1.0;
        }
        return;
    }

    case UdongeObjectGasWeaveBall:
        select_sequence(spawn_params[SpawnParamVariant]);
        switch (sequence_index) {
        case 0:
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            return;

        case 1:
            return;

        case 2:
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(50, 0.01f, 1.0);
            spin_0 = random_float(20) * 0.1f - 1.0;
            return;

        case 3:
            scale_y = scale_x = 3;
            color_alpha = 0;
            return;
        }
        return;

    case UdongeObjectKokushiMusouPill: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        switch (sequence_index) {
        case 0:
            rotation_z = random_float(360);
            return;

        case 1:
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(50, 0.01f, 1.0);
            rotation_y = random_float(60) - 30.0;
            rotation_x = random_float(60) - 30.0;
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                rotation_y += 180.0;
            return;

        case 3:
            SCALE_RANDOMLY_INLINE(100, 0.01f, 1.0);
            rotation_z = random_float(360);
            return;

        case 4:
            color_alpha = static_cast<signed char>(owner_character->self_buff_level) * 60;
            return;

        case 5:
            scale_x = 0.05f;
            return;

        case 6:
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 7;
            attack_state.remaining_hits = 1;
            SPAWN_UNPARENTED(UdongeObjectKokushiMusouPill, 1, 3);
            SPAWN_UNPARENTED(UdongeObjectKokushiMusouPill, 1, 3);
            SPAWN_UNPARENTED(UdongeObjectKokushiMusouPill, 1, 3);
            for (float n = 0; n < 4; ++n) {
                float const angle = random_float(40) - n * 60.0 - 20.0;
                for (input_scale = 0; input_scale < 8; ++input_scale) {
                    payload[0] =
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) +
                        angle - 15.0;
                    payload[1] = random_float(6) + input_scale * 7.0 + 12.0;
                    payload[2] = 10;
                    SPAWN_UNPARENTED(UdongeObjectKokushiMusouPill, 1, 3);
                }
            }
            return;

        case 7:
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(50, 0.01f, 1.0);
            rotation_y = random_float(60) - 30.0;
            rotation_x = random_float(60) - 30.0;
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                rotation_y += 180.0;
            return;

        case 10:
            SCALE_RANDOMLY_INLINE(10, 0.1f, 1.0);
            rotation_z = random_float(360);
            spin_0 = 20.0 - random_float(10);
            return;
        }
        return;
    }

    case UdongeStoryObjectObsessioner: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            SPAWN_UNPARENTED(UdongeStoryObjectObsessioner, 1, 3);
        }
        if (sequence_index == 1)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2) {
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4) {
            SCALE_RANDOMLY_INLINE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<unsigned>(selector_random_roll(30) + 45);
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7 || sequence_index == 6) {
            rotation_z = random_float(360);
            rotation_x = 30.0 - random_float(60);
            rotation_y = 30.0 - random_float(60);
            rate_0 = random_float(8) + 4.0;
            float const product = random_float(15) * 0.01f;
            growth_1 = product + 0.1f;
            SCALE_RANDOMLY(100, 0.01f, 1.0);
        }
        if (sequence_index == 8) {
            rotation_z = random_float(360);
            rate_0 = random_float(10) - 5.0;
        }
        return;
    }

    case UdongeStoryObjectBluffBarrage: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            owner_character->dispatch_character_wave_handle(2);
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(20, 0.1f, 0.8f);
            for (int n = 0; n < 5; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<unsigned>(selector_random_roll(15) + 10);
                payload[2] = 2;
                SPAWN_UNPARENTED(UdongeObjectShotB, 1, 3);
            }
        }
        if (sequence_index == 2) {
            SCALE_RANDOMLY_INLINE(50, 0.01f, 0.5);
        }
        if (sequence_index == 3)
            scale_x = 2;
        if (sequence_index == 4) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 0;
            SPAWN_PARENTED(UdongeStoryObjectBluffBarrage, -1, 3);
            payload[2] = 1;
            SPAWN_UNPARENTED(UdongeStoryObjectBluffBarrage, -1, 3);
            color_alpha = 128;
        }
        return;
    }

    case UdongeStoryObjectBluffBarrageA:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            angle_1 = -atan2_degrees(attack_state.opponent->position_y + 100.0 - position_y,
                                     (attack_state.opponent->position_x - position_x) * facing);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            input_scale = spawn_params[SpawnParamScale0] - 0.3f;
        heading_scale:
            color_alpha = 0;
            scale_y = scale_x = input_scale;
        }
        return;

    case UdongeStoryObjectBluffBarrageB:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 4)
            scale_x = 35;
        return;

    case UdongeStoryObjectParallelCross: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            color_alpha = 192;
        }
        if (sequence_index == 14) {
            owner_character->dispatch_character_wave_handle(2);
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 15;
            attack_state.remaining_hits = 1;
            SPAWN_UNPARENTED(UdongeStoryObjectParallelCross, 1, 3);
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 17;
            SPAWN_PARENTED(UdongeStoryObjectParallelCross, -1, 3);
        }
        if (sequence_index == 15) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(20, 0.1f, 0.8f);
            for (int n = 0; n < 2; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<unsigned>(selector_random_roll(15) + 10);
                payload[2] = 16;
                SPAWN_UNPARENTED(UdongeStoryObjectParallelCross, 1, 3);
            }
        }
        if (sequence_index == 16) {
            SCALE_RANDOMLY_INLINE(50, 0.01f, 0.5);
        }
        if (sequence_index == 17)
            scale_x = 2;
        return;
    }

    case FighterObjectParticle:
        start_common_particle();
        return;

    case FighterObjectGuardBarrier:
        return;
    }
}
