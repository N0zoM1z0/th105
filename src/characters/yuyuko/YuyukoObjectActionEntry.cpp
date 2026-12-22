// JP1.06a 0x00578000: YuyukoObject primary slot +0x3C action entry initializer.
// See docs/YUYUKO_OBJECT_ENTRY_2026_10_24.md.
#include "characters/FighterCommandBits.hpp"
#include "characters/yuyuko/YuyukoObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"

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
#define JITTER() { float const product = random_float(100) * static_cast<double>(0.1f); work_float_0 = product - 5.0; }

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

} // namespace th105

void YuyukoObject::finalize_action() {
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
    case YuyukoObjectShotB: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            scale_y = scale_x = 0.1f;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectShotB, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index >= 12 && sequence_index <= 15) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index - 4;
            SPAWN(YuyukoObjectShotB, -1, 3);
        }
        return;
    }
    case YuyukoObjectShotC:
        SELECT();
        if (sequence_index == 1) {
            MOVE();
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 2) {
            velocity_y = position_y;
            velocity_x = 0;
        }
        if (sequence_index == 3)
            attack_state.remaining_hits = 3;
        if (sequence_index == 4)
            velocity_y = 2;
        if (sequence_index == 5) {
            MOVE();
            attack_state.remaining_hits = 1;
        }
        return;
    case YuyukoObjectYuukochou: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 0;
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectYuukochou, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 13)
            velocity_y = 5;
        return;
    }
    case YuyukoObjectKoushiNoRei: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 4;
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectKoushiNoRei, 1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index >= 8 && sequence_index <= 11) {
            attack_state.remaining_hits = 1;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            scale_x = 0;
            scale_y = 2;
        }
        if (sequence_index == 13)
            velocity_y = 5;
        if (sequence_index == 14) {
            if (owner_character->skill_levels[4] <= 1) {
                for (float n = 0; n < 3; n += 1.0) {
                    payload[0] = n * 15.0 - spawn_params[SpawnParamHeading];
                    payload[1] = 20;
                    payload[2] = n;
                    SPAWN(YuyukoObjectKoushiNoRei, 1, 3);
                }
                work_short_4 = 3;
            } else if (owner_character->skill_levels[4] <= 3) {
                for (float n = 0; n < 4; n += 1.0) {
                    payload[0] = n * 15.0 - spawn_params[SpawnParamHeading];
                    payload[1] = 20;
                    payload[2] = n;
                    SPAWN(YuyukoObjectKoushiNoRei, 1, 3);
                }
                work_short_4 = 4;
            } else {
                for (float n = 0; n < 5; n += 1.0) {
                    payload[0] = n * 15.0 - spawn_params[SpawnParamHeading];
                    payload[1] = 20;
                    payload[2] = static_cast<int>(n) % 4;
                    SPAWN(YuyukoObjectKoushiNoRei, 1, 3);
                }
                work_short_4 = 5;
            }
        }
        return;
    }
    case YuyukoObjectSphereBloom:
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 8;
        SELECT();
        if (sequence_index == 1 || sequence_index == 4 || sequence_index == 5)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 3) {
            SCALE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectMishouNoHikari:
        attack_state.remaining_hits = 5;
        attack_state.skill_index = 1;
        SELECT();
        if (sequence_index == 1) {
            scale_x = 10;
            scale_y = 0.1f;
        }
        return;
    case YuyukoObjectAgehaYari: {
        float payload[3];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 5;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            SCALE(4, 0.1f, 0.8f);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectAgehaYari, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        // The first request leaves payload[1] untouched in the original frame.
        if (sequence_index == 12) {
            MOVE();
            payload[0] = 0;
            payload[2] = 13;
            UNSPAWN(YuyukoObjectAgehaYari, 1, 3);
            payload[1] = 0.5f;
            payload[2] = 14;
            UNSPAWN(YuyukoObjectAgehaYari, 1, 3);
        }
        if (sequence_index == 15)
            scale_y = scale_x = spawn_params[SpawnParamSpeed];
        if (sequence_index == 16) {
            color_alpha = 0;
            attack_state.remaining_hits = 0;
            rotation_z = spawn_params[SpawnParamHeading] + 180.0;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 8;
            SPAWN(YuyukoObjectAgehaYari, -1, 3);
        }
        return;
    }
    case YuyukoObjectShikkaiHoukou:
        attack_state.skill_index = 2;
        attack_state.remaining_hits = 3;
        work_float_0 = owner_character->position_x + facing * 50;
        work_float_1 = owner_character->position_y + 170.0;
        work_float_2 = 1;
        SELECT();
        if (sequence_index == 3)
            velocity_y = 5;
        return;
    case YuyukoObjectYuureiNoKanmitsu:
        attack_state.skill_index = 6;
        SELECT();
        if (sequence_index == 0)
            MOVE();
        if (sequence_index == 1) {
            work_float_0 = 255;
            attack_state.remaining_hits = 1;
            MOVE();
        }
        if (sequence_index == 3) {
            position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] + parent_object->position_x;
            position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) * spawn_params[SpawnParamSpeed] + parent_object->position_y;
            ROUND_SCALE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectKochouYumeNoMaiB:
        SELECT();
        if (sequence_index == 0) {
            rotation_x = 40;
            rotation_y = facing * -40;
            rotation_z = random_float(360);
        }
        if (sequence_index == 1) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectSakasaByoubu: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 7;
        SELECT();
        if (sequence_index == 0) {
            for (int n = 0; n < 8; ++n) {
                payload[0] = random_float(360);
                payload[1] = random_float(50) * static_cast<double>(0.1f) + 5.0;
                payload[2] = 1;
                UNSPAWN(YuyukoObjectSakasaByoubu, 1, 3);
            }
            return;
        }
        if (sequence_index >= 1 && sequence_index <= 4) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        return;
    }
    case YuyukoObjectMelee:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 3)
            rotation_x = facing * 60;
        if (sequence_index == 4)
            rotation_x = facing * 20;
        if (sequence_index == 10) {
            work_float_0 = position_x - owner_character->position_x;
            work_float_1 = position_y - owner_character->position_y;
            velocity_x = 25;
            velocity_y = -3;
        }
        if (sequence_index == 11) {
            ROUND_SCALE(5, 0.1f, 0.75);
        }
        if (sequence_index == 12)
            rotation_x = facing * 70;
        return;
    case YuyukoObjectGhastlyDream: {
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectGhastlyDream, 1, 3);
            spawn_params[SpawnParamHeading] = spawn_params[SpawnParamHeading] + 30.0;
            work_float_0 = 2;
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case YuyukoObjectYomotsuHirasaka:
        SELECT();
        if (sequence_index == 1) {
            replace_secondary_animation(990, 20, 10, 1, 2);
            velocity_x = spawn_params[1];
            attack_state.remaining_hits = 1;
            sequence_time = static_cast<short>(selector_random_roll(360));
            ROUND_SCALE(50, 0.01f, 1.0);
            work_float_1 = random_float(5) + 3.0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 0;
            work_float_0 = 1;
        }
        return;
    case YuyukoObjectMujuNoYume:
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            ROUND_SCALE(100, 0.01f, 1.0);
            work_short_0 = selector_random_roll(180) + 60;
            work_float_0 = random_float(360);
            float const product = random_float(20) * static_cast<double>(0.1f);
            work_float_1 = product + 1.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                work_float_1 = work_float_1 * -1.0;
            color_alpha = 0;
        }
        if (sequence_index == 4)
            color_alpha = 0;
        return;
    case YuyukoObjectKashoNoEimin: {
        float payload[3];
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectKashoNoEimin, 1, 3);
            spawn_params[SpawnParamHeading] = spawn_params[SpawnParamHeading] + 30.0;
            work_float_0 = 2;
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case YuyukoObjectGensoukyouYomigaeri:
        SELECT();
        if (sequence_index == 1) {
            float const width = random_float(10) + 10.0;
            int const divisions = selector_random_roll(10) + 5;
            replace_secondary_animation(990, width, divisions, 1, 2);
            velocity_y = spawn_params[SpawnParamSpeed];
            attack_state.remaining_hits = 1;
            sequence_time = static_cast<short>(selector_random_roll(360));
            ROUND_SCALE(100, 0.01f, 1.0);
            work_float_1 = random_float(5) + 3.0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                work_float_1 = 1;
            else
                work_float_1 = -1;
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 0;
            work_float_0 = 1;
        }
        if (sequence_index == 5) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 5) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectMujuPromissoryNote:
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            ROUND_SCALE(50, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            work_float_0 = random_float(360);
            float const product = random_float(20) * static_cast<double>(0.1f);
            work_float_1 = product + 1.0;
            work_float_2 = 200;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                work_float_1 = work_float_1 * -1.0;
            color_alpha = 0;
        }
        if (sequence_index == 4)
            color_alpha = 0;
        if (sequence_index == 5) {
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 6) {
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 7)
            attack_state.remaining_hits = 1;
        if (sequence_index == 9) {
            JITTER();
            MOVE();
            SCALE(15, 0.1f, 1.0);
        }
        return;
    case YuyukoObjectChouNoHane: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectChouNoHane, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 13)
            velocity_y = 5;
        return;
    }
    case YuyukoObjectAgehaShisou: {
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            SCALE(4, 0.1f, 0.8f);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            SPAWN(YuyukoObjectAgehaYari, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        if (sequence_index == 12) {
            MOVE();
            for (float n = 0; n < 6; n += 1.0) {
                payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(20))) +
                             static_cast<double>(spawn_params[SpawnParamHeading]) - 10.0;
                payload[1] = random_float(20) + 10.0;
                payload[2] = 0;
                UNSPAWN(YuyukoObjectAgehaShisou, -1, 3);
            }
            payload[0] = 0;
            payload[2] = 13;
            UNSPAWN(YuyukoObjectAgehaShisou, -1, 3);
            payload[1] = 0.5f;
            payload[2] = 15;
            UNSPAWN(YuyukoObjectAgehaShisou, 1, 3);
        }
        if (sequence_index == 14) {
            scale_y = scale_x = 0.1f;
            ignores_time_stop = 1;
            work_float_0 = 1;
            center_y = 200;
        }
        return;
    }
    case YuyukoObjectYuugaYuugatou:
        SELECT();
        if (sequence_index == 1) {
            work_float_2 = 1;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            attack_state.remaining_hits = 1;
            position_x =
                lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading] + work_short_4 * 4) *
                    spawn_params[1] * facing +
                saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading] + work_short_4 * 4) * spawn_params[1] + saved_y_1;
        }
        if (sequence_index == 3) {
            velocity_y = 5;
            rotation_z = random_float(360);
            SCALE(4, 0.1f, 0.8f);
        }
        return;
    case YuyukoStoryObjectMeikaiMysterySpot:
        work_float_0 = owner_character->position_x + facing * 50;
        work_float_1 = owner_character->position_y + 170.0;
        work_float_2 = 1;
        SELECT();
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 3)
            velocity_y = 5;
        if (sequence_index == 4)
            color_alpha = 0;
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    case YuyukoStoryObjectChouNoHane:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 3)
            velocity_y = 5;
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    case YuyukoStoryObjectChouNoHaneChild: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index >= 0 && sequence_index <= 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = sequence_index + 8;
            attack_state.remaining_hits = 1;
            SPAWN(YuyukoStoryObjectChouNoHaneChild, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            JITTER();
            JITTER();
            MOVE();
            SCALE(10, 0.1f, 0.5);
        }
        return;
    }
    case Yuyuko::STORY_SPIRAL_EMITTER:
        rotation_z = spawn_params[SpawnParamHeading];
        SELECT();
        if (sequence_index == 0) {
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) * spawn_params[1] * facing + saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * spawn_params[1] + saved_y_1;
            color_alpha = 0;
        }
        return;
    case Yuyuko::STORY_HOVER_AURA:
        SELECT();
        if (sequence_index == 0) {
            scale_y = scale_x = 0.05f;
            center_x = 0;
            center_y = 100;
            work_float_1 = work_float_0 = 1;
        }
        if (sequence_index == 1) {
            work_float_0 = 0.4f;
            center_x = 0;
            center_y = 100;
        }
        if (sequence_index == 3) {
            SCALE(15, 0.1f, 0.5);
        }
        if (sequence_index == 4) {
            work_float_0 = 0.6f;
            rotation_z = random_float(360);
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

#undef JITTER
#undef ROUND_SCALE
#undef SCALE
#undef UNSPAWN
#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th105
