#include "battle/effects/EffectIds.hpp"
#include "characters/FighterCommandBits.hpp"
#include "characters/CharacterObject.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"
#include "characters/CharacterObjectManager.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"
#include "engine/AngleAtan2.hpp"
#include "AnimationSequenceVirtuals.hpp"

#include <math.h>

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace {

typedef void *(__thiscall *SpawnOwnedObject)(
    void *manager,
    void *parent,
    void *related,
    int action_id,
    float x,
    float y,
    signed char facing_value,
    signed char draw_layer,
    const float *copied_words,
    int copied_word_count);

} // namespace

} // namespace th105

// Replace an eligible projectile with a burst and its flash during the order window.
unsigned char KomachiObject::spawn_burst_if_ordered()
{
    if (owner_character->orb_burst_ticks) {
        float payload[3];
        payload[0] = 0.0f;
        payload[1] = 1.0f;
        payload[2] = Komachi::ORB_BURST;
        owner_character->object_manager->spawn_object(
            0, attack_state.credited_fighter, Komachi::BURSTABLE_ORB,
            position_x, position_y, facing, 1,
            payload, 3);
        payload[2] = Komachi::ORB_BURST_FLASH;
        owner_character->object_manager->spawn_object(
            0, attack_state.credited_fighter, Komachi::BURSTABLE_ORB,
            position_x, position_y, facing, 1,
            payload, 3);
        return 1;
    }
    return 0;
}

namespace th105 {

} // namespace th105

using namespace th105;

void CharacterObject::turn_heading_toward_related(
    float heading_bias,
    float max_step,
    float y_offset)
{
    y_offset = static_cast<float>(-static_cast<double>(atan2_degrees(
        attack_state.opponent->position_y + y_offset - position_y,
        (attack_state.opponent->position_x - position_x) * static_cast<float>(facing))));
    double const desired_heading = y_offset + heading_bias;
    float delta = static_cast<float>(desired_heading - *spawn_params);
    delta = static_cast<float>(static_cast<int>(delta) % 360);

    if (delta > 180.0f) {
        delta -= 360.0f;
    }
    if (delta < -180.0f) {
        delta += 360.0f;
    }

    float const absolute_delta = static_cast<float>(fabs(delta));
    if (absolute_delta <= max_step) {
        *spawn_params = desired_heading;
    } else if (delta < 0.0f) {
        *spawn_params -= max_step;
    } else if (delta > 0.0f) {
        *spawn_params += max_step;
    }
}

void CharacterObject::set_secondary_animation_alpha(unsigned char alpha)
{
    if (secondary_renderer)
        secondary_renderer->set_vertex_color(
            (static_cast<unsigned int>(alpha) << 24) | 0x00ffffffu);
}

void CharacterObject::set_secondary_animation_sampling(
    unsigned char append, unsigned char expire)
{
    SecondaryAnimation *const renderer = secondary_renderer;
    if (renderer)
        renderer->set_sampling(append, expire);
}

void CharacterObject::release_secondary_animation_renderer()
{
    if (secondary_renderer) {
        delete secondary_renderer;
        secondary_renderer = 0;
    }
}

// Child spawns still use the original manager and carry the current hit credit.
template <typename FighterType, typename ObjectType>
void *CharacterObjectEx<FighterType, ObjectType>::spawn_unparented_related_object(
    int action_id,
    float x,
    float y,
    signed char facing_value,
    signed char draw_layer,
    const float *copied_words,
    int copied_word_count)
{
    void *manager = owner_character->object_manager;
    SpawnOwnedObject const spawn =
        reinterpret_cast<SpawnOwnedObject>(
            (*reinterpret_cast<void ***>(manager))[1]);
    return spawn(
        manager,
        0,
        attack_state.credited_fighter,
        action_id,
        x,
        y,
        facing_value,
        draw_layer,
        copied_words,
        copied_word_count);
}

template <typename FighterType, typename ObjectType>
void *CharacterObjectEx<FighterType, ObjectType>::spawn_parented_related_object(
    int action_id,
    float x,
    float y,
    signed char facing_value,
    signed char draw_layer,
    const float *copied_words,
    int copied_word_count)
{
    void *manager = owner_character->object_manager;
    return reinterpret_cast<SpawnOwnedObject>(
        (*reinterpret_cast<void ***>(manager))[1])(
            manager,
            this,
            attack_state.credited_fighter,
            action_id,
            x,
            y,
            facing_value,
            draw_layer,
            copied_words,
            copied_word_count);
}

