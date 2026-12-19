#include "characters/RosterObjectPools.hpp"
#include "characters/aya/AyaObject.hpp"
#include "characters/Character.hpp"
#include "characters/RosterFighters.hpp"

using namespace th105;

namespace th105 {

int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32(void);
extern int g_battle_difficulty;
float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

// Call view for 0x0064CCB0: it forwards ordinary four-byte x86 slots;
// Aya manager 0x00618470 consumes facing and draw_layer as low bytes.
// This local view does not establish the original C++ wrapper declaration.
class AyaObjectSpawnCallView {
public:
    void *spawn_unparented_related_object(
        int action_id, float x, float y, signed char facing,
        unsigned char draw_layer, const unsigned *copied_words,
        int copied_word_count);
};

// The same callable with four-byte facing and layer slots. Aya's direct
// spawns reach 0x0064CCB0 through this signature: with the shared byte
// signature one x87 operand order in action 817 flips.
class AyaObjectSpawnWordCallView {
public:
    void *spawn_unparented_related_object(
        int action_id, float x, float y, int facing,
        int draw_layer, const unsigned *copied_words,
        int copied_word_count);
};

class AyaFighterEffectCallView {
public:
    void emit_effect(
        int effect_code, float x, float y,
        unsigned char direction, int trailing_value);
};

// Complete semantic source probe for AyaObject RTTI primary-vtable +0x28
// update root @ 0x0061A290. Canonical exactness remains a whole-function gate.

} // namespace th105

