#include "characters/RosterObjectPools.hpp"
#include "characters/aya/AyaObjectActionView.hpp"
#include "characters/Character.hpp"

namespace th105 {


float __fastcall aya_stage_surface_height_at_x(AyaObjectActionView *object);
int __fastcall aya_is_y_at_or_below_stage_surface(AyaObjectActionView *object);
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

void AyaObjectActionView::update_action_state()
{
    float payload[3];
    float scale;
    switch (current_action) {
    case 800:
        if (collision_result == 5) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 5)) {
                retire();
                return;
            }
            advance_phase_counter_conditional(1);
            if (collision_result || sequence_time >= 60) {
                next_sequence_block();
                return;
            }
            if ((sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f
                || sprite_state.position_y < -160.0f)) {
                retire();
                return;
            }
        }
        if (sequence_index == 1) {
            scale = static_cast<float>(sprite_state.scale_x + 0.05f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
        }
        motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 801: {
        if (collision_result == 5) {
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
                    801, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6 && ++graze_count < 5) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                next_sequence_block();
                return;
            }
            spawn_params[0] = static_cast<float>(spawn_params[0] + spawn_params[1]);
            motion_core()->set_velocity_polar(spawn_params[0], 40.0f);
            sprite_state.rotation_z = spawn_params[0];
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + static_cast<double>(0.1f));
            if (sprite_state.color_alpha < 5) {
                retire();
                return;
            }
            sprite_state.color_alpha -= 5;
        }
        if (sequence_index == 2) {
            if (sprite_state.color_alpha < 20) {
                retire();
                return;
            }
            sprite_state.color_alpha -= 20;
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
        if (collision_result == 5) {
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
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                next_sequence_block();
                return;
            }
            if ((sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f
                || sprite_state.position_y < -160.0f)) {
                retire();
                return;
            }
            if (sequence_time > 60) {
                next_sequence_block();
                return;
            }
        }
        motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
        if (spawn_params[1] < 1.0f)
            spawn_params[1] = 1.0f;
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 807: {
        if (collision_result == 5
            || (!sequence_index
                && reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 10))) {
            retire();
            return;
        }
        if (sequence_index == 0) {
            if (collision_result == 6 && ++graze_count < 5) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                select_sequence(2);
                return;
            }
            if (!(sequence_time % 5)) {
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = 1.0f;
                reinterpret_cast<Character *>(owner_character)
                    ->spawn_owned_object_via_manager(
                        807, sprite_state.position_x, sprite_state.position_y,
                        sprite_state.facing, 1,
                        reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        if (sequence_index == 1) {
            if (sprite_state.color_alpha <= 15) {
                retire();
                return;
            }
            double const next_angle = sprite_state.rotation_z + 10.0;
            sprite_state.color_alpha -= 15;
            sprite_state.rotation_z = static_cast<float>(next_angle);
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + 0.05000000074505806);
        }
        if (sequence_index == 0) {
            motion_core()->velocity_x =
                static_cast<float>(motion_core()->velocity_x - 0.6000000238418579);
            sprite_state.rotation_z =
                static_cast<float>(sprite_state.rotation_z + 40.0);
        }
        if (sequence_index == 2) {
            motion_core()->velocity_x =
                static_cast<float>(motion_core()->velocity_x * 0.8999999761581421);
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            retire();
        }
        return;
    }

    case 810: {
        if (collision_result == 5) {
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
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                select_sequence(3);
                return;
            }
            if ((sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0
                || sprite_state.position_y > 1000.0
                || sprite_state.position_y < -160.0f)) {
                retire();
                return;
            }
            double object_y;
            if (frame_timer > 60
                || (sequence == 2
                    && (!static_cast<unsigned char>(aya_is_y_at_or_below_stage_surface(this))
                        || (object_y = sprite_state.position_y,
                            aya_stage_surface_height_at_x(this) > object_y)))) {
                select_sequence(3);
                return;
            }
        }
        if (sequence_index == 1) {
            if (collision_result == 6 && ++graze_count < 20) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                select_sequence(2);
                return;
            }
            if (static_cast<unsigned char>(has_crossed_stage_surface_while_descending())) {
                select_sequence(2);
                sprite_state.position_y = aya_stage_surface_height_at_x(this);
                spawn_params[0] = 0.0f;
                spawn_params[1] = 6.0f;
                sprite_state.rotation_z = spawn_params[0];
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 3.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    810, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f) {
                retire();
                return;
            }
            if (frame_timer > 60 || collision_result)
                select_sequence(2);
        }
        if (sequence_index == 3) {
            scale = static_cast<float>(
                sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
        }
        motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 811: {
        if (collision_result == 5) {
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
                    811, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6 && ++graze_count < 15) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result)
                next_sequence_block();
            spawn_params[0] = static_cast<float>(spawn_params[0] - 1.0);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 15.0f)
                spawn_params[1] = 15.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.rotation_z = spawn_params[0];
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + static_cast<double>(0.1f));
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + static_cast<double>(0.1f));
            if (sprite_state.color_alpha < 5) {
                retire();
                return;
            }
            sprite_state.color_alpha -= 5;
        }
        if (sequence_index == 2) {
            if (sprite_state.color_alpha < 20) {
                retire();
                return;
            }
            sprite_state.color_alpha -= 20;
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
        if (collision_result == 5) {
            retire();
            return;
        }
        switch (sequence_index) { case 1: {
            if (sprite_state.color_alpha < 20) {
                retire();
                return;
            }
            sprite_state.color_alpha -= 20;
            sprite_state.position_x = static_cast<float>(
                static_cast<double>(sprite_state.position_x)
                + 8 * static_cast<signed char>(sprite_state.facing));
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            scale = static_cast<float>(
                sprite_state.scale_x + 0.1f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        } break; case 2: {
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 0.5f)
                spawn_params[1] = 0.5f;
            bool const negative_counter = sequence_time < 0;
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y = static_cast<float>(
                sprite_state.position_y + motion_core()->velocity_y * 0.25);
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + work_float_1);
            scale = static_cast<float>(
                sprite_state.scale_x + 0.02f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (!negative_counter) {
                if (sprite_state.color_alpha <= 5) {
                    retire();
                    return;
                }
                sprite_state.color_alpha -= 5;
            }
        } break; case 0: {
            if (!frame_index
                && reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 0, 4)) {
                retire();
                return;
            }
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            work_short_0 += 10;
            if (work_short_0 > 90)
                work_short_0 = 90;
            spawn_params[0] = static_cast<float>(spawn_params[0] + 5.0);
            work_float_2 = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(work_short_0))
                * spawn_params[1]);
            sprite_state.position_x = static_cast<float>(
                lookup_orientation_cosine_quantized_abs(static_cast<float>(
                    static_cast<double>(spawn_params[0])
                    * static_cast<signed char>(sprite_state.facing)))
                * work_float_2 + work_float_0);
            sprite_state.position_y = static_cast<float>(
                lookup_orientation_sine_quantized_abs(static_cast<float>(
                    static_cast<double>(spawn_params[0])
                    * static_cast<signed char>(sprite_state.facing)))
                * work_float_2 + work_float_1);
            sprite_state.rotation_z = static_cast<float>(
                -spawn_params[0]
                - 90 * static_cast<signed char>(sprite_state.facing));
            work_float_0 = static_cast<float>(
                static_cast<double>(work_float_0)
                + 8 * static_cast<signed char>(sprite_state.facing));
        } break; }
        if (sprite_state.position_x > 1580.0f
            || sprite_state.position_x < -300.0f
            || sprite_state.position_y > 1200.0f
            || sprite_state.position_y < -300.0f) {
            retire();
            return;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 815: {
        if (collision_result == 5) {
            retire();
            return;
        }
        CharacterObjectEffectEmitter *const owner = owner_character;
        if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) < 520
            || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) > 524) {
            if (sequence_index <= 1) {
                select_sequence(2);
                return;
            }
        } else if (*reinterpret_cast<short *>(
                reinterpret_cast<unsigned char *>(owner) + 0x13e) > 1
            && sequence_index <= 1) {
            select_sequence(2);
            return;
        }
        if (sequence_index < 2) {
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 520) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 521) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 90.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 522) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 90.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 523) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 90.0);
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 816: {
        if (collision_result == 5) {
            retire();
            return;
        }
        CharacterObjectEffectEmitter *const owner = owner_character;
        if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) >= 525
            && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) <= 529) {
            if (sequence_index < 2) {
                if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 529) {
                    short const owner_sequence = *reinterpret_cast<short *>(
                        reinterpret_cast<unsigned char *>(owner) + 0x13e);
                    if (owner_sequence >= 16 || owner_sequence == 0) {
                        select_sequence(2);
                        return;
                    }
                } else if (*reinterpret_cast<short *>(
                               reinterpret_cast<unsigned char *>(owner) + 0x13e) >= 3) {
                    select_sequence(2);
                    return;
                }
            }
        } else if (sequence_index < 2) {
            select_sequence(2);
            return;
        }
        if (sequence_index < 2) {
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) >= 525
                && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) <= 528) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
            if (*reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(owner) + 0x13c) == 529) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = owner->position_y + spawn_params[1];
            }
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 817: {
        if (collision_result == 5) {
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
                    817, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            advance_phase_counter_conditional(3);
            if (sequence_time >= 10)
                remaining_hits = 0;
            if (!remaining_hits) {
                spawn_params[1] = static_cast<float>(
                    spawn_params[1] * 0.8500000238418579);
                if (sprite_state.color_alpha < 10) {
                    retire();
                    return;
                }
                sprite_state.color_alpha -= 10;
            }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        } break; case 1: {
            unsigned char const current_alpha = sprite_state.color_alpha;
            scale = static_cast<float>(
                sprite_state.scale_x + 0.1f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            if (current_alpha < 15) {
                retire();
                return;
            }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 15);
        } break; case 2: {
            unsigned char const current_alpha = sprite_state.color_alpha;
            sprite_state.rotation_z += work_float_0;
            work_float_0 = static_cast<float>(work_float_0 * 0.949999988079071);
            scale = static_cast<float>(
                sprite_state.scale_x + 0.1f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (current_alpha < 20) {
                retire();
                return;
            }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 20);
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
        if (collision_result == 5) {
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
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = owner->position_y;
            if (!(sequence_time % 5)) {
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = static_cast<float>((mt19937_next_u32() & 1u) + 2.0f);
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    820, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            CharacterObjectEffectEmitter *const current_owner = owner_character;
            if (*reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(current_owner) + 0x13c) != 540
                || *reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(current_owner) + 0x13e) > 1)
                next_sequence_block();
        }

        if (sequence_index == 1) {
            unsigned char const current_alpha = sprite_state.color_alpha;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            scale = static_cast<float>(
                sprite_state.scale_x + 0.2f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (current_alpha <= 15) {
                retire();
                return;
            }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 2 || sequence_index == 3) {
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 30.0);
            scale = static_cast<float>(
                sprite_state.scale_x + work_float_0);
            sprite_state.scale_x = scale;
            work_float_0 = static_cast<float>(work_float_0 - 0.05000000074505806);
            if (work_float_0 < 0.0099999998f)
                work_float_0 = 0.0099999998f;
            unsigned char const current_alpha = sprite_state.color_alpha;
            sprite_state.scale_y = sprite_state.scale_x;
            if (current_alpha <= 15) {
                retire();
                return;
            }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 4 || sequence_index == 6) {
            if (collision_result == 6 && ++graze_count < 20) {
                ++remaining_hits;
                collision_result = 0;
            }
            double object_y;
            if (frame_timer > 30
                || collision_result
                || (object_y = sprite_state.position_y,
                    aya_stage_surface_height_at_x(this) >= object_y)) {
                select_sequence(5);
                return;
            }
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f) {
                retire();
                return;
            }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 5) {
            scale = static_cast<float>(
                sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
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
        if (collision_result == 5) { retire(); return; }
        if (sequence_index == 0) {
            work_short_0 += 6;
            if (work_short_0 >= 90) work_short_0 = 90;
            work_float_0 = static_cast<float>(work_float_0 + 0.05000000074505806);
            scale = static_cast<float>(lookup_orientation_sine(work_short_0) + 1.0 + work_float_0);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        }
        if (sequence_index == 1) {
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 0.5f) spawn_params[1] = 0.5f;
            bool const negative_counter = sequence_time < 0;
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y = static_cast<float>(sprite_state.position_y + motion_core()->velocity_y * 0.25);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + work_float_1);
            scale = static_cast<float>(sprite_state.scale_x + 0.02f);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            if (!negative_counter) { if (sprite_state.color_alpha <= 5) { retire(); return; } sprite_state.color_alpha -= 5; }
        }
        if (sequence_index == 2) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_action != 545 || owner_sequence == 2) { retire(); return; }
            sprite_state.position_x = static_cast<float>(static_cast<double>(owner->position_x) + 20 * static_cast<signed char>(sprite_state.facing));
            sprite_state.position_y = owner->position_y;
        }
        if (sequence_index == 3) {
            motion_core()->velocity_x = static_cast<float>(motion_core()->velocity_x - 0.5);
            if (motion_core()->velocity_x < 10.0f) motion_core()->velocity_x = 10.0f;
            if (collision_result == 5 || sprite_state.position_x > 1480.0f || sprite_state.position_x < -200.0f || reinterpret_cast< ::AyaObject *>(this)->emit_repeated_effects_for_owner_state(0, 2, 5)) { retire(); return; }
            if (collision_result == 6 && ++graze_count < 20) { ++remaining_hits; collision_result = 0; }
            double object_y;
            if (collision_result
                || sequence_time >= 90
                || !static_cast<unsigned char>(aya_is_y_at_or_below_stage_surface(this))
                || (object_y = sprite_state.position_y,
                    aya_stage_surface_height_at_x(this) > object_y)) {
                remaining_hits = 0; next_sequence_block(); return;
            } else {
                sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            }
        }
        if (sequence_index == 4) {
            sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 5) {
            unsigned char const current_alpha = sprite_state.color_alpha;
            scale = static_cast<float>(sprite_state.scale_x + 0.2f);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 15.0);
            if (current_alpha <= 20) { retire(); return; }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 20);
        }
        if (sequence_index == 6) {
            unsigned char const current_alpha = sprite_state.color_alpha;
            scale = static_cast<float>(sprite_state.scale_x + 0.15f);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 25.0);
            if (current_alpha <= 10) { retire(); return; }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 10);
        }
        if (advance_frame_and_dispatch()) retire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) retire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 5) retire();
        return;
    }

    case 822: {
        if (collision_result == 5) {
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
                    822, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6) {
                ++graze_count;
                ++remaining_hits;
                collision_result = 0;
            }
            if (!remaining_hits) {
                spawn_params[1] = static_cast<float>(
                    spawn_params[1] * 0.8500000238418579);
                if (sprite_state.color_alpha < 10) {
                    retire();
                    return;
                }
                sprite_state.color_alpha -= 10;
            }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (sprite_state.position_x > 1480.0f
                || sprite_state.position_x < -200.0f
                || sprite_state.position_y > 1480.0f
                || sprite_state.position_y < -400.0f) {
                retire();
                return;
            }
        } break; case 1: {
            unsigned char const current_alpha = sprite_state.color_alpha;
            scale = static_cast<float>(
                sprite_state.scale_x + 0.1f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            if (current_alpha < 15) {
                retire();
                return;
            }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 15);
        } break; case 2: {
            unsigned char const current_alpha = sprite_state.color_alpha;
            sprite_state.rotation_z += work_float_0;
            work_float_0 = static_cast<float>(work_float_0 * 0.949999988079071);
            scale = static_cast<float>(
                sprite_state.scale_x + 0.1f);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (current_alpha < 20) {
                retire();
                return;
            }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 20);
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
        if (collision_result == 5) {
            retire();
            return;
        }
        switch (sequence_index) {
        case 0:
            motion_core()->velocity_x = static_cast<float>(
                (static_cast<double>(spawn_params[0] - sprite_state.position_x) / 1280.0)
                * 40.0 * static_cast<double>(sprite_state.facing));
            motion_core()->velocity_y = static_cast<float>(
                (static_cast<double>(spawn_params[1] - sprite_state.position_y) / 1280.0) * 40.0);
            if (state_174 < 0) {
                select_sequence(2);
                motion_core()->velocity_x = 0.0f;
                motion_core()->velocity_y = 0.0f;
                return;
            }
            if (sequence_time >= 120) {
                next_sequence_block();
                motion_core()->velocity_x = 30.0f;
                motion_core()->velocity_y = -30.0f;
                return;
            }
            break;
        case 1:
            if (state_174 < 0 || sequence_time >= 15
                || static_cast<signed char>(remaining_hits) <= 0) {
                select_sequence(2);
                motion_core()->velocity_x =
                    static_cast<float>(motion_core()->velocity_x * 0.1f);
                motion_core()->velocity_y =
                    static_cast<float>(motion_core()->velocity_y * 0.1f);
                return;
            }
            break;
        case 2:
            motion_core()->velocity_y =
                static_cast<float>(motion_core()->velocity_y + 0.5);
            motion_core()->velocity_x =
                static_cast<float>(motion_core()->velocity_x + 0.25);
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f
                || sprite_state.position_y < -200.0f) {
                retire();
                return;
            }
            break;
        default:
            break;
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 826: {
        short const sequence = sequence_index;
        if (sequence == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) != 565
                && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) != 567) {
                if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) >= 50
                    && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) <= 149) { retire(); return; }
                if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) >= 500
                    && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) <= 700) { retire(); return; }
            } else {
                short const owner_frame = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x140);
                short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
                if (!owner_frame && !owner_sequence) { retire(); return; }
            }
            if (!remaining_hits) { retire(); return; }
            double owner_y = owner->position_y;
            if (aya_stage_surface_height_at_x(this) >= owner_y
                && spawn_params[0] == 1.0f) { retire(); return; }
            owner_y = owner_character->position_y;
            if (aya_stage_surface_height_at_x(this) < owner_y
                && spawn_params[0] == 0.0f) { retire(); return; }
            CharacterObjectEffectEmitter *const position_owner = owner_character;
            sprite_state.position_x = position_owner->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(position_owner->position_y) + 100.0);
            payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[2] = 1.0f;
            if (!(sequence_time % 20)) {
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    861, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6) {
                if (++graze_count >= 5) { retire(); return; }
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                if (++work_short_0 >= 6) { work_short_0 = 0; collision_result = 0; }
            }
        }
        if (sequence_index == 1) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.position_x = owner->position_x;
            double const owner_y = owner->position_y;
            sprite_state.color_alpha -= 10;
            sprite_state.position_y = static_cast<float>(owner_y + 100.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + work_float_0);
            sprite_state.scale_y = sprite_state.scale_x;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 20.0);
            work_float_0 = static_cast<float>(work_float_0 - 0.03f);
            if (work_float_0 < 0.0099999998f) work_float_0 = 0.0099999998f;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 850: {
        if (sequence_index < 2) {
            motion_core()->velocity_x = static_cast<float>(motion_core()->velocity_x - 0.4000000059604645);
            if (motion_core()->velocity_x < 1.0f)
                motion_core()->velocity_x = 1.0f;
            if (!(sequence_time % 10)) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1);
            }
            if (sequence_time % 10 == 5) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(-sprite_state.facing), 1);
            }
        } else {
            motion_core()->velocity_x = static_cast<float>(motion_core()->velocity_x - 0.2f);
            if (motion_core()->velocity_x < 0.0f)
                motion_core()->velocity_x = 0.0f;
        }
        if (sequence_index == 1) {
            if (collision_result == 6) {
                ++graze_count;
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                if (++work_short_0 >= 6) {
                    remaining_hits = 1;
                    collision_result = 0;
                    work_short_0 = 0;
                }
            }
            if (sequence_time > 90)
                next_sequence_block();
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 851: {
        if (sequence_index < 2) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = owner->position_y;
            if (!(sequence_time % 10)) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129,
                    sprite_state.position_x
                        - 100 * static_cast<signed char>(sprite_state.facing),
                    sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1);
            }
            if (sequence_time % 10 == 5) {
                reinterpret_cast<AyaFighterEffectCallView *>(this)->emit_effect(
                    129,
                    sprite_state.position_x
                        + 100 * static_cast<signed char>(sprite_state.facing),
                    sprite_state.position_y,
                    static_cast<unsigned char>(-sprite_state.facing), 1);
            }
        }
        if (sequence_index == 1) {
            if (collision_result == 6) {
                ++graze_count;
                ++remaining_hits;
                collision_result = 0;
            }
            if (!(sequence_time % 5)) {
                remaining_hits = 1;
                collision_result = 0;
            }
            CharacterObjectEffectEmitter *const owner = owner_character;
            if (*reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(owner) + 0x13c) != 601) {
                next_sequence_block();
                return;
            }
            if (*reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(owner) + 0x13e) > 1) {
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
                if (sprite_state.facing == 1) {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, -100.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, 1380.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        static_cast<unsigned char>(sprite_state.facing),
                        1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
            if (!(sequence_time % 40)) {
                payload[0] = static_cast<float>(15.0f - static_cast<unsigned>(selector_random_roll(30)));
                payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(10)) + 35.0f);
                payload[2] = 3.0f;
                if (sprite_state.facing == 1) {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, -100.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, 1380.0f,
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640))),
                        static_cast<unsigned char>(sprite_state.facing),
                        1, reinterpret_cast<const unsigned *>(payload), 3);
                }
            }
            if (!(sequence_time % 15)) {
                payload[0] = 0.0f;
                payload[1] = 0.0f;
                payload[2] = 1.0f;
                if (sprite_state.facing == 1) {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, static_cast<float>(-400.0f - static_cast<unsigned>(selector_random_roll(128))),
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) - 180u),
                        1, 1, reinterpret_cast<const unsigned *>(payload), 3);
                } else {
                    reinterpret_cast<AyaObjectSpawnCallView *>(this)->spawn_unparented_related_object(
                        852, static_cast<float>(static_cast<unsigned>(selector_random_roll(128)) + 1680.0f),
                        static_cast<float>(static_cast<unsigned>(selector_random_roll(640)) - 180u),
                        static_cast<unsigned char>(sprite_state.facing),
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
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(opponent) + 0x174) <= 0) { retire(); return; }
            CharacterObjectEffectEmitter *const owner = owner_character;
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x174) <= 0) { retire(); return; }
            if (sprite_state.facing == -1) {
                *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(owner) + 0x6ac) =
                    static_cast<float>(static_cast<double>(*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner->opponent) + 0x104)) * (-work_float_1));
            } else {
                *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(owner) + 0x6ac) =
                    static_cast<float>(static_cast<double>(*reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner->opponent) + 0x104)) * work_float_1);
            }
        }
        if (sequence_index == 1) {
            motion_core()->set_velocity_polar(-10.0f, 100.0f);
            sprite_state.rotation_z = -10.0f;
            if ((sprite_state.facing == 1 && sprite_state.position_x > 1880.0f) || (sprite_state.facing == -1 && sprite_state.position_x < -600.0f)) { retire(); return; }
        }
        if (sequence_index == 2) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + work_float_0);
            if (sequence_time == 120) { retire(); return; }
        }
        if (sequence_index == 3) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + work_float_0);
            if (sequence_time == 120) { retire(); return; }
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
        if (advance_frame_and_dispatch()) retire();
        return;
    }

    case 853: {
        if (collision_result == 5) { retire(); return; }
        if (sequence_index == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = owner->position_y;
            if (!(sequence_time % 5)) {
                payload[0] = 0.0f; payload[1] = 0.0f; payload[2] = static_cast<float>((mt19937_next_u32() & 1u) + 2.0f);
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(853, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            CharacterObjectEffectEmitter *const current_owner = owner_character;
            if (*reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(current_owner) + 0x13c) != 603
                || *reinterpret_cast<short *>(
                    reinterpret_cast<unsigned char *>(current_owner) + 0x13e) > 1)
                next_sequence_block();
        }
        if (sequence_index == 1) {
            unsigned char const current_alpha = sprite_state.color_alpha;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            scale = static_cast<float>(sprite_state.scale_x + 0.3f);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            if (current_alpha <= 15) { retire(); return; } sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 2 || sequence_index == 3) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 30.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 - 0.05000000074505806);
            if (work_float_0 < 0.0099999998f) work_float_0 = 0.0099999998f;
            unsigned char const current_alpha = sprite_state.color_alpha;
            sprite_state.scale_y = sprite_state.scale_x;
            if (current_alpha <= 15) { retire(); return; }
            sprite_state.color_alpha = static_cast<unsigned char>(current_alpha - 15);
        }
        if (sequence_index == 4) {
            if (collision_result == 6 && ++graze_count < 20) { ++remaining_hits; collision_result = 0; }
            advance_phase_counter_conditional(3);
            double object_y;
            if (sequence_time > 60
                || collision_result
                || (object_y = sprite_state.position_y,
                    aya_stage_surface_height_at_x(this) >= object_y)) { select_sequence(5); return; }
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f) { retire(); return; }
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 5) {
            scale = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 6) {
            if (collision_result == 6 && ++graze_count < 5) { ++remaining_hits; collision_result = 0; }
            double object_y;
            if (sequence_time > 60
                || collision_result
                || (object_y = sprite_state.position_y,
                    aya_stage_surface_height_at_x(this) >= object_y)) {
                select_sequence(7);
                return;
            } else {
                if (sprite_state.position_x > 1380.0f
                    || sprite_state.position_x < -100.0f
                    || sprite_state.position_y > 1000.0f
                    || (object_y = sprite_state.position_y,
                        aya_stage_surface_height_at_x(this) >= object_y)) { retire(); return; }
                sprite_state.position_x +=
                    static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
                sprite_state.position_y += motion_core()->velocity_y;
            }
        }
        if (sequence_index == 7) {
            scale = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 8) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.2f);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.1f);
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
                    854, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result)
                next_sequence_block();
            spawn_params[0] = static_cast<float>(spawn_params[0] + spawn_params[1]);
            motion_core()->set_velocity_polar(spawn_params[0], 40.0f);
            sprite_state.rotation_z = spawn_params[0];
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
        }
        if (sequence_index == 1) {
            unsigned char const prior_alpha = sprite_state.color_alpha;
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + 0.1f);
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + 0.1f);
            if (prior_alpha < 5) {
                retire();
                return;
            }
            sprite_state.color_alpha = prior_alpha - 5;
        }
        if (sequence_index == 2) {
            if (sprite_state.color_alpha < 20) {
                retire();
                return;
            }
            sprite_state.color_alpha -= 20;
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
                effect_emitter()->emit_effect(
                    127, sprite_state.position_x, 0.0f,
                    static_cast<unsigned char>(sprite_state.facing), -1);
            }
            if (collision_result == 6) {
                ++graze_count;
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                ++work_short_0;
                motion_core()->velocity_x = 0.0f;
                if (work_short_0 > 3) {
                    collision_result = 0;
                    motion_core()->velocity_x = 30.0f;
                    work_short_0 = 0;
                }
            }
            if (static_cast<signed char>(remaining_hits) <= 0) {
                next_sequence_block();
                return;
            }
        }
        if (sequence_index == 2) {
            remaining_hits = 0;
            sprite_state.scale_y =
                static_cast<float>(sprite_state.scale_y * 0.8999999761581421);
            sprite_state.scale_x =
                static_cast<float>(sprite_state.scale_x + 0.2f);
        }
        if (sprite_state.position_x < -300.0f
            || sprite_state.position_x >= 1680.0f) {
            retire();
            return;
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        if (advance_frame_and_dispatch())
            retire();
        return;

    case 856:
        switch (sequence_index) {
        case 0:
            motion_core()->velocity_x = 60.0f;
            motion_core()->velocity_y = 16.0f;
            sprite_state.position_x = static_cast<float>(
                static_cast<double>(sprite_state.facing) * 60.0
                + sprite_state.position_x);
            sprite_state.position_y = static_cast<float>(
                sprite_state.position_y + 16.0);
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f) {
                retire();
                return;
            }
            break;

        case 1:
            motion_core()->set_velocity_polar(
                spawn_params[0], spawn_params[1]);
            sprite_state.position_x = static_cast<float>(
                static_cast<double>(sprite_state.facing)
                    * motion_core()->velocity_x
                + sprite_state.position_x);
            sprite_state.position_y = static_cast<float>(
                sprite_state.position_y + motion_core()->velocity_y);
            if (sprite_state.position_x > 1480.0f
                || sprite_state.position_x < -200.0f) {
                retire();
                return;
            }
            break;

        case 2:
        case 3:
            motion_core()->set_velocity_polar(
                spawn_params[0], spawn_params[1]);
            sprite_state.position_x = static_cast<float>(
                static_cast<double>(sprite_state.facing)
                    * motion_core()->velocity_x
                + sprite_state.position_x);
            sprite_state.position_y = static_cast<float>(
                sprite_state.position_y + motion_core()->velocity_y);
            if (sprite_state.position_x > 2080.0f
                || sprite_state.position_x < -800.0f) {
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
            motion_core()->set_velocity_polar(
                spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(
                spawn_params[1] * 0.8999999761581421);
            unsigned char const alpha = sprite_state.color_alpha;
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x - 0.004999999888241291);
            if (alpha < 5) {
                retire();
                return;
            }
            sprite_state.color_alpha = sprite_state.color_alpha - 5;
            sprite_state.position_x = static_cast<float>(
                static_cast<double>(sprite_state.facing)
                    * motion_core()->velocity_x
                + sprite_state.position_x);
            sprite_state.position_y = static_cast<float>(
                sprite_state.position_y + motion_core()->velocity_y);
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
            CharacterObjectEffectEmitter *const owner = owner_character;
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) >= 50
                && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) <= 149) {
                retire();
                return;
            }
            if (!remaining_hits) {
                retire();
                return;
            }
            double owner_y = owner->position_y;
            if (aya_stage_surface_height_at_x(this) >= owner_y
                && spawn_params[0] == 1.0f) {
                retire();
                return;
            }
            owner_y = owner_character->position_y;
            if (aya_stage_surface_height_at_x(this) < owner_y
                && spawn_params[0] == 0.0f) {
                retire();
                return;
            }
            CharacterObjectEffectEmitter *const position_owner = owner_character;
            sprite_state.position_x = position_owner->position_x;
            sprite_state.position_y = static_cast<float>(
                static_cast<double>(position_owner->position_y) + 100.0);
            payload[0] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(100)) - 50.0f);
            payload[2] = 1.0f;
            if (!(sequence_time % 15)) {
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(
                    861, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result) {
                if (++work_short_0 >= 6) {
                    collision_result = 0;
                    work_short_0 = 0;
                }
            }
        }
        if (sequence_index == 1) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.position_x = owner->position_x;
            double const owner_y = owner->position_y;
            sprite_state.color_alpha -= 10;
            sprite_state.position_y = static_cast<float>(owner_y + 100.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + work_float_0);
            sprite_state.scale_y = sprite_state.scale_x;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 20.0);
            work_float_0 = static_cast<float>(work_float_0 - 0.03f);
            if (work_float_0 < 0.0099999998f)
                work_float_0 = 0.0099999998f;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 862: {
        CharacterObjectEffectEmitter *const owner = owner_character;
        short const owner_action = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13c);
        if (owner_action != 612 && owner_action != 662) {
            if (sequence_index <= 1) {
                select_sequence(2);
                return;
            }
        } else if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e) > 1
            && sequence_index <= 1) {
            select_sequence(2);
            return;
        }
        if (sequence_index < 2) {
            if (owner_action == 612) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 662) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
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
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            if (owner_action != 710) { retire(); return; }
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_sequence != 1 && owner_sequence != 2) { retire(); return; }
            if (!*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x186))
                sprite_state.position_x = static_cast<float>(static_cast<double>(spawn_params[1]) * sprite_state.facing + sprite_state.position_x);
            owner->position_x = sprite_state.position_x;
            owner_character->position_y = sprite_state.position_y;
            if (sprite_state.position_x > 0.0f && sprite_state.position_x < 1280.0f && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x13e) == 2)
                reinterpret_cast<AyaObjectActionView *>(owner_character)->select_sequence(1);
            if (((sprite_state.position_x >= 1280.0f && sprite_state.facing == 1) || (sprite_state.position_x <= 0.0f && sprite_state.facing == -1)) && !work_short_0) {
            switch (g_battle_difficulty) {
            case 3: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 120.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 6.0f); break; }
            case 2: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 140.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 5.0f); break; }
            case 1: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 150.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 4.0f); break; }
            case 0: {
                float i = 0.0f; do { payload[0] = static_cast<float>(i * 20.0f + 170.0f); payload[1] = 6.0f; payload[2] = 3.0f; reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 2.0f); break; }
            default: break;
            }
                if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x13e) == 1)
                    reinterpret_cast<AyaObjectActionView *>(owner_character)->next_sequence_block();
                work_short_0 = 1;
            }
            if (!(sprite_state.position_x >= 2000.0f || sprite_state.position_x <= -720.0f)) goto aya900_advance;
            // 61DC18..61DC64 reloads owner after each state publication.
            if (!*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x730)) {
                *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x730) = 1;
                if (g_battle_difficulty == 0 || g_battle_difficulty == 1)
                    *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x730) = 3;
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x730) == 2)
                *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x730) = 3;
            retire(); return;
        }
        case 1:
        case 2:
            if (!parent_object) { retire(); return; }
            sprite_state.position_x = parent_object->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(parent_object->position_y) + 100.0);
        // Target 61DC9E shares this tail from the other sequence paths.
