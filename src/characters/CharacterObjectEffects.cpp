#include "CharacterObjectEffects.hpp"
#include "characters/CharacterObject.hpp"
#include "battle/animation/SecondaryAnimationRender.hpp"
#include "engine/AngleAtan2.hpp"
#include "AnimationSequenceVirtuals.hpp"

#include <math.h>

namespace th105 {

extern "C" void __cdecl _invalid_parameter_noinfo(void);

namespace {

typedef void *(__thiscall *SpawnOwnedObject)(
    void *manager,
    CharacterObjectEffectEmitter *parent,
    void *related,
    int action_id,
    float x,
    float y,
    int facing_value,
    int draw_layer,
    const unsigned *copied_words,
    int copied_word_count);

struct CharacterObjectPairOwnedManagerView {
    virtual void slot00();
    virtual void *spawn(
        void *parent,
        void *related,
        int action_id,
        float x,
        float y,
        unsigned char facing_value,
        signed char layer,
        const float *params,
        int count);
};

struct CharacterObjectPairSpawnOwnerView {
    unsigned char reserved_000[0x658];
    CharacterObjectPairOwnedManagerView *object_manager;
    unsigned char reserved_65c[0x7a8 - 0x65c];
    int object_826_spawn_gate_7a8;
};

typedef char CheckCharacterObjectPairSpawnManagerOffset[
    offsetof(CharacterObjectPairSpawnOwnerView, object_manager) == 0x658 ? 1 : -1];
typedef char CheckCharacterObjectPairSpawnGateOffset[
    offsetof(CharacterObjectPairSpawnOwnerView, object_826_spawn_gate_7a8) == 0x7a8 ? 1 : -1];

} // namespace

struct KomachiObjectPairEmitterView {
    CharacterObjectEffectEmitter object_000;

    unsigned char emit_owner_gated_object_826_pair();
};

unsigned char KomachiObjectPairEmitterView::emit_owner_gated_object_826_pair()
{
    if (reinterpret_cast<CharacterObjectPairSpawnOwnerView *>(
            object_000.owner_character)->object_826_spawn_gate_7a8) {
        float payload[3];
        payload[0] = 0.0f;
        payload[1] = 1.0f;
        payload[2] = 1.0f;
        reinterpret_cast<CharacterObjectPairSpawnOwnerView *>(
            object_000.owner_character)->object_manager->spawn(
            0, object_000.related_object, 826,
            object_000.position_x, object_000.position_y,
            static_cast<unsigned char>(object_000.facing), 1,
            payload, 3);
        payload[2] = 2.0f;
        reinterpret_cast<CharacterObjectPairSpawnOwnerView *>(
            object_000.owner_character)->object_manager->spawn(
            0, object_000.related_object, 826,
            object_000.position_x, object_000.position_y,
            static_cast<unsigned char>(object_000.facing), 1,
            payload, 3);
        return 1;
    }
    return 0;
}

void *CharacterObjectEffectEmitter::spawn_unparented_related_object(
    int action_id,
    float x,
    float y,
    int facing_value,
    int draw_layer,
    const unsigned *copied_words,
    int copied_word_count)
{
    void *manager = owner_character->object_manager;
    SpawnOwnedObject const spawn =
        reinterpret_cast<SpawnOwnedObject>(
            (*reinterpret_cast<void ***>(manager))[1]);
    return spawn(
        manager,
        0,
        related_object,
        action_id,
        x,
        y,
        facing_value,
        draw_layer,
        copied_words,
        copied_word_count);
}

void *CharacterObjectEffectEmitter::spawn_parented_related_object(
    int action_id,
    float x,
    float y,
    int facing_value,
    int draw_layer,
    const unsigned *copied_words,
    int copied_word_count)
{
    void *manager = owner_character->object_manager;
    return reinterpret_cast<SpawnOwnedObject>(
        (*reinterpret_cast<void ***>(manager))[1])(
            manager,
            this,
            related_object,
            action_id,
            x,
            y,
            facing_value,
            draw_layer,
            copied_words,
            copied_word_count);
}

Character *CharacterObjectEffectEmitter::position_relative_to_owner_offsets(
    int x_offset, int y_offset)
{
    Character *const owner = owner_character;
    facing = owner->facing;
    position_x = (velocity_x + x_offset) *
        static_cast<signed char>(owner->facing) + owner->position_x;
    position_y = owner->position_y + y_offset + velocity_y;
    return owner;
}

void CharacterObjectEffectEmitter::update_ping_pong_motion_and_periodic_spawn()
{
    float copied_words[3];

    switch (static_cast<int>(update_mode_13e)) {
    case 1: {
        float value;
        if (work_short_0 == 0) {
            if (ping_pong_phase_113 <= 250u) {
                ping_pong_phase_113 += 5;
            } else {
                ping_pong_phase_113 = 0xff;
                work_short_0 = 1;
            }
        } else {
            if (ping_pong_phase_113 >= 4u) {
                ping_pong_phase_113 -= 4;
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
        work_float_0 += 0.05f;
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
    if (time >= spawn_params[1]) {
        --active;
        return;
    }
    if (sequence_time % 2 == 0) {
        copied_words[0] = time * work_float_1 + work_float_0;
        copied_words[1] = 1.0f;
        copied_words[2] = 1.0f;
        spawn_unparented_related_object(
            980,
            position_x,
            position_y,
            static_cast<unsigned char>(facing),
            draw_layer,
            reinterpret_cast<const unsigned *>(copied_words),
            3);
    }
}

unsigned char CharacterObjectEffectEmitter::emit_repeated_effects_for_owner_state(
    int mode,
    int effect_200_count,
    int effect_201_count)
{
    if (mode == 0) {
        short const owner_state = owner_character->current_action;
        if (owner_state <= 49 || owner_state >= 150) {
            return 0;
        }
    } else {
        if (mode != 1) {
            return 0;
        }
        short const owner_state = owner_character->current_action;
        if (owner_state > 70) {
            if (owner_state < 150) {
                // Accepted mode-one owner action window.
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }

    if (effect_200_count > 0) {
        int count = effect_200_count;
        do {
            emit_fighter_effect_433cc0(
                200,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        } while (--count != 0);
    }
    if (effect_201_count > 0) {
        int count = effect_201_count;
        do {
            emit_fighter_effect_433cc0(
                201,
                position_x,
                position_y,
                static_cast<unsigned char>(facing),
                1);
        } while (--count != 0);
    }
    return 1;
}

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

void CharacterObject::set_secondary_animation_runtime_flags(
    unsigned char render_enabled, unsigned char update_step)
{
    SecondaryAnimationRenderRuntimeView *const renderer = secondary_renderer;
    if (renderer)
        renderer->set_runtime_flags(render_enabled, update_step);
}

void CharacterObject::release_secondary_animation_renderer()
{
    if (secondary_renderer) {
        delete secondary_renderer;
        secondary_renderer = 0;
    }
}
