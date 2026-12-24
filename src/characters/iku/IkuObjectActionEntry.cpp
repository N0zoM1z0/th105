#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/iku/IkuActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {
#define DRAGON_EYE_LEVEL (owner_character->skill_levels[IkuLevelDragonEye])
__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}
} // namespace th105

// 0x0063B310: initial state of each IkuObject action.
void IkuObject::finalize_action()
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
    case IkuObjectShotB:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case IkuObjectShotC: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 3;
        if (sequence_index == 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED_AT(IkuObjectShotC, position_x, position_y, 1, 3);
        }
        if (sequence_index == 4) {
            opacity_0 = 255;
            replace_secondary_animation(991, 32, 30, 1, RenderBlendAdditive);
        }
        if (sequence_index == 5) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 6)
            scale_y = 0.5f;
        return;
    }

    case IkuObjectShot2C: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = -20;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            attack_state.remaining_hits = 3;
            SPAWN_PARENTED_AT(IkuObjectShot2C, position_x, position_y, 1, 3);
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 3) {
            rotation_x = facing * spawn_params[SpawnParamHeading];
            rotation_y = 70;
        }
        if (sequence_index == 4) {
            rotation_y = 70;
            rotation_z = spawn_params[SpawnParamHeading];
            rotation_x = facing * -20.0;
        }
        if (sequence_index == 5) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    }

    case IkuObjectRyuugyoStrike:
        scale_x = 2;
        attack_state.skill_index = IkuLevelRyuugyoStrike;
        scale_y = 0.75f;
        return;

    case IkuObjectHagoromoWaterA:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            ignores_time_stop = 1;
        return;

    case IkuObjectRyuugyoWrath:
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.remaining_hits = 3;
        attack_state.skill_index = IkuLevelRyuugyoWrath;
        select_sequence(spawn_params[SpawnParamVariant]);
        offset_0 = 1000;
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        return;

    case IkuObjectStaticHomingBullet: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = IkuLevelStaticHomingBullet;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = random_float(360);
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_UNPARENTED(IkuObjectStaticHomingBullet, 1, 3);
        }
        return;
    }

    case IkuObjectHagoromoWaterB:
        attack_state.skill_index = IkuLevelRyuujinStrike;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 3)
            attack_state.remaining_hits = 4;
        if (sequence_index == 1 || sequence_index == 4)
            attack_state.remaining_hits = 5;
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;

    case IkuObjectHagoromoWind: {
        float params[3];
        attack_state.skill_index = IkuLevelHagoromoWind;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 6) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED_AT(IkuObjectHagoromoWind, position_x, position_y, 1, 3);
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 3)
            rotation_y = 70;
        if (sequence_index == 4) {
            rotation_y = 70;
            rotation_z = spawn_params[SpawnParamHeading];
            velocity_x = -4;
        }
        if (sequence_index == 5) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    }

    case IkuObjectRyuujinWrath: {
        float params[3];
        attack_state.skill_index = IkuLevelRyuujinWrath;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            growth_0 = 0.5f;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 3)
            growth_0 = 0.5f;
        if (sequence_index == 6) {
            scale_y = 30;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 9;
            SPAWN_PARENTED_AT(IkuObjectRyuujinWrath, position_x, 0, -1, 3);
        }
        if (sequence_index == 9)
            color_alpha = 0;
        return;
    }

    case IkuObjectRyuujinLightning: {
        float params[3];
        attack_state.skill_index = IkuLevelRyuujinLightning;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_PARENTED_AT(IkuObjectRyuujinLightning, position_x, position_y, 1, 3);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_UNPARENTED(IkuObjectRyuujinLightning, 1, 3);
        }
        if (sequence_index == 1) {
            opacity_0 = 255;
            replace_secondary_animation(990, 15, 30, 1, RenderBlendAdditive);
        }
        if (sequence_index == 2) {
            float scale = random_float(5) * 0.1f;
            scale_y = scale_x = scale + 0.75;
        }
        if (sequence_index == 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_UNPARENTED(IkuObjectRyuujinLightning, 1, 3);
        }
        if (sequence_index == 4) {
            float scale = random_float(10) * 0.01f;
            growth_0 = scale + 0.25;
            rotation_x = random_float(120) - 60.0;
            rotation_y = random_float(120) - 60.0;
        }
        return;
    }

    case IkuObjectDragonEye: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = IkuLevelDragonEye;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            scale_x = 0;
            attack_state.remaining_hits = 2;
            if (DRAGON_EYE_LEVEL >= 2)
                attack_state.remaining_hits = 3;
            if (DRAGON_EYE_LEVEL >= 4)
                attack_state.remaining_hits = 4;
            params[SpawnParamHeading] = 0;
            params[SpawnParamRadius1] = 1;
            params[SpawnParamVariant] = 0;
            SPAWN_PARENTED_AT(IkuObjectDragonEye, position_x, position_y, 1, 3);
            params[SpawnParamHeading] = 0;
            params[SpawnParamRadius1] = -1;
            params[SpawnParamVariant] = 0;
            SPAWN_PARENTED_AT(IkuObjectDragonEye, position_x, position_y, 1, 3);
        }
        if (sequence_index == 3) {
            float scale = random_float(5) * 0.1f;
            scale_y = scale_x = scale + 0.75;
        }
        return;
    }

    case IkuObjectRaikoDan:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 3;
        if (sequence_index == 1) {
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            ease_2 = 1;
        }
        if (sequence_index == 3) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 4)
            growth_0 = 1;
        if (sequence_index == 5) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(60) * 0.01f + 1.0;
        }
        return;

    case IkuObjectRyuugyoDrill:
        scale_x = 2;
        scale_y = 0.75f;
        return;

    case IkuObjectElekiRyuuguu: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        offset_0 = 1000;
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_UNPARENTED(IkuObjectElekiRyuuguu, 1, 3);
        }
        return;
    }

    case IkuObjectKouryuuBreath:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_x = 0;
            scale_y = 0;
        }
        if (sequence_index == 1)
            scale_y = 4;
        if (sequence_index == 2) {
            ease_0 = 1;
            attack_state.remaining_hits = 99;
        }
        return;

    case IkuObjectThunderFishSwarm: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = random_float(360);
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 1;
            SPAWN_UNPARENTED(IkuObjectThunderFishSwarm, 1, 3);
        }
        return;
    }

    case Iku::MELEE_WARD_AURA:
        ignores_time_stop = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            scale_y = scale_x = random_float(5) * 0.1f + 0.5;
            rotation_z = random_float(360);
            rotation_y = random_float(90) - 45.0;
            rotation_x = random_float(90) - 45.0;
        }
        return;

    case IkuObjectThunderThornfish: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 2) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_PARENTED_AT(IkuObjectThunderThornfish, position_x,
                              stage_surface_height_at_x(this), -1, 3);
            params[SpawnParamVariant] = 5;
            SPAWN_PARENTED_AT(IkuObjectThunderThornfish, position_x, position_y, 1, 3);
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED_AT(IkuObjectThunderThornfish, position_x, position_y, 1, 3);
            params[SpawnParamVariant] = 9;
            SPAWN_PARENTED_AT(IkuObjectThunderThornfish, position_x, position_y, -1, 3);
        }
        if (sequence_index == 3)
            color_alpha = 0;
        if (sequence_index == 4) {
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 7) {
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
        }
        return;
    }

    case IkuObjectRyuuguuMessengerSwarm:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            unread_float_2 = 45;
            unread_float_3 = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 4) {
            scale_x = 0;
            scale_y = 0;
        }
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        return;

    case IkuStoryObjectSpiralDescent:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            scale_x = 2;
            scale_y = 2;
        }
        return;

    case IkuObjectMelee:
        rotation_z = spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case IkuStoryObjectDragonEyes: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            scale_x = 0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamRadius1] = 1;
            params[SpawnParamVariant] = 0;
            attack_state.remaining_hits = 4;
            SPAWN_PARENTED_AT(IkuStoryObjectDragonEyes, position_x, position_y, 1, 3);
            params[SpawnParamHeading] = 0;
            params[SpawnParamRadius1] = -1;
            params[SpawnParamVariant] = 0;
            SPAWN_PARENTED_AT(IkuStoryObjectDragonEyes, position_x, position_y, 1, 3);
        }
        if (sequence_index == 3) {
            float scale = random_float(5) * 0.1f;
            scale_y = scale_x = scale + 0.75;
        }
        if (sequence_index == 4) {
            scale_y = 4;
            attack_state.remaining_hits = 1;
            scale_x = 0.25f;
        }
        if (sequence_index == 5) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_PARENTED_AT(IkuStoryObjectDragonEyes, position_x, position_y, 1, 3);
        }
        if (sequence_index == 7)
            attack_state.remaining_hits = 1;
        return;
    }

    case IkuStoryObjectKaminariHome: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 2)
            growth_0 = 0.5f;
        if (sequence_index == 4) {
            scale_y = 30;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED_AT(IkuStoryObjectKaminariHome, position_x, 0, -1, 3);
        }
        if (sequence_index == 6)
            color_alpha = 0;
        if (sequence_index == 7) {
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
        }
        return;
    }

    case IkuStoryObjectThunderThornfish: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 3;
            SPAWN_PARENTED_AT(IkuStoryObjectThunderThornfish, position_x,
                              stage_surface_height_at_x(this), -1, 3);
            params[SpawnParamVariant] = 5;
            SPAWN_PARENTED_AT(IkuStoryObjectThunderThornfish, position_x, position_y, 1, 3);
            params[SpawnParamVariant] = 6;
            SPAWN_PARENTED_AT(IkuStoryObjectThunderThornfish, position_x, position_y, 1, 3);
            params[SpawnParamVariant] = 9;
            SPAWN_PARENTED_AT(IkuStoryObjectThunderThornfish, position_x, position_y, -1, 3);
        }
        if (sequence_index == 3)
            color_alpha = 0;
        if (sequence_index == 4) {
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 7) {
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
        }
        return;
    }

    case IkuStoryObjectThunderGarden:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            rotation_z += 90.0;
            scale_x = 15;
            scale_y = 0;
        }
        return;

    case FighterObjectParticle:
        start_common_particle();
        return;

    case Iku::STORY_REVEAL_SCREEN_EFFECT:
        screen_space = 1;
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 1.0;
        }
        return;

    case FighterObjectGuardBarrier:
        rotation_z = random_float(360);
        rotation_y = 60;
        return;
    }
}

namespace th105 {
}
