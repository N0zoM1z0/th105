#pragma once

#include <stddef.h>
#include <map>
#include "battle/PatResourceContracts.hpp"

namespace th105 {

typedef PatRecord88 AnimationSequenceFrame;
typedef PatGroup AnimationSequenceBlock;

typedef std::map<int, AnimationSequenceBlock *> AnimationSequenceMap;

class AnimationSequenceObjectView {
public:
    virtual void scalar_delete_slot_00();
    virtual void set_action_sequence_and_finalize(short action, int sequence);
    virtual void set_action_and_finalize(short action);
    virtual int select_sequence(int sequence);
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
    float x_ec;
    float y_f0;
    float velocity_x_f4;
    float velocity_y_f8;
    unsigned char unknown_0fc[4];
    float acceleration_y_100;
    unsigned char unknown_104[0x38];

    short action_id_13c;
    short sequence_index_13e;
    short frame_index_140;
    short frame_timer_142;
    int time_counter_144;
    short sequence_frame_count_148;
    unsigned char unknown_14a[0x02];
    short frame_limit_14c;
    unsigned char unknown_14e[0x02];
    AnimationSequenceFrame *frame_150;
    void *unknown_154;
    AnimationSequenceFrame *frame_158;
    AnimationSequenceBlock *sequence_15c;
    AnimationSequenceMap *sequence_tree_160;
    unsigned *wave_handles_164;
    void *owner_168;
    void *related_16c;
    void *related_170;

};

typedef char AnimationSequenceFrame_size_must_be_0x88[
    sizeof(AnimationSequenceFrame) == 0x88 ? 1 : -1];
typedef char AnimationSequenceBlock_size_must_be_0x20[
    sizeof(AnimationSequenceBlock) == 0x20 ? 1 : -1];
typedef char AnimationSequenceObject_action_offset_must_be_0x13c[
    offsetof(AnimationSequenceObjectView, action_id_13c) == 0x13c ? 1 : -1];
typedef char AnimationSequenceObject_frame_offset_must_be_0x150[
    offsetof(AnimationSequenceObjectView, frame_150) == 0x150 ? 1 : -1];
typedef char AnimationSequenceObject_tree_offset_must_be_0x160[
    offsetof(AnimationSequenceObjectView, sequence_tree_160) == 0x160 ? 1 : -1];
typedef char AnimationSequenceObject_related_offset_must_be_0x170[
    offsetof(AnimationSequenceObjectView, related_170) == 0x170 ? 1 : -1];

typedef char AnimationSequenceObject_x_ec_offset[
    offsetof(AnimationSequenceObjectView, x_ec) == 0xec ? 1 : -1];
typedef char AnimationSequenceObject_y_f0_offset[
    offsetof(AnimationSequenceObjectView, y_f0) == 0xf0 ? 1 : -1];
typedef char AnimationSequenceObject_velocity_x_f4_offset[
    offsetof(AnimationSequenceObjectView, velocity_x_f4) == 0xf4 ? 1 : -1];
typedef char AnimationSequenceObject_velocity_y_f8_offset[
    offsetof(AnimationSequenceObjectView, velocity_y_f8) == 0xf8 ? 1 : -1];
typedef char AnimationSequenceObject_acceleration_y_100_offset[
    offsetof(AnimationSequenceObjectView, acceleration_y_100) == 0x100 ? 1 : -1];

} // namespace th105
