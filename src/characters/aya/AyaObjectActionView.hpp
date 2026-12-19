#pragma once

#include "battle/animation/AnimationSpriteState.hpp"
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
class AyaLifetimeBase {
public:
    __forceinline void retire() { --active; }

    int active;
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
    AnimationSequenceFrame *render_frame;
    void *aux_sprite;
    AnimationSequenceFrame *collision_frame;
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




} // namespace th105
