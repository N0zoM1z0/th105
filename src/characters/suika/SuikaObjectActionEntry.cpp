#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"

using namespace th105;

// 0x005BD380: initial state of each SuikaObject action.
namespace th105 {

#define SPAWN_CHILD(a, l) \
    spawn_unparented_related_object(a, position_x, position_y, facing, l, params, 3)

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

void SuikaObject::finalize_action()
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
    case SuikaObjectShotB:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 3)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 5) {
            scale_y = scale_x = random_float(10) * 0.1f + 1.0;
            rotation_z = random_float(360);
            spin_0 = random_float(40) * 0.1f - 2.0;
        }
        return;
    case SuikaObjectShotC:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 1)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 4)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        return;
    case SuikaObjectYoukiMitsu: {
        float params[3];
        attack_state.skill_index = SuikaLevelYoukiMitsu;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1 || sequence_index == 5) {
            params[SpawnParamVariant] = 3;
            for (float n = 0; n < 4; n += 1.0) {
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(8) + 4.0;
                SPAWN_CHILD(SuikaObjectYoukiMitsu, 1);
            }
        }
        if (sequence_index == 2) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
        }
        if (sequence_index == 3) {
            float product = random_float(100) * 0.1f;
            spin_0 = product - 5.0;
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.1f + 1.0;
        }
        return;
    }
    case SuikaObjectJireiMitsu:
        attack_state.skill_index = SuikaLevelJireiMitsu;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (velocity_x > 0)
                unread_float_0 = -0.15f;
            else
                unread_float_0 = 0.15f;
        }
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.05f + 1.0;
        }
        if (sequence_index == 2)
            rotation_x = 80;
        if (sequence_index == 3) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (velocity_x > 0)
                unread_float_0 = -0.15f;
            else
                unread_float_0 = 0.15f;
        }
        if (sequence_index == 4) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (velocity_x > 0)
                unread_float_0 = -0.15f;
            else
                unread_float_0 = 0.15f;
        }
        return;
    case SuikaObjectYoukiSo:
        attack_state.skill_index = SuikaLevelYoukiSo;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            if (velocity_y > 0)
                rate_0 = -0.1f;
            else
                rate_0 = 0.1f;
        }
        if (sequence_index == 2)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        return;
    case SuikaObjectSuikiB:
        attack_state.skill_index = SuikaLevelSuiki;
        attack_state.remaining_hits = 5;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 3) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 2 || sequence_index == 5)
            rotation_z = random_float(360);
        return;
    case SuikaObjectGanKiDama:
        attack_state.skill_index = SuikaLevelGanKiDama;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3)
            scale_y = scale_x = spawn_params[SpawnParamScale3];
        if (sequence_index == 4) {
            float product = random_float(100) * 0.1f;
            spin_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * 0.1f;
            scale_y = scale_x = delta + spawn_params[SpawnParamScale3];
        }
        if (sequence_index == 5) {
            float product = random_float(100) * 0.1f;
            spin_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * 0.1f;
            scale_y = scale_x = delta + spawn_params[SpawnParamScale3];
        }
        if (sequence_index == 10) {
            velocity_x = 0;
            velocity_y = 0;
            if (parent_object) {
                position_x =
                    lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    parent_object->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    parent_object->position_y;
            }
        }
        return;
    case SuikaObjectJireiSo:
        attack_state.skill_index = SuikaLevelJireiSo;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (velocity_x > 0)
                unread_float_0 = -0.15f;
            else
                unread_float_0 = 0.15f;
        }
        if (sequence_index == 1)
            velocity_y = 5;
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.05f + 1.0;
        }
        if (sequence_index == 3)
            rotation_x = 80;
        return;
    case SuikaObjectEnmu:
        attack_state.skill_index = SuikaLevelEnmu;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 4 ||
            sequence_index == 5) {
            if (sequence_index == 5)
                color_alpha = 0;
            float product = random_float(50) * 0.01f;
            scale_y = scale_x = product + 1.0;
            spin_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 1;
        return;
    case SuikaObjectSoki:
        attack_state.skill_index = SuikaLevelSoki;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 3) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 2 || sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            scale_y = scale_x = random_float(40) * 0.01f + 0.9f;
        }
        return;
    case SuikaObjectHiOni: {
        float params[3];
        attack_state.skill_index = SuikaLevelHiOni;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_CHILD(SuikaObjectHiOni, -1);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 8) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * 0.01f;
            scale_y = scale_x = product + 1.0;
            rate_0 = 0.2f;
        }
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * 0.01f;
            scale_y = scale_x = product + 1.0;
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 5 || sequence_index == 8) {
            rate_0 = 0.2f;
            rate_1 = 0.4f;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    }
    case SuikaObjectMelee:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case SuikaObjectTogakushiyamaNage:
        ignores_time_stop = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float product = random_float(10) * 0.1f;
            scale_y = scale_x = product + 1.0;
            rotation_z = random_float(360);
        }
        return;
    case SuikaObjectKibakuNoJutsu:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            color_alpha = 0;
            color_red = 0;
            color_green = 0;
        }
        return;
    case SuikaObjectMissingPower:
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case SuikaObjectTajikaraNage:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float product = random_float(10) * 0.1f;
            scale_y = scale_x = product + 1.0;
            rotation_z = random_float(360);
        }
        return;
    case SuikaObjectSpiritDrainGrab:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        }
        return;
    case SuikaStoryObjectMissingPurplePowerA: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(15) * 0.1f + 1.0;
            rate_0 = random_float(10);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                rate_0 *= -1.0;
            delay_0 = selector_random_roll(35) + 45;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 5)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            params[SpawnParamVariant] = 8;
            for (float n = 0; n < 4; n += 1.0) {
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(8) + 4.0;
                SPAWN_CHILD(SuikaStoryObjectMissingPurplePowerA, 1);
            }
        }
        if (sequence_index == 7) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
        }
        if (sequence_index == 8) {
            float product = random_float(100) * 0.1f;
            rate_0 = product - 5.0;
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.1f + 1.0;
        }
        return;
    }
    case SuikaObjectUnshuuMusan:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2) {
            float product = random_float(15) * 0.1f;
            scale_y = scale_x = product + 0.5;
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        if (sequence_index == 3) {
            float product = random_float(20) * 0.01f;
            scale_y = scale_x = product + 0.8f;
            rotation_z = random_float(360);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case SuikaObjectRinkaJutsu: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 9) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_CHILD(SuikaObjectRinkaJutsu, -1);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 8) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * 0.01f;
            scale_y = scale_x = product + 1.0;
            rate_0 = 0.2f;
        }
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * 0.01f;
            scale_y = scale_x = product + 1.0;
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 5 || sequence_index == 8 || sequence_index == 10) {
            rate_0 = 0.2f;
            rate_1 = 0.4f;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    }
    case SuikaObjectOoeyamaMinagoroshi:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(75) * 0.01f + 0.75;
            spin_0 = random_float(50) * 0.1f - 2.5;
        }
        if (sequence_index == 4)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case SuikaStoryObjectOniDeepBreathA:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 1)
            rotation_z = random_float(360);
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case SuikaStoryObjectOniDeepBreathB:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 1)
            rotation_z = random_float(360);
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case SuikaStoryObjectActiveJirei: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_CHILD(SuikaStoryObjectActiveJirei, -1);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 8) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * 0.01f;
            scale_y = scale_x = product + 1.0;
            rate_0 = 0.2f;
        }
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * 0.01f;
            scale_y = scale_x = product + 1.0;
            rate_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 5 || sequence_index == 8) {
            rate_0 = 0.2f;
            rate_1 = 0.4f;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    }
    case SuikaStoryObjectMissingPurplePowerB:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            spin_0 = random_float(10) - 5.0;
        }
        return;
    case SuikaStoryObjectMissingPurplePowerC: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            params[SpawnParamVariant] = 3;
            for (float n = 0; n < 4; n += 1.0) {
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(8) + 4.0;
                SPAWN_CHILD(SuikaStoryObjectMissingPurplePowerC, 1);
            }
        }
        if (sequence_index == 2) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
        }
        if (sequence_index == 3) {
            float product = random_float(100) * 0.1f;
            spin_0 = product - 5.0;
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.1f + 1.0;
        }
        if (sequence_index == 4) {
            scale_y = scale_x = random_float(30) * 0.01f + 0.85f;
            attack_state.remaining_hits = 1;
        }
        return;
    }
    case SuikaStoryObjectMouMouMeiMu:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            spin_0 = random_float(60) * 0.1f - 3.0;
            scale_y = scale_x = random_float(75) * 0.01f + 1.0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            float product = random_float(50) * 0.01f;
            scale_y = scale_x = product + 1.0;
            spin_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 3;
            color_alpha = 0;
        }
        return;
    case SuikaStoryObjectMillionOni:
        rotation_z = spawn_params[SpawnParamHeading];
        set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 4) {
            float product = random_float(100) * 0.1f;
            spin_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * 0.1f;
            scale_y = scale_x = delta + spawn_params[SpawnParamScale3];
        }
        if (sequence_index == 5) {
            float product = random_float(100) * 0.1f;
            spin_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * 0.1f;
            scale_y = scale_x = delta + spawn_params[SpawnParamScale3];
        }
        if (sequence_index == 10) {
            velocity_x = 0;
            velocity_y = 0;
            scale_y = scale_x = random_float(15) * 0.1f + 0.5;
            if (parent_object) {
                position_x =
                    lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    parent_object->position_x;
                position_y =
                    lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                        spawn_params[SpawnParamRadius1] +
                    parent_object->position_y;
            }
        }
        if (sequence_index == 14) {
            attack_state.remaining_hits = 1;
            growth_0 = 0.55f;
            scale_x = 0.1f;
            scale_y = 0.1f;
        }
        if (sequence_index == 16) {
            color_alpha = 0;
            growth_0 = 0.4f;
            scale_x = 0.1f;
            scale_y = 0.1f;
        }
        if (sequence_index == 17) {
            attack_state.remaining_hits = 1;
            scale_x = 2;
        }
        if (sequence_index == 18) {
            scale_x = 0.1f;
            scale_y = 0.1f;
        }
        return;
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectGuardBarrier:
        rotation_z = 0;
        rotation_y = 60;
        return;
    case FighterObjectStoryCarrier:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            float product = random_float(50) * 0.01f;
            scale_y = scale_x = product + 1.0;
            spin_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            float product = random_float(50) * 0.01f;
            scale_y = scale_x = product + 1.0;
            spin_0 = random_float(10) - 5.0;
        }
        return;
    }
}

namespace th105 {

#undef SPAWN_CHILD

} // namespace th105
