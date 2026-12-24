#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/Mt19937.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/komachi/KomachiActions.hpp"

using namespace th105;

// 0x00600390: initial state of each KomachiObject action.
namespace th105 {

#define SPAWN_CHILD(a) \
    spawn_unparented_related_object(a, position_x, position_y, facing, 1, params, 3)

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

void KomachiObject::finalize_action()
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
    switch (current_action) {
    case KomachiObjectShotB:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case KomachiObjectShotC:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_secondary_animation(991, 20, 30, 2, RenderBlendAdditive);
            anchor_x_0 = position_x;
            anchor_y_1 = position_y;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 4) {
            rotation_y = spawn_params[SpawnParamHeading];
            rotation_x = spawn_params[SpawnParamTilt1];
        }
        return;
    case KomachiObjectMayowazuIkitaHitodama:
        attack_state.skill_index = KomachiLevelMayowazuIkitaHitodama;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1 || sequence_index == 4 || sequence_index == 5) {
            attack_state.remaining_hits = 1;
            factor_0 = 2;
        }
        if (sequence_index == 2) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            rotation_z = random_float(360);
        }
        if (sequence_index == 3) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            delay_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
        }
        return;
    case KomachiObjectReaperScythe:
        attack_state.skill_index = KomachiLevelReaperScythe;
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        return;
    case KomachiObjectPassingHitodama:
        attack_state.skill_index = KomachiLevelPassingHitodama;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            position_y = stage_surface_height_at_x(this);
        }
        if (sequence_index == 1) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            delay_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            position_y = stage_surface_height_at_x(this);
        }
        if (sequence_index == 3) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            rotation_z = random_float(360);
            accel_0 = random_float(25) * 0.01f + 0.25;
        }
        return;
    case KomachiObjectJibakurei:
        attack_state.skill_index = KomachiLevelJibakurei;
        attack_state.remaining_hits = 1;
        scale_y = scale_x = random_float(40) * 0.01f + 0.8f;
        rotation_z = mt19937_next_u32() % 360;
        select_sequence(spawn_params[SpawnParamVariant]);
        work_short_0 = 0;
        if (sequence_index == 0)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 2) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectDakkonNoGiA:
        attack_state.skill_index = KomachiLevelShideNoKaze;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            double scale = static_cast<float>(random_float(50) * 0.01f);
            scale_y = scale_x = scale + spawn_params[SpawnParamScale0];
            rotation_z = random_float(360);
            rotation_x = random_float(30) - 15.0;
            rotation_y = random_float(20) + 50.0;
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    case KomachiObjectDakkonNoGiB: {
        float params[3];
        attack_state.skill_index = KomachiLevelDakkonNoGi;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 1) {
            for (int n = 12; n != 0; --n) {
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(30) + 10.0;
                params[SpawnParamVariant] = 3;
                SPAWN_CHILD(KomachiObjectDakkonNoGiB);
            }
        }
        if (sequence_index == 3)
            scale_y = scale_x = random_float(15) * 0.1f + 0.5;
        if (sequence_index == 4)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5)
            velocity_y = 4;
        return;
    }
    case KomachiObjectMugenNoMichi:
        attack_state.skill_index = KomachiLevelMugenNoMichi;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            ease_0 = 1;
        }
        if (sequence_index == 4)
            growth_0 = 0.35f;
        if (sequence_index == 2 || sequence_index == 3)
            scale_x = spawn_params[SpawnParamScale0];
        return;
    case KomachiObjectTrialWelcome:
        attack_state.skill_index = KomachiLevelTrialWelcome;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            roll_0 = 10.0 - random_float(20);
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
            color_alpha = 0;
        }
        return;
    case KomachiObjectLazyFuyuureiB:
        attack_state.remaining_hits = 1;
        attack_state.skill_index = KomachiLevelLazyFuyuurei;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_secondary_animation(994, 20, 30, 2, RenderBlendAdditive);
            anchor_x_0 = position_x;
            anchor_y_1 = position_y;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        work_short_0 = 0;
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case Komachi::BURSTABLE_ORB:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == Komachi::ORB_BURST) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
        }
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case KomachiObjectLonelyJibakureiB:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_secondary_animation(993, 20, 30, 2, RenderBlendAdditive);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectRiverFlow:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            growth_0 = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 1.0;
        }
        return;
    case KomachiObjectWanderingFuyuurei:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_secondary_animation(991, 20, 30, 2, RenderBlendAdditive);
            anchor_x_0 = position_x;
            anchor_y_1 = position_y;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectYaegiriFerry:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            attack_state.remaining_hits = 1;
            sequence_time = static_cast<short>(selector_random_roll(360));
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 1.0;
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            growth_0 = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 1.0;
        }
        return;
    case KomachiObjectFushakuShinmyou:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 1) {
            speed_1 = 10;
            velocity_y = 10;
        }
        if (sequence_index == 2 || sequence_index == 3) {
            rotation_z = random_float(360);
            offset_0 = 0.5f;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 1.0;
        }
        if (sequence_index == 4) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        return;
    case KomachiObjectGrudgeJibakurei:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            replace_secondary_animation(993, 20, 30, 2, RenderBlendAdditive);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = random_float(360);
            scale_x = 1.25f;
            scale_y = 1.25f;
        }
        return;
    case KomachiObjectSenbetsuScythe:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        if (sequence_index == 1) {
            float scale = random_float(25) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            delay_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
        }
        if (sequence_index == 2)
            growth_0 = 1;
        if (sequence_index == 3) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            delay_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
            spin_1 = random_float(8) - 4.0;
        }
        if (sequence_index == 4)
            growth_0 = 0.6f;
        return;
    case KomachiObjectMugenNoHazama:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            ease_0 = 1;
        }
        if (sequence_index == 4)
            growth_0 = 0.5f;
        return;
    case KomachiStoryObjectAwakenedJibakurei:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            color_alpha = 0;
            amplitude_0 = random_float(20) * 0.1f + 2.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                amplitude_0 = -amplitude_0;
        }
        if (sequence_index == 1)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 4) {
            attack_state.remaining_hits = 1;
            factor_0 = 1;
        }
        if (sequence_index == 5)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        return;
    case KomachiStoryObjectSenbetsuScythe:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1)
            ease_0 = 1;
        if (sequence_index == 2 || sequence_index == 3)
            scale_x = 2;
        if (sequence_index == 4)
            growth_0 = 0.6f;
        if (sequence_index == 6) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            random_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
            spin_1 = random_float(8) - 4.0;
        }
        if (sequence_index == 7) {
            float scale = random_float(25) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            random_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
        }
        if (sequence_index >= 10 && sequence_index <= 13) {
            attack_state.remaining_hits = 1;
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;
    case KomachiStoryObjectSoulGameA: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            SPAWN_CHILD(KomachiStoryObjectSoulGameA);
            params[SpawnParamVariant] = 3;
            SPAWN_CHILD(KomachiStoryObjectSoulGameA);
            switch (g_battle_difficulty) {
            case DifficultyHard:
            case DifficultyLunatic:
                delay_0 = 480;
                break;
            case DifficultyNormal:
                delay_0 = 300;
                break;
            case DifficultyEasy:
                delay_0 = 240;
                break;
            }
        }
        if (sequence_index == 1) {
            float scale = random_float(15) * 0.1f;
            scale_y = scale_x = scale + 1.0;
            delay_0 = selector_random_roll(20) + 10;
            rotation_z = random_float(360);
        }
        return;
    }
    case KomachiStoryObjectSoulGameB: {
        float params[3];
        attack_state.skill_index = KomachiLevelDakkonNoGi;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            color_alpha = 0;
        if (sequence_index == 1) {
            for (int n = 12; n != 0; --n) {
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(30) + 10.0;
                params[SpawnParamVariant] = 3;
                SPAWN_CHILD(KomachiStoryObjectSoulGameB);
            }
        }
        if (sequence_index == 3)
            scale_y = scale_x = random_float(15) * 0.1f + 0.5;
        return;
    }
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectStoryCarrier:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;
    }
}

namespace th105 {

#undef SPAWN_CHILD

} // namespace th105