template <typename FighterType, typename ObjectType>
th105::Character *CharacterObjectEx<FighterType, ObjectType>::position_relative_to_owner_offsets(
    int x_offset, int y_offset)
{
    th105::Character *const owner = owner_character;
    facing = owner->facing;
    position_x = (velocity_x + x_offset) *
        static_cast<signed char>(owner->facing) + owner->position_x;
    position_y = owner->position_y + y_offset + velocity_y;
    return owner;
}

template <typename FighterType, typename ObjectType>
void CharacterObjectEx<FighterType, ObjectType>::update_ping_pong_motion_and_periodic_spawn()
{
    float copied_words[3];

    switch (static_cast<int>(sequence_index)) {
    case 1: {
        float value;
        if (flag_0 == 0) {
            if (color_alpha <= 250u) {
                color_alpha += 5;
            } else {
                color_alpha = 0xff;
                flag_0 = 1;
            }
        } else {
            if (color_alpha >= 4u) {
                color_alpha -= 4;
            } else {
                goto expire;
            }
        }

        value = scale_x + 0.0025f;
        scale_x = value;
        scale_y = value;
        rotation_z += 2.0f;
        velocity_x *= 0.99f;
        velocity_y += 0.01f;
        if (velocity_y > 2.0f) {
            velocity_y = 2.0f;
        }
        *spawn_params += 3.0f;
        offset_0 += 0.05f;
        position_x += static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        return;

    expire:
        --active;
        return;
    }
    case 0:
        break;
    default:
        return;
    }

    float time = static_cast<float>(sequence_time);
    if (time >= spawn_params[SpawnParamDuration1]) {
        --active;
        return;
    }
    if (sequence_time % 2 == 0) {
        copied_words[0] = time * rate_1 + offset_0;
        copied_words[1] = 1.0f;
        copied_words[2] = 1.0f;
        spawn_unparented_related_object(
            FighterObjectParticle,
            position_x,
            position_y,
            static_cast<unsigned char>(facing),
            draw_layer,
            copied_words,
            3);
    }
}

template <typename FighterType, typename ObjectType>
unsigned char CharacterObjectEx<FighterType, ObjectType>::emit_repeated_effects_for_owner_state(
    int mode,
    int big_orb_count,
    int small_orb_count)
{
    if (mode == ScatterOnOwnerHit) {
        short const owner_state = owner_character->current_action;
        if (owner_state <= FighterLastBeforeHitReaction || owner_state >= FighterStandingGuardFirst) {
            return 0;
        }
    } else {
        if (mode != ScatterOnOwnerAirHit) {
            return 0;
        }
        short const owner_state = owner_character->current_action;
        if (owner_state > FighterAirHit) {
            if (owner_state < FighterStandingGuardFirst) {
                // Accepted mode-one owner action window.
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }

    if (big_orb_count > 0) {
        int count = big_orb_count;
        do {
            emit_effect(
                CommonEffectBigOrb,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        } while (--count != 0);
    }
    if (small_orb_count > 0) {
        int count = small_orb_count;
        do {
            emit_effect(
                CommonEffectSmallOrb,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        } while (--count != 0);
    }
    return 1;
}

#define TH105_OBJECT_HELPERS(Fighter)                                                      \
    template void *CharacterObjectEx<Fighter, Fighter##Object>::spawn_unparented_related_object( \
        int, float, float, signed char, signed char, const float *, int);                               \
    template void *CharacterObjectEx<Fighter, Fighter##Object>::spawn_parented_related_object(   \
        int, float, float, signed char, signed char, const float *, int);                               \
    template th105::Character *                                                             \
        CharacterObjectEx<Fighter, Fighter##Object>::position_relative_to_owner_offsets(int, int); \
    template void                                                                           \
        CharacterObjectEx<Fighter, Fighter##Object>::update_ping_pong_motion_and_periodic_spawn(); \
    template unsigned char                                                                  \
        CharacterObjectEx<Fighter, Fighter##Object>::emit_repeated_effects_for_owner_state(int, int, int);

TH105_OBJECT_HELPERS(Reimu)
TH105_OBJECT_HELPERS(Marisa)
TH105_OBJECT_HELPERS(Sakuya)
TH105_OBJECT_HELPERS(Alice)
TH105_OBJECT_HELPERS(Patchouli)
TH105_OBJECT_HELPERS(Youmu)
TH105_OBJECT_HELPERS(Remilia)
TH105_OBJECT_HELPERS(Yuyuko)
TH105_OBJECT_HELPERS(Yukari)
TH105_OBJECT_HELPERS(Suika)
TH105_OBJECT_HELPERS(Udonge)
TH105_OBJECT_HELPERS(Komachi)
TH105_OBJECT_HELPERS(Aya)
TH105_OBJECT_HELPERS(Iku)
TH105_OBJECT_HELPERS(Tenshi)

#undef TH105_OBJECT_HELPERS
