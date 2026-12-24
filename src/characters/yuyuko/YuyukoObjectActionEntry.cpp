#include "characters/FighterCommandBits.hpp"
#include <stddef.h>
#include "battle/collision/OutcomeRandom.hpp"
#include "engine/AngleLookup.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/yuyuko/YuyukoActions.hpp"
#include "characters/ObjectScriptMacros.hpp"

using namespace th105;

namespace th105 {

#define RANDOMIZE_SPIN()                                \
    {                                                   \
        float const product = random_float(100) * 0.1f; \
        spin_0 = product - 5.0;                         \
    }

__forceinline static float random_float(int n)
{
    return static_cast<unsigned>(selector_random_roll(n));
}

} // namespace th105

// 0x00578000: initial state of each YuyukoObject action.
void YuyukoObject::finalize_action()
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
    case YuyukoObjectShotB: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            scale_y = scale_x = 0.1f;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectShotB, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index >= 12 && sequence_index <= 15) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index - 4;
            SPAWN_PARENTED(YuyukoObjectShotB, -1, 3);
        }
        return;
    }
    case YuyukoObjectShotC:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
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
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
        }
        return;
    case YuyukoObjectYuukochou: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = YuyukoLevelYuukochou;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectYuukochou, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 13)
            velocity_y = 5;
        return;
    }
    case YuyukoObjectKoushiNoRei: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = YuyukoLevelKoushiNoRei;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectKoushiNoRei, 1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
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
            if (owner_character->skill_levels[YuyukoLevelKoushiNoRei] <= 1) {
                for (float n = 0; n < 3; n += 1.0) {
                    params[SpawnParamHeading] = n * 15.0 - spawn_params[SpawnParamHeading];
                    params[SpawnParamSpeed] = 20;
                    params[SpawnParamVariant] = n;
                    SPAWN_PARENTED(YuyukoObjectKoushiNoRei, 1, 3);
                }
                limit_4 = 3;
            } else if (owner_character->skill_levels[YuyukoLevelKoushiNoRei] <= 3) {
                for (float n = 0; n < 4; n += 1.0) {
                    params[SpawnParamHeading] = n * 15.0 - spawn_params[SpawnParamHeading];
                    params[SpawnParamSpeed] = 20;
                    params[SpawnParamVariant] = n;
                    SPAWN_PARENTED(YuyukoObjectKoushiNoRei, 1, 3);
                }
                limit_4 = 4;
            } else {
                for (float n = 0; n < 5; n += 1.0) {
                    params[SpawnParamHeading] = n * 15.0 - spawn_params[SpawnParamHeading];
                    params[SpawnParamSpeed] = 20;
                    params[SpawnParamVariant] = static_cast<int>(n) % 4;
                    SPAWN_PARENTED(YuyukoObjectKoushiNoRei, 1, 3);
                }
                limit_4 = 5;
            }
        }
        return;
    }
    case YuyukoObjectSphereBloom:
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = YuyukoLevelSphereBloom;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1 || sequence_index == 4 || sequence_index == 5)
            attack_state.remaining_hits = 1;
        if (sequence_index == 2) {
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 3) {
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectMishouNoHikari:
        attack_state.remaining_hits = 5;
        attack_state.skill_index = YuyukoLevelMishouNoHikari;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            scale_x = 10;
            scale_y = 0.1f;
        }
        return;
    case YuyukoObjectAgehaYari: {
        float params[3];
        attack_state.remaining_hits = 1;
        attack_state.skill_index = YuyukoLevelAgehaYari;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            SCALE_RANDOMLY_INLINE(4, 0.1f, 0.8f);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectAgehaYari, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        // The first request leaves the speed word unwritten.
        if (sequence_index == 12) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            params[SpawnParamHeading] = 0;
            params[SpawnParamVariant] = 13;
            SPAWN_UNPARENTED(YuyukoObjectAgehaYari, 1, 3);
            params[SpawnParamGrowth1] = 0.5f;
            params[SpawnParamVariant] = 14;
            SPAWN_UNPARENTED(YuyukoObjectAgehaYari, 1, 3);
        }
        if (sequence_index == 15)
            scale_y = scale_x = spawn_params[SpawnParamScale1];
        if (sequence_index == 16) {
            color_alpha = 0;
            attack_state.remaining_hits = 0;
            rotation_z = spawn_params[SpawnParamHeading] + 180.0;
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = 8;
            SPAWN_PARENTED(YuyukoObjectAgehaYari, -1, 3);
        }
        return;
    }
    case YuyukoObjectShikkaiHoukou:
        attack_state.skill_index = YuyukoLevelShikkaiHoukou;
        attack_state.remaining_hits = 3;
        anchor_x_0 = owner_character->position_x + facing * 50;
        anchor_y_1 = owner_character->position_y + 170.0;
        factor_2 = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3)
            velocity_y = 5;
        return;
    case YuyukoObjectYuureiNoKanmitsu:
        attack_state.skill_index = YuyukoLevelYuureiNoKanmitsu;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        if (sequence_index == 1) {
            alpha_0 = 255;
            attack_state.remaining_hits = 1;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        if (sequence_index == 3) {
            position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         parent_object->position_x;
            position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         parent_object->position_y;
            SCALE_RANDOMLY(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectKochouYumeNoMaiB:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            rotation_x = 40;
            rotation_y = facing * -40;
            rotation_z = random_float(360);
        }
        if (sequence_index == 1) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectSakasaByoubu: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        attack_state.skill_index = YuyukoLevelSakasaByoubu;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            for (int n = 0; n < 8; ++n) {
                params[SpawnParamHeading] = random_float(360);
                params[SpawnParamSpeed] = random_float(50) * 0.1f + 5.0;
                params[SpawnParamVariant] = 1;
                SPAWN_UNPARENTED(YuyukoObjectSakasaByoubu, 1, 3);
            }
            return;
        }
        if (sequence_index >= 1 && sequence_index <= 4) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        return;
    }
    case YuyukoObjectMelee:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3)
            rotation_x = facing * 60;
        if (sequence_index == 4)
            rotation_x = facing * 20;
        if (sequence_index == 10) {
            offset_0 = position_x - owner_character->position_x;
            offset_1 = position_y - owner_character->position_y;
            velocity_x = 25;
            velocity_y = -3;
        }
        if (sequence_index == 11) {
            SCALE_RANDOMLY(5, 0.1f, 0.75);
        }
        if (sequence_index == 12)
            rotation_x = facing * 70;
        return;
    case YuyukoObjectGhastlyDream: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectGhastlyDream, 1, 3);
            spawn_params[SpawnParamHeading] += 30.0;
            spin_0 = 2;
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case YuyukoObjectYomotsuHirasaka:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            replace_secondary_animation(990, 20, 10, 1, RenderBlendAdditive);
            velocity_x = spawn_params[SpawnParamVelocityX1];
            attack_state.remaining_hits = 1;
            sequence_time = static_cast<short>(selector_random_roll(360));
            SCALE_RANDOMLY(50, 0.01f, 1.0);
            amplitude_1 = random_float(5) + 3.0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 0;
            ease_0 = 1;
        }
        return;
    case YuyukoObjectMujuNoYume:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            SCALE_RANDOMLY(100, 0.01f, 1.0);
            duration_0 = selector_random_roll(180) + 60;
            angle_0 = random_float(360);
            float const product = random_float(20) * 0.1f;
            spin_1 = product + 1.0;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                spin_1 *= -1.0;
            color_alpha = 0;
        }
        if (sequence_index == 4)
            color_alpha = 0;
        return;
    case YuyukoObjectKashoNoEimin: {
        float params[3];
        attack_state.remaining_hits = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectKashoNoEimin, 1, 3);
            spawn_params[SpawnParamHeading] += 30.0;
            spin_0 = 2;
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        rotation_z = spawn_params[SpawnParamHeading];
        return;
    }
    case YuyukoObjectGensoukyouYomigaeri:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            float const width = random_float(10) + 10.0;
            int const divisions = selector_random_roll(10) + 5;
            replace_secondary_animation(990, width, divisions, 1, RenderBlendAdditive);
            velocity_y = spawn_params[SpawnParamVelocityY1];
            attack_state.remaining_hits = 1;
            sequence_time = static_cast<short>(selector_random_roll(360));
            SCALE_RANDOMLY(100, 0.01f, 1.0);
            amplitude_1 = random_float(5) + 3.0;
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            rotation_z = random_float(360);
            if (static_cast<unsigned>(selector_random_roll(100)) <= 49)
                spin_1 = 1;
            else
                spin_1 = -1;
        }
        if (sequence_index == 4) {
            scale_y = scale_x = 0;
            ease_0 = 1;
        }
        if (sequence_index == 5) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 5) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        return;
    case YuyukoObjectMujuPromissoryNote:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0)
            attack_state.remaining_hits = 1;
        if (sequence_index == 1) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 2) {
            rotation_z = random_float(360);
            SCALE_RANDOMLY(50, 0.01f, 1.0);
        }
        if (sequence_index == 3) {
            unread_float_0 = random_float(360);
            float const product = random_float(20) * 0.1f;
            distance_1 = product + 1.0;
            ease_2 = 200;
            if (static_cast<unsigned>(selector_random_roll(100)) < 50)
                distance_1 *= -1.0;
            color_alpha = 0;
        }
        if (sequence_index == 4)
            color_alpha = 0;
        if (sequence_index == 5) {
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 6) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 7)
            attack_state.remaining_hits = 1;
        if (sequence_index == 9) {
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(15, 0.1f, 1.0);
        }
        return;
    case YuyukoObjectChouNoHane: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectChouNoHane, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 13)
            velocity_y = 5;
        return;
    }
    case YuyukoObjectAgehaShisou: {
        float params[3];
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            SCALE_RANDOMLY_INLINE(4, 0.1f, 0.8f);
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            SPAWN_PARENTED(YuyukoObjectAgehaYari, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        if (sequence_index == 12) {
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            for (float n = 0; n < 6; n += 1.0) {
                params[SpawnParamHeading] =
                    static_cast<float>(static_cast<unsigned>(selector_random_roll(20))) +
                    spawn_params[SpawnParamHeading] - 10.0;
                params[SpawnParamSpeed] = random_float(20) + 10.0;
                params[SpawnParamVariant] = 0;
                SPAWN_UNPARENTED(YuyukoObjectAgehaShisou, -1, 3);
            }
            params[SpawnParamHeading] = 0;
            params[SpawnParamVariant] = 13;
            SPAWN_UNPARENTED(YuyukoObjectAgehaShisou, -1, 3);
            params[SpawnParamGrowth1] = 0.5f;
            params[SpawnParamVariant] = 15;
            SPAWN_UNPARENTED(YuyukoObjectAgehaShisou, 1, 3);
        }
        if (sequence_index == 14) {
            scale_y = scale_x = 0.1f;
            ignores_time_stop = 1;
            ease_0 = 1;
            center_y = 200;
        }
        return;
    }
    case YuyukoObjectYuugaYuugatou:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 1) {
            unread_float_2 = 1;
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            attack_state.remaining_hits = 1;
            position_x = lookup_orientation_cosine_quantized_abs(spawn_params[SpawnParamAngle0] +
                                                                 count_4 * 4) *
                             spawn_params[SpawnParamRadius1] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(spawn_params[SpawnParamAngle0] +
                                                               count_4 * 4) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
        }
        if (sequence_index == 3) {
            velocity_y = 5;
            rotation_z = random_float(360);
            SCALE_RANDOMLY_INLINE(4, 0.1f, 0.8f);
        }
        return;
    case YuyukoStoryObjectMeikaiMysterySpot:
        anchor_x_0 = owner_character->position_x + facing * 50;
        anchor_y_1 = owner_character->position_y + 170.0;
        unread_float_2 = 1;
        select_sequence(spawn_params[SpawnParamVariant]);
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
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 3)
            velocity_y = 5;
        if (sequence_index == 5)
            rotation_z = random_float(360);
        return;
    case YuyukoStoryObjectChouNoHaneChild: {
        float params[3];
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index >= 0 && sequence_index <= 3) {
            params[SpawnParamHeading] = 0;
            params[SpawnParamSpeed] = 0;
            params[SpawnParamVariant] = sequence_index + 8;
            attack_state.remaining_hits = 1;
            SPAWN_PARENTED(YuyukoStoryObjectChouNoHaneChild, -1, 3);
        }
        if (sequence_index >= 4 && sequence_index <= 7) {
            RANDOMIZE_SPIN();
            RANDOMIZE_SPIN();
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            SCALE_RANDOMLY_INLINE(10, 0.1f, 0.5);
        }
        return;
    }
    case Yuyuko::STORY_SPIRAL_EMITTER:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            saved_x_0 = position_x;
            saved_y_1 = position_y;
            position_x = lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] * facing +
                         saved_x_0;
            position_y = lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) *
                             spawn_params[SpawnParamRadius1] +
                         saved_y_1;
            color_alpha = 0;
        }
        return;
    case Yuyuko::STORY_HOVER_AURA:
        select_sequence(spawn_params[SpawnParamVariant]);
        if (sequence_index == 0) {
            scale_y = scale_x = 0.05f;
            center_x = 0;
            center_y = 100;
            ease_1 = ease_0 = 1;
        }
        if (sequence_index == 1) {
            growth_0 = 0.4f;
            center_x = 0;
            center_y = 100;
        }
        if (sequence_index == 3) {
            SCALE_RANDOMLY_INLINE(15, 0.1f, 0.5);
        }
        if (sequence_index == 4) {
            growth_0 = 0.6f;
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

#undef RANDOMIZE_SPIN

} // namespace th105