void AyaObject::update_slot_28()
{
    float payload[3];
    float scale;
    switch (current_action) {
    case 800:
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 5)) {
                retire();
                return;
            }
            advance_phase_counter_conditional(1);
            if (attack_state.collision_result || sequence_time >= 60) {
                next_sequence_block();
                return;
            }
            if ((position_x > 1380.0f
                || position_x < -100.0f
                || position_y > 1000.0f
                || position_y < -160.0f)) {
                retire();
                return;
            }
        }
        if (sequence_index == 1) {
            scale = static_cast<float>(scale_x + 0.05f);
            scale_x = scale;
            scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
        }
        set_velocity_polar(spawn_params[0], spawn_params[1]);
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 801: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 3, 7)) {
                retire();
                return;
            }
            if (!(sequence_time % 2)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 2.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    801, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6 && ++graze_count < 5) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                next_sequence_block();
                return;
            }
            spawn_params[0] = static_cast<float>(spawn_params[0] + spawn_params[1]);
            set_velocity_polar(spawn_params[0], 40.0f);
            rotation_z = spawn_params[0];
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            scale_x = static_cast<float>(
                scale_x + static_cast<double>(0.1f));
            scale_y = static_cast<float>(
                scale_y + static_cast<double>(0.1f));
            if (color_alpha < 5) {
                retire();
                return;
            }
            color_alpha -= 5;
        }
        if (sequence_index == 2) {
            if (color_alpha < 20) {
                retire();
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;
    }

    case 804:
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 3, 10)) {
                retire();
                return;
            }
        }
        if (sequence_index == 0) {
            if (attack_state.collision_result == 6 && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                next_sequence_block();
                return;
            }
            if ((position_x > 1380.0f
                || position_x < -100.0f
                || position_y > 1000.0f
                || position_y < -160.0f)) {
                retire();
                return;
            }
            if (sequence_time > 60) {
                next_sequence_block();
                return;
            }
        }
        set_velocity_polar(spawn_params[0], spawn_params[1]);
        spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
        if (spawn_params[1] < 1.0f)
            spawn_params[1] = 1.0f;
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 807: {
        if (attack_state.collision_result == 5
            || (!sequence_index
                && reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 10))) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (attack_state.collision_result == 6 && ++graze_count < 5) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                select_sequence(2);
                return;
            }
            if (!(sequence_time % 5)) {
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = 1.0f;
                reinterpret_cast<Character *>(owner_character)
                    ->spawn_owned_object_via_manager(
                        807, position_x, position_y,
                        facing, 1,
                        reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        if (sequence_index == 1) {
            if (color_alpha <= 15) {
                retire();
                return;
            }
            double const next_angle = rotation_z + 10.0;
            color_alpha -= 15;
            rotation_z = static_cast<float>(next_angle);
            scale_x = static_cast<float>(
                scale_x + 0.05000000074505806);
            scale_y = static_cast<float>(
                scale_y + 0.05000000074505806);
        }
        if (sequence_index == 0) {
            velocity_x =
                static_cast<float>(velocity_x - 0.6000000238418579);
            rotation_z =
                static_cast<float>(rotation_z + 40.0);
        }
        if (sequence_index == 2) {
            velocity_x =
                static_cast<float>(velocity_x * 0.8999999761581421);
        }
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;
    }

    case 810: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index < 3
            && reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 5, 10)) {
            retire();
            return;
        }
        short const sequence = sequence_index;
        if (sequence == 0 || sequence == 2) {
            if (attack_state.collision_result == 6 && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                select_sequence(3);
                return;
            }
            if ((position_x > 1380.0f
                || position_x < -100.0
                || position_y > 1000.0
                || position_y < -160.0f)) {
                retire();
                return;
            }
            double object_y;
            if (frame_timer > 60
                || (sequence == 2
                    && (!static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))
                        || (object_y = position_y,
                            stage_surface_height_at_x(this) > object_y)))) {
                select_sequence(3);
                return;
            }
        }
        if (sequence_index == 1) {
            if (attack_state.collision_result == 6 && ++graze_count < 20) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                select_sequence(2);
                return;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                position_y = stage_surface_height_at_x(this);
                spawn_params[0] = 0.0f;
                spawn_params[1] = 6.0f;
                rotation_z = spawn_params[0];
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 3.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    810, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (position_x > 1380.0f
                || position_x < -100.0f
                || position_y > 1000.0f) {
                retire();
                return;
            }
            if (frame_timer > 60 || attack_state.collision_result)
                select_sequence(2);
        }
        if (sequence_index == 3) {
            scale = static_cast<float>(
                scale_x + 0.05000000074505806);
            scale_x = scale;
            scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
        }
        set_velocity_polar(spawn_params[0], spawn_params[1]);
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 811: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 7)) {
                retire();
                return;
            }
            if (!(sequence_time % 3)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 2.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    811, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6 && ++graze_count < 15) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result)
                next_sequence_block();
            spawn_params[0] = static_cast<float>(spawn_params[0] - 1.0);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 15.0f)
                spawn_params[1] = 15.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = spawn_params[0];
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            scale_x = static_cast<float>(
                scale_x + static_cast<double>(0.1f));
            scale_y = static_cast<float>(
                scale_y + static_cast<double>(0.1f));
            if (color_alpha < 5) {
                retire();
                return;
            }
            color_alpha -= 5;
        }
        if (sequence_index == 2) {
            if (color_alpha < 20) {
                retire();
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;
    }

    case 812: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        switch (sequence_index) { case 1: {
            if (color_alpha < 20) {
                retire();
                return;
            }
            color_alpha -= 20;
            position_x = static_cast<float>(
                static_cast<double>(position_x)
                + 8 * static_cast<signed char>(facing));
            rotation_z = static_cast<float>(
                rotation_z + 10.0);
            scale = static_cast<float>(
                scale_x + 0.1f);
            scale_x = scale;
            scale_y = scale;
        } break; case 2: {
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 0.5f)
                spawn_params[1] = 0.5f;
            bool const negative_counter = sequence_time < 0;
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y = static_cast<float>(
                position_y + velocity_y * 0.25);
            rotation_z = static_cast<float>(
                rotation_z + work_float_1);
            scale = static_cast<float>(
                scale_x + 0.02f);
            scale_x = scale;
            scale_y = scale;
            if (!negative_counter) {
                if (color_alpha <= 5) {
                    retire();
                    return;
                }
                color_alpha -= 5;
            }
        } break; case 0: {
            if (!frame_index
                && reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 4)) {
                retire();
                return;
            }
            if (attack_state.collision_result == 6 && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            work_short_0 += 10;
            if (work_short_0 > 90)
                work_short_0 = 90;
            spawn_params[0] = static_cast<float>(spawn_params[0] + 5.0);
            work_float_2 = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(work_short_0))
                * spawn_params[1]);
            position_x = static_cast<float>(
                lookup_orientation_cosine_quantized_abs(static_cast<float>(
                    static_cast<double>(spawn_params[0])
                    * static_cast<signed char>(facing)))
                * work_float_2 + work_float_0);
            position_y = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(
                    static_cast<double>(spawn_params[0])
                    * static_cast<signed char>(facing)))
                * work_float_2 + work_float_1);
            rotation_z = static_cast<float>(
                -spawn_params[0]
                - 90 * static_cast<signed char>(facing));
            work_float_0 = static_cast<float>(
                static_cast<double>(work_float_0)
                + 8 * static_cast<signed char>(facing));
        } break; }
        if (position_x > 1580.0f
            || position_x < -300.0f
            || position_y > 1200.0f
            || position_y < -300.0f) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 815: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        ::Aya *const owner = owner_character;
        if (owner->current_action < 520
            || owner->current_action > 524) {
            if (sequence_index <= 1) {
                select_sequence(2);
                return;
            }
        } else if (owner->sequence_index > 1
            && sequence_index <= 1) {
            select_sequence(2);
            return;
        }
        if (sequence_index < 2) {
            if (owner->current_action == 520) {
                position_x = owner->position_x;
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
            if (owner->current_action == 521) {
                position_x = owner->position_x;
                position_y = static_cast<float>(static_cast<double>(owner->position_y) + 90.0);
            }
            if (owner->current_action == 522) {
                position_x = owner->position_x;
                position_y = static_cast<float>(static_cast<double>(owner->position_y) + 90.0);
            }
            if (owner->current_action == 523) {
                position_x = owner->position_x;
                position_y = static_cast<float>(static_cast<double>(owner->position_y) + 90.0);
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 816: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        ::Aya *const owner = owner_character;
        if (owner->current_action >= 525
            && owner->current_action <= 529) {
            if (sequence_index < 2) {
                if (owner->current_action == 529) {
                    short const owner_sequence = owner->sequence_index;
                    if (owner_sequence >= 16 || owner_sequence == 0) {
                        select_sequence(2);
                        return;
                    }
                } else if (owner->sequence_index >= 3) {
                    select_sequence(2);
                    return;
                }
            }
        } else if (sequence_index < 2) {
            select_sequence(2);
            return;
        }
        if (sequence_index < 2) {
            if (owner->current_action >= 525
                && owner->current_action <= 528) {
                position_x = owner->position_x;
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
            if (owner->current_action == 529) {
                position_x = owner->position_x;
                position_y = owner->position_y + spawn_params[1];
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 817: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        switch (sequence_index) { case 0: {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 4, 3)) {
                retire();
                return;
            }
            if (!(sequence_time % 2)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 2.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    817, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6 && ++graze_count < 10) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            advance_phase_counter_conditional(3);
            if (sequence_time >= 10)
                attack_state.remaining_hits = 0;
            if (!attack_state.remaining_hits) {
                spawn_params[1] = static_cast<float>(
                    spawn_params[1] * 0.8500000238418579);
                if (color_alpha < 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
            }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        } break; case 1: {
            unsigned char const current_alpha = color_alpha;
            scale = static_cast<float>(
                scale_x + 0.1f);
            scale_x = scale;
            scale_y = scale;
            rotation_z = static_cast<float>(
                rotation_z + 10.0);
            if (current_alpha < 15) {
                retire();
                return;
            }
            color_alpha = static_cast<unsigned char>(current_alpha - 15);
        } break; case 2: {
            unsigned char const current_alpha = color_alpha;
            rotation_z += work_float_0;
            work_float_0 = static_cast<float>(work_float_0 * 0.949999988079071);
            scale = static_cast<float>(
                scale_x + 0.1f);
            scale_x = scale;
            scale_y = scale;
            if (current_alpha < 20) {
                retire();
                return;
            }
            color_alpha = static_cast<unsigned char>(current_alpha - 20);
        } break; }
    }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;

    case 820: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index == 0 || sequence_index == 4) {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 5, 10)) {
                retire();
                return;
            }
        }
        if (sequence_index == 0) {
            ::Aya *const owner = owner_character;
            rotation_z = static_cast<float>(
                rotation_z + 10.0);
            position_x = owner->position_x;
            position_y = owner->position_y;
            if (!(sequence_time % 5)) {
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = static_cast<float>((mt19937_next_u32() & 1u) + 2.0f);
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    820, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            ::Aya *const current_owner = owner_character;
            if (current_owner->current_action != 540
                || current_owner->sequence_index > 1)
                next_sequence_block();
        }

        if (sequence_index == 1) {
            unsigned char const current_alpha = color_alpha;
            rotation_z = static_cast<float>(
                rotation_z + 10.0);
            scale = static_cast<float>(
                scale_x + 0.2f);
            scale_x = scale;
            scale_y = scale;
            if (current_alpha <= 15) {
                retire();
                return;
            }
            color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 2 || sequence_index == 3) {
            rotation_z = static_cast<float>(
                rotation_z + 30.0);
            scale = static_cast<float>(
                scale_x + work_float_0);
            scale_x = scale;
            work_float_0 = static_cast<float>(work_float_0 - 0.05000000074505806);
            if (work_float_0 < 0.0099999998f)
                work_float_0 = 0.0099999998f;
            unsigned char const current_alpha = color_alpha;
            scale_y = scale_x;
            if (current_alpha <= 15) {
                retire();
                return;
            }
            color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 4 || sequence_index == 6) {
            if (attack_state.collision_result == 6 && ++graze_count < 20) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            double object_y;
            if (frame_timer > 30
                || attack_state.collision_result
                || (object_y = position_y,
                    stage_surface_height_at_x(this) >= object_y)) {
                select_sequence(5);
                return;
            }
            if (position_x > 1380.0f
                || position_x < -100.0f
                || position_y > 1000.0f) {
                retire();
                return;
            }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 5) {
            scale = static_cast<float>(
                scale_x + 0.05000000074505806);
            scale_x = scale;
            scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 6) {
            retire();
        }
        return;
    }

    case 821: {
        if (attack_state.collision_result == 5) { retire(); return; }
        if (sequence_index == 0) {
            work_short_0 += 6;
            if (work_short_0 >= 90) work_short_0 = 90;
            work_float_0 = static_cast<float>(work_float_0 + 0.05000000074505806);
            scale = static_cast<float>(lookup_orientation_sine(work_short_0) + 1.0 + work_float_0);
            scale_x = scale;
            scale_y = scale;
        }
        if (sequence_index == 1) {
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 0.5f) spawn_params[1] = 0.5f;
            bool const negative_counter = sequence_time < 0;
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y = static_cast<float>(position_y + velocity_y * 0.25);
            rotation_z = static_cast<float>(rotation_z + work_float_1);
            scale = static_cast<float>(scale_x + 0.02f);
            scale_x = scale; scale_y = scale;
            if (!negative_counter) { if (color_alpha <= 5) { retire(); return; } color_alpha -= 5; }
        }
        if (sequence_index == 2) {
            ::Aya *const owner = owner_character;
            short const owner_action = owner->current_action;
            short const owner_sequence = owner->sequence_index;
            if (owner_action != 545 || owner_sequence == 2) { retire(); return; }
            position_x = static_cast<float>(static_cast<double>(owner->position_x) + 20 * static_cast<signed char>(facing));
            position_y = owner->position_y;
        }
        if (sequence_index == 3) {
            velocity_x = static_cast<float>(velocity_x - 0.5);
            if (velocity_x < 10.0f) velocity_x = 10.0f;
            if (attack_state.collision_result == 5 || position_x > 1480.0f || position_x < -200.0f || reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 2, 5)) { retire(); return; }
            if (attack_state.collision_result == 6 && ++graze_count < 20) { ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            double object_y;
            if (attack_state.collision_result
                || sequence_time >= 90
                || !static_cast<unsigned char>(is_y_at_or_below_stage_surface(this))
                || (object_y = position_y,
                    stage_surface_height_at_x(this) > object_y)) {
                attack_state.remaining_hits = 0; next_sequence_block(); return;
            } else {
                position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            }
        }
        if (sequence_index == 4) {
            position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        }
        if (sequence_index == 5) {
            unsigned char const current_alpha = color_alpha;
            scale = static_cast<float>(scale_x + 0.2f);
            scale_x = scale; scale_y = scale;
            rotation_z = static_cast<float>(rotation_z + 15.0);
            if (current_alpha <= 20) { retire(); return; }
            color_alpha = static_cast<unsigned char>(current_alpha - 20);
        }
        if (sequence_index == 6) {
            unsigned char const current_alpha = color_alpha;
            scale = static_cast<float>(scale_x + 0.15f);
            scale_x = scale; scale_y = scale;
            rotation_z = static_cast<float>(rotation_z + 25.0);
            if (current_alpha <= 10) { retire(); return; }
            color_alpha = static_cast<unsigned char>(current_alpha - 10);
        }
        if (advance_frame_and_dispatch()) retire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) retire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 5) retire();
        return;
    }

    case 822: {
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        switch (sequence_index) { case 0: {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 4, 3)) {
                retire();
                return;
            }
            if (!(sequence_time % 2)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 2.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    822, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (!attack_state.remaining_hits) {
                spawn_params[1] = static_cast<float>(
                    spawn_params[1] * 0.8500000238418579);
                if (color_alpha < 10) {
                    retire();
                    return;
                }
                color_alpha -= 10;
            }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (position_x > 1480.0f
                || position_x < -200.0f
                || position_y > 1480.0f
                || position_y < -400.0f) {
                retire();
                return;
            }
        } break; case 1: {
            unsigned char const current_alpha = color_alpha;
            scale = static_cast<float>(
                scale_x + 0.1f);
            scale_x = scale;
            scale_y = scale;
            rotation_z = static_cast<float>(
                rotation_z + 10.0);
            if (current_alpha < 15) {
                retire();
                return;
            }
            color_alpha = static_cast<unsigned char>(current_alpha - 15);
        } break; case 2: {
            unsigned char const current_alpha = color_alpha;
            rotation_z += work_float_0;
            work_float_0 = static_cast<float>(work_float_0 * 0.949999988079071);
            scale = static_cast<float>(
                scale_x + 0.1f);
            scale_x = scale;
            scale_y = scale;
            if (current_alpha < 20) {
                retire();
                return;
            }
            color_alpha = static_cast<unsigned char>(current_alpha - 20);
        } break; }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;
    }

    case 825:
        if (attack_state.collision_result == 5) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            velocity_x = static_cast<float>(
                (static_cast<double>(spawn_params[0] - position_x) / 1280.0)
                * 40.0 * static_cast<double>(facing));
            velocity_y = static_cast<float>(
                (static_cast<double>(spawn_params[1] - position_y) / 1280.0) * 40.0);
            if (attack_state.health < 0) {
                select_sequence(2);
                velocity_x = 0.0f;
                velocity_y = 0.0f;
                return;
            }
            if (sequence_time >= 120) {
                next_sequence_block();
                velocity_x = 30.0f;
                velocity_y = -30.0f;
                return;
            }
            break;
        case 1:
            if (attack_state.health < 0 || sequence_time >= 15
                || static_cast<signed char>(attack_state.remaining_hits) <= 0) {
                select_sequence(2);
                velocity_x =
                    static_cast<float>(velocity_x * 0.1f);
                velocity_y =
                    static_cast<float>(velocity_y * 0.1f);
                return;
            }
            break;
        case 2:
            velocity_y =
                static_cast<float>(velocity_y + 0.5);
            velocity_x =
                static_cast<float>(velocity_x + 0.25);
            if (position_x > 1380.0f
                || position_x < -100.0f
                || position_y > 1000.0f
                || position_y < -200.0f) {
                retire();
                return;
            }
            break;
        default:
            break;
        }
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 826: {
        short const sequence = sequence_index;
        if (sequence == 0) {
            ::Aya *const owner = owner_character;
            if (owner->current_action != 565
                && owner->current_action != 567) {
                if (owner->current_action >= 50
                    && owner->current_action <= 149) { retire(); return; }
                if (owner->current_action >= 500
                    && owner->current_action <= 700) { retire(); return; }
            } else {
                short const owner_frame = owner->frame_index;
                short const owner_sequence = owner->sequence_index;
                if (!owner_frame && !owner_sequence) { retire(); return; }
            }
            if (!attack_state.remaining_hits) { retire(); return; }
            double owner_y = owner->position_y;
            if (stage_surface_height_at_x(this) >= owner_y
                && spawn_params[0] == 1.0f) { retire(); return; }
            owner_y = owner_character->position_y;
            if (stage_surface_height_at_x(this) < owner_y
                && spawn_params[0] == 0.0f) { retire(); return; }
            ::Aya *const position_owner = owner_character;
            position_x = position_owner->position_x;
            position_y = static_cast<float>(static_cast<double>(position_owner->position_y) + 100.0);
            payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[2] = 1.0f;
            if (!(sequence_time % 20)) {
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    861, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6) {
                if (++graze_count >= 5) { retire(); return; }
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                if (++work_short_0 >= 6) { work_short_0 = 0; attack_state.collision_result = 0; }
            }
        }
        if (sequence_index == 1) {
            ::Aya *const owner = owner_character;
            position_x = owner->position_x;
            double const owner_y = owner->position_y;
            color_alpha -= 10;
            position_y = static_cast<float>(owner_y + 100.0);
            scale_x = static_cast<float>(scale_x + work_float_0);
            scale_y = scale_x;
            rotation_z = static_cast<float>(rotation_z + 20.0);
            work_float_0 = static_cast<float>(work_float_0 - 0.03f);
            if (work_float_0 < 0.0099999998f) work_float_0 = 0.0099999998f;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 850: {
        if (sequence_index < 2) {
            velocity_x = static_cast<float>(velocity_x - 0.4000000059604645);
            if (velocity_x < 1.0f)
                velocity_x = 1.0f;
            if (!(sequence_time % 10)) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129, position_x, position_y,
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time % 10 == 5) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129, position_x, position_y,
                    static_cast<unsigned char>(-facing), 1);
            }
        } else {
            velocity_x = static_cast<float>(velocity_x - 0.2f);
            if (velocity_x < 0.0f)
                velocity_x = 0.0f;
        }
        if (sequence_index == 1) {
            if (attack_state.collision_result == 6) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                if (++work_short_0 >= 6) {
                    attack_state.remaining_hits = 1;
                    attack_state.collision_result = 0;
                    work_short_0 = 0;
                }
            }
            if (sequence_time > 90)
                next_sequence_block();
        }
        position_x +=
            static_cast<float>(facing) * velocity_x;
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 851: {
        if (sequence_index < 2) {
            ::Aya *const owner = owner_character;
            position_x = owner->position_x;
            position_y = owner->position_y;
            if (!(sequence_time % 10)) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129,
                    position_x
                        - 100 * static_cast<signed char>(facing),
                    position_y,
                    static_cast<unsigned char>(facing), 1);
            }
            if (sequence_time % 10 == 5) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129,
                    position_x
                        + 100 * static_cast<signed char>(facing),
                    position_y,
                    static_cast<unsigned char>(-facing), 1);
            }
        }
        if (sequence_index == 1) {
            if (attack_state.collision_result == 6) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (!(sequence_time % 5)) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
            }
            ::Aya *const owner = owner_character;
            if (owner->current_action != 601) {
                next_sequence_block();
                return;
            }
            if (owner->sequence_index > 1) {
                next_sequence_block();
                return;
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 852: {
        short const sequence = sequence_index;
        if (sequence == 0) {
            if (!(sequence_time % 12)) {
                payload[0] = static_cast<float>(20.0f - static_cast<unsigned>(selector_random_roll(40)));
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(10)) + 50.0f);
                payload[2] = 2.0f;
                if (facing == 1) {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, -100.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, 1380.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        static_cast<unsigned char>(facing),
                        1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
            if (!(sequence_time % 40)) {
                payload[0] = static_cast<float>(15.0f - static_cast<unsigned>(selector_random_roll(30)));
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(10)) + 35.0f);
                payload[2] = 3.0f;
                if (facing == 1) {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, -100.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, 1380.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        static_cast<unsigned char>(facing),
                        1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
            if (!(sequence_time % 15)) {
                payload[0] = 0.0f;
                payload[1] = 0.0f;
                payload[2] = 1.0f;
                if (facing == 1) {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, static_cast<float>(-400.0f - static_cast<unsigned>(selector_random_roll(128))),
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) - 180u),
                        1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, static_cast<float>(static_cast<unsigned>(selector_random_roll(128)) + 1680.0f),
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) - 180u),
                        static_cast<unsigned char>(facing),
                        1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
            if (sequence_time < 240) {
                work_float_1 = static_cast<float>(work_float_1 + 0.5);
                if (work_float_1 > 7.0f) work_float_1 = 7.0f;
            } else {
                work_float_1 = static_cast<float>(work_float_1 - 0.5);
                if (work_float_1 < 0.0f) work_float_1 = 0.0f;
            }
            if (sequence_time == 240) { retire(); return; }
            if (attack_state.opponent->attack_state.health <= 0) { retire(); return; }
            ::Aya *const owner = owner_character;
            if (owner->attack_state.health <= 0) { retire(); return; }
            if (facing == -1) {
                owner->corner_pushback =
                    static_cast<float>(static_cast<double>(owner->attack_state.opponent->facing) * (-work_float_1));
            } else {
                owner->corner_pushback =
                    static_cast<float>(static_cast<double>(owner->attack_state.opponent->facing) * work_float_1);
            }
        }
        if (sequence_index == 1) {
            set_velocity_polar(-10.0f, 100.0f);
            rotation_z = -10.0f;
            if ((facing == 1 && position_x > 1880.0f) || (facing == -1 && position_x < -600.0f)) { retire(); return; }
        }
        if (sequence_index == 2) {
            rotation_z = static_cast<float>(rotation_z + work_float_0);
            if (sequence_time == 120) { retire(); return; }
        }
        if (sequence_index == 3) {
            rotation_z = static_cast<float>(rotation_z + work_float_0);
            if (sequence_time == 120) { retire(); return; }
        }
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch()) retire();
        return;
    }

    case 853: {
        if (attack_state.collision_result == 5) { retire(); return; }
        if (sequence_index == 0) {
            ::Aya *const owner = owner_character;
            rotation_z = static_cast<float>(rotation_z + 10.0);
            position_x = owner->position_x;
            position_y = owner->position_y;
            if (!(sequence_time % 5)) {
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = static_cast<float>((mt19937_next_u32() & 1u) + 2.0f);
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(853, position_x, position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            ::Aya *const current_owner = owner_character;
            if (current_owner->current_action != 603
                || current_owner->sequence_index > 1)
                next_sequence_block();
        }
        if (sequence_index == 1) {
            unsigned char const current_alpha = color_alpha;
            rotation_z = static_cast<float>(rotation_z + 10.0);
            scale = static_cast<float>(scale_x + 0.3f);
            scale_x = scale; scale_y = scale;
            if (current_alpha <= 15) { retire(); return; } color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 2 || sequence_index == 3) {
            rotation_z = static_cast<float>(rotation_z + 30.0);
            scale_x = static_cast<float>(scale_x + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 - 0.05000000074505806);
            if (work_float_0 < 0.0099999998f) work_float_0 = 0.0099999998f;
            unsigned char const current_alpha = color_alpha;
            scale_y = scale_x;
            if (current_alpha <= 15) { retire(); return; }
            color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 4) {
            if (attack_state.collision_result == 6 && ++graze_count < 20) { ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            advance_phase_counter_conditional(3);
            double object_y;
            if (sequence_time > 60
                || attack_state.collision_result
                || (object_y = position_y,
                    stage_surface_height_at_x(this) >= object_y)) { select_sequence(5); return; }
            if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f) { retire(); return; }
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 5) {
            scale = static_cast<float>(scale_x + 0.05000000074505806);
            scale_x = scale; scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 6) {
            if (attack_state.collision_result == 6 && ++graze_count < 5) { ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            double object_y;
            if (sequence_time > 60
                || attack_state.collision_result
                || (object_y = position_y,
                    stage_surface_height_at_x(this) >= object_y)) {
                select_sequence(7);
                return;
            } else {
                if (position_x > 1380.0f
                    || position_x < -100.0f
                    || position_y > 1000.0f
                    || (object_y = position_y,
                        stage_surface_height_at_x(this) >= object_y)) { retire(); return; }
                position_x +=
                    static_cast<float>(facing) * velocity_x;
                position_y += velocity_y;
            }
        }
        if (sequence_index == 7) {
            scale = static_cast<float>(scale_x + 0.05000000074505806);
            scale_x = scale; scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 8) {
            scale_x = static_cast<float>(scale_x + 0.2f);
            scale_y = static_cast<float>(scale_y + 0.1f);
        }
        if (advance_frame_and_dispatch()) retire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 6) { retire(); return; }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 7) { retire(); return; }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 8) retire();
        return;
    }

    case 854: {
        if (sequence_index == 0) {
            if (!(sequence_time % 2)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 2.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    854, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6) {
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result)
                next_sequence_block();
            spawn_params[0] = static_cast<float>(spawn_params[0] + spawn_params[1]);
            set_velocity_polar(spawn_params[0], 40.0f);
            rotation_z = spawn_params[0];
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
        }
        if (sequence_index == 1) {
            unsigned char const prior_alpha = color_alpha;
            scale_x = static_cast<float>(
                scale_x + 0.1f);
            scale_y = static_cast<float>(
                scale_y + 0.1f);
            if (prior_alpha < 5) {
                retire();
                return;
            }
            color_alpha = prior_alpha - 5;
        }
        if (sequence_index == 2) {
            if (color_alpha < 20) {
                retire();
                return;
            }
            color_alpha -= 20;
        }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;
    }

    case 855:
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                emit_effect(
                    127, position_x, 0.0f,
                    static_cast<unsigned char>(facing), -1);
            }
            if (attack_state.collision_result == 6) {
                ++graze_count;
                ++attack_state.remaining_hits;
                attack_state.collision_result = 0;
            }
            if (attack_state.collision_result) {
                ++work_short_0;
                velocity_x = 0.0f;
                if (work_short_0 > 3) {
                    attack_state.collision_result = 0;
                    velocity_x = 30.0f;
                    work_short_0 = 0;
                }
            }
            if (static_cast<signed char>(attack_state.remaining_hits) <= 0) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            attack_state.remaining_hits = 0;
            scale_y =
                static_cast<float>(scale_y * 0.8999999761581421);
            scale_x =
                static_cast<float>(scale_x + 0.2f);
        }
        if (position_x < -300.0f
            || position_x >= 1680.0f) {
            retire();
            return;
        }
        position_x +=
            static_cast<float>(facing) * velocity_x;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 856:
        switch (sequence_index) {
        case 0:
            velocity_x = 60.0f;
            velocity_y = 16.0f;
            position_x = static_cast<float>(
                static_cast<double>(facing) * 60.0
                + position_x);
            position_y = static_cast<float>(
                position_y + 16.0);
            if (position_x > 1380.0f
                || position_x < -100.0f) {
                retire();
                return;
            }
            break;

        case 1:
            set_velocity_polar(
                spawn_params[0], spawn_params[1]);
            position_x = static_cast<float>(
                static_cast<double>(facing)
                    * velocity_x
                + position_x);
            position_y = static_cast<float>(
                position_y + velocity_y);
            if (position_x > 1480.0f
                || position_x < -200.0f) {
                retire();
                return;
            }
            break;

        case 2:
        case 3:
            set_velocity_polar(
                spawn_params[0], spawn_params[1]);
            position_x = static_cast<float>(
                static_cast<double>(facing)
                    * velocity_x
                + position_x);
            position_y = static_cast<float>(
                position_y + velocity_y);
            if (position_x > 2080.0f
                || position_x < -800.0f) {
                retire();
                return;
            }
            break;

        case 4:
            if (sequence_time >= 5) {
                retire();
                return;
            }
            break;

        case 5: {
            set_velocity_polar(
                spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(
                spawn_params[1] * 0.8999999761581421);
            unsigned char const alpha = color_alpha;
            scale_x = static_cast<float>(
                scale_x - 0.004999999888241291);
            if (alpha < 5) {
                retire();
                return;
            }
            color_alpha = color_alpha - 5;
            position_x = static_cast<float>(
                static_cast<double>(facing)
                    * velocity_x
                + position_x);
            position_y = static_cast<float>(
                position_y + velocity_y);
            break;
        }

        default:
            break;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 861: {
        short const sequence = sequence_index;
        if (sequence == 0) {
            ::Aya *const owner = owner_character;
            if (owner->current_action >= 50
                && owner->current_action <= 149) {
                retire();
                return;
            }
            if (!attack_state.remaining_hits) {
                retire();
                return;
            }
            double owner_y = owner->position_y;
            if (stage_surface_height_at_x(this) >= owner_y
                && spawn_params[0] == 1.0f) {
                retire();
                return;
            }
            owner_y = owner_character->position_y;
            if (stage_surface_height_at_x(this) < owner_y
                && spawn_params[0] == 0.0f) {
                retire();
                return;
            }
            ::Aya *const position_owner = owner_character;
            position_x = position_owner->position_x;
            position_y = static_cast<float>(
                static_cast<double>(position_owner->position_y) + 100.0);
            payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[2] = 1.0f;
            if (!(sequence_time % 15)) {
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    861, position_x, position_y,
                    static_cast<unsigned char>(facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result) {
                if (++work_short_0 >= 6) {
                    attack_state.collision_result = 0;
                    work_short_0 = 0;
                }
            }
        }
        if (sequence_index == 1) {
            ::Aya *const owner = owner_character;
            position_x = owner->position_x;
            double const owner_y = owner->position_y;
            color_alpha -= 10;
            position_y = static_cast<float>(owner_y + 100.0);
            scale_x = static_cast<float>(scale_x + work_float_0);
            scale_y = scale_x;
            rotation_z = static_cast<float>(rotation_z + 20.0);
            work_float_0 = static_cast<float>(work_float_0 - 0.03f);
            if (work_float_0 < 0.0099999998f)
                work_float_0 = 0.0099999998f;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 862: {
        ::Aya *const owner = owner_character;
        short const owner_action = owner->current_action;
        if (owner_action != 612 && owner_action != 662) {
            if (sequence_index <= 1) {
                select_sequence(2);
                return;
            }
        } else if (owner->sequence_index > 1
            && sequence_index <= 1) {
            select_sequence(2);
            return;
        }
        if (sequence_index < 2) {
            if (owner_action == 612) {
                position_x = owner->position_x;
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
            if (owner->current_action == 662) {
                position_x = owner->position_x;
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 3) {
            retire();
        }
        return;
    }

    case 900: {
        switch (sequence_index) {
        case 0: {
            ::Aya *const owner = owner_character;
            short const owner_action = owner->current_action;
            if (owner_action != 710) { retire(); return; }
            short const owner_sequence = owner->sequence_index;
            if (owner_sequence != 1 && owner_sequence != 2) { retire(); return; }
            if (!owner->attack_state.hit_stop)
                position_x = static_cast<float>(static_cast<double>(spawn_params[1]) * facing + position_x);
            owner->position_x = position_x;
            owner_character->position_y = position_y;
            if (position_x > 0.0f && position_x < 1280.0f && owner_character->sequence_index == 2)
                reinterpret_cast<::AyaObject *>(owner_character)->select_sequence(1);
            if (((position_x >= 1280.0f && facing == 1) || (position_x <= 0.0f && facing == -1)) && !work_short_0) {
            switch (g_battle_difficulty) {
            case 3: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 120.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 6.0f); break; }
            case 2: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 140.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 5.0f); break; }
            case 1: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 150.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 4.0f); break; }
            case 0: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 170.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, position_x, static_cast<float>(position_y + 100.0), static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 2.0f); break; }
            default: break;
            }
                if (owner_character->sequence_index == 1)
                    reinterpret_cast<::AyaObject *>(owner_character)->next_sequence_block();
                work_short_0 = 1;
            }
            if (!(position_x >= 2000.0f || position_x <= -720.0f)) goto aya900_advance;
            // 61DC18..61DC64 reloads owner after each state publication.
            if (!owner_character->work_short_0) {
                owner_character->work_short_0 = 1;
                if (g_battle_difficulty == 0 || g_battle_difficulty == 1)
                    owner_character->work_short_0 = 3;
            }
            if (owner_character->work_short_0 == 2)
                owner_character->work_short_0 = 3;
            retire(); return;
        }
        case 1:
        case 2:
            if (!parent_object) { retire(); return; }
            position_x = parent_object->position_x;
            position_y = static_cast<float>(static_cast<double>(parent_object->position_y) + 100.0);
        // Target 61DC9E shares this tail from the other sequence paths.
aya900_advance:
            if (advance_frame_and_dispatch()) retire();
            if (!sequence_time && !frame_timer && !frame_index && sequence_index == 5) retire();
            return;
        case 3:
            advance_phase_counter_conditional(2);
            if (attack_state.collision_result == 6 && ++graze_count < 5) { ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            if (attack_state.collision_result || owner_character->attack_state.health <= 0) { next_sequence_block(); return; }
            if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f || position_y < -160.0f) { retire(); return; }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            goto aya900_advance;
        case 4: {
            scale = static_cast<float>(scale_x + 0.05000000074505806);
            scale_x = scale;
            scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            goto aya900_advance;
        }
        case 5: {
            owner_character->position_x = position_x; owner_character->position_y = position_y;
            position_x = static_cast<float>(static_cast<double>(facing) * velocity_x + position_x);
            position_y = static_cast<float>(position_y - velocity_y);
            velocity_x = static_cast<float>(velocity_x - 0.75); if (velocity_x < 10.0f) velocity_x = 10.0f;
            if (sequence_time >= 20) { owner_character->work_short_0 = 1; retire(); return; }
            goto aya900_advance;
        }
        default: goto aya900_advance;
        }
    }

    case 901: {
        if (attack_state.collision_result == 5) { retire(); return; }
        switch (sequence_index) {
        case 0:
            if (!(sequence_time % 10)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 1.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(901, position_x, position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            spawn_params[0] = static_cast<float>(work_float_0 + work_float_1 - 90.0);
            work_float_1 = static_cast<float>(work_float_1 - 2.0);
            if (work_float_1 < 0.0f) work_float_1 = 0.0f;
            if (attack_state.collision_result == 6 && ++graze_count < 5) { ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            advance_phase_counter_conditional(5);
            if (attack_state.collision_result || owner_character->attack_state.health <= 0) { next_sequence_block(); return; }
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 5.0f) spawn_params[1] = 5.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = spawn_params[0];
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (work_float_1 == 0.0f && ++work_short_0 >= 300) {
                if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f || position_y < -160.0f) { retire(); return; }
            }
            break;
        case 1:
            if (color_alpha < 20) { retire(); return; }
            color_alpha -= 20;
            break;
        case 2: {
            unsigned char const previous_alpha = color_alpha;
            scale_x = static_cast<float>(scale_x + 0.1f);
            scale_y = static_cast<float>(scale_y + 0.1f);
            if (previous_alpha < 5) { retire(); return; }
            color_alpha = static_cast<unsigned char>(previous_alpha - 5);
            break;
        }
        case 3:
            if (!(sequence_time % 10)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 1.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(901, position_x, position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (attack_state.collision_result == 6 && ++graze_count < 20) { ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            advance_phase_counter_conditional(5);
            if (attack_state.collision_result || owner_character->attack_state.health <= 0) { next_sequence_block(); return; }
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 5.0f) spawn_params[1] = 5.0f;
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            rotation_z = spawn_params[0];
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f || position_y < -160.0f) { retire(); return; }
            break;
        default:
            break;
        }
        if (advance_frame_and_dispatch()) retire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 3) retire();
        return;
    }

    case 902: {
        if (sequence_index < 2) {
            velocity_x = static_cast<float>(velocity_x - 0.4000000059604645);
            if (velocity_x < 3.0f) velocity_x = 3.0f;
            if (facing == 1 && position_x >= 1240.0f) facing = -1;
            if (facing == -1 && position_x <= 40.0f) facing = 1;
            if (!(sequence_time % 3)) {
                work_float_0 = static_cast<float>(work_float_0 - 16.0);
                if (work_float_0 <= -180.0f) work_float_0 = static_cast<float>(work_float_0 + 360.0);
                payload[0] = work_float_0; payload[1] = 15.0f; payload[2] = 1.0f;
                if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                    reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(821, position_x, position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
                else
                    reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(821, position_x, position_y, static_cast<unsigned char>(facing), -1, reinterpret_cast<const unsigned *>(payload), 3);
            }
        } else {
            velocity_x = static_cast<float>(velocity_x - 0.2f);
            if (velocity_x < 0.0f) velocity_x = 0.0f;
        }
        if (sequence_index == 1) {
            if (attack_state.collision_result == 6) { ++graze_count; ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            if (attack_state.collision_result && ++work_short_0 >= 6) {
                attack_state.remaining_hits = 1;
                attack_state.collision_result = 0;
                work_short_0 = 0;
            }
            switch (g_battle_difficulty) {
            case 3:
                if (sequence_time > 600 || owner_character->attack_state.health <= 0) { attack_state.remaining_hits = 0; next_sequence_block(); }
                break;
            case 2:
                if (sequence_time <= 500 && owner_character->attack_state.health > 0) break;
                attack_state.remaining_hits = 0; next_sequence_block();
                break;
            case 1:
                if (sequence_time > 320 || owner_character->attack_state.health <= 0) { attack_state.remaining_hits = 0; next_sequence_block(); }
                break;
            case 0:
                if (sequence_time <= 180 && owner_character->attack_state.health > 0) break;
                attack_state.remaining_hits = 0; next_sequence_block();
                break;
            default:
                break;
            }
        }
        position_x = static_cast<float>(static_cast<double>(facing) * velocity_x + position_x);
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 903: {
        switch (sequence_index) {
        case 0:
            position_x = static_cast<float>(position_x + 40 * static_cast<signed char>(facing));
            position_y = static_cast<float>(position_y + 8.0);
            if (position_x > 1380.0f || position_x < -100.0f) { retire(); return; }
            break;
        case 1:
            if (owner_character->attack_state.health <= 0) { retire(); return; }
            if (attack_state.collision_result == 6) { ++graze_count; ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (sequence_time >= 180) { retire(); return; }
            break;
        case 2: {
            if (owner_character->attack_state.health <= 0) { retire(); return; }
            if (attack_state.collision_result == 6) { ++graze_count; ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            scale_x = static_cast<float>(scale_x + 0.02500000037252903);
            scale_y = static_cast<float>(scale_y * 0.949999988079071);
            if (work_short_0 == 0) {
                if (sequence_time >= 180) work_short_0 = 1;
            } else {
                scale_y = static_cast<float>(scale_y * 0.949999988079071);
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_blue -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        case 3: {
            if (owner_character->attack_state.health <= 0) { retire(); return; }
            if (attack_state.collision_result == 6) { ++graze_count; ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            scale_x = static_cast<float>(scale_x + 0.05000000074505806);
            scale_y = static_cast<float>(scale_y * 0.9800000190734863);
            if (work_short_0 == 0) {
                if (sequence_time >= 180) work_short_0 = 1;
            } else {
                scale_y = static_cast<float>(scale_y * 0.949999988079071);
                if (color_alpha >= 20) {
                    color_alpha -= 20;
                    color_green -= 20;
                    color_blue -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        case 4: {
            ::Aya *const owner = owner_character;
            short const owner_action = owner->current_action;
            if (owner_action != 740) { retire(); return; }
            short const owner_sequence = owner->sequence_index;
            if (owner_sequence != 1 && owner_sequence != 2) { retire(); return; }
            position_x = owner->position_x;
            position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            unsigned char const prior_alpha = color_alpha;
            rotation_z = static_cast<float>(rotation_z + 1.0);
            if (prior_alpha <= 245) color_alpha = static_cast<unsigned char>(prior_alpha + 10);
            else color_alpha = 255;
            break;
        }
        case 5: {
            ::Aya *const owner = owner_character;
            short const owner_action = owner->current_action;
            if (owner_action != 740) { retire(); return; }
            short const owner_sequence = owner->sequence_index;
            if (owner_sequence != 1 && owner_sequence != 2) { retire(); return; }
            position_x = owner->position_x;
            position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            unsigned char const prior_alpha = color_alpha;
            rotation_z = static_cast<float>(rotation_z + -1.0);
            if (prior_alpha <= 245) color_alpha = static_cast<unsigned char>(prior_alpha + 10);
            else color_alpha = 255;
            break;
        }
        case 6:
            if (owner_character->attack_state.health <= 0) { retire(); return; }
            if (attack_state.collision_result == 6) { ++graze_count; ++attack_state.remaining_hits; attack_state.collision_result = 0; }
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (sequence_time >= 180) { retire(); return; }
            break;
        case 7:
            if (attack_state.collision_result) { next_sequence_block(); return; }
            velocity_y = static_cast<float>(velocity_y - 0.2f);
            if (work_float_0 > velocity_y) velocity_y = work_float_0;
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f || position_y < -160.0f) { retire(); return; }
            break;
        case 8: {
            scale_x = static_cast<float>(scale_x * 0.9200000166893005);
            scale_y = scale_x;
            if (color_alpha < 20 || sequence_time < 5) { retire(); return; }
            color_alpha -= 20;
            color_green -= 20;
            color_blue -= 20;
            break;
        }
        case 9:
            set_velocity_polar(spawn_params[0], spawn_params[1]);
            position_x +=
                static_cast<float>(facing) * velocity_x;
            position_y += velocity_y;
            if (!(sequence_time % 3)) {
                payload[0] = static_cast<float>(-70.0f - static_cast<unsigned>(selector_random_roll(40))); payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(60)) * 0.1f + 4.0); payload[2] = 7.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(903, position_x, position_y, static_cast<unsigned char>(facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (position_x > 1380.0f || position_x < -100.0f || position_y > 1000.0f || position_y < -160.0f || sequence_time >= 60) { retire(); return; }
            break;
        default:
            break;
        }
        break;
    }

    case 980:
        // This ten-byte physical owner is independently shared by ReimuObject,
        // AliceObject, YoumuObject and AyaObject +0x28 roots.
        reinterpret_cast< ::AyaObject *>(this)->update_ping_pong_motion_and_periodic_spawn();
        break;

    case 990: {
        scale = static_cast<float>(scale_x + 0.30000001192092896);
        scale_x = scale;
        scale_y = scale;
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 998: {
        rotation_z =
            static_cast<float>(rotation_z + 15.0);
        if (sequence_index == 0) {
            ::Aya *const owner = owner_character;
            if (owner->current_action > 153
                && owner->current_action < 158) {
                position_x = static_cast<float>(
                    static_cast<double>(57 * static_cast<signed char>(facing))
                    + owner->position_x);
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 60.0);
            }
            if (owner->current_action > 149
                && owner->current_action < 154) {
                position_x = static_cast<float>(
                    static_cast<double>(57 * static_cast<signed char>(facing))
                    + owner->position_x);
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 94.0);
            }
            if (owner->current_action == 158) {
                position_x = static_cast<float>(
                    static_cast<double>(57 * static_cast<signed char>(facing))
                    + owner->position_x);
                position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 100.0);
            }
            if (owner->current_action < 150
                || owner->current_action > 158) {
                next_sequence_block();
                owner_character->work_flag_1 = 0;
            }
        }
        if (sequence_index == 1) {
            unsigned char const alpha = color_alpha;
            if (alpha < 10) {
                retire();
                return;
            }
            color_alpha = color_alpha - 10;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 997:
        if (sequence_index == 0
            && (position_x > 1480.0f
                || position_x < -200.0f)) {
            retire();
            return;
        }
        position_x +=
            static_cast<float>(facing) * velocity_x;
        position_y += velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    default:
        advance_frame_and_dispatch();
        return;
    }
    if (advance_frame_and_dispatch())
        retire();
}
