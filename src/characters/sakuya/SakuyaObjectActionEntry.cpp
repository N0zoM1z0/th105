#include "characters/FighterCommandBits.hpp"
#include "characters/RosterObjectPools.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/sakuya/SakuyaActions.hpp"
#include "characters/sakuya/SakuyaPlus.hpp"

using namespace th105;

namespace th105 {

__forceinline static void select_requested_sequence(::SakuyaObject *entry)
{
    if (entry->spawn_params[SpawnParamVariant] > 0.0f)
        entry->select_sequence(entry->spawn_params[SpawnParamVariant]);
}

__forceinline static void spawn_entry_child(::SakuyaObject *entry, int action, const float *params,
                                            int count)
{
    entry->spawn_parented_related_object(action, entry->position_x, entry->position_y,
                                         entry->facing, -1, params, count);
}

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}
} // namespace th105

// 0x004E8060: initial state of each SakuyaObject action.
void SakuyaObject::finalize_action()
{
    velocity_x = 0.0f;
    velocity_y = 0.0f;
    work_float_0 = 0.0f;
    work_float_1 = 0.0f;
    work_float_2 = 0.0f;
    work_float_3 = 0.0f;
    graze_count = 0;
    work_float_4 = 0.0f;
    clash_count = 0;
    attack_state.remaining_hits = 0;
    work_short_0 = 0;
    work_short_1 = 0;
    work_short_2 = 0;
    work_short_3 = 0;
    work_short_4 = 0;
    switch (current_action) {
    case SakuyaObjectShot6B:
    case SakuyaObjectShotCA:
    case SakuyaObjectShot2C:
    case SakuyaObjectShotCB:
    case SakuyaObjectMagicStarSword:
        state_3 = g_sakuya_knife_styles[owner_character->player_index];
    }
    switch (current_action) {
    case SakuyaObjectShot6B: {
        float params[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index <= 2) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, SakuyaObjectShot6B, params, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 6) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 7.0f;
            spawn_entry_child(this, SakuyaObjectShot6B, params, 3);
        }
        return;
    }
    case SakuyaObjectShotCA: {
        float params[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index <= 2) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, SakuyaObjectShotCA, params, 3);
        }
        return;
    }
    case SakuyaObjectShot2C:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index <= 2)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        return;
    case SakuyaObjectShotCB: {
        float params[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        alpha_1 = 255.0f;
        select_requested_sequence(this);
        if (sequence_index == 0 || sequence_index == 3) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 2.0f;
            spawn_entry_child(this, SakuyaObjectShotCB, params, 3);
        }
        return;
    }
    // No move creates this object.
    case 804:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        return;
    case SakuyaObjectCloseUpMagicChild:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        return;
    case SakuyaObjectCloseUpMagic:
        rotation_x = 0.0f;
        attack_state.skill_index = SakuyaLevelCloseUpMagic;
        rotation_y = 0.0f;
        ignores_time_stop = 1;
        select_requested_sequence(this);
        return;
    case SakuyaObjectBounceNoBounce: {
        float params[4];
        attack_state.skill_index = SakuyaLevelBounceNoBounce;
        attack_state.remaining_hits = 3;
        select_requested_sequence(this);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, SakuyaObjectBounceNoBounce, params, 3);
        }
        return;
    }
    case SakuyaObjectMagicStarSword: {
        float params[4];
        attack_state.skill_index = SakuyaLevelMagicStarSword;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            spawn_entry_child(this, SakuyaObjectMagicStarSword, params, 3);
        }
        return;
    }
    case SakuyaObjectVanishingEverythingB:
        fade_0 = 1.0f;
        attack_state.skill_index = SakuyaLevelVanishingEverything;
        ignores_time_stop = 1;
        select_requested_sequence(this);
        if (sequence_index <= 5) {
            rotation_z = random_float(90) - 45.0;
            random_0 = selector_random_roll(11);
            random_1 = selector_random_roll(11);
            random_2 = selector_random_roll(11);
            step_3 = selector_random_roll(5);
            step_4 = selector_random_roll(5);
            velocity_x = random_float(9) - 4.0;
            velocity_y = -random_float(10) * 0.1f;
        }
        if (sequence_index == 6 || sequence_index == 7 || sequence_index == 9 ||
            sequence_index == 10) {
            velocity_y = spawn_params[SpawnParamVelocityY1];
            velocity_x = spawn_params[SpawnParamVelocityX0];
        }
        return;
    case SakuyaObjectPropellingSilver:
        rotation_x = 0.0f;
        attack_state.skill_index = SakuyaLevelPropellingSilver;
        rotation_y = 0.0f;
        origin_x_0 = position_x;
        origin_y_1 = position_y;
        attack_state.remaining_hits = 1;
        attack_state.collision_result = 0;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index == 2)
            radius_0 = 0.5f;
        if (sequence_index == 3)
            radius_0 = 0.5f;
        if (sequence_index == 4)
            radius_0 = 0.6f;
        return;
    case SakuyaObjectSquareRicochet: {
        float params[4];
        attack_state.skill_index = SakuyaLevelSquareRicochet;
        if (owner_character->skill_levels[SakuyaLevelSquareRicochet] == 4) {
            attack_state.remaining_hits = 6;
            if (spawn_params[SpawnParamSelector3] == 1.0f)
                attack_state.remaining_hits = 7;
        } else {
            attack_state.remaining_hits = 5;
            if (spawn_params[SpawnParamSelector3] == 1.0f)
                attack_state.remaining_hits = 6;
        }
        alpha_1 = 255.0f;
        select_requested_sequence(this);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, SakuyaObjectSquareRicochet, params, 3);
        }
        return;
    }
    case SakuyaObjectRikenNoKen:
        attack_state.skill_index = SakuyaLevelRikenNoKen;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index <= 2)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        return;
    case SakuyaObjectPerfectMaidA:
        attack_state.skill_index = SakuyaLevelPerfectMaid;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.collision_result = 0;
        select_requested_sequence(this);
        if (sequence_index == 0) {
            ignores_time_stop = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2) {
            ignores_time_stop = 1;
            scale_x = 1.5f;
            scale_y = 1.5f;
        }
        return;
    case SakuyaObjectMelee:
        ignores_time_stop = 1;
        select_requested_sequence(this);
        return;
    case SakuyaObjectKillingDoll:
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        return;
    case Sakuya::ALTERNATING_STOP_SCREEN_EFFECT:
        ignores_time_stop = 1;
        color_alpha = 0;
        select_requested_sequence(this);
        return;
    case SakuyaObjectInscribeRedSoul: {
        scale_y = scale_x = random_float(7) * 0.1f + 1.0;
        rotation_x = static_cast<unsigned>(selector_random_roll(50)) + 30.0f +
                     (static_cast<unsigned>(selector_random_roll(100)) < 50) * 180;
        rotation_z = random_float(60);
        rotation_y = random_float(90) - 25.0;
        select_requested_sequence(this);
        if (sequence_index == 0)
            velocity_x = random_float(12);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(random_float(90) - 45.0, 20.0f);
        }
        return;
    }
    case SakuyaObjectNightMistMurderer: {
        float params[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index == 1) {
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 4.0f;
            params[SpawnParamDuration3] = 0.0f;
            spawn_entry_child(this, SakuyaObjectNightMistMurderer, params, 4);
            params[SpawnParamVariant] = 5.0f;
            spawn_entry_child(this, SakuyaObjectNightMistMurderer, params, 4);
        }
        return;
    }
    case Sakuya::CONTINUOUS_STOP_SCREEN_EFFECT:
        color_alpha = 0;
        ignores_time_stop = 1;
        select_requested_sequence(this);
        return;
    case SakuyaObjectSoulSculpture:
        select_requested_sequence(this);
        if (sequence_index == 0) {
            velocity_x = random_float(12);
            scale_y = scale_x = random_float(9) * 0.1f + 1.7f;
            rotation_x = static_cast<unsigned>(selector_random_roll(50)) + 30.0f +
                         (static_cast<unsigned>(selector_random_roll(100)) < 50) * 180;
            rotation_z = random_float(60);
            rotation_y = random_float(90) - 25.0;
        }
        if (sequence_index == 1) {
            scale_y = 2.0f;
            spawn_params[SpawnParamSpeed] = 60.0f;
            spawn_params[SpawnParamHeading] =
                static_cast<unsigned>(selector_random_roll(40)) - 20.0f;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(random_float(80) - 40.0, 60.0f);
        }
        return;
    case SakuyaObjectSilverBound: {
        float params[4];
        attack_state.remaining_hits = 1;
        select_requested_sequence(this);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, SakuyaObjectSilverBound, params, 3);
        }
        return;
    }
    case SakuyaObjectEternalMeek: {
        float params[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index == 0 || sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            if (sequence_index == 0) {
                params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 2.0f;
                spawn_entry_child(this, SakuyaObjectEternalMeek, params, 3);
            }
            if (sequence_index == 1) {
                params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
                params[SpawnParamSpeed] = 0.0f;
                params[SpawnParamVariant] = 3.0f;
                spawn_entry_child(this, SakuyaObjectEternalMeek, params, 3);
            }
        }
        return;
    }
    case SakuyaObjectLuminesRicochet: {
        float params[4];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            params[SpawnParamUnread3] = 0.0f;
            spawn_entry_child(this, SakuyaObjectLuminesRicochet, params, 3);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2) {
            params[SpawnParamHeading] = 0.0f;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            params[SpawnParamUnread3] = 0.0f;
            spawn_unparented_related_object(SakuyaObjectLuminesRicochet, position_x, position_y,
                                            facing, 1, params, 4);
        }
        return;
    }
    case SakuyaObjectStopwatch: {
        float params[4];
        select_requested_sequence(this);
        if (sequence_index == 0) {
            scale_x = 0.0f;
            scale_y = 0.0f;
            color_alpha = 128;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            spawn_parented_related_object(SakuyaObjectStopwatch, position_x, position_y, 1, -1,
                                          params, 3);
            params[SpawnParamVariant] = 2.0f;
            spawn_parented_related_object(SakuyaObjectStopwatch, position_x, position_y, 1, -1,
                                          params, 3);
            params[SpawnParamVariant] = 3.0f;
            spawn_parented_related_object(SakuyaObjectStopwatch, position_x, position_y, 1, -1,
                                          params, 3);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 4)
            growth_0 = 0.75f;
        if (sequence_index == 5)
            growth_0 = 0.75f;
        if (sequence_index == 6)
            growth_0 = 0.9f;
        return;
    }
    case SakuyaStoryObjectSilverBound: {
        float params[4];
        attack_state.remaining_hits = 1;
        select_requested_sequence(this);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = -atan2_degrees(velocity_y, velocity_x);
            params[SpawnParamHeading] = rotation_z;
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, SakuyaObjectSilverBound, params, 3);
        }
        return;
    }
    case SakuyaStoryObjectStopwatch: {
        float params[4];
        select_requested_sequence(this);
        if (sequence_index == 0) {
            scale_x = 0.0f;
            scale_y = 0.0f;
            color_alpha = 128;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 1.0f;
            spawn_parented_related_object(SakuyaStoryObjectStopwatch, position_x, position_y, 1, -1,
                                          params, 3);
            params[SpawnParamVariant] = 2.0f;
            spawn_parented_related_object(SakuyaStoryObjectStopwatch, position_x, position_y, 1, -1,
                                          params, 3);
            params[SpawnParamVariant] = 3.0f;
            spawn_parented_related_object(SakuyaStoryObjectStopwatch, position_x, position_y, 1, -1,
                                          params, 3);
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 1) {
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 4)
            growth_0 = 0.75f;
        if (sequence_index == 5)
            growth_0 = 0.75f;
        if (sequence_index == 6)
            growth_0 = 0.9f;
        if (sequence_index == 7) {
            double const heading = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            rotation_z = heading;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 8.0f;
            spawn_entry_child(this, SakuyaStoryObjectStopwatch, params, 3);
        }
        if (sequence_index == 8)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case Sakuya::TIME_STOP_KNIFE_VOLLEY: {
        float params[4];
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index <= 1) {
            boost_1 = 10.0f;
            spin_0 = random_float(10) + 20.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                spin_0 *= -1.0;
            attack_state.remaining_hits = 1;
            ignores_time_stop = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, Sakuya::TIME_STOP_KNIFE_VOLLEY, params, 3);
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, Sakuya::TIME_STOP_KNIFE_VOLLEY, params, 3);
        }
        if (sequence_index == 3) {
            ignores_time_stop = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    }
    case Sakuya::TIME_STOP_KNIFE_RING: {
        float params[4];
        rotation_z = spawn_params[SpawnParamHeading];
        select_requested_sequence(this);
        if (sequence_index <= 1) {
            unread_float_1 = 10.0f;
            roll_0 = random_float(10) + 20.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                roll_0 *= -1.0;
            attack_state.remaining_hits = 1;
            ignores_time_stop = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, Sakuya::TIME_STOP_KNIFE_RING, params, 3);
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0.0f;
            params[SpawnParamVariant] = 3.0f;
            spawn_entry_child(this, Sakuya::TIME_STOP_KNIFE_RING, params, 3);
        }
        if (sequence_index == 3) {
            ignores_time_stop = 1;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        return;
    }
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectGuardBarrier:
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
