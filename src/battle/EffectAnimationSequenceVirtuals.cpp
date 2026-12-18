#include "EffectObjectHierarchy.hpp"

using th105::EffectResourceGroup;
using th105::FrameData;

void EffectObjectBase::apply_sequence_frame()
{
    EffectResourceGroup *const block = sequence_168;
    unsigned int const index = static_cast<unsigned int>(frame_index);
    frame_150 = &block->frames_04[index];
    frame_timer = 0;
    frame_duration = static_cast<short>(static_cast<FrameData *>(frame_150)->duration_bits_08);
    apply_current_frame();
}

void EffectObjectBase::set_sequence_frame(short frame)
{
    frame_index = frame;
    apply_sequence_frame();
}

unsigned char EffectObjectBase::next_sequence_frame()
{
    frame_index = static_cast<short>(
        (frame_index + 1) % sequence_frame_count);
    apply_sequence_frame();
    return frame_index == 0 && sequence_168->suppress_wrap_signal_14 == 0;
}

void EffectObjectBase::previous_sequence_frame()
{
    frame_index = static_cast<short>(
        (frame_index + sequence_frame_count - 1) % sequence_frame_count);
    apply_sequence_frame();
}

unsigned char EffectObjectBase::next_sequence_block()
{
    EffectResourceGroup *block = sequence_168;
    if (block->next_1c != 0) {
        ++sequence_index;
        sequence_time = 0;
        sequence_168 = block->next_1c;
    }
    block = sequence_168;
    sequence_frame_count = static_cast<short>(block->frames_04.size());
    set_sequence_frame(0);
    if (sequence_168->previous_18 == 0) {
        sequence_index = 0;
        sequence_time = 0;
        return 1;
    }
    return 0;
}

void EffectObjectBase::previous_sequence_block()
{
    EffectResourceGroup *block = sequence_168;
    if (block->previous_18 != 0) {
        --sequence_index;
        sequence_time = 0;
        sequence_168 = block->previous_18;
    }
    block = sequence_168;
    sequence_frame_count = static_cast<short>(block->frames_04.size());
    set_sequence_frame(0);
}

void EffectObjectBase::select_sequence(int sequence)
{
    int const key = current_action;
    sequence_168 = sequence_tree_160->find(key)->second;
    sequence_index = static_cast<short>(sequence);
    sequence_time = 0;
    while (static_cast<short>(sequence) != 0) {
        --sequence;
        sequence_168 = sequence_168->next_1c;
    }
    EffectResourceGroup *const block = sequence_168;
    sequence_frame_count = static_cast<short>(block->frames_04.size());
    set_sequence_frame(0);
}

void EffectObjectBase::reset_sequence()
{
    sequence_index = 0;
    sequence_time = 0;
    int const key = current_action;
    sequence_168 = sequence_tree_160->find(key)->second;
    EffectResourceGroup *const block = sequence_168;
    sequence_frame_count = static_cast<short>(block->frames_04.size());
    set_sequence_frame(0);
}
