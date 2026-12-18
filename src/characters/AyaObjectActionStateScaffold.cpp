#include "battle/AnimationSpriteState.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "characters/CharacterObjectEffects.hpp"
#include "characters/CharacterObjectRuntime.hpp"

#include <stddef.h>

namespace th105 {

class AyaObjectActionStateScaffoldView;
float __fastcall aya_stage_surface_height_at_x(AyaObjectActionStateScaffoldView *object);
int __fastcall aya_is_y_at_or_below_stage_surface(AyaObjectActionStateScaffoldView *object);
int __cdecl selector_random_roll(int limit);
unsigned int __cdecl mt19937_next_u32(void);
extern int g_battle_difficulty;
float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

class FighterOwnedObjectSpawnView {
public:
    int spawn_owned_object_via_manager(
        int object_id, float x, float y,
        int direction, int arg5, int arg6, int arg7);
};

// Partial semantic reconstruction for AyaObject's RTTI-owned primary-vtable
// +0x28 update root @ 0x0061A290.
//
// This is deliberately not the 19,522-byte target root and is not source-present
// or exact credit. Each accepted case below is checked against the target's
// physical action-owner map, raw PE instructions, and canonical-exact callees.
// Unknown actions return false until their complete logical source is reviewed.

class AyaObjectActionStateScaffoldView {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short action, int sequence);
    virtual int set_action_and_finalize(short action);
    virtual int select_sequence(int sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void update_slot_28();
    virtual void render_main();
    virtual void render_to_battle_scene();
    virtual void prepare_render_transform();
    virtual void render_color_mode();
    virtual void initialize_action_entry();

    bool try_dispatch_verified_update_action(int action);
    int has_crossed_stage_surface_while_descending();

    AnimationSpriteState sprite_state;
    unsigned int state_130;
    unsigned char screen_space;
    unsigned char render_to_battle;
    unsigned char unknown_136[2];
    float battle_y_offset;
    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    short sequence_frame_count;
    unsigned char unknown_14a[2];
    short frame_duration;
    unsigned char unknown_14e[2];
    AnimationSequenceFrame *frame_150;
    void *aux_renderer_154;
    AnimationSequenceFrame *frame_158;
    AnimationSequenceBlock *sequence_block;
    AnimationSequenceMap *action_tree;
    unsigned int *wave_handles;
    void *owner_fighter;
    CharacterObjectEffectEmitter *related_object;
    CharacterObjectEffectEmitter *opponent;
    short state_174;
    unsigned char unknown_176[6];
    unsigned char state_17c;
    unsigned char unknown_17d[3];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1ab];
    int lifetime_330;
    unsigned char unknown_334[0x0c];
    float *spawn_params;
    short state_344;
    unsigned char unknown_346[2];
    CharacterObjectEffectEmitter *owner_character;
    CharacterObjectEffectEmitter *parent_object;
    unsigned char unknown_350[0x14];
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_36e[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;

    CharacterObjectRuntime *motion_core()
    {
        return reinterpret_cast<CharacterObjectRuntime *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }

    CharacterObjectEffectEmitter *effect_emitter()
    {
        return reinterpret_cast<CharacterObjectEffectEmitter *>(this);
    }

private:
    void expire()
    {
        --lifetime_330;
    }

    void advance_and_expire()
    {
        if (motion_core()->advance_frame_and_dispatch())
            expire();
    }

    bool outside_common_bounds() const
    {
        return sprite_state.position_x > 1380.0f
            || sprite_state.position_x < -100.0f
            || sprite_state.position_y > 1000.0f
            || sprite_state.position_y < -160.0f;
    }

    void advance_position()
    {
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->component_f0;
        sprite_state.position_y += motion_core()->component_f4;
    }
};

typedef char AyaObjectActionStateScaffold_action_offset[
    offsetof(AyaObjectActionStateScaffoldView, current_action) == 0x13c ? 1 : -1];
typedef char AyaObjectActionStateScaffold_related_34c_offset[
    offsetof(AyaObjectActionStateScaffoldView, parent_object) == 0x34c ? 1 : -1];
typedef char AyaObjectActionStateScaffold_state_174_offset[
    offsetof(AyaObjectActionStateScaffoldView, state_174) == 0x174 ? 1 : -1];
typedef char AyaObjectActionStateScaffold_phase_state_offset[
    offsetof(AyaObjectActionStateScaffoldView, collision_result) == 0x180 ? 1 : -1];
typedef char AyaObjectActionStateScaffold_lifetime_offset[
    offsetof(AyaObjectActionStateScaffoldView, lifetime_330) == 0x330 ? 1 : -1];
typedef char AyaObjectActionStateScaffold_heading_offset[
    offsetof(AyaObjectActionStateScaffoldView, spawn_params) == 0x340 ? 1 : -1];
typedef char AyaObjectActionStateScaffold_owner_offset[
    offsetof(AyaObjectActionStateScaffoldView, owner_character) == 0x348 ? 1 : -1];
typedef char AyaObjectActionStateScaffold_size[
    sizeof(AyaObjectActionStateScaffoldView) == 0x388 ? 1 : -1];

bool AyaObjectActionStateScaffoldView::try_dispatch_verified_update_action(int action)
{
    switch (action) {
    case 800:
        if (collision_result == 5) {
            expire();
            return true;
        }
        if (sequence_index == 0) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 0, 5)) {
                expire();
                return true;
            }
            motion_core()->advance_phase_counter_conditional(1);
            if (collision_result || sequence_time >= 60) {
                next_sequence_block();
                return true;
            }
            if (outside_common_bounds()) {
                expire();
                return true;
            }
        }
        if (sequence_index == 1) {
            float const scale = static_cast<float>(sprite_state.scale_x + 0.05);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
        }
        motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
        advance_position();
        advance_and_expire();
        return true;

    case 801: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        if (sequence_index == 0) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 3, 7)) {
                expire();
                return true;
            }
            if (!(sequence_time % 2)) {
                float payload[3] = {spawn_params[0], 0.0f, 2.0f};
                effect_emitter()->spawn_unparented_related_object(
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
                return true;
            }
            spawn_params[0] = static_cast<float>(spawn_params[0] + spawn_params[1]);
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], 40.0f);
            sprite_state.rotation_z = spawn_params[0];
            advance_position();
        }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + 0.1000000014901161);
            if (alpha < 5) {
                expire();
                return true;
            }
            alpha -= 5;
        }
        if (sequence_index == 2) {
            if (alpha < 20) {
                expire();
                return true;
            }
            alpha -= 20;
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            expire();
        }
        return true;
    }

    case 804:
        if (collision_result == 5) {
            expire();
            return true;
        }
        if (sequence_index == 0) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 3, 10)) {
                expire();
                return true;
            }
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                next_sequence_block();
                return true;
            }
            if (outside_common_bounds()) {
                expire();
                return true;
            }
            if (sequence_time > 60) {
                next_sequence_block();
                return true;
            }
        }
        motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
        spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
        if (spawn_params[1] < 1.0f)
            spawn_params[1] = 1.0f;
        advance_position();
        advance_and_expire();
        return true;

    case 807: {
        if (collision_result == 5
            || (!sequence_index
                && effect_emitter()->emit_repeated_effects_for_owner_state(0, 0, 10))) {
            expire();
            return true;
        }
        if (sequence_index == 0) {
            if (collision_result == 6 && ++graze_count < 5) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                select_sequence(2);
                return true;
            }
            if (!(sequence_time % 5)) {
                float payload[3] = {0.0f, 0.0f, 1.0f};
                reinterpret_cast<FighterOwnedObjectSpawnView *>(owner_character)
                    ->spawn_owned_object_via_manager(
                        807, sprite_state.position_x, sprite_state.position_y,
                        static_cast<unsigned char>(sprite_state.facing),
                        1, reinterpret_cast<int>(payload), 3);
            }
        }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 1) {
            if (alpha <= 15) {
                expire();
                return true;
            }
            alpha -= 15;
            sprite_state.rotation_z =
                static_cast<float>(sprite_state.rotation_z + 10.0);
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + 0.05000000074505806);
        }
        if (sequence_index == 0) {
            motion_core()->component_f0 =
                static_cast<float>(motion_core()->component_f0 - 0.6000000238418579);
            sprite_state.rotation_z =
                static_cast<float>(sprite_state.rotation_z + 40.0);
        }
        if (sequence_index == 2) {
            motion_core()->component_f0 =
                static_cast<float>(motion_core()->component_f0 * 0.8999999761581421);
        }
        advance_position();
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            expire();
        }
        return true;
    }

    case 810: {
        if (collision_result == 5
            || (sequence_index < 3
                && effect_emitter()->emit_repeated_effects_for_owner_state(0, 5, 10))) {
            expire();
            return true;
        }
        short const sequence = sequence_index;
        if (sequence == 0 || sequence == 2) {
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                select_sequence(3);
                return true;
            }
            if (outside_common_bounds()) {
                expire();
                return true;
            }
            if (frame_timer > 60
                || (sequence == 2
                    && (!aya_is_y_at_or_below_stage_surface(this)
                        || aya_stage_surface_height_at_x(this)
                            > sprite_state.position_y))) {
                select_sequence(3);
                return true;
            }
        }
        if (sequence == 1) {
            if (collision_result == 6 && ++graze_count < 20) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                select_sequence(2);
                return true;
            }
            if (has_crossed_stage_surface_while_descending()) {
                select_sequence(2);
                sprite_state.position_y = aya_stage_surface_height_at_x(this);
                spawn_params[0] = 0.0f;
                spawn_params[1] = 6.0f;
                sprite_state.rotation_z = spawn_params[0];
                float payload[3] = {spawn_params[0], 0.0f, 3.0f};
                effect_emitter()->spawn_unparented_related_object(
                    810, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f) {
                expire();
                return true;
            }
            if (frame_timer > 60 || collision_result)
                select_sequence(2);
        }
        if (sequence_index == 3) {
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
        }
        motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
        advance_position();
        advance_and_expire();
        return true;
    }

    case 811: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        if (sequence_index == 0) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 0, 7)) {
                expire();
                return true;
            }
            if (!(sequence_time % 3)) {
                float payload[3] = {spawn_params[0], 0.0f, 2.0f};
                effect_emitter()->spawn_unparented_related_object(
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
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            sprite_state.rotation_z = spawn_params[0];
            advance_position();
        }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + 0.1000000014901161);
            if (alpha < 5) {
                expire();
                return true;
            }
            alpha -= 5;
        }
        if (sequence_index == 2) {
            if (alpha < 20) {
                expire();
                return true;
            }
            alpha -= 20;
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            expire();
        }
        return true;
    }

    case 812: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 1) {
            if (alpha < 20) {
                expire();
                return true;
            }
            alpha -= 20;
            sprite_state.position_x = static_cast<float>(
                static_cast<double>(sprite_state.position_x)
                + 8 * static_cast<signed char>(sprite_state.facing));
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        } else if (sequence_index == 2) {
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 0.5f)
                spawn_params[1] = 0.5f;
            bool const negative_counter = sequence_time < 0;
            advance_position();
            sprite_state.position_y = static_cast<float>(
                sprite_state.position_y + motion_core()->component_f4 * 0.25);
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + work_float_1);
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.01999999955296516);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (!negative_counter) {
                if (alpha <= 5) {
                    expire();
                    return true;
                }
                alpha -= 5;
            }
        } else if (sequence_index == 0) {
            if (!frame_index
                && effect_emitter()->emit_repeated_effects_for_owner_state(0, 0, 4)) {
                expire();
                return true;
            }
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            work_short_0 += 10;
            if (work_short_0 > 90)
                work_short_0 = 90;
            spawn_params[0] = static_cast<float>(spawn_params[0] + 5.0);
            float const stage_phase = static_cast<float>(work_short_0);
            work_float_2 = static_cast<float>(
                lookup_orientation_sine_quantized_abs(stage_phase) * spawn_params[1]);
            float const oriented_phase = static_cast<float>(
                static_cast<double>(spawn_params[0])
                * static_cast<signed char>(sprite_state.facing));
            sprite_state.position_x = static_cast<float>(
                lookup_orientation_cosine_quantized_abs(oriented_phase) * work_float_2
                + work_float_0);
            sprite_state.position_y = static_cast<float>(
                lookup_orientation_sine_quantized_abs(oriented_phase) * work_float_2
                + work_float_1);
            sprite_state.rotation_z = static_cast<float>(
                -spawn_params[0]
                - 90 * static_cast<signed char>(sprite_state.facing));
            work_float_0 = static_cast<float>(
                static_cast<double>(work_float_0)
                + 8 * static_cast<signed char>(sprite_state.facing));
        }
        if (sprite_state.position_x > 1580.0f
            || sprite_state.position_x < -300.0f
            || sprite_state.position_y > 1200.0f
            || sprite_state.position_y < -300.0f) {
            expire();
            return true;
        }
        advance_and_expire();
        return true;
    }

    case 815: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        CharacterObjectEffectEmitter *const owner = owner_character;
        short const owner_action = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13c);
        short const owner_sequence = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13e);
        if (owner_action >= 520 && owner_action <= 524) {
            if (owner_sequence > 1 && sequence_index <= 1) {
                select_sequence(2);
                return true;
            }
        } else if (sequence_index <= 1) {
            select_sequence(2);
            return true;
        }
        if (sequence_index < 2) {
            if (owner_action >= 520 && owner_action <= 523) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
        }
        advance_and_expire();
        return true;
    }

    case 816: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        CharacterObjectEffectEmitter *const owner = owner_character;
        short const owner_action = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13c);
        short const owner_sequence = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13e);
        if (owner_action < 525 || owner_action > 529) {
            if (sequence_index < 2) {
                select_sequence(2);
                return true;
            }
        } else if (sequence_index < 2) {
            if (owner_action == 529) {
                if (owner_sequence == 0 || owner_sequence >= 16) {
                    select_sequence(2);
                    return true;
                }
            } else if (owner_sequence >= 3) {
                select_sequence(2);
                return true;
            }
            if (owner_action >= 525 && owner_action <= 528) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            } else if (owner_action == 529) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = owner->position_y + spawn_params[1];
            }
        }
        advance_and_expire();
        return true;
    }

    case 817: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 0) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 4, 3)) {
                expire();
                return true;
            }
            if (!(sequence_time % 2)) {
                float payload[3] = {spawn_params[0], 0.0f, 2.0f};
                effect_emitter()->spawn_unparented_related_object(
                    817, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6 && ++graze_count < 10) {
                ++remaining_hits;
                collision_result = 0;
            }
            motion_core()->advance_phase_counter_conditional(3);
            if (sequence_time >= 10)
                remaining_hits = 0;
            if (!remaining_hits) {
                spawn_params[1] = static_cast<float>(
                    spawn_params[1] * 0.8500000238418579);
                if (alpha < 10) {
                    expire();
                    return true;
                }
                alpha -= 10;
            }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
        } else if (sequence_index == 1) {
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            if (alpha < 15) {
                expire();
                return true;
            }
            alpha -= 15;
        } else if (sequence_index == 2) {
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 * 0.949999988079071);
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (alpha < 20) {
                expire();
                return true;
            }
            alpha -= 20;
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            expire();
        }
        return true;
    }

    case 820: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        short sequence = sequence_index;
        if (sequence == 0 || sequence == 4) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 5, 10)) {
                expire();
                return true;
            }
        }
        if (sequence == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = owner->position_y;
            if (!(sequence_time % 5)) {
                float payload[3] = {
                    0.0f,
                    0.0f,
                    static_cast<float>((mt19937_next_u32() & 1u) + 2u),
                };
                effect_emitter()->spawn_unparented_related_object(
                    820, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            short const owner_action = *reinterpret_cast<short *>(
                reinterpret_cast<unsigned char *>(owner) + 0x13c);
            short const owner_sequence = *reinterpret_cast<short *>(
                reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_action != 540 || owner_sequence > 1)
                next_sequence_block();
        }

        sequence = sequence_index;
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence == 1) {
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.2000000029802322);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (alpha <= 15) {
                expire();
                return true;
            }
            alpha -= 15;
        }
        if (sequence == 2 || sequence == 3) {
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 30.0);
            float const scale = static_cast<float>(
                sprite_state.scale_x + work_float_0);
            sprite_state.scale_x = scale;
            work_float_0 = static_cast<float>(work_float_0 - 0.05000000074505806);
            if (work_float_0 < 0.0099999998f)
                work_float_0 = 0.0099999998f;
            sprite_state.scale_y = sprite_state.scale_x;
            if (alpha <= 15) {
                expire();
                return true;
            }
            alpha -= 15;
        }
        if (sequence == 4 || sequence == 6) {
            if (collision_result == 6 && ++graze_count < 20) {
                ++remaining_hits;
                collision_result = 0;
            }
            if (frame_timer > 30
                || collision_result
                || aya_stage_surface_height_at_x(this) >= sprite_state.position_y) {
                select_sequence(5);
                return true;
            }
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f) {
                expire();
                return true;
            }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
        }
        if (sequence == 5) {
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0);
            if (spawn_params[1] < 1.0f)
                spawn_params[1] = 1.0f;
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 6) {
            expire();
        }
        return true;
    }

    case 821: {
        if (collision_result == 5) { expire(); return true; }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        short sequence = sequence_index;
        if (sequence == 0) {
            work_short_4 += 6;
            if (work_short_4 >= 90) work_short_4 = 90;
            work_float_0 = static_cast<float>(work_float_0 + 0.05000000074505806);
            float const scale = static_cast<float>(lookup_orientation_sine(work_short_4) + 1.0 + work_float_0);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
        }
        if (sequence == 1) {
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 0.5f) spawn_params[1] = 0.5f;
            bool const negative_counter = sequence_time < 0;
            advance_position();
            sprite_state.position_y = static_cast<float>(sprite_state.position_y + motion_core()->component_f4 * 0.25);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + work_float_1);
            float const scale = static_cast<float>(sprite_state.scale_x + 0.01999999955296516);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            if (!negative_counter) { if (alpha <= 5) { expire(); return true; } alpha -= 5; }
        }
        if (sequence == 2) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_action != 545 || owner_sequence == 2) { expire(); return true; }
            sprite_state.position_x = static_cast<float>(static_cast<double>(owner->position_x) + 20 * static_cast<signed char>(sprite_state.facing));
            sprite_state.position_y = owner->position_y;
        }
        if (sequence == 3) {
            motion_core()->component_f0 = static_cast<float>(motion_core()->component_f0 - 0.5);
            if (motion_core()->component_f0 < 10.0f) motion_core()->component_f0 = 10.0f;
            if (collision_result == 5 || sprite_state.position_x > 1480.0f || sprite_state.position_x < -200.0f || effect_emitter()->emit_repeated_effects_for_owner_state(0, 2, 5)) { expire(); return true; }
            if (collision_result == 6 && ++graze_count < 20) { ++remaining_hits; collision_result = 0; }
            if (collision_result || sequence_time >= 90 || !aya_is_y_at_or_below_stage_surface(this) || aya_stage_surface_height_at_x(this) > sprite_state.position_y) {
                remaining_hits = 0; next_sequence_block();
            } else { advance_position(); }
        }
        sequence = sequence_index;
        if (sequence == 4) advance_position();
        if (sequence == 5) {
            float const scale = static_cast<float>(sprite_state.scale_x + 0.2000000029802322);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 15.0);
            if (alpha <= 20) { expire(); return true; } alpha -= 20;
        }
        if (sequence == 6) {
            float const scale = static_cast<float>(sprite_state.scale_x + 0.1500000059604645);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 25.0);
            if (alpha <= 10) { expire(); return true; } alpha -= 10;
        }
        if (motion_core()->advance_frame_and_dispatch()) expire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 1) expire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 5) expire();
        return true;
    }

    case 822: {
        if (collision_result == 5) {
            expire();
            return true;
        }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 0) {
            if (effect_emitter()->emit_repeated_effects_for_owner_state(0, 4, 3)) {
                expire();
                return true;
            }
            if (!(sequence_time % 2)) {
                float payload[3] = {spawn_params[0], 0.0f, 2.0f};
                effect_emitter()->spawn_unparented_related_object(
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
                if (alpha < 10) {
                    expire();
                    return true;
                }
                alpha -= 10;
            }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
            if (sprite_state.position_x > 1480.0f
                || sprite_state.position_x < -200.0f
                || sprite_state.position_y > 1480.0f
                || sprite_state.position_y < -400.0f) {
                expire();
                return true;
            }
        } else if (sequence_index == 1) {
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 10.0);
            if (alpha < 15) {
                expire();
                return true;
            }
            alpha -= 15;
        } else if (sequence_index == 2) {
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 * 0.949999988079071);
            float const scale = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            if (alpha < 20) {
                expire();
                return true;
            }
            alpha -= 20;
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            expire();
        }
        return true;
    }

    case 825:
        if (collision_result == 5) {
            expire();
            return true;
        }
        if (sequence_index == 0) {
            motion_core()->component_f0 = static_cast<float>(
                (static_cast<double>(spawn_params[0] - sprite_state.position_x) / 1280.0)
                * 40.0 * static_cast<double>(sprite_state.facing));
            motion_core()->component_f4 = static_cast<float>(
                (static_cast<double>(spawn_params[1] - sprite_state.position_y) / 1280.0) * 40.0);
            if (state_174 < 0) {
                select_sequence(2);
                motion_core()->component_f0 = 0.0f;
                motion_core()->component_f4 = 0.0f;
                return true;
            }
            if (sequence_time >= 120) {
                next_sequence_block();
                motion_core()->component_f0 = 30.0f;
                motion_core()->component_f4 = -30.0f;
                return true;
            }
        } else if (sequence_index == 1) {
            if (state_174 < 0 || sequence_time >= 15
                || static_cast<signed char>(remaining_hits) <= 0) {
                select_sequence(2);
                motion_core()->component_f0 =
                    static_cast<float>(motion_core()->component_f0 * 0.1f);
                motion_core()->component_f4 =
                    static_cast<float>(motion_core()->component_f4 * 0.1f);
                return true;
            }
        } else if (sequence_index == 2) {
            motion_core()->component_f4 =
                static_cast<float>(motion_core()->component_f4 + 0.5);
            motion_core()->component_f0 =
                static_cast<float>(motion_core()->component_f0 + 0.25);
            if (sprite_state.position_x > 1380.0f
                || sprite_state.position_x < -100.0f
                || sprite_state.position_y > 1000.0f
                || sprite_state.position_y < -200.0f) {
                expire();
                return true;
            }
        }
        advance_position();
        advance_and_expire();
        return true;

    case 826: {
        short const sequence = sequence_index;
        if (sequence == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            if (owner_action == 565 || owner_action == 567) {
                short const owner_frame = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x140);
                short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
                if (!owner_frame && !owner_sequence) { expire(); return true; }
            } else {
                if (owner_action >= 50 && owner_action <= 149) { expire(); return true; }
                if (owner_action >= 500 && owner_action <= 700) { expire(); return true; }
            }
            if (!remaining_hits) { expire(); return true; }
            float const owner_y = owner->position_y;
            float const stage_height = aya_stage_surface_height_at_x(this);
            if (stage_height >= owner_y && spawn_params[0] == 1.0f) { expire(); return true; }
            if (stage_height < owner_y && spawn_params[0] == 0.0f) { expire(); return true; }
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            float payload[3];
            payload[0] = static_cast<float>(selector_random_roll(100) - 50);
            payload[1] = static_cast<float>(selector_random_roll(100) - 50);
            payload[2] = 1.0f;
            if (!(sequence_time % 20)) {
                effect_emitter()->spawn_unparented_related_object(
                    861, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6) {
                if (++graze_count >= 5) { expire(); return true; }
                ++remaining_hits;
                collision_result = 0;
            }
            if (collision_result) {
                if (++work_short_0 >= 6) { collision_result = 0; work_short_0 = 0; }
            }
        }
        if (sequence_index == 1) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.position_x = owner->position_x;
            reinterpret_cast<unsigned char *>(this)[0x113] -= 10;
            sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            float const scale = static_cast<float>(sprite_state.scale_x + work_float_0);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 20.0);
            work_float_0 = static_cast<float>(work_float_0 - 0.02999999932944775);
            if (work_float_0 < 0.0099999998f) work_float_0 = 0.0099999998f;
        }
        advance_and_expire();
        return true;
    }

    case 850: {
        float velocity_x = motion_core()->component_f0;
        if (sequence_index < 2) {
            velocity_x = static_cast<float>(velocity_x - 0.4000000059604645);
            motion_core()->component_f0 = velocity_x;
            if (velocity_x < 1.0f)
                motion_core()->component_f0 = 1.0f;
            if (!(sequence_time % 10)) {
                effect_emitter()->emit_fighter_effect_433cc0(
                    129, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1);
            }
            if (sequence_time % 10 == 5) {
                effect_emitter()->emit_fighter_effect_433cc0(
                    129, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(-sprite_state.facing), 1);
            }
        } else {
            velocity_x = static_cast<float>(velocity_x - 0.2000000029802322);
            motion_core()->component_f0 = velocity_x;
            if (velocity_x < 0.0f)
                motion_core()->component_f0 = 0.0f;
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
            static_cast<float>(sprite_state.facing) * motion_core()->component_f0;
        advance_and_expire();
        return true;
    }

    case 851: {
        if (sequence_index < 2) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = owner->position_y;
            int const facing_offset =
                100 * static_cast<signed char>(sprite_state.facing);
            if (!(sequence_time % 10)) {
                effect_emitter()->emit_fighter_effect_433cc0(
                    129,
                    static_cast<float>(
                        static_cast<double>(sprite_state.position_x) - facing_offset),
                    sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1);
            }
            if (sequence_time % 10 == 5) {
                effect_emitter()->emit_fighter_effect_433cc0(
                    129,
                    static_cast<float>(
                        static_cast<double>(sprite_state.position_x) + facing_offset),
                    sprite_state.position_y,
                    static_cast<unsigned char>(-sprite_state.facing), 1);
            }
        }
        if (sequence_index != 1) {
            advance_and_expire();
            return true;
        }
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
        short const owner_action = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13c);
        short const owner_sequence = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13e);
        if (owner_action != 601) {
            next_sequence_block();
            return true;
        }
        if (owner_sequence <= 1) {
            advance_and_expire();
            return true;
        }
        next_sequence_block();
        return true;
    }

    case 852: {
        short const sequence = sequence_index;
        if (sequence == 0) {
            if (!(sequence_time % 12)) {
                float payload[3] = {static_cast<float>(20 - selector_random_roll(40)), static_cast<float>(selector_random_roll(10) + 50), 2.0f};
                float const x = sprite_state.facing == 1 ? -100.0f : 1380.0f;
                float const y = static_cast<float>(selector_random_roll(640));
                effect_emitter()->spawn_unparented_related_object(852, x, y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (!(sequence_time % 40)) {
                float payload[3] = {static_cast<float>(15 - selector_random_roll(30)), static_cast<float>(selector_random_roll(10) + 35), 3.0f};
                float const x = sprite_state.facing == 1 ? -100.0f : 1380.0f;
                float const y = static_cast<float>(selector_random_roll(640));
                effect_emitter()->spawn_unparented_related_object(852, x, y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (!(sequence_time % 15)) {
                float payload[3] = {0.0f, 0.0f, 1.0f};
                float const y = static_cast<float>(selector_random_roll(640) - 180);
                float const x = sprite_state.facing == 1 ? static_cast<float>(-400 - selector_random_roll(128)) : static_cast<float>(selector_random_roll(128) + 1680);
                effect_emitter()->spawn_unparented_related_object(852, x, y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (sequence_time >= 240) { work_float_1 = static_cast<float>(work_float_1 - 0.5); if (work_float_1 < 0.0f) work_float_1 = 0.0f; }
            else { work_float_1 = static_cast<float>(work_float_1 + 0.5); if (work_float_1 > 7.0f) work_float_1 = 7.0f; }
            if (sequence_time == 240) { expire(); return true; }
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(opponent) + 0x174) <= 0) { expire(); return true; }
            CharacterObjectEffectEmitter *const owner = owner_character;
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x174) <= 0) { expire(); return true; }
            CharacterObjectEffectEmitter *const owner_target = owner->opponent;
            signed char const nested_facing = *reinterpret_cast<signed char *>(reinterpret_cast<unsigned char *>(owner_target) + 0x104);
            float const rate = sprite_state.facing == -1 ? static_cast<float>(-static_cast<double>(nested_facing) * work_float_1) : static_cast<float>(static_cast<double>(nested_facing) * work_float_1);
            *reinterpret_cast<float *>(reinterpret_cast<unsigned char *>(owner) + 0x6ac) = rate;
        }
        if (sequence_index == 1) {
            motion_core()->set_oriented_components_f0_f4(-10.0f, 100.0f);
            sprite_state.rotation_z = -10.0f;
            if ((sprite_state.facing == 1 && sprite_state.position_x > 1880.0f) || (sprite_state.facing == -1 && sprite_state.position_x < -600.0f)) { expire(); return true; }
        }
        if (sequence_index == 2 || sequence_index == 3) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + work_float_0);
            if (sequence_time == 120) { expire(); return true; }
        }
        advance_position();
        if (motion_core()->advance_frame_and_dispatch()) expire();
        return true;
    }

    case 853: {
        if (collision_result == 5) { expire(); return true; }
        if (sequence_index == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = owner->position_y;
            if (!(sequence_time % 5)) {
                float payload[3] = {0.0f, 0.0f, static_cast<float>((mt19937_next_u32() & 1u) + 2u)};
                effect_emitter()->spawn_unparented_related_object(853, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_action != 603 || owner_sequence > 1) next_sequence_block();
        }
        short sequence = sequence_index;
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence == 1) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 10.0);
            float const scale = static_cast<float>(sprite_state.scale_x + 0.300000011920929);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            if (alpha <= 15) { expire(); return true; } alpha -= 15;
        }
        if (sequence == 2 || sequence == 3) {
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + 30.0);
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + work_float_0);
            work_float_0 = static_cast<float>(work_float_0 - 0.05000000074505806);
            if (work_float_0 < 0.0099999998f) work_float_0 = 0.0099999998f;
            sprite_state.scale_y = sprite_state.scale_x;
            if (alpha <= 15) { expire(); return true; } alpha -= 15;
        }
        if (sequence == 4) {
            if (collision_result == 6 && ++graze_count < 20) { ++remaining_hits; collision_result = 0; }
            motion_core()->advance_phase_counter_conditional(3);
            if (sequence_time > 60 || collision_result || aya_stage_surface_height_at_x(this) >= sprite_state.position_y) { select_sequence(5); return true; }
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f) { expire(); return true; }
            advance_position();
        }
        if (sequence == 5) {
            float const scale = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]); advance_position();
        }
        if (sequence == 6) {
            if (collision_result == 6 && ++graze_count < 5) { ++remaining_hits; collision_result = 0; }
            if (sequence_time > 60 || collision_result || aya_stage_surface_height_at_x(this) >= sprite_state.position_y) {
                select_sequence(7);
            } else {
                if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || aya_stage_surface_height_at_x(this) >= sprite_state.position_y) { expire(); return true; }
                advance_position();
            }
        }
        sequence = sequence_index;
        if (sequence == 7) {
            float const scale = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 3.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]); advance_position();
        }
        if (sequence == 8) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.2000000029802322);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.1000000014901161);
        }
        if (motion_core()->advance_frame_and_dispatch()) expire();
        if (!sequence_time && !frame_timer && !frame_index && (sequence_index == 6 || sequence_index == 7)) { expire(); return true; }
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 8) expire();
        return true;
    }

    case 854: {
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 0) {
            if (!(sequence_time % 2)) {
                float payload[3] = {spawn_params[0], 0.0f, 2.0f};
                effect_emitter()->spawn_unparented_related_object(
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
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], 40.0f);
            sprite_state.rotation_z = spawn_params[0];
            advance_position();
        }
        if (sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(
                sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_y = static_cast<float>(
                sprite_state.scale_y + 0.1000000014901161);
            if (alpha < 5) {
                expire();
                return true;
            }
            alpha -= 5;
        }
        if (sequence_index == 2) {
            if (alpha < 20) {
                expire();
                return true;
            }
            alpha -= 20;
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 2) {
            expire();
        }
        return true;
    }

    case 855:
        if (sequence_index == 1) {
            if (!(sequence_time % 5)) {
                effect_emitter()->emit_fighter_effect_433cc0(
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
                motion_core()->component_f0 = 0.0f;
                if (work_short_0 > 3) {
                    collision_result = 0;
                    motion_core()->component_f0 = 30.0f;
                    work_short_0 = 0;
                }
            }
            if (static_cast<signed char>(remaining_hits) <= 0)
                next_sequence_block();
        }
        if (sequence_index == 2) {
            remaining_hits = 0;
            sprite_state.scale_y =
                static_cast<float>(sprite_state.scale_y * 0.8999999761581421);
            sprite_state.scale_x =
                static_cast<float>(sprite_state.scale_x + 0.2000000029802322);
        }
        if (sprite_state.position_x < -300.0f
            || sprite_state.position_x >= 1680.0f) {
            expire();
            return true;
        }
        sprite_state.position_x +=
            static_cast<float>(sprite_state.facing) * motion_core()->component_f0;
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        return true;

    case 856: {
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        if (sequence_index == 0) {
            if (!(sequence_time % 2)) {
                float payload[3] = {spawn_params[0], 0.0f, 2.0f};
                effect_emitter()->spawn_unparented_related_object(
                    854, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6) { ++remaining_hits; collision_result = 0; }
            if (collision_result) next_sequence_block();
            spawn_params[0] = static_cast<float>(spawn_params[0] + spawn_params[1]);
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], 40.0f);
            sprite_state.rotation_z = spawn_params[0];
            advance_position();
        }
        if (sequence_index == 1) {
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.1000000014901161);
            if (alpha < 5) { expire(); return true; }
            alpha -= 5;
        }
        if (sequence_index == 2) {
            if (alpha < 20) { expire(); return true; }
            alpha -= 20;
        }
        if (motion_core()->advance_frame_and_dispatch()) expire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 2) expire();
        return true;
    }

    case 861: {
        if (sequence_index == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(
                reinterpret_cast<unsigned char *>(owner) + 0x13c);
            if (owner_action >= 50 && owner_action <= 149) {
                expire();
                return true;
            }
            if (!remaining_hits) {
                expire();
                return true;
            }
            float const owner_y = owner->position_y;
            float const stage_height = aya_stage_surface_height_at_x(this);
            if (stage_height >= owner_y && spawn_params[0] == 1.0f) {
                expire();
                return true;
            }
            if (stage_height < owner_y && spawn_params[0] == 0.0f) {
                expire();
                return true;
            }
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = static_cast<float>(
                static_cast<double>(owner->position_y) + 100.0);
            float payload[3];
            payload[0] = static_cast<float>(selector_random_roll(100) - 50);
            payload[1] = static_cast<float>(selector_random_roll(100) - 50);
            payload[2] = 1.0f;
            if (!(sequence_time % 15)) {
                effect_emitter()->spawn_unparented_related_object(
                    861, sprite_state.position_x, sprite_state.position_y,
                    static_cast<unsigned char>(sprite_state.facing), 1,
                    reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        if (collision_result) {
            if (++work_short_0 >= 6) {
                collision_result = 0;
                work_short_0 = 0;
            }
        }
        if (sequence_index == 1) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            sprite_state.position_x = owner->position_x;
            reinterpret_cast<unsigned char *>(this)[0x113] -= 10;
            sprite_state.position_y = static_cast<float>(
                static_cast<double>(owner->position_y) + 100.0);
            float const scale = static_cast<float>(
                sprite_state.scale_x + work_float_0);
            sprite_state.scale_x = scale;
            sprite_state.scale_y = scale;
            sprite_state.rotation_z = static_cast<float>(
                sprite_state.rotation_z + 20.0);
            work_float_0 = static_cast<float>(work_float_0 - 0.02999999932944775);
            if (work_float_0 < 0.0099999998f)
                work_float_0 = 0.0099999998f;
        }
        advance_and_expire();
        return true;
    }

    case 862: {
        CharacterObjectEffectEmitter *const owner = owner_character;
        short const owner_action = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13c);
        short const owner_sequence = *reinterpret_cast<short *>(
            reinterpret_cast<unsigned char *>(owner) + 0x13e);
        if (owner_action == 612 || owner_action == 662) {
            if (owner_sequence > 1 && sequence_index <= 1) {
                select_sequence(2);
                return true;
            }
        } else if (sequence_index <= 1) {
            select_sequence(2);
            return true;
        }
        if (sequence_index < 2) {
            if (owner_action == 612 || owner_action == 662) {
                sprite_state.position_x = owner->position_x;
                sprite_state.position_y = static_cast<float>(
                    static_cast<double>(owner->position_y) + 90.0);
            }
        }
        if (motion_core()->advance_frame_and_dispatch())
            expire();
        if (!sequence_time && !frame_timer && !frame_index
            && sequence_index == 3) {
            expire();
        }
        return true;
    }

    case 900: {
        switch (sequence_index) {
        case 0: {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_action != 710 || (owner_sequence != 1 && owner_sequence != 2)) { expire(); return true; }
            if (!*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x186))
                sprite_state.position_x = static_cast<float>(static_cast<double>(spawn_params[1]) * sprite_state.facing + sprite_state.position_x);
            owner->position_x = sprite_state.position_x;
            owner->position_y = sprite_state.position_y;
            if (sprite_state.position_x > 0.0f && sprite_state.position_x < 1280.0f && owner_sequence == 2)
                reinterpret_cast<AyaObjectActionStateScaffoldView *>(owner)->select_sequence(1);
            if (((sprite_state.position_x >= 1280.0f && sprite_state.facing == 1) || (sprite_state.position_x <= 0.0f && sprite_state.facing == -1)) && !work_short_0) {
            switch (g_battle_difficulty) {
            case 0: {
                float i = 0.0f; do { float payload[3] = {static_cast<float>(i * 20.0f + 170.0f), 6.0f, 3.0f}; effect_emitter()->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 2.0f); break; }
            case 1: {
                float i = 0.0f; do { float payload[3] = {static_cast<float>(i * 20.0f + 150.0f), 6.0f, 3.0f}; effect_emitter()->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 4.0f); break; }
            case 2: {
                float i = 0.0f; do { float payload[3] = {static_cast<float>(i * 20.0f + 140.0f), 6.0f, 3.0f}; effect_emitter()->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 5.0f); break; }
            case 3: {
                float i = 0.0f; do { float payload[3] = {static_cast<float>(i * 20.0f + 120.0f), 6.0f, 3.0f}; effect_emitter()->spawn_unparented_related_object(900, sprite_state.position_x, static_cast<float>(sprite_state.position_y + 100.0), static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3); i += 1.0f; } while (i < 6.0f); break; }
            default: break;
            }
                if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e) == 1)
                    reinterpret_cast<AyaObjectActionStateScaffoldView *>(owner)->next_sequence_block();
                work_short_0 = 1;
            }
            if (sprite_state.position_x < 2000.0f && sprite_state.position_x > -720.0f) break;
            short &owner_state_730 = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x730);
            if (!owner_state_730) { owner_state_730 = 1; if (static_cast<unsigned int>(g_battle_difficulty) <= 1u) owner_state_730 = 3; }
            if (owner_state_730 == 2) owner_state_730 = 3;
            expire(); return true;
        }
        case 1:
        case 2:
            if (!parent_object) { expire(); return true; }
            sprite_state.position_x = parent_object->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(parent_object->position_y) + 100.0);
            break;
        case 3:
            motion_core()->advance_phase_counter_conditional(2);
            if (collision_result == 6 && ++graze_count < 5) { ++remaining_hits; collision_result = 0; }
            if (collision_result || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { next_sequence_block(); return true; }
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { expire(); return true; }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
            break;
        case 4: {
            float const scale = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_x = scale; sprite_state.scale_y = scale;
            spawn_params[1] = static_cast<float>(spawn_params[1] - 1.0); if (spawn_params[1] < 1.0f) spawn_params[1] = 1.0f;
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]); advance_position();
            break;
        }
        case 5: {
            CharacterObjectEffectEmitter *const owner = owner_character;
            owner->position_x = sprite_state.position_x; owner->position_y = sprite_state.position_y;
            sprite_state.position_x = static_cast<float>(static_cast<double>(sprite_state.facing) * motion_core()->component_f0 + sprite_state.position_x);
            sprite_state.position_y = static_cast<float>(sprite_state.position_y - motion_core()->component_f4);
            motion_core()->component_f0 = static_cast<float>(motion_core()->component_f0 - 0.75); if (motion_core()->component_f0 < 10.0f) motion_core()->component_f0 = 10.0f;
            if (sequence_time >= 20) { *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x730) = 1; expire(); return true; }
            break;
        }
        default: break;
        }
        if (motion_core()->advance_frame_and_dispatch()) expire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 5) expire();
        return true;
    }

    case 901: {
        if (collision_result == 5) { expire(); return true; }
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        switch (sequence_index) {
        case 0:
            if (!(sequence_time % 10)) {
                float payload[3] = {spawn_params[0], 0.0f, 1.0f};
                effect_emitter()->spawn_unparented_related_object(901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            spawn_params[0] = static_cast<float>(work_float_0 + work_float_1 - 90.0);
            work_float_1 = static_cast<float>(work_float_1 - 2.0);
            if (work_float_1 < 0.0f) work_float_1 = 0.0f;
            if (collision_result == 6 && ++graze_count < 5) { ++remaining_hits; collision_result = 0; }
            motion_core()->advance_phase_counter_conditional(5);
            if (collision_result || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) next_sequence_block();
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 5.0f) spawn_params[1] = 5.0f;
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            sprite_state.rotation_z = spawn_params[0];
            advance_position();
            if (work_float_1 == 0.0f && ++work_short_0 >= 300) {
                if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { expire(); return true; }
            }
            break;
        case 1:
            if (alpha < 20) { expire(); return true; }
            alpha -= 20;
            break;
        case 2:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.1000000014901161);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y + 0.1000000014901161);
            if (alpha < 5) { expire(); return true; }
            alpha -= 5;
            break;
        case 3:
            if (!(sequence_time % 10)) {
                float payload[3] = {spawn_params[0], 0.0f, 1.0f};
                effect_emitter()->spawn_unparented_related_object(901, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (collision_result == 6 && ++graze_count < 20) { ++remaining_hits; collision_result = 0; }
            motion_core()->advance_phase_counter_conditional(5);
            if (collision_result || *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) next_sequence_block();
            spawn_params[1] = static_cast<float>(spawn_params[1] - 0.5);
            if (spawn_params[1] < 5.0f) spawn_params[1] = 5.0f;
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            sprite_state.rotation_z = spawn_params[0];
            advance_position();
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { expire(); return true; }
            break;
        default:
            break;
        }
        if (motion_core()->advance_frame_and_dispatch()) expire();
        if (!sequence_time && !frame_timer && !frame_index && sequence_index == 3) expire();
        return true;
    }

    case 902: {
        if (sequence_index >= 2) {
            motion_core()->component_f0 = static_cast<float>(motion_core()->component_f0 - 0.2000000029802322);
            if (motion_core()->component_f0 < 0.0f) motion_core()->component_f0 = 0.0f;
        } else {
            motion_core()->component_f0 = static_cast<float>(motion_core()->component_f0 - 0.4000000059604645);
            if (motion_core()->component_f0 < 3.0f) motion_core()->component_f0 = 3.0f;
            if (sprite_state.facing == 1 && sprite_state.position_x >= 1240.0f) sprite_state.facing = -1;
            if (sprite_state.facing == -1 && sprite_state.position_x <= 40.0f) sprite_state.facing = 1;
            if (!(sequence_time % 3)) {
                work_float_0 = static_cast<float>(work_float_0 - 16.0);
                if (work_float_0 <= -180.0f) work_float_0 = static_cast<float>(work_float_0 + 360.0);
                float payload[3] = {work_float_0, 15.0f, 1.0f};
                int const spawn_side = (work_float_0 < 0.0f || work_float_0 > 180.0f) ? -1 : 1;
                effect_emitter()->spawn_unparented_related_object(821, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), spawn_side, reinterpret_cast<const unsigned *>(payload), 3);
            }
        }
        if (sequence_index == 1) {
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            if (collision_result) {
                if (++work_short_0 > 3) { collision_result = 0; motion_core()->component_f0 = 30.0f; work_short_0 = 0; }
                else motion_core()->component_f0 = 0.0f;
            }
            if (static_cast<signed char>(remaining_hits) <= 0) next_sequence_block();
            short const owner_state = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174);
            switch (g_battle_difficulty) {
            case 0:
                if (sequence_time > 180 || owner_state <= 0) { remaining_hits = 0; next_sequence_block(); }
                break;
            case 1:
                if (!(sequence_time <= 320 && owner_state > 0)) { remaining_hits = 0; next_sequence_block(); }
                break;
            case 2:
                if (sequence_time > 500 || owner_state <= 0) { remaining_hits = 0; next_sequence_block(); }
                break;
            case 3:
                if (!(sequence_time <= 600 && owner_state > 0)) { remaining_hits = 0; next_sequence_block(); }
                break;
            default:
                break;
            }
        }
        sprite_state.position_x = static_cast<float>(static_cast<double>(sprite_state.facing) * motion_core()->component_f0 + sprite_state.position_x);
        advance_and_expire();
        return true;
    }

    case 903: {
        unsigned char &alpha = reinterpret_cast<unsigned char *>(this)[0x113];
        switch (sequence_index) {
        case 0:
            sprite_state.position_x = static_cast<float>(sprite_state.position_x + 40 * static_cast<signed char>(sprite_state.facing));
            sprite_state.position_y = static_cast<float>(sprite_state.position_y + 8.0);
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f) { expire(); return true; }
            break;
        case 1:
        case 6:
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { expire(); return true; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
            if (sequence_time >= 180) { expire(); return true; }
            break;
        case 2: {
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { expire(); return true; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            bool const initial_phase = work_short_0 == 0;
            advance_position();
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.02500000037252903);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.949999988079071);
            if (initial_phase) {
                if (sequence_time >= 180) work_short_0 = 1;
            } else {
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.949999988079071);
                if (alpha < 20) { expire(); return true; }
                alpha -= 20;
                reinterpret_cast<unsigned char *>(this)[0x111] -= 20;
                reinterpret_cast<unsigned char *>(this)[0x110] -= 20;
            }
            break;
        }
        case 3: {
            if (*reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner_character) + 0x174) <= 0) { expire(); return true; }
            if (collision_result == 6) { ++graze_count; ++remaining_hits; collision_result = 0; }
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            bool const initial_phase = work_short_0 == 0;
            advance_position();
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x + 0.05000000074505806);
            sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.9800000190734863);
            if (initial_phase) {
                if (sequence_time >= 180) work_short_0 = 1;
            } else {
                sprite_state.scale_y = static_cast<float>(sprite_state.scale_y * 0.949999988079071);
                if (alpha < 20) { expire(); return true; }
                alpha -= 20;
                reinterpret_cast<unsigned char *>(this)[0x111] -= 20;
                reinterpret_cast<unsigned char *>(this)[0x110] -= 20;
            }
            break;
        }
        case 4:
        case 5: {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13c);
            short const owner_sequence = *reinterpret_cast<short *>(reinterpret_cast<unsigned char *>(owner) + 0x13e);
            if (owner_action != 740 || (owner_sequence != 1 && owner_sequence != 2)) { expire(); return true; }
            sprite_state.position_x = owner->position_x;
            sprite_state.position_y = static_cast<float>(static_cast<double>(owner->position_y) + 100.0);
            sprite_state.rotation_z = static_cast<float>(sprite_state.rotation_z + (sequence_index == 4 ? 1.0 : -1.0));
            alpha = alpha > 245 ? 255 : static_cast<unsigned char>(alpha + 10);
            break;
        }
        case 7:
            if (collision_result) { next_sequence_block(); return true; }
            motion_core()->component_f4 = static_cast<float>(motion_core()->component_f4 - 0.2000000029802322);
            if (work_float_0 > motion_core()->component_f4) motion_core()->component_f4 = work_float_0;
            advance_position();
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f) { expire(); return true; }
            break;
        case 8:
            sprite_state.scale_x = static_cast<float>(sprite_state.scale_x * 0.9200000166893005);
            sprite_state.scale_y = sprite_state.scale_x;
            if (alpha < 20 || sequence_time < 5) { expire(); return true; }
            alpha -= 20;
            reinterpret_cast<unsigned char *>(this)[0x111] -= 20;
            reinterpret_cast<unsigned char *>(this)[0x110] -= 20;
            break;
        case 9:
            motion_core()->set_oriented_components_f0_f4(spawn_params[0], spawn_params[1]);
            advance_position();
            if (!(sequence_time % 3)) {
                float payload[3] = {
                    static_cast<float>(-70.0 - selector_random_roll(40)),
                    static_cast<float>(selector_random_roll(60) * 0.1000000014901161 + 4.0),
                    7.0f,
                };
                effect_emitter()->spawn_unparented_related_object(903, sprite_state.position_x, sprite_state.position_y, static_cast<unsigned char>(sprite_state.facing), 1, reinterpret_cast<const unsigned *>(payload), 3);
            }
            if (sprite_state.position_x > 1380.0f || sprite_state.position_x < -100.0f || sprite_state.position_y > 1000.0f || sprite_state.position_y < -160.0f || sequence_time >= 60) { expire(); return true; }
            break;
        default:
            break;
        }
        advance_and_expire();
        return true;
    }

    case 980:
        // This ten-byte physical owner is independently shared by ReimuObject,
        // AliceObject, YoumuObject and AyaObject +0x28 roots.
        effect_emitter()->update_ping_pong_motion_and_periodic_spawn();
        advance_and_expire();
        return true;

    case 990: {
        float const scale = static_cast<float>(sprite_state.scale_x + 0.30000001192092896);
        sprite_state.scale_x = scale;
        sprite_state.scale_y = scale;
        advance_and_expire();
        return true;
    }

    case 997:
        if (sequence_index == 0
            && (sprite_state.position_x > 1480.0f
                || sprite_state.position_x < -200.0f)) {
            expire();
            return true;
        }
        advance_position();
        advance_and_expire();
        return true;

    case 998: {
        sprite_state.rotation_z =
            static_cast<float>(sprite_state.rotation_z + 15.0);
        if (sequence_index == 0) {
            CharacterObjectEffectEmitter *const owner = owner_character;
            short const owner_action = *reinterpret_cast<short *>(
                reinterpret_cast<unsigned char *>(owner) + 0x13c);
            if (owner_action >= 154 && owner_action <= 157) {
                sprite_state.position_x = owner->position_x
                    + 57.0f * static_cast<float>(sprite_state.facing);
                sprite_state.position_y = owner->position_y + 60.0f;
            }
            if (owner_action >= 150 && owner_action <= 153) {
                sprite_state.position_x = owner->position_x
                    + 57.0f * static_cast<float>(sprite_state.facing);
                sprite_state.position_y = owner->position_y + 94.0f;
            }
            if (owner_action == 158) {
                sprite_state.position_x = owner->position_x
                    + 57.0f * static_cast<float>(sprite_state.facing);
                sprite_state.position_y = owner->position_y + 100.0f;
            }
            if (owner_action < 150 || owner_action > 158) {
                next_sequence_block();
                reinterpret_cast<unsigned char *>(owner)[0x751] = 0;
            }
        }
        if (sequence_index == 1) {
            unsigned char const alpha =
                reinterpret_cast<unsigned char *>(this)[0x113];
            if (alpha < 10) {
                expire();
                return true;
            }
            reinterpret_cast<unsigned char *>(this)[0x113] = alpha - 10;
        }
        advance_and_expire();
        return true;
    }

    default:
        return false;
    }
}

} // namespace th105
