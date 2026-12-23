// JP1.06a 0x005DF0E0: complete source.
#include "characters/FighterCommandBits.hpp"
#include "UdongeObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/udonge/UdongeActions.hpp"

using namespace th105;

namespace th105 {
#define SELECT() select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]))
#define MOVE() set_velocity_polar(spawn_params[SpawnParamHeading],spawn_params[SpawnParamSpeed])
#define SPAWN(a, l, c)                                                                           \
    spawn_parented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                  l, payload, c)
#define UNSPAWN(a, l, c)                                                                           \
    spawn_unparented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                    l, payload, c)
#define SCALE(n,factor,base) scale_y=scale_x=static_cast<float>(random_float(n)*static_cast<double>(factor)+static_cast<double>(base))
#define ROUND_SCALE(n, factor, base)                                                 \
    {                                                                                \
        float const product = random_float(n) * static_cast<double>(factor);         \
        scale_y = scale_x = static_cast<float>(product + static_cast<double>(base)); \
    }
__forceinline static float random_float(int n) { return static_cast<float>(static_cast<unsigned>(selector_random_roll(n))); }
} // namespace th105

void UdongeObject::finalize_action()
{
    // This live float shares the observed inner-index/result storage lifetime.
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
        SELECT();
        if (sequence_index == 0) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 1;
            SPAWN(UdongeObjectShotB, -1, 3);
        }
        if (sequence_index == 1) {
            owner_character->dispatch_character_wave_handle(2);
            rotation_z = random_float(360);
            SCALE(20, 0.1f, 0.8f);
            for (int n = 0; n < 5; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15) + 10));
                payload[2] = 2;
                UNSPAWN(UdongeObjectShotB, 1, 3);
            }
        }
        if (sequence_index == 2) {
            SCALE(50, 0.01f, 0.5);
        }
        if (sequence_index == 3)
            scale_x = 2;
        if (sequence_index == 4) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 0;
            SPAWN(UdongeObjectShotB, -1, 3);
            color_alpha = 128;
        }
        return;
    }

    case UdongeObjectShotC:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0 || sequence_index == 7)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1 || sequence_index == 10 || sequence_index == 12)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2)
            rate_0 = 0.4f;
        if (sequence_index == 3) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_index == 5 || sequence_index == 6) {
            rotation_z = random_float(360);
            rotation_x = 30.0-random_float(60);
            rotation_y = 30.0-random_float(60);
            rate_0 = random_float(8) + 4.0;
            float const product = random_float(8)*static_cast<double>(0.01f);
            growth_1 = product + static_cast<double>(0.04f);
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        return;

    case UdongeObjectShot2C:
        attack_state.remaining_hits = 1;
        return;

    case UdongeObjectMindExplosion:
        attack_state.skill_index = 0;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4) {
            SCALE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7 || sequence_index == 6) {
            rotation_z = random_float(360);
            rotation_x = 30.0-random_float(60);
            rotation_y = 30.0-random_float(60);
            rate_0 = random_float(8) + 4.0;
            float const product = random_float(15)*static_cast<double>(0.01f);
            growth_1 = product + static_cast<double>(0.1f);
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        return;

    case UdongeObjectMindBending:
        attack_state.skill_index = 4;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1 || sequence_index == 6)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3) {
            SCALE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            rotation_z = random_float(360);
        }
        if (sequence_index == 4)
            rotation_z = random_float(360);
        if (sequence_index == 8 || sequence_index == 10 || sequence_index == 11) {
            attack_state.remaining_hits = 1;
            scale_y = scale_x = 0.2f;
        }
        if (sequence_index == 9) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        return;

    case UdongeObjectMindDropping:
        attack_state.skill_index = 8;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            MOVE();
            velocity_y = velocity_y * 0.25;
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 1;
        if (sequence_index == 4) {
            SCALE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7) {
            SCALE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        return;

    case UdongeObjectIllusionaryBlast: {
        float payload[3];
        attack_state.skill_index = 1;
        attack_state.remaining_hits = 10;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            scale_x = 4;
            scale_y = 3;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN(UdongeObjectIllusionaryBlast, 1, 3);
        }
        return;
    }

    case UdongeObjectEyesightCleaning:
        attack_state.skill_index = 5;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0 || sequence_index == 4)
            scale_x = 35;
        if (sequence_index == 1)
            attack_state.remaining_hits = 7;
        return;

    case UdongeObjectRippleVision:
        rotation_y = 60;
        attack_state.skill_index = 9;
        rotation_x = static_cast<signed char>(facing)*spawn_params[SpawnParamTilt0];
        attack_state.skill_index = 9;
        SELECT();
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
        SELECT();
        if (sequence_index == 3) {
            input_scale = spawn_params[SpawnParamScale0]-static_cast<double>(0.3f);
            goto heading_scale;
        }
        return;

    case UdongeObjectUnderSenseBreak:
        attack_state.skill_index = 10;
        rotation_z = random_float(360);
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 10;
        if (sequence_index == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                rotation_y = 180;
            SCALE(60, 0.01f, 0.7f);
        }
        if (sequence_index == 3) {
            float const product1 = random_float(100)*static_cast<double>(0.01f);
            scale_x = product1 + 0.5;
            float const product2 = random_float(50)*static_cast<double>(0.01f);
            scale_y = product2 + 0.5;
        }
        return;

    case UdongeObjectDisbeliefAspect: {
        float payload[3];
        attack_state.skill_index = 3;
        rotation_z = spawn_params[SpawnParamHeading];
        acceleration_y = 0;
        level_4 = owner_character->skill_levels[UdongeLevelDisbeliefAspect];
        SELECT();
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
            SPAWN(UdongeObjectShotB, -1, 3);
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
        SELECT();
        if (sequence_index == 1)
            attack_state.remaining_hits = 1;
        if (sequence_index <= 4) {
            center_x = 0;
            center_y = 80;
        }
        if (sequence_index == 5)
            growth_0 = 0.71f;
        rotation_z = -spawn_params[SpawnParamHeading]*static_cast<signed char>(facing);
        return;

    case UdongeObjectMeleeA:
        SELECT();
        if (sequence_index <= 2)
            set_sequence_frame(static_cast<short>(spawn_params[SpawnParamFrame1]));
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
        SELECT();
        return;

    case UdongeObjectCorollaVision: {
        float payload[3];
        rotation_y = 60;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 5;
            payload[1] = 0;
            payload[2] = 1;
            for (float n = 0; n < 4; n += 1.0) {
                payload[0] = n * 90.0;
                SPAWN(UdongeObjectCorollaVision, 1, 3);
            }
        }
        if (sequence_index == 2) {
            scale_x = spawn_params[SpawnParamScale3];
            scale_y = spawn_params[SpawnParamScale3];
        }
        return;
    }

    case UdongeObjectMindStarmine:
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4) {
            SCALE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;

    case UdongeObjectCrownVision: {
        float payload[3];
        rotation_y = 60;
        SELECT();
        if (sequence_index == 0) {
            payload[1] = 0;
            payload[2] = 1;
            payload[0] = 0;
            attack_state.remaining_hits = 1;
            SPAWN(UdongeObjectCrownVision, 1, 3);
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
        SELECT();
        return;

    case UdongeObjectDemotivation: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            attack_state.remaining_hits = 1;
            UNSPAWN(UdongeObjectDemotivation, 1, 3);
        }
        if (sequence_index == 2)
            rate_0 = 0.3f;
        if (sequence_index >= 3 && sequence_index <= 6) {
            rotation_z = random_float(360);
            rate_0 = 3.0-random_float(6);
            ROUND_SCALE(10, 0.1f, 0.5);
            MOVE();
        }
        if (sequence_index == 7) {
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 8) {
            ROUND_SCALE(4, 0.1f, 0.8f);
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                angle_1 = 1;
            else
                angle_1 = -1;
        }
        return;
    }

    case UdongeObjectDiscarder: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            attack_state.remaining_hits = 1;
            UNSPAWN(UdongeObjectDiscarder, 1, 3);
            for (int n = 0; n < 6; ++n) {
                payload[0] = random_float(360);
                payload[1] = 0;
                payload[2] = 12;
                UNSPAWN(UdongeObjectDiscarder, 1, 3);
            }
        }
        if (sequence_index == 2)
            rate_0 = 0.4f;
        if (sequence_index >= 3 && sequence_index <= 6) {
            rotation_z = random_float(360);
            rate_0 = 3.0-random_float(6);
            ROUND_SCALE(10, 0.1f, 0.5);
            MOVE();
        }
        if (sequence_index == 7) {
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 8) {
            ROUND_SCALE(4, 0.1f, 0.8f);
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                angle_1 = 1;
            else
                angle_1 = -1;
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
            float const product1 = random_float(5)*static_cast<double>(0.1f);
            scale_x = product1 + 1.0;
            float const product2 = random_float(10)*static_cast<double>(0.1f);
            scale_y = product2 + 1.0;
        }
        return;
    }

    case UdongeObjectGasWeaveBall:
        SELECT();
        switch (sequence_index) {
        case 0:
            MOVE();
            return;

        case 1:
            return;

        case 2:
            rotation_z = random_float(360);
            SCALE(50, 0.01f, 1.0);
            angle_0 = random_float(20)*static_cast<double>(0.1f) - 1.0;
            return;

        case 3:
            scale_y = scale_x = 3;
            color_alpha = 0;
            return;
        }
        return;

    case UdongeObjectKokushiMusouPill: {
        float payload[3];
        SELECT();
        switch (sequence_index) {
        case 0:
            rotation_z = random_float(360);
            return;

        case 1:
            rotation_z = random_float(360);
            SCALE(50, 0.01f, 1.0);
            rotation_y = random_float(60) - 30.0;
            rotation_x = random_float(60) - 30.0;
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                rotation_y = rotation_y + 180.0;
            return;

        case 3:
            SCALE(100, 0.01f, 1.0);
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
            UNSPAWN(UdongeObjectKokushiMusouPill, 1, 3);
            UNSPAWN(UdongeObjectKokushiMusouPill, 1, 3);
            UNSPAWN(UdongeObjectKokushiMusouPill, 1, 3);
            for (float n = 0; n < 4; ++n) {
                float const angle = random_float(40)-n * 60.0 - 20.0;
                for (input_scale = 0; input_scale < 8; ++input_scale) {
                    payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(30))) + static_cast<double>(angle) - 15.0;
                    payload[1] = random_float(6) + input_scale * 7.0 + 12.0;
                    payload[2] = 10;
                    UNSPAWN(UdongeObjectKokushiMusouPill, 1, 3);
                }
            }
            return;

        case 7:
            rotation_z = random_float(360);
            SCALE(50, 0.01f, 1.0);
            rotation_y = random_float(60) - 30.0;
            rotation_x = random_float(60) - 30.0;
            if (static_cast<unsigned>(selector_random_roll(100)) >= 50)
                rotation_y = rotation_y + 180.0;
            return;

        case 10:
            SCALE(10, 0.1f, 1.0);
            rotation_z = random_float(360);
            angle_0 = 20.0-random_float(10);
            return;
        }
        return;
    }

    case UdongeStoryObjectObsessioner: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 5;
            UNSPAWN(UdongeStoryObjectObsessioner, 1, 3);
        }
        if (sequence_index == 1)
            scale_y = scale_x = 0.2f;
        if (sequence_index == 2) {
            ROUND_SCALE(100, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE(40, 0.01f, 0.8f);
            rotation_z = random_float(360);
        }
        if (sequence_index == 4) {
            SCALE(40, 0.01f, 0.8f);
            rotation_x = spawn_params[SpawnParamHeading];
            rotation_y = static_cast<float>(static_cast<unsigned>(selector_random_roll(30) + 45));
            rotation_z = random_float(360);
        }
        if (sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7 || sequence_index == 6) {
            rotation_z = random_float(360);
            rotation_x = 30.0-random_float(60);
            rotation_y = 30.0-random_float(60);
            rate_0 = random_float(8) + 4.0;
            float const product = random_float(15)*static_cast<double>(0.01f);
            growth_1 = product + static_cast<double>(0.1f);
            ROUND_SCALE(100, 0.01f, 1.0);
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
        SELECT();
        if (sequence_index == 1) {
            owner_character->dispatch_character_wave_handle(2);
            rotation_z = random_float(360);
            SCALE(20, 0.1f, 0.8f);
            for (int n = 0; n < 5; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15) + 10));
                payload[2] = 2;
                UNSPAWN(UdongeObjectShotB, 1, 3);
            }
        }
        if (sequence_index == 2) {
            SCALE(50, 0.01f, 0.5);
        }
        if (sequence_index == 3)
            scale_x = 2;
        if (sequence_index == 4) {
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 0;
            SPAWN(UdongeStoryObjectBluffBarrage, -1, 3);
            payload[2] = 1;
            UNSPAWN(UdongeStoryObjectBluffBarrage, -1, 3);
            color_alpha = 128;
        }
        return;
    }

    case UdongeStoryObjectBluffBarrageA:
        SELECT();
        if (sequence_index == 0) {
            angle_1 = -atan2_degrees(
                static_cast<float>(attack_state.opponent->position_y + 100.0 - position_y),
                static_cast<float>((attack_state.opponent->position_x - position_x) *
                                   static_cast<signed char>(facing)));
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            input_scale = spawn_params[SpawnParamScale0]-static_cast<double>(0.3f);
        heading_scale:
            color_alpha = 0;
            scale_y = scale_x = input_scale;
        }
        return;

    case UdongeStoryObjectBluffBarrageB:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0 || sequence_index == 4)
            scale_x = 35;
        return;

    case UdongeStoryObjectParallelCross: {
        float payload[3];
        SELECT();
        if (sequence_index == 1) {
            MOVE();
            color_alpha = 192;
        }
        if (sequence_index == 14) {
            owner_character->dispatch_character_wave_handle(2);
            rotation_z = spawn_params[SpawnParamHeading];
            MOVE();
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 15;
            attack_state.remaining_hits = 1;
            UNSPAWN(UdongeStoryObjectParallelCross, 1, 3);
            payload[0] = rotation_z;
            payload[1] = 0;
            payload[2] = 17;
            SPAWN(UdongeStoryObjectParallelCross, -1, 3);
        }
        if (sequence_index == 15) {
            rotation_z = random_float(360);
            SCALE(20, 0.1f, 0.8f);
            for (int n = 0; n < 2; ++n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(15) + 10));
                payload[2] = 16;
                UNSPAWN(UdongeStoryObjectParallelCross, 1, 3);
            }
        }
        if (sequence_index == 16) {
            SCALE(50, 0.01f, 0.5);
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

namespace th105 {
}
