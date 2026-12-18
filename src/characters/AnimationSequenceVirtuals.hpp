#pragma once

#include <stddef.h>
#include <map>
#include "battle/animation/PatResourceContracts.hpp"

namespace th105 {

typedef PatRecord88 AnimationSequenceFrame;
typedef PatGroup AnimationSequenceBlock;

typedef std::map<int, AnimationSequenceBlock *> AnimationSequenceMap;

class AnimationSequenceObjectView {
public:
    virtual void scalar_delete_slot_00();
    virtual void set_action_sequence_and_finalize(short action, int sequence);
    virtual void set_action_and_finalize(short action);
    virtual int select_sequence(short sequence);
    virtual int reset_sequence();
    virtual unsigned char next_sequence_block();
    virtual int previous_sequence_block();
    virtual int set_sequence_frame(short frame);
    virtual unsigned char next_sequence_frame();
    virtual int previous_sequence_frame();
    virtual void pure_slot_28() = 0;
    virtual void render_slot_2c();
    virtual void render_slot_30();
    virtual void render_slot_34();
    virtual void render_slot_38();
    virtual void finalize_action() = 0;

    void set_action(short action);
    void set_action_sequence(short action, int sequence);
    int apply_sequence_frame();
    int apply_current_frame();

    void dispatch_character_wave_handle(unsigned index);
    void forward_hit_quantity(
        int quantity, int scalar_per_thousand,
        short forwarded_counter_delta, signed char use_dynamic_scalar);

    unsigned char unknown_004[0xe8];
    float position_x;
    float position_y;
    float velocity_x;
    float velocity_y;
    unsigned char unknown_0fc[4];
    float acceleration_y;
    unsigned char unknown_104[0x38];

    short current_action;
    short sequence_index;
    short frame_index;
    short frame_timer;
    int sequence_time;
    short sequence_frame_count;
    unsigned char unknown_14a[0x02];
    short frame_duration;
    unsigned char unknown_14e[0x02];
    AnimationSequenceFrame *render_frame;
    void *unknown_154;
    AnimationSequenceFrame *collision_frame;
    AnimationSequenceBlock *sequence_block;
    AnimationSequenceMap *action_tree;
    unsigned *wave_handles;
    void *owner_fighter;
    void *related_object;
    void *opponent;

};

typedef char AnimationSequenceFrame_size_must_be_0x88[
    sizeof(AnimationSequenceFrame) == 0x88 ? 1 : -1];
typedef char AnimationSequenceBlock_size_must_be_0x20[
    sizeof(AnimationSequenceBlock) == 0x20 ? 1 : -1];
typedef char AnimationSequenceObject_action_offset_must_be_0x13c[
    offsetof(AnimationSequenceObjectView, current_action) == 0x13c ? 1 : -1];
typedef char AnimationSequenceObject_frame_offset_must_be_0x150[
    offsetof(AnimationSequenceObjectView, render_frame) == 0x150 ? 1 : -1];
typedef char AnimationSequenceObject_tree_offset_must_be_0x160[
    offsetof(AnimationSequenceObjectView, action_tree) == 0x160 ? 1 : -1];
typedef char AnimationSequenceObject_related_offset_must_be_0x170[
    offsetof(AnimationSequenceObjectView, opponent) == 0x170 ? 1 : -1];

typedef char AnimationSequenceObject_x_ec_offset[
    offsetof(AnimationSequenceObjectView, position_x) == 0xec ? 1 : -1];
typedef char AnimationSequenceObject_y_f0_offset[
    offsetof(AnimationSequenceObjectView, position_y) == 0xf0 ? 1 : -1];
typedef char AnimationSequenceObject_velocity_x_f4_offset[
    offsetof(AnimationSequenceObjectView, velocity_x) == 0xf4 ? 1 : -1];
typedef char AnimationSequenceObject_velocity_y_f8_offset[
    offsetof(AnimationSequenceObjectView, velocity_y) == 0xf8 ? 1 : -1];
typedef char AnimationSequenceObject_acceleration_y_100_offset[
    offsetof(AnimationSequenceObjectView, acceleration_y) == 0x100 ? 1 : -1];

} // namespace th105
