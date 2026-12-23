#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/iku/IkuActions.hpp"

using namespace th105;

// 0x0063B310: initial state of each IkuObject action.
namespace th105 {
#define DRAGON_EYE_LEVEL (owner_character->skill_levels[IkuLevelDragonEye])
#define SPAWN_CHILD(a, x, y, layer)                                                         \
    spawn_parented_related_object(a, x, y, facing, layer, \
                                  payload, 3)
#define SPAWN_FREE(a)                                                                                 \
    spawn_unparented_related_object(a, position_x, position_y, facing, \
                                    1, payload, 3)
__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}
} // namespace th105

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
        float payload[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 3;
        if (sequence_index == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            attack_state.remaining_hits = 1;
            SPAWN_CHILD(IkuObjectShotC, position_x, position_y, 1);
        }
        if (sequence_index == 4) {
            opacity_0 = 255;
            replace_secondary_animation(991, 32, 30, 1, 2);
        }
        if (sequence_index == 5) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading],spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 6)
            scale_y = 0.5f;
        return;
    }

    case IkuObjectShot2C: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[0] = -20;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 3;
            SPAWN_CHILD(IkuObjectShot2C, position_x, position_y, 1);
        }
        if (sequence_index == 2) {
            rotation_z = spawn_params[SpawnParamHeading];
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 3) {
            rotation_x = facing*spawn_params[SpawnParamHeading];
            rotation_y = 70;
        }
        if (sequence_index == 4) {
            rotation_y = 70;
            rotation_z = spawn_params[SpawnParamHeading];
            rotation_x = facing*-20.0;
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
        attack_state.skill_index = 0;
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
        attack_state.skill_index = 2;
        select_sequence(spawn_params[SpawnParamVariant]);
        offset_0 = 1000;
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        return;

    case IkuObjectStaticHomingBullet: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = 3;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[0] = random_float(360);
            payload[1] = 0;
            payload[2] = 1;
            SPAWN_FREE(IkuObjectStaticHomingBullet);
        }
        return;
    }

    case IkuObjectHagoromoWaterB:
        attack_state.skill_index = 4;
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
        float payload[3];
        attack_state.skill_index = 5;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0 || sequence_index == 6) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            attack_state.remaining_hits = 1;
            SPAWN_CHILD(IkuObjectHagoromoWind, position_x, position_y, 1);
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
        float payload[3];
        attack_state.skill_index = 6;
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
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 9;
            SPAWN_CHILD(IkuObjectRyuujinWrath, position_x, 0, -1);
        }
        if (sequence_index == 9)
            color_alpha = 0;
        return;
    }

    case IkuObjectRyuujinLightning: {
        float payload[3];
        attack_state.skill_index = 7;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            velocity_x = spawn_params[SpawnParamHeading];
            velocity_y = spawn_params[SpawnParamVelocityY1];
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 1;
            SPAWN_CHILD(IkuObjectRyuujinLightning, position_x, position_y, 1);
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN_FREE(IkuObjectRyuujinLightning);
        }
        if (sequence_index == 1) {
            opacity_0 = 255;
            replace_secondary_animation(990, 15, 30, 1, 2);
        }
        if (sequence_index == 2) {
            float scale = random_float(5)*0.1f;
            scale_y = scale_x = scale + 0.75;
        }
        if (sequence_index == 3) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN_FREE(IkuObjectRyuujinLightning);
        }
        if (sequence_index == 4) {
            float scale = random_float(10)*0.01f;
            growth_0 = scale + 0.25;
            rotation_x = random_float(120) - 60.0;
            rotation_y = random_float(120) - 60.0;
        }
        return;
    }

    case IkuObjectDragonEye: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = 11;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            scale_x = 0;
            attack_state.remaining_hits = 2;
            if (DRAGON_EYE_LEVEL >= 2)
                attack_state.remaining_hits = 3;
            if (DRAGON_EYE_LEVEL >= 4)
                attack_state.remaining_hits = 4;
            payload[0] = 0;
            payload[1] = 1;
            payload[2] = 0;
            SPAWN_CHILD(IkuObjectDragonEye, position_x, position_y, 1);
            payload[0] = 0;
            payload[1] = -1;
            payload[2] = 0;
            SPAWN_CHILD(IkuObjectDragonEye, position_x, position_y, 1);
        }
        if (sequence_index == 3) {
            float scale = random_float(5)*0.1f;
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
            float scale = random_float(10)*0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 4)
            growth_0 = 1;
        if (sequence_index == 5) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(60)*0.01f + 1.0;
        }
        return;

    case IkuObjectRyuugyoDrill:
        scale_x = 2;
        scale_y = 0.75f;
        return;

    case IkuObjectElekiRyuuguu: {
        float payload[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        offset_0 = 1000;
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN_FREE(IkuObjectElekiRyuuguu);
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
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            payload[0] = random_float(360);
            payload[1] = 0;
            payload[2] = 1;
            SPAWN_FREE(IkuObjectThunderFishSwarm);
        }
        return;
    }

    case Iku::MELEE_WARD_AURA:
        ignores_time_stop = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            scale_y = scale_x = random_float(5)*0.1f + 0.5;
            rotation_z = random_float(360);
            rotation_y = random_float(90) - 45.0;
            rotation_x = random_float(90) - 45.0;
        }
        return;

    case IkuObjectThunderThornfish: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 2) {
            attack_state.collision_result = 0;
            attack_state.remaining_hits = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN_CHILD(IkuObjectThunderThornfish, position_x, stage_surface_height_at_x(this), -1);
            payload[2] = 5;
            SPAWN_CHILD(IkuObjectThunderThornfish, position_x, position_y, 1);
            payload[2] = 6;
            SPAWN_CHILD(IkuObjectThunderThornfish, position_x, position_y, 1);
            payload[2] = 9;
            SPAWN_CHILD(IkuObjectThunderThornfish, position_x, position_y, -1);
        }
        if (sequence_index == 3)
            color_alpha = 0;
        if (sequence_index == 4) {
            float scale = random_float(50)*0.01f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 7) {
            float scale = random_float(50)*0.01f;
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
            set_velocity_polar(spawn_params[SpawnParamHeading],spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        if (sequence_index == 3) {
            float scale = random_float(10)*0.1f;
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
        if (spawn_params[SpawnParamVariant]>0.0f)
            select_sequence(spawn_params[SpawnParamVariant]);
        return;

    case IkuStoryObjectDragonEyes: {
        float payload[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2) {
            scale_x = 0;
            payload[0] = 0;
            payload[1] = 1;
            payload[2] = 0;
            attack_state.remaining_hits = 4;
            SPAWN_CHILD(IkuStoryObjectDragonEyes, position_x, position_y, 1);
            payload[0] = 0;
            payload[1] = -1;
            payload[2] = 0;
            SPAWN_CHILD(IkuStoryObjectDragonEyes, position_x, position_y, 1);
        }
        if (sequence_index == 3) {
            float scale = random_float(5)*0.1f;
            scale_y = scale_x = scale + 0.75;
        }
        if (sequence_index == 4) {
            scale_y = 4;
            attack_state.remaining_hits = 1;
            scale_x = 0.25f;
        }
        if (sequence_index == 5) {
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 4;
            SPAWN_CHILD(IkuStoryObjectDragonEyes, position_x, position_y, 1);
        }
        if (sequence_index == 7)
            attack_state.remaining_hits = 1;
        return;
    }

    case IkuStoryObjectKaminariHome: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 2)
            growth_0 = 0.5f;
        if (sequence_index == 4) {
            scale_y = 30;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 6;
            SPAWN_CHILD(IkuStoryObjectKaminariHome, position_x, 0, -1);
        }
        if (sequence_index == 6)
            color_alpha = 0;
        if (sequence_index == 7) {
            float scale = random_float(50)*0.01f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            attack_state.remaining_hits = 1;
        }
        return;
    }

    case IkuStoryObjectThunderThornfish: {
        float payload[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            scale_y = 4;
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            payload[0] = 0;
            payload[1] = 0;
            payload[2] = 3;
            SPAWN_CHILD(IkuStoryObjectThunderThornfish, position_x, stage_surface_height_at_x(this), -1);
            payload[2] = 5;
            SPAWN_CHILD(IkuStoryObjectThunderThornfish, position_x, position_y, 1);
            payload[2] = 6;
            SPAWN_CHILD(IkuStoryObjectThunderThornfish, position_x, position_y, 1);
            payload[2] = 9;
            SPAWN_CHILD(IkuStoryObjectThunderThornfish, position_x, position_y, -1);
        }
        if (sequence_index == 3)
            color_alpha = 0;
        if (sequence_index == 4) {
            float scale = random_float(50)*0.01f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 7) {
            float scale = random_float(50)*0.01f;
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
        if (spawn_params[SpawnParamVariant]>0.0f)
            select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            float scale = random_float(10)*0.1f;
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
#undef SPAWN_FREE
#undef SPAWN_CHILD
#undef SKILL
}
