#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/BattleState.hpp"
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "battle/WeatherIds.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/tenshi/TenshiActions.hpp"

using namespace th105;

// 0x00657150: initial state of each TenshiObject action.
namespace th105 {

#define SPAWN_CHILD(a, x, y, l) spawn_parented_related_object(a, x, y, facing, l, params, 3)
#define SPAWN_FREE(a, l) \
    spawn_unparented_related_object(a, position_x, position_y, facing, l, params, 3)

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

void TenshiObject::finalize_action()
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
    case TenshiObjectShotB: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            attack_state.remaining_hits = 1;
            SPAWN_FREE(TenshiObjectShotB, 1);
            params[SpawnParamVariant] = 3;
            SPAWN_FREE(TenshiObjectShotB, 1);
        }
        if (sequence_index == 3)
            rotation_y = 60;
        if (sequence_index == 4) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 2;
            attack_state.remaining_hits = 6;
            SPAWN_FREE(TenshiObjectShotB, 1);
            params[SpawnParamVariant] = 3;
            SPAWN_FREE(TenshiObjectShotB, 1);
        }
        return;
    }
    case TenshiObjectShotC:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            double const heading = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            rotation_z = heading;
            scale_y = 0.1f;
        }
        if (sequence_index == 3) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 4) {
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            unread_short_4 = static_cast<unsigned>(selector_random_roll(100)) <= 50;
        }
        return;
    case TenshiObjectKongiNoKen:
        attack_state.skill_index = TenshiLevelKongiNoKen;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            float scale = random_float(50) * 0.01f;
            scale_y = scale_x = scale + 0.5;
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 10;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        return;
    case TenshiObjectSixQuakes:
        attack_state.skill_index = TenshiLevelSixQuakes;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        return;
    case TenshiObjectPunishmentPillar:
        attack_state.skill_index = TenshiLevelPunishmentPillar;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 10;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 1) {
            rotation_z = spawn_params[SpawnParamHeading];
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        if (sequence_index == 4) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    case Tenshi::SKILL_ORBITER:
        attack_state.skill_index = TenshiLevelGuardianKeystone;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == Tenshi::ORBITER_ATTACHED) {
            color_alpha = 0;
            factor_0 = 0.25f;
            attack_state.remaining_hits = 1;
            offset_1 = 100;
        }
        if (sequence_index == 3 || sequence_index == 4) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        return;
    case TenshiObjectHisouNoIkou: {
        float params[3];
        attack_state.skill_index = TenshiLevelHisouNoIkou;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            scale_3 = 1;
            scale_x = 32;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 0;
            SPAWN_CHILD(TenshiObjectHisouNoIkou, position_x, position_y, draw_layer);
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = 0;
            if (parent_object) {
                attack_state.remaining_hits = 1;
                offset_0 = position_x - parent_object->position_x;
                offset_1 = position_y - parent_object->position_y;
            }
        }
        if (sequence_index == 2) {
            scale_y = 0;
            rotation_z = spawn_params[SpawnParamHeading];
            if (parent_object) {
                attack_state.remaining_hits = 1;
                offset_0 = position_x - parent_object->position_x;
                offset_1 = position_y - parent_object->position_y;
            }
        }
        if (sequence_index == 3) {
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            angle_2 = 5;
        }
        if (sequence_index == 5) {
            scale_x = 32;
            scale_3 = 2;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 4;
            SPAWN_CHILD(TenshiObjectHisouNoIkou, position_x, position_y, draw_layer);
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = 0;
            if (parent_object) {
                attack_state.remaining_hits = 1;
                offset_0 = position_x - parent_object->position_x;
                offset_1 = position_y - parent_object->position_y;
            }
        }
        return;
    }
    case TenshiObjectHeavenEarthPress:
        attack_state.skill_index = TenshiLevelHeavenEarthPress;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            speed_1 = 15;
            color_alpha = 0;
        }
        if (sequence_index == 4 || sequence_index == 5 || sequence_index == 6) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        if (sequence_index == 7)
            attack_state.remaining_hits = 1;
        if (sequence_index == 8)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    case TenshiObjectHisouNoKenA:
        attack_state.skill_index = TenshiLevelHisouNoKen;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_y = scale_x = random_float(50) * 0.01f + 0.5;
            rotation_z = random_float(360);
        }
        return;
    case TenshiObjectHisouNoKenB:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            angle_0 = spawn_params[SpawnParamAngle0];
        if (sequence_index == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 2) {
            scale_x = 0;
            scale_y = 0;
            ease_0 = 1;
        }
        if (sequence_index == 3) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    case TenshiObjectFujouDojouNoKen:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            float scale = random_float(25) * 0.01f;
            scale_y = scale_x = scale + 1.0;
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 10;
            aux_sprite->scale_y = 10;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 6)
            attack_state.remaining_hits = 1;
        return;
    case TenshiObjectHisouHiHisouNoKen:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            scale_y = scale_x = spawn_params[SpawnParamScale1] + 1.0;
        if (sequence_index == 5)
            scale_y = scale_x = random_float(15) * 0.1f + 0.5;
        return;
    case TenshiObjectTendouZehiNoKen:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 2) {
            scale_y = scale_x = random_float(10) * 0.1f + 1.0;
            rotation_z = random_float(360);
            spin_0 = random_float(10) - 5.0;
        }
        return;
    case TenshiObjectSenyuuKourakuNoKen:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        if (sequence_index == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 6 || sequence_index == 7)
            attack_state.remaining_hits = 1;
        return;
    case TenshiObjectTenkeiKishouNoKen:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            attack_state.remaining_hits = 5;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 1)
            growth_0 = 0.4f;
        if (sequence_index == 2) {
            float scale = random_float(40) * 0.01f;
            growth_0 = scale + 0.2f;
        }
        if (sequence_index == 3) {
            ignores_time_stop = 1;
            color_alpha = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         owner_character->position_x;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         (owner_character->position_y + 100.0);
        }
        if (sequence_index == 4)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        if (sequence_index == 5) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 6) {
            attack_state.remaining_hits = 10;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 7) {
            scale_y = 40;
            rotation_z = spawn_params[SpawnParamHeading];
        }
        if (sequence_index == 8) {
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        return;
    case TenshiObjectKanameishiPress:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2 || sequence_index == 3 || sequence_index == 4) {
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        return;
    case TenshiObjectMunenMusou:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            rotation_z = spawn_params[SpawnParamHeading];
            float scale = random_float(20) * 0.01f;
            scale_y = scale_x = scale + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            spin_1 = random_float(20) - 10.0;
        }
        return;
    case TenshiObjectScarletWeatherRhapsody: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 3) {
            rotation_z = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            scale_y = 2;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            SPAWN_CHILD(TenshiObjectScarletWeatherRhapsody, position_x, position_y, 1);
        }
        if (sequence_index == 6)
            rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    // No move creates this object.
    case 899:
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1)
            rotation_z = random_float(360);
        return;
    case TenshiStoryObjectSkyStone:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            color_alpha = 0;
            scale_x = 0;
            scale_y = 3;
        }
        if (sequence_index == 1) {
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            scale_y = scale_x = random_float(75) * 0.01f + 0.75;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case TenshiStoryObjectEarthCalmingStone: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            pillar_0 = spawn_params[SpawnParamOrdinal0];
            offset_0 = 200;
            attack_state.remaining_hits = 1;
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 4;
            aux_sprite->scale_y = 4;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
        }
        if (sequence_index == 1) {
            scale_x = 1.5f;
            scale_y = 1.5f;
            pillar_0 = spawn_params[SpawnParamOrdinal0];
            attack_state.remaining_hits = 1;
            set_velocity_polar(-90, spawn_params[SpawnParamSpeed]);
            replace_auxiliary_sprite(990);
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
        }
        if (sequence_index == 4) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            double const heading = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            rotation_z = heading;
            scale_y = 0.1f;
        }
        if (sequence_index == 6) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        if (sequence_index == 8) {
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            unread_short_4 = static_cast<unsigned>(selector_random_roll(100)) <= 50;
        }
        if (sequence_index == 9) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 10;
            SPAWN_CHILD(TenshiStoryObjectEarthCalmingStone, position_x,
                        stage_surface_height_at_x(this), -1);
            replace_auxiliary_sprite(990);
            aux_sprite->scale_x = 4;
            aux_sprite->scale_y = 4;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = stage_surface_height_at_x(this);
            aux_sprite->facing = facing;
        }
        if (sequence_index == 10)
            color_alpha = 0;
        return;
    }
    case TenshiStoryObjectWorldOverlook:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
        }
        if (sequence_index == 2) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
        }
        return;
    case TenshiStoryObjectScarletWeatherRhapsody: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            ignores_time_stop = 1;
            color_alpha = 0;
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         owner_character->position_x;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         owner_character->position_y;
        }
        if (sequence_index == 2) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = 0.1f;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 5;
            attack_state.remaining_hits = 1;
            SPAWN_FREE(TenshiStoryObjectScarletWeatherRhapsody, 1);
        }
        if (sequence_index == 4)
            scale_y = scale_x = random_float(10) * 0.1f + 0.5;
        if (sequence_index == 7) {
            scale_x = 40;
            rotation_z = spawn_params[SpawnParamHeading];
            scale_y = 0;
            counter_0 = 1;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 6;
            SPAWN_CHILD(TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y, 1);
        }
        if (sequence_index == 8) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 9) {
            rotation_z = spawn_params[SpawnParamHeading];
            attack_state.remaining_hits = 1;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 11;
            SPAWN_CHILD(TenshiStoryObjectScarletWeatherRhapsody, position_x, position_y, 1);
        }
        if (sequence_index == 12)
            rotation_z = spawn_params[SpawnParamHeading];
        if (sequence_index == 13) {
            owner_character->play_character_sound(56);
            sequence_time = 0;
            params[SpawnParamHeading] = spawn_params[SpawnParamHeading];
            params[SpawnParamSpeed] = 180;
            params[SpawnParamVariant] = 9;
            SPAWN_CHILD(TenshiStoryObjectScarletWeatherRhapsody,
                        lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                100.0 * facing +
                            position_x,
                        lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                                100.0 +
                            position_y,
                        1);
        }
        return;
    }
    case Tenshi::BACKDROP_TERRAIN_SEGMENT:
    case Tenshi::QUAKE_TERRAIN_SEGMENT:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 7) {
            if (g_announced_weather == WEATHER_RANDOM) {
                color_green = 128;
                color_red = 128;
            }
            replace_auxiliary_sprite(989);
            aux_sprite->scale_x = 1.05f;
            aux_sprite->scale_y = 1;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = 0;
            aux_sprite->facing = facing;
        }
        return;
    case Tenshi::FINALE_TERRAIN_SEGMENT: {
        float params[3];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index <= 7) {
            if (g_announced_weather == WEATHER_RANDOM) {
                color_green = 128;
                color_red = 128;
            }
            replace_auxiliary_sprite(989);
            aux_sprite->scale_x = 1.05f;
            aux_sprite->scale_y = 1;
            aux_sprite->position_x = position_x;
            aux_sprite->position_y = -owner_character->terrain_backdrop_shift;
            aux_sprite->facing = facing;
            params[SpawnParamSpeed] = 20;
            params[SpawnParamVariant] = 4;
            for (float n = 0; n < 8; n += 1.0) {
                params[SpawnParamHeading] = random_float(30) + n * 45.0;
                if (params[SpawnParamHeading] >= 0 && params[SpawnParamHeading] <= 180)
                    spawn_unparented_related_object(TenshiObjectPunishmentPillar, position_x,
                                                    stage_surface_height_at_x(this), facing, 1,
                                                    params, 3);
                else
                    spawn_unparented_related_object(TenshiObjectPunishmentPillar, position_x,
                                                    stage_surface_height_at_x(this), facing, -1,
                                                    params, 3);
            }
        }
        return;
    }
    case FighterObjectParticle:
        start_common_particle();
        return;
    case Tenshi::FINALE_INTRO_EFFECT:
        velocity_x = 5;
        velocity_y = 20;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3) {
            float scale = random_float(10) * 0.1f;
            scale_y = scale_x = scale + 0.5;
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 4)
            rotation_z = -90;
        return;
    }
}

namespace th105 {

#undef SPAWN_FREE
#undef SPAWN_CHILD

} // namespace th105
