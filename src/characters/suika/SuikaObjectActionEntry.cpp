#include "characters/FighterCommandBits.hpp"
#include "characters/suika/SuikaObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/suika/SuikaActions.hpp"

using namespace th105;

// JP1.06a 0x005BD380: SuikaObject primary slot +0x3C action entry initializer.
// See docs/SUIKA_OBJECT_ENTRY_2026_10_24.md.
namespace th105 {

#define SELECT() select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]))
#define MOVE() set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed])
#define SPAWN(a, l)                                                                                \
    spawn_unparented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                    l, payload, 3)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

} // namespace th105

void SuikaObject::finalize_action() {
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
        SELECT();
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamHeading];
            velocity_y = spawn_params[SpawnParamSpeed];
        }
        if (sequence_index == 3)
            MOVE();
        if (sequence_index == 5) {
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 1.0);
            rotation_z = random_float(360);
            work_float_0 = random_float(40) * static_cast<double>(0.1f) - 2.0;
        }
        return;
    case SuikaObjectShotC:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamHeading];
            velocity_y = spawn_params[SpawnParamSpeed];
        }
        if (sequence_index == 1)
            MOVE();
        if (sequence_index == 4)
            MOVE();
        return;
    case SuikaObjectYoukiMitsu: {
        float payload[3];
        attack_state.skill_index = 0;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        MOVE();
        SELECT();
        if (sequence_index == 1 || sequence_index == 5) {
            payload[2] = 3;
            for (float n = 0; n < 4; n += 1.0) {
                payload[0] = random_float(360);
                payload[1] = random_float(8) + 4.0;
                SPAWN(SuikaObjectYoukiMitsu, 1);
            }
        }
        if (sequence_index == 2) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
        }
        if (sequence_index == 3) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 1.0);
        }
        return;
    }
    case SuikaObjectJireiMitsu:
        attack_state.skill_index = 1;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            MOVE();
            if (velocity_x > 0)
                work_float_0 = -0.15f;
            else
                work_float_0 = 0.15f;
        }
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.05f) + 1.0);
        }
        if (sequence_index == 2)
            rotation_x = 80;
        if (sequence_index == 3) {
            MOVE();
            if (velocity_x > 0)
                work_float_0 = -0.15f;
            else
                work_float_0 = 0.15f;
        }
        if (sequence_index == 4) {
            MOVE();
            if (velocity_x > 0)
                work_float_0 = -0.15f;
            else
                work_float_0 = 0.15f;
        }
        return;
    case SuikaObjectYoukiSo:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamHeading];
            velocity_y = spawn_params[SpawnParamSpeed];
            if (velocity_y > 0)
                work_float_0 = -0.1f;
            else
                work_float_0 = 0.1f;
        }
        if (sequence_index == 2)
            MOVE();
        return;
    case SuikaObjectSuikiB:
        attack_state.skill_index = 3;
        attack_state.remaining_hits = 5;
        SELECT();
        if (sequence_index == 0 || sequence_index == 3) {
            velocity_x = spawn_params[0];
            velocity_y = spawn_params[1];
        }
        if (sequence_index == 2 || sequence_index == 5)
            rotation_z = random_float(360);
        return;
    case SuikaObjectGanKiDama:
        attack_state.skill_index = 4;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        MOVE();
        SELECT();
        if (sequence_index == 3)
            scale_y = scale_x = spawn_params[3];
        if (sequence_index == 4) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(delta + spawn_params[3]);
        }
        if (sequence_index == 5) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(delta + spawn_params[3]);
        }
        if (sequence_index == 10) {
            velocity_x = 0;
            velocity_y = 0;
            if (parent_object) {
                position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] + parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] + parent_object->position_y;
            }
        }
        return;
    case SuikaObjectJireiSo:
        attack_state.skill_index = 5;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            MOVE();
            if (velocity_x > 0)
                work_float_0 = -0.15f;
            else
                work_float_0 = 0.15f;
        }
        if (sequence_index == 1)
            velocity_y = 5;
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.05f) + 1.0);
        }
        if (sequence_index == 3)
            rotation_x = 80;
        return;
    case SuikaObjectEnmu:
        attack_state.skill_index = 6;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 1 || sequence_index == 2 || sequence_index == 4 || sequence_index == 5) {
            if (sequence_index == 5)
                color_alpha = 0;
            float product = random_float(50) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 1;
        return;
    case SuikaObjectSoki:
        attack_state.skill_index = 7;
        SELECT();
        if (sequence_index == 0 || sequence_index == 3) {
            velocity_x = spawn_params[SpawnParamHeading];
            velocity_y = spawn_params[SpawnParamSpeed];
        }
        if (sequence_index == 2 || sequence_index == 5)
            rotation_z = random_float(360);
        if (sequence_index == 7) {
            attack_state.remaining_hits = 1;
            MOVE();
            scale_y = scale_x = static_cast<float>(random_float(40) * static_cast<double>(0.01f) + static_cast<double>(0.9f));
        }
        return;
    case SuikaObjectHiOni: {
        float payload[3];
        attack_state.skill_index = 9;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            MOVE();
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(SuikaObjectHiOni, -1);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 8) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = 0.2f;
        }
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 5 || sequence_index == 8) {
            work_float_0 = 0.2f;
            work_float_1 = 0.4f;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        return;
    }
    case SuikaObjectMelee:
        SELECT();
        if (sequence_index == 2)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case SuikaObjectTogakushiyamaNage:
        ignores_time_stop = 1;
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            MOVE();
            float product = random_float(10) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            rotation_z = random_float(360);
        }
        return;
    case SuikaObjectKibakuNoJutsu:
        SELECT();
        if (sequence_index == 0) {
            color_alpha = 0;
            color_red = 0;
            color_green = 0;
        }
        return;
    case SuikaObjectMissingPower:
        SELECT();
        return;
    case SuikaObjectTajikaraNage:
        SELECT();
        if (sequence_index == 1) {
            MOVE();
            float product = random_float(10) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            rotation_z = random_float(360);
        }
        return;
    case SuikaObjectSpiritDrainGrab:
        SELECT();
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        }
        return;
    case SuikaStoryObjectMissingPurplePowerA: {
        float payload[3];
        SELECT();
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 1.0);
            work_float_0 = random_float(10);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 50)
                work_float_0 = work_float_0 * -1.0;
            work_short_0 = selector_random_roll(35) + 45;
            MOVE();
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 3) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        if (sequence_index == 5)
            MOVE();
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            payload[2] = 8;
            for (float n = 0; n < 4; n += 1.0) {
                payload[0] = random_float(360);
                payload[1] = random_float(8) + 4.0;
                SPAWN(SuikaStoryObjectMissingPurplePowerA, 1);
            }
        }
        if (sequence_index == 7) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
        }
        if (sequence_index == 8) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 1.0);
        }
        return;
    }
    case SuikaObjectUnshuuMusan:
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2) {
            float product = random_float(15) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(product + 0.5);
            rotation_z = random_float(360);
            color_alpha = 0;
        }
        if (sequence_index == 3) {
            float product = random_float(20) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + static_cast<double>(0.8f));
            rotation_z = random_float(360);
            MOVE();
        }
        return;
    case SuikaObjectRinkaJutsu: {
        float payload[3];
        SELECT();
        if (sequence_index == 0 || sequence_index == 9) {
            attack_state.remaining_hits = 1;
            MOVE();
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(SuikaObjectRinkaJutsu, -1);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 8) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = 0.2f;
        }
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 5 || sequence_index == 8 || sequence_index == 10) {
            work_float_0 = 0.2f;
            work_float_1 = 0.4f;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        return;
    }
    case SuikaObjectOoeyamaMinagoroshi:
        SELECT();
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 0.75);
            work_float_0 = random_float(50) * static_cast<double>(0.1f) - 2.5;
        }
        if (sequence_index == 4)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case SuikaStoryObjectOniDeepBreathA:
        SELECT();
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 1)
            rotation_z = random_float(360);
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        return;
    case SuikaStoryObjectOniDeepBreathB:
        SELECT();
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 1)
            rotation_z = random_float(360);
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        return;
    case SuikaStoryObjectActiveJirei: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            MOVE();
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN(SuikaStoryObjectActiveJirei, -1);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 8) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = 0.2f;
        }
        if (sequence_index == 4) {
            rotation_z = spawn_params[SpawnParamHeading];
            float product = random_float(25) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 5 || sequence_index == 8) {
            work_float_0 = 0.2f;
            work_float_1 = 0.4f;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 1;
            MOVE();
        }
        return;
    }
    case SuikaStoryObjectMissingPurplePowerB:
        SELECT();
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            work_float_0 = random_float(10) - 5.0;
        }
        return;
    case SuikaStoryObjectMissingPurplePowerC: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        MOVE();
        SELECT();
        if (sequence_index == 1) {
            payload[2] = 3;
            for (float n = 0; n < 4; n += 1.0) {
                payload[0] = random_float(360);
                payload[1] = random_float(8) + 4.0;
                SPAWN(SuikaStoryObjectMissingPurplePowerC, 1);
            }
        }
        if (sequence_index == 2) {
            rotation_x = random_float(360);
            rotation_y = random_float(360);
        }
        if (sequence_index == 3) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 1.0);
        }
        if (sequence_index == 4) {
            scale_y = scale_x = static_cast<float>(random_float(30) * static_cast<double>(0.01f) + static_cast<double>(0.85f));
            attack_state.remaining_hits = 1;
        }
        return;
    }
    case SuikaStoryObjectMouMouMeiMu:
        SELECT();
        if (sequence_index == 1) {
            work_float_0 = random_float(60) * static_cast<double>(0.1f) - 3.0;
            scale_y = scale_x = static_cast<float>(random_float(75) * static_cast<double>(0.01f) + 1.0);
            rotation_z = random_float(360);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            float product = random_float(50) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 3;
            color_alpha = 0;
        }
        return;
    case SuikaStoryObjectMillionOni:
        rotation_z = spawn_params[SpawnParamHeading];
        MOVE();
        SELECT();
        if (sequence_index <= 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 4) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(delta + spawn_params[3]);
        }
        if (sequence_index == 5) {
            float product = random_float(100) * static_cast<double>(0.1f);
            work_float_0 = product - 5.0;
            rotation_z = random_float(360);
            double const delta = random_float(10) * static_cast<double>(0.1f);
            scale_y = scale_x = static_cast<float>(delta + spawn_params[3]);
        }
        if (sequence_index == 10) {
            velocity_x = 0;
            velocity_y = 0;
            scale_y = scale_x = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
            if (parent_object) {
                position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] + parent_object->position_x;
                position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] + parent_object->position_y;
            }
        }
        if (sequence_index == 14) {
            attack_state.remaining_hits = 1;
            work_float_0 = 0.55f;
            scale_x = 0.1f;
            scale_y = 0.1f;
        }
        if (sequence_index == 16) {
            color_alpha = 0;
            work_float_0 = 0.4f;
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
        SELECT();
        if (sequence_index == 0) {
            rotation_z = random_float(360);
            float product = random_float(50) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            float product = random_float(50) * static_cast<double>(0.01f);
            scale_y = scale_x = static_cast<float>(product + 1.0);
            work_float_0 = random_float(10) - 5.0;
        }
        return;
    }
}

namespace th105 {

#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th105