aya900_advance:
            if (advance_frame_and_dispatch()) retire();
            if (!sequence_time && !frame_timer && !frame_index && sequence_index == 5) retire();
            return;
        case 3:
            advance_phase_counter_conditional(2);
            if (collision_result == 6 && ++graze_count < 5) { ++remaining_hits; collision_result = 0; }
            if (collision_result || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { next_sequence_block(); return; }
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { retire(); return; }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            goto aya900_advance;
        case 4: {
            scale = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            goto aya900_advance;
        }
        case 5: {
            owner_character->position_x = sprite_state.position_x; owner_character->position_y = sprite_state.position_y;
            sprite_state.position_x = static_cast<float>(static_cast<double>(sprite_state.facing) * motion_core()->velocity_x + sprite_state.position_x);
            sprite_state.position_y = static_cast<float>(sprite_state.position_y - motion_core()->velocity_y);
            motion_core()->velocity_x = static_cast<float>(motion_core()->velocity_x - 0.75); if (motion_core()->velocity_x < 10.0f) motion_core()->velocity_x = 10.0f;
            if (sequence_time >= 20) { *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x730) = 1; retire(); return; }
            goto aya900_advance;
        }
        default: goto aya900_advance;
        }
    }

    case 901: {
        if (collision_result == 5) { retire(); return; }
        switch (sequence_index) {
        case 0:
            if (!(sequence_time % 10)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 1.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            spawn_params[0] = static_cast<float>(work_float_0 + work_float_1 - 90.0);
            work_float_1 = static_cast<float>(work_float_1 - 2.0);
            if (work_float_1 < 0.0f) work_float_1 = 0.0f;
            if (collision_result == 6 && ++graze_count < 5) { ++remaining_hits; collision_result = 0; }
            advance_phase_counter_conditional(5);
            if (collision_result || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { next_sequence_block(); return; }
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 5.0f) spawn_params[1] = 5.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.rotation_z = spawn_params[0];
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (work_float_1 == 0.0f && ++work_short_0 >= 300) {
                if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { retire(); return; }
            }
            break;
        case 1:
            if (sprite_state.color_alpha < 20) { retire(); return; }
            sprite_state.color_alpha -= 20;
            break;
        case 2: {
            unsigned char const previous_alpha = sprite_state.color_alpha;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.1f);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.1f);
            if (previous_alpha < 5) { retire(); return; }
            sprite_state.color_alpha = static_cast<unsigned char>(previous_alpha - 5);
            break;
        }
        case 3:
            if (!(sequence_time % 10)) {
                payload[0] = spawn_params[0]; payload[1] = 0.0f; payload[2] = 1.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6 && ++graze_count < 20) { ++remaining_hits; collision_result = 0; }
            advance_phase_counter_conditional(5);
            if (collision_result || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { next_sequence_block(); return; }
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 5.0f) spawn_params[1] = 5.0f;
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.rotation_z = spawn_params[0];
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { retire(); return; }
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
            motion_core()->velocity_x = static_cast<float>(motion_core()->velocity_x - 0.4000000059604645);
            if (motion_core()->velocity_x < 3.0f) motion_core()->velocity_x = 3.0f;
            if (sprite_state.facing == 1 && sprite_state.position_x >= 1240.0f) sprite_state.facing = -1;
            if (sprite_state.facing == -1 && sprite_state.position_x <= 40.0f) sprite_state.facing = 1;
            if (!(sequence_time % 3)) {
                work_float_0 = static_cast<float>(work_float_0 - 16.0);
                if (work_float_0 <= -180.0f) work_float_0 = static_cast<float>(work_float_0 + 360.0);
                payload[0] = work_float_0; payload[1] = 15.0f; payload[2] = 1.0f;
                if (payload[0] >= 0.0f && payload[0] <= 180.0f)
                    reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(821, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
                else
                    reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(821, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), -1, reinterpret_cast<const unsigned *>(payload), 3);
            }
        } else {
            motion_core()->velocity_x = static_cast<float>(motion_core()->velocity_x - 0.2f);
            if (motion_core()->velocity_x < 0.0f) motion_core()->velocity_x = 0.0f;
        }
        if (sequence_index == 1) {
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            if (collision_result && ++work_short_0 >= 6) {
                remaining_hits = 1;
                collision_result = 0;
                work_short_0 = 0;
            }
            switch (g_battle_difficulty) {
            case 3:
                if (sequence_time > 600 || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { remaining_hits = 0; next_sequence_block(); }
                break;
            case 2:
                if (sequence_time <= 500 && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) > 0) break;
                remaining_hits = 0; next_sequence_block();
                break;
            case 1:
                if (sequence_time > 320 || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { remaining_hits = 0; next_sequence_block(); }
                break;
            case 0:
                if (sequence_time <= 180 && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) > 0) break;
                remaining_hits = 0; next_sequence_block();
                break;
            default:
                break;
            }
        }
        sprite_state.position_x = static_cast<float>(static_cast<double>(sprite_state.facing) * motion_core()->velocity_x + sprite_state.position_x);
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 903: {
        switch (sequence_index) {
        case 0:
            sprite_state.position_x = static_cast<float>(sprite_state.position_x + 40 * static_cast<signed char>(sprite_state.facing));
            sprite_state.position_y = static_cast<float>(sprite_state.position_y + 8.0);
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f) { retire(); return; }
            break;
        case 1:
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { retire(); return; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (sequence_time >= 180) { retire(); return; }
            break;
        case 2: {
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { retire(); return; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.02500000037252903);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.949999988079071);
            if (work_short_0 == 0) {
                if (sequence_time >= 180) work_short_0 = 1;
            } else {
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.949999988079071);
                if (sprite_state.color_alpha >= 20) {
                    sprite_state.color_alpha -= 20;
                    sprite_state.color_green -= 20;
                    sprite_state.color_blue -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        case 3: {
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { retire(); return; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.9800000190734863);
            if (work_short_0 == 0) {
                if (sequence_time >= 180) work_short_0 = 1;
            } else {
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.949999988079071);
                if (sprite_state.color_alpha >= 20) {
                    sprite_state.color_alpha -= 20;
                    sprite_state.color_green -= 20;
                    sprite_state.color_blue -= 20;
                } else {
                    retire();
                    return;
                }
            }
            break;
        }
        case 4: {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            if (owner_action != 740) { retire(); return; }
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_sequence != 1 && owner_sequence != 2) { retire(); return; }
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            unsigned char const prior_alpha = sprite_state.color_alpha;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 1.0);
            if (prior_alpha <= 245) sprite_state.color_alpha = static_cast<unsigned char>(prior_alpha + 10);
            else sprite_state.color_alpha = 255;
            break;
        }
        case 5: {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            if (owner_action != 740) { retire(); return; }
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_sequence != 1 && owner_sequence != 2) { retire(); return; }
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            unsigned char const prior_alpha = sprite_state.color_alpha;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + -1.0);
            if (prior_alpha <= 245) sprite_state.color_alpha = static_cast<unsigned char>(prior_alpha + 10);
            else sprite_state.color_alpha = 255;
            break;
        }
        case 6:
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { retire(); return; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (sequence_time >= 180) { retire(); return; }
            break;
        case 7:
            if (collision_result) { next_sequence_block(); return; }
            motion_core()->velocity_y = static_cast<float>(motion_core()->velocity_y - 0.2f);
            if (work_float_0 > motion_core()->velocity_y) motion_core()->velocity_y = work_float_0;
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { retire(); return; }
            break;
        case 8: {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * 0.9200000166893005);
            sprite_state.scale_y = sprite_state.scale_x;
            if (sprite_state.color_alpha < 20 || sequence_time < 5) { retire(); return; }
            sprite_state.color_alpha -= 20;
            sprite_state.color_green -= 20;
            sprite_state.color_blue -= 20;
            break;
        }
        case 9:
            motion_core()->set_velocity_polar(spawn_params[0], spawn_params[1]);
            sprite_state.position_x +=
                static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
            sprite_state.position_y += motion_core()->velocity_y;
            if (!(sequence_time % 3)) {
                payload[0] = static_cast<float>(-70.0f - static_cast<unsigned>(selector_random_roll(40))); payload[1] = static_cast<float>(static_cast<unsigned>(selector_random_roll(60)) * 0.1f + 4.0); payload[2] = 7.0f;
                reinterpret_cast<AyaObjectSpawnWordCallView *>(this)->spawn_unparented_related_object(903, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f || sequence_time >= 60) { retire(); return; }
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
        scale = static_cast<float>(sprite_state.scale_x + 0.30000001192092896);
        sprite_state.scale_x = scale;
        sprite_state.scale_y = scale;
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 998: {
        sprite_state.rotation_z =
            static_cast<float>(sprite_state.rotation_z + 15.0);
        if (sequence_index == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) > 153
                && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) < 158) {
                sprite_state.position_x = static_cast<float>(
                    static_cast<double>(57 * static_cast<signed char>(sprite_state.facing))
                    + owner->position_x);
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 60.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) > 149
                && *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) < 154) {
                sprite_state.position_x = static_cast<float>(
                    static_cast<double>(57 * static_cast<signed char>(sprite_state.facing))
                    + owner->position_x);
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 94.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) == 158) {
                sprite_state.position_x = static_cast<float>(
                    static_cast<double>(57 * static_cast<signed char>(sprite_state.facing))
                    + owner->position_x);
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 100.0);
            }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) < 150
                || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c) > 158) {
                next_sequence_block();
                reinterpret_cast<unsigned char *>(owner_character)[0x751] = 0;
            }
        }
        if (sequence_index == 1) {
            unsigned char const alpha = sprite_state.color_alpha;
            if (alpha < 10) {
                retire();
                return;
            }
            sprite_state.color_alpha = sprite_state.color_alpha - 10;
        }
        if (advance_frame_and_dispatch())
            retire();
        return;
    }

    case 997:
        if (sequence_index == 0
            && (sprite_state.position_x > 1480.0f
                || sprite_state.position_x < -200.0f)) {
            retire();
            return;
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->velocity_x;
        sprite_state.position_y += motion_core()->velocity_y;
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

} // namespace th105
