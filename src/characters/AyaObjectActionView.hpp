#pragma once

#include "battle/AnimationSpriteState.hpp"
#include "characters/AnimationSequenceVirtuals.hpp"
#include "characters/CharacterObjectEffects.hpp"
#include "characters/CharacterObjectRuntime.hpp"

#include <stddef.h>

namespace th105 {

// Partial primary-subobject view shared by AyaObject's +0x28 and +0x3C methods.
// Never construct or embed this view; 0x388 is the represented prefix only.
// The primary vtable at 0x6C624C binds both methods and selects sequences at +0x0C.
// That callee consumes a low word in a four-byte slot; see the 202-byte witness
// in docs/AYA_ENTRY_SEQUENCE_WORD_ABI_2026_10_19.md.

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.
class AyaLifetimeBase {
public:
    __forceinline void retire() { --lifetime_330; }

    int lifetime_330;
    unsigned char unknown_334[4];
};

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.
class AyaAttackBase {
public:
    virtual void scalar_delete_slot_00();
    virtual int set_action_sequence_and_finalize(short action, int sequence);
    virtual int set_action_and_finalize(short action);
    virtual int select_sequence(short sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void update_action_state();
    virtual void render_main();
    virtual void render_to_battle_scene();
    virtual void prepare_render_transform();
    virtual void render_color_mode();
    virtual void initialize_action_entry();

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
};

class AyaObjectActionView : public AyaLifetimeBase, public AyaAttackBase {
public:
    virtual void update_action_state();
    virtual void initialize_action_entry();

    void continue_action_980_596370();

    int has_crossed_stage_surface_while_descending();
    unsigned char advance_frame_and_dispatch();
    unsigned char advance_state_six_counter_conditional(int limit);
    unsigned char advance_phase_counter_conditional(int limit);

    unsigned char unknown_338[8];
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

    float &velocity_x()
    {
        return *reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(this) + 0xf4);
    }
    float &velocity_y()
    {
        return *reinterpret_cast<float *>(
            reinterpret_cast<unsigned char *>(this) + 0xf8);
    }
    CharacterObjectRuntime *motion_core()
    {
        return reinterpret_cast<CharacterObjectRuntime *>(
            reinterpret_cast<unsigned char *>(this) + 4);
    }

    CharacterObjectEffectEmitter *effect_emitter()
    {
        return reinterpret_cast<CharacterObjectEffectEmitter *>(this);
    }
};

typedef char AyaObjectAction_sprite_004_offset[
    offsetof(AyaObjectActionView, sprite_state) == 0x4 ? 1 : -1];
typedef char AyaObjectAction_action_id_13c_offset[
    offsetof(AyaObjectActionView, current_action) == 0x13c ? 1 : -1];
typedef char AyaObjectAction_sequence_index_13e_offset[
    offsetof(AyaObjectActionView, sequence_index) == 0x13e ? 1 : -1];
typedef char AyaObjectAction_state_174_offset[
    offsetof(AyaObjectActionView, state_174) == 0x174 ? 1 : -1];
typedef char AyaObjectAction_phase_state_180_offset[
    offsetof(AyaObjectActionView, collision_result) == 0x180 ? 1 : -1];
typedef char AyaObjectAction_phase_index_184_offset[
    offsetof(AyaObjectActionView, remaining_hits) == 0x184 ? 1 : -1];
typedef char AyaObjectAction_lifetime_330_offset[
    offsetof(AyaObjectActionView, lifetime_330) == 0x330 ? 1 : -1];
typedef char AyaObjectAction_heading_340_offset[
    offsetof(AyaObjectActionView, spawn_params) == 0x340 ? 1 : -1];
typedef char AyaObjectAction_state_344_offset[
    offsetof(AyaObjectActionView, state_344) == 0x344 ? 1 : -1];
typedef char AyaObjectAction_fighter_owner_348_offset[
    offsetof(AyaObjectActionView, owner_character) == 0x348 ? 1 : -1];
typedef char AyaObjectAction_related_34c_offset[
    offsetof(AyaObjectActionView, parent_object) == 0x34c ? 1 : -1];
typedef char AyaObjectAction_state_364_offset[
    offsetof(AyaObjectActionView, work_short_0) == 0x364 ? 1 : -1];
typedef char AyaObjectAction_state_370_offset[
    offsetof(AyaObjectActionView, work_float_0) == 0x370 ? 1 : -1];
typedef char AyaObjectAction_state_six_counter_384_offset[
    offsetof(AyaObjectActionView, graze_count) == 0x384 ? 1 : -1];
typedef char AyaObjectAction_phase_counter_386_offset[
    offsetof(AyaObjectActionView, work_short_5) == 0x386 ? 1 : -1];
typedef char AyaObjectAction_prefix_size[
    sizeof(AyaObjectActionView) == 0x388 ? 1 : -1];

} // namespace th105
