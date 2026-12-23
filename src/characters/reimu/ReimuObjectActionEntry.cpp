#include "characters/FighterCommandBits.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/CharacterObject.hpp"
// Original Japanese 1.06a ReimuObject vslot+3C, 0x004A1CE0 (canonical exact).
#include "battle/animation/AnimationSpriteState.hpp"
#include "engine/AngleAtan2.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"

#include <stddef.h>
#include "characters/RosterFighters.hpp"
#include "characters/reimu/ReimuActions.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

__forceinline static float unsigned_random_as_float(int limit)
{
    return static_cast<float>(
        static_cast<unsigned int>(selector_random_roll(limit)));
}

} // namespace th105

void ReimuObject::finalize_action()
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

    float *shared_parameters;
    switch (current_action) {
    case ReimuObjectShotB:
        attack_state.remaining_hits = 1;
        goto angle_and_positive_sequence;
    case ReimuObjectShotC:
        shared_parameters = spawn_params;
        attack_state.remaining_hits = 3;
        if (shared_parameters[3] != 0.0f)
            attack_state.remaining_hits = 6;
        goto zero_scales_angle_and_positive_sequence;
    case 804:
        attack_state.remaining_hits = 5;
angle_and_positive_sequence:
        rotation_z = spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectShot2B:
        scale_x = 1.5f;
        attack_state.remaining_hits = 1;
        scale_y = 1.5f;
        rotation_z = 0.0f;
        rotation_x = 75.0f;
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectShot2C:
        scale_x = 2.5f;
        attack_state.remaining_hits = 1;
        scale_y = 2.5f;
        rotation_z = 0.0f;
        rotation_x = 75.0f;
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectHakureiAmulet:
        shared_parameters = spawn_params;
        attack_state.skill_index = 0;
        attack_state.remaining_hits = 2;
zero_scales_angle_and_positive_sequence:
        scale_x = 0.0f;
        scale_y = 0.0f;
        rotation_z = shared_parameters[0];
        if (shared_parameters[2] > 0.0f) {
            select_sequence(static_cast<int>(shared_parameters[2]));
            scale_x = 1.0f;
            scale_y = 1.0f;
        }
        return;
    case ReimuObjectYoukaiBuster:
        attack_state.skill_index = 4;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            float payload[3] = {rotation_z, 0.0f, 1.0f};
            reinterpret_cast< ::ReimuObject *>(this)->spawn_parented_related_object(
                ReimuObjectYoukaiBuster, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
        }
        if (sequence_index == 4) {
            scale_x = unsigned_random_as_float(20) * 0.01f + 1.0f;
            scale_y = unsigned_random_as_float(20) * 0.01f + 1.0f;
        }
        return;
    case ReimuObjectSpreadAmulet:
        attack_state.skill_index = 8;
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            attack_state.remaining_hits = 1;
            scale_x = 0.0f;
            scale_y = 0.0f;
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 1;
            speed_0 = 13.0f;
        }
        return;
    case ReimuObjectKeiseijin:
        attack_state.skill_index = 1;
        rotation_z = -spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 3) {
            attack_state.remaining_hits = 2;
            if (owner_character->skill_levels[ReimuLevelKeiseijin] >= 1)
                attack_state.remaining_hits = 3;
            if (owner_character->skill_levels[ReimuLevelKeiseijin] >= 4)
                attack_state.remaining_hits = 4;
        }
        return;
    case ReimuObjectKeibakujin:
        attack_state.skill_index = 5;
        rotation_z = spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            color_alpha = 0;
            velocity_x = -30.0f;
        }
        if (sequence_index == 4) {
            color_alpha = 0;
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
        }
        return;
    case ReimuObjectJoochijin:
        attack_state.skill_index = 9;
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0) {
            float payload[3] = {0.0f, 0.0f, 2.0f};
            reinterpret_cast< ::ReimuObject *>(this)->spawn_parented_related_object(
                ReimuObjectJoochijin, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
        }
        if (sequence_index == 3)
            alpha_0 = 255.0f;
        if (sequence_index == 4) {
            attack_state.collision_result = 0;
            growth_0 = 1.0f;
            attack_state.remaining_hits = 5;
        }
        if (sequence_index == 8) {
            float const scale = unsigned_random_as_float(5) * 0.1f + 0.5f;
            scale_x = scale;
            scale_y = scale;
            fade_0 = unsigned_random_as_float(10) + 5.0f;
            roll_1 = unsigned_random_as_float(5) + 4.0f;
            if (static_cast<unsigned int>(selector_random_roll(100)) <= 50)
                roll_1 = -roll_1;
            rotation_z = unsigned_random_as_float(360);
        }
        if (sequence_index == 9) {
            velocity_x = spawn_params[SpawnParamVelocityX1];
            float payload[3] = {0.0f, 0.0f, 2.0f};
            reinterpret_cast< ::ReimuObject *>(this)->spawn_parented_related_object(
                ReimuObjectJoochijin, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
        }
        return;
    case ReimuObjectFuumaAkuuketsu:
        attack_state.skill_index = 6;
        attack_state.remaining_hits = 1;
        rotation_z = spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectSetsunaAkuuketsu:
        attack_state.skill_index = 10;
        rotation_z = spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] > 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            attack_state.remaining_hits = owner_character->skill_levels[ReimuLevelSetsunaAkuuketsu] >= 4;
        if (sequence_index == 1)
            color_alpha = 0;
        if (sequence_index == 4) {
            rotation_z = unsigned_random_as_float(360);
            float const scale = unsigned_random_as_float(100) * 0.01f + 0.5f;
            scale_x = scale;
            scale_y = scale;
            spin_0 = unsigned_random_as_float(20) - 10.0f;
        }
        if (sequence_index == 5 || sequence_index == 6) {
            float const scaled_y = unsigned_random_as_float(40) * 0.1f;
            velocity_y = scaled_y + 2.0f;
            scale_y = scale_x =
                unsigned_random_as_float(50) * 0.01f + 0.5f;
        }
        return;
    case ReimuObjectShoutenkyaku:
        attack_state.remaining_hits = 1;
        rotation_z = -spawn_params[SpawnParamHeading];
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectMelee:
        rotation_z = spawn_params[SpawnParamHeading];
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 3 || sequence_index == 4) {
            rotation_x = static_cast<float>(35 * facing);
            rotation_y = 75.0f;
        }
        return;
    case ReimuObjectMusouMyouju:
        unread_short_0 = 1;
        attack_state.remaining_hits = 1;
        scale_x = 0.1f;
        scale_y = 0.1f;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectUnlistedSpell204:
        attack_state.remaining_hits = 99;
        if (spawn_params[SpawnParamVariant0] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant0]));
        return;
    case ReimuObjectOnmyouHougyoku:
        attack_state.remaining_hits = 5;
        scale_x = 2.0f;
        scale_y = 2.0f;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectMusouFuuinA:
        scale_x = 0.1f;
        unread_short_0 = 1;
        scale_y = 0.1f;
        pace_1 = 1500;
        attack_state.remaining_hits = 1;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectUnlistedSpell202:
        pace_1 = 1500;
        unread_short_0 = 1;
        attack_state.remaining_hits = 1;
        scale_x = 0.1f;
        scale_y = 0.1f;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectUnlistedSpell205:
        scale_x = 0.0f;
        scale_y = 0.0f;
        return;
    case ReimuObjectHappouKibakujin:
        if (spawn_params[SpawnParamVariant0] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant0]));
        if (sequence_index == 0)
            attack_state.remaining_hits = 99;
        if (sequence_index == 2)
            attack_state.remaining_hits = 1;
        return;
    case ReimuObjectMeijuAntou:
        attack_state.remaining_hits = 2;
        rotation_z = spawn_params[SpawnParamAngle1];
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 0)
            reinterpret_cast<CharacterObject *>(this)->replace_secondary_animation(992, 60.0f, 20, 1, 2);
        return;
    case ReimuObjectOnmyouKishinGyoku:
        scale_x = 1.5f;
        attack_state.remaining_hits = 99;
        scale_y = 1.5f;
        return;
    case ReimuObjectMusouFuuinB:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    case ReimuObjectMusouMyoujuChild: {
        float const speed = static_cast<float>(
            static_cast<float>(mt19937_next_u32() % 20) + 40.0f);
        spawn_params[SpawnParamSpeed] = speed;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        return;
    }
    case ReimuObjectUnlistedSpell216:
        ignores_time_stop = 1;
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 2:
            rotation_z = unsigned_random_as_float(360);
            break;
        }
        return;
    case Reimu::SEVEN_ORB_OBJECT:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        ignores_time_stop = 1;
        switch (sequence_index) {
        case 0:
            aspect_0 = 0.2f;
            amplitude_1 = 360.0f;
            speed_2 = 10.0f;
            break;
        case 2:
            rotation_z = unsigned_random_as_float(360);
            break;
        case 3:
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            break;
        case 5:
            spin_0 = 10.0f - unsigned_random_as_float(20);
            // The target writes +120 twice, with an RNG call between them.
            scale_y = unsigned_random_as_float(10) * 0.1f + 0.5f;
            scale_y = unsigned_random_as_float(10) * 0.1f + 0.5f;
            break;
        }
        return;
    case ReimuStoryObjectYakuyokeKigan:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0: case 1: {
            rotation_z = spawn_params[SpawnParamHeading];
            float payload[3] = {0.0f, 0.0f, 2.0f};
            attack_state.remaining_hits = 1;
            reinterpret_cast< ::ReimuObject *>(this)->spawn_unparented_related_object(
                ReimuStoryObjectYakuyokeKigan, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
            break;
        }
        }
        return;
    case ReimuStoryObjectOdoruOnmyouDama:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            speed_0 = 15.0f;
            break;
        case 1: {
            velocity_y = 15.0f;
            attack_state.remaining_hits = 1;
            velocity_x = static_cast<float>(
                lookup_orientation_cosine_quantized_abs(-spawn_params[SpawnParamHeading]) * 5.0);
            velocity_y = static_cast<float>(
                lookup_orientation_sine_quantized_abs(-spawn_params[SpawnParamHeading]) * 2.0 + velocity_y);
            speed_0 = unsigned_random_as_float(40) * 0.1f - 2.0f;
            attack_state.health = static_cast<short>(spawn_params[SpawnParamHealth1]);
            break;
        }
        case 5: {
            float const scale = unsigned_random_as_float(10) * 0.1f + 0.5f;
            scale_x = scale;
            scale_y = scale;
            break;
        }
        }
        return;
    case Reimu::STORY_BOUNDARY_PATTERN:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case Reimu::INNER_BOUNDARY: case Reimu::OUTER_BOUNDARY:
            ease_0 = 1.0f;
            break;
        case Reimu::CROSSING_SHOT: {
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            float payload[3] = {0.0f, 0.0f, Reimu::EDGE_FLASH};
            attack_state.remaining_hits = 1;
            reinterpret_cast< ::ReimuObject *>(this)->spawn_unparented_related_object(
                Reimu::STORY_BOUNDARY_PATTERN, position_x, position_y,
                static_cast<unsigned char>(facing),
                1, payload, 3);
            break;
        }
        }
        return;
    case ReimuStoryObjectShinreiHouju:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0: case 1: case 2: {
            scale_y = scale_x =
                unsigned_random_as_float(10) * 0.1f + 1.0f;
            attack_state.remaining_hits = 1;
            break;
        }
        case 3: case 4: case 5: {
            scale_y = scale_x =
                unsigned_random_as_float(15) * 0.1f + 0.5f;
            rotation_z = unsigned_random_as_float(360);
            break;
        }
        }
        return;
    case ReimuStoryObjectShinreiHoujuChild:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0: case 1: case 2: {
            scale_y = scale_x =
                unsigned_random_as_float(10) * 0.1f + 1.0f;
            attack_state.remaining_hits = 1;
            break;
        }
        case 3: case 4: case 5: {
            scale_y = scale_x =
                unsigned_random_as_float(15) * 0.1f + 0.5f;
            rotation_z = unsigned_random_as_float(360);
            break;
        }
        }
        return;
    case ReimuStoryObjectKyoukaiMikoA:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            ease_0 = 1.0f;
            break;
        case 2:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 3:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
            rotation_z = spawn_params[SpawnParamHeading];
            spawn_params[SpawnParamHeading] = -atan2_degrees(
                static_cast<float>((attack_state.opponent->position_y + 100.0) - position_y),
                static_cast<float>(facing) *
                    (attack_state.opponent->position_x - position_x));
            attack_state.remaining_hits = 1;
            break;
        case 5:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        }
        return;
    case ReimuStoryObjectKyoukaiMikoB:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            ease_0 = 1.0f;
            break;
        case 2:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 3:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
            color_alpha = 0;
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 5:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        }
        return;
    case ReimuStoryObjectKyoukaiMikoC:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            ease_0 = 1.0f;
            break;
        case 2:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 3:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
            rotation_z = spawn_params[SpawnParamHeading];
            set_velocity_polar(spawn_params[SpawnParamHeading], spawn_params[SpawnParamSpeed]);
            attack_state.remaining_hits = 1;
            break;
        }
        return;
    case ReimuStoryObjectKyoukaiMikoD:
        if (spawn_params[SpawnParamVariant] != 0.0f)
            select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        switch (sequence_index) {
        case 0:
            ease_0 = 1.0f;
            break;
        case 2:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 3:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 4:
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 5:
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 6:
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 7:
            attack_state.remaining_hits = 1;
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 8:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        case 9:
            rotation_z = spawn_params[SpawnParamHeading];
            break;
        }
        return;
    case Reimu::KNOCKDOWN_EFFECT:
        center_x = -45.0f;
        center_y = 45.0f;
        return;
    case FighterObjectParticle:
        start_common_particle();
        return;
    case FighterObjectGuardBarrier:
        rotation_z = 0.0f;
        rotation_y = 60.0f;
        return;
    case FighterObjectStoryCarrier:
        select_sequence(static_cast<int>(spawn_params[SpawnParamVariant]));
        if (sequence_index == 4) {
            velocity_x = spawn_params[SpawnParamVelocityX0];
            velocity_y = spawn_params[SpawnParamVelocityY1];
        }
        return;
    default:
        return;
    }
}
