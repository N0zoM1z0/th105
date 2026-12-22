#include "characters/FighterCommandBits.hpp"
#include "characters/komachi/KomachiObjectActionEntry.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/komachi/KomachiActions.hpp"

using namespace th105;

// JP1.06a 0x00600390: KomachiObject primary slot +0x3C action entry initializer.
// Evidence: docs/KOMACHI_OBJECT_ENTRY_2026_10_24.md.
namespace th105 {

#define SELECT() select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]))
#define MOVE() set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed])
#define SPAWN(a)                                                                                   \
    spawn_unparented_related_object(a, position_x, position_y, static_cast<unsigned char>(facing), \
                                    1, payload, 3)

__forceinline static float random_float(int n) {
    return static_cast<float>(static_cast<unsigned>(selector_random_roll(n)));
}

} // namespace th105

void KomachiObject::finalize_action() {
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
    case KomachiObjectShotB:
        attack_state.remaining_hits = 1;
        SELECT();
        return;
    case KomachiObjectShotC:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            replace_secondary_animation(991, 20, 30, 2, 2);
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            MOVE();
        }
        if (sequence_index == 1) {
            MOVE();
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 4) {
            rotation_y = spawn_params[SpawnParamHeading];
            rotation_x = spawn_params[SpawnParamSpeed];
        }
        return;
    case KomachiObjectMayowazuIkitaHitodama:
        attack_state.skill_index = 0;
        SELECT();
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1 || sequence_index == 4 || sequence_index == 5) {
            attack_state.remaining_hits = 1;
            work_float_0 = 2;
        }
        if (sequence_index == 2) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            rotation_z = random_float(360);
        }
        if (sequence_index == 3) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
        }
        return;
    case KomachiObjectReaperScythe:
        attack_state.skill_index = 4;
        attack_state.remaining_hits = 1;
        SELECT();
        return;
    case KomachiObjectPassingHitodama:
        attack_state.skill_index = 8;
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            position_y = stage_surface_height_at_x(this);
        }
        if (sequence_index == 1) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            position_y = stage_surface_height_at_x(this);
        }
        if (sequence_index == 3) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            rotation_z = random_float(360);
            work_float_0 = static_cast<float>(random_float(25) * static_cast<double>(0.01f) + 0.25);
        }
        return;
    case KomachiObjectJibakurei:
        attack_state.skill_index = 1;
        attack_state.remaining_hits = 1;
        scale_y = scale_x = static_cast<float>(random_float(40) * static_cast<double>(0.01f) + static_cast<double>(0.8f));
        rotation_z = static_cast<float>(mt19937_next_u32() % 360);
        SELECT();
        work_short_0 = 0;
        if (sequence_index == 0)
            MOVE();
        if (sequence_index == 2) {
            MOVE();
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectDakkonNoGiA:
        attack_state.skill_index = 5;
        SELECT();
        if (sequence_index == 0) {
            double scale = static_cast<float>(random_float(50) * static_cast<double>(0.01f));
            scale_y = scale_x = static_cast<float>(scale + spawn_params[SpawnParamHeading]);
            rotation_z = random_float(360);
            rotation_x = static_cast<float>(random_float(30) - 15.0);
            rotation_y = static_cast<float>(random_float(20) + 50.0);
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                work_float_1 = 1;
            else
                work_float_1 = -1;
        }
        return;
    case KomachiObjectDakkonNoGiB: {
        float payload[3];
        attack_state.skill_index = 2;
        SELECT();
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 1) {
            for (int n = 12; n != 0; --n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(30) + 10.0);
                payload[2] = 3;
                SPAWN(KomachiObjectDakkonNoGiB);
            }
        }
        if (sequence_index == 3)
            scale_y = scale_x = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
        if (sequence_index == 4)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5)
            velocity_y = 4;
        return;
    }
    case KomachiObjectMugenNoMichi:
        attack_state.skill_index = 6;
        SELECT();
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            work_float_0 = 1;
        }
        if (sequence_index == 4)
            work_float_0 = 0.35f;
        if (sequence_index == 2 || sequence_index == 3)
            scale_x = spawn_params[0];
        return;
    case KomachiObjectTrialWelcome:
        attack_state.skill_index = 10;
        SELECT();
        if (sequence_index == 0) {
            work_float_0 = static_cast<float>(10.0 - random_float(20));
            rotation_z = random_float(360);
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
            color_alpha = 0;
        }
        return;
    case KomachiObjectLazyFuyuureiB:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 3;
        SELECT();
        if (sequence_index == 0) {
            replace_secondary_animation(994, 20, 30, 2, 2);
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            MOVE();
        }
        work_short_0 = 0;
        if (sequence_index == 1) {
            MOVE();
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case Komachi::BURSTABLE_ORB:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == Komachi::ORB_BURST) {
            MOVE();
            rotation_z = random_float(360);
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case KomachiObjectLonelyJibakureiB:
        SELECT();
        if (sequence_index == 0) {
            replace_secondary_animation(993, 20, 30, 2, 2);
            MOVE();
        }
        if (sequence_index == 1) {
            MOVE();
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectRiverFlow:
        SELECT();
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            work_float_0 = 0.5f;
            MOVE();
            float scale = static_cast<float>(random_float(10) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
        }
        return;
    case KomachiObjectWanderingFuyuurei:
        attack_state.remaining_hits = 1;
        SELECT();
        if (sequence_index == 0) {
            replace_secondary_animation(991, 20, 30, 2, 2);
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            MOVE();
        }
        if (sequence_index == 1) {
            MOVE();
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectYaegiriFerry:
        SELECT();
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            sequence_time = static_cast<short>(selector_random_roll(360));
            float scale = static_cast<float>(random_float(50) * static_cast<double>(0.01f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            work_float_0 = 0.5f;
            MOVE();
            float scale = static_cast<float>(random_float(10) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
        }
        return;
    case KomachiObjectFushakuShinmyou:
        SELECT();
        if (sequence_index == 0 || sequence_index == 1) {
            work_float_1 = 10;
            velocity_y = 10;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            rotation_z = random_float(360);
            work_float_0 = 0.5f;
            MOVE();
            float scale = static_cast<float>(random_float(10) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
        }
        if (sequence_index == 4) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 0.5);
        }
        return;
    case KomachiObjectGrudgeJibakurei:
        SELECT();
        if (sequence_index == 0) {
            replace_secondary_animation(993, 20, 30, 2, 2);
            MOVE();
        }
        if (sequence_index == 1) {
            MOVE();
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectSenbetsuScythe:
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            velocity_y = spawn_params[1];
        }
        if (sequence_index == 1) {
            float scale = static_cast<float>(random_float(25) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
        }
        if (sequence_index == 2)
            work_float_0 = 1;
        if (sequence_index == 3) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
            work_float_1 = static_cast<float>(random_float(8) - 4.0);
        }
        if (sequence_index == 4)
            work_float_0 = 0.6f;
        return;
    case KomachiObjectMugenNoHazama:
        SELECT();
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            work_float_0 = 1;
        }
        if (sequence_index == 4)
            work_float_0 = 0.5f;
        return;
    case KomachiStoryObjectAwakenedJibakurei:
        SELECT();
        if (sequence_index == 0) {
            color_alpha = 0;
            work_float_0 = static_cast<float>(random_float(20) * static_cast<double>(0.1f) + 2.0);
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                work_float_0 = -work_float_0;
        }
        if (sequence_index == 1)
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 4) {
            attack_state.remaining_hits = 1;
            work_float_0 = 1;
        }
        if (sequence_index == 5)
            scale_y = scale_x = static_cast<float>(random_float(10) * static_cast<double>(0.1f) + 0.5);
        return;
    case KomachiStoryObjectSenbetsuScythe:
        SELECT();
        if (sequence_index == 1)
            work_float_0 = 1;
        if (sequence_index == 2 || sequence_index == 3)
            scale_x = 2;
        if (sequence_index == 4)
            work_float_0 = 0.6f;
        if (sequence_index == 6) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
            work_float_1 = static_cast<float>(random_float(8) - 4.0);
        }
        if (sequence_index == 7) {
            float scale = static_cast<float>(random_float(25) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
        }
        if (sequence_index >= 10 && sequence_index <= 13) {
            attack_state.remaining_hits = 1;
            velocity_y = spawn_params[1];
        }
        return;
    case KomachiStoryObjectSoulGameA: {
        float payload[3];
        SELECT();
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 2;
            SPAWN(KomachiStoryObjectSoulGameA);
            payload[2] = 3;
            SPAWN(KomachiStoryObjectSoulGameA);
            switch (g_battle_difficulty) {
            case DifficultyHard: case DifficultyLunatic: work_short_0 = 480; break;
            case DifficultyNormal: work_short_0 = 300; break;
            case DifficultyEasy: work_short_0 = 240; break;
            }
        }
        if (sequence_index == 1) {
            float scale = static_cast<float>(random_float(15) * static_cast<double>(0.1f));
            scale_y = scale_x = static_cast<float>(scale + 1.0);
            work_short_0 = static_cast<short>(selector_random_roll(20) + 10);
            rotation_z = random_float(360);
        }
        return;
    }
    case KomachiStoryObjectSoulGameB: {
        float payload[3];
        attack_state.skill_index = 2;
        SELECT();
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 1) {
            for (int n = 12; n != 0; --n) {
                payload[0] = random_float(360);
                payload[1] = static_cast<float>(random_float(30) + 10.0);
                payload[2] = 3;
                SPAWN(KomachiStoryObjectSoulGameB);
            }
        }
        if (sequence_index == 3)
            scale_y = scale_x = static_cast<float>(random_float(15) * static_cast<double>(0.1f) + 0.5);
        return;
    }
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectStoryCarrier:
        SELECT();
        if (sequence_index == 2) {
            velocity_x = spawn_params[0];
            velocity_y = spawn_params[1];
        }
        return;
    }
}

namespace th105 {

#undef SPAWN
#undef MOVE
#undef SELECT

} // namespace th105
