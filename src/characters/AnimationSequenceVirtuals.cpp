#include "AnimationSequenceVirtuals.hpp"

#include <map>

namespace th105 {

void AnimationSequenceObjectView::set_action(short action)
{
    current_action = action;
    reset_sequence();
}

void AnimationSequenceObjectView::set_action_sequence(short action, int sequence)
{
    current_action = action;
    select_sequence(sequence);
}

int AnimationSequenceObjectView::apply_sequence_frame()
{
    AnimationSequenceBlock *const block = sequence_block;
    unsigned int const index = static_cast<unsigned int>(frame_index);
    frame_150 = frame_158 = &block->records_00[index];
    frame_timer = 0;
    frame_duration = static_cast<short>(frame_150->duration_bits_08);
    return apply_current_frame();
}

int AnimationSequenceObjectView::set_sequence_frame(short frame)
{
    frame_index = frame;
    return apply_sequence_frame();
}

unsigned char AnimationSequenceObjectView::next_sequence_frame()
{
    frame_index = static_cast<short>(
        (frame_index + 1) % sequence_frame_count);
    apply_sequence_frame();
    return frame_index == 0 && sequence_block->suppress_wrap_signal_14 == 0;
}

int AnimationSequenceObjectView::previous_sequence_frame()
{
    frame_index = static_cast<short>(
        (frame_index + sequence_frame_count - 1) %
        sequence_frame_count);
    return apply_sequence_frame();
}

unsigned char AnimationSequenceObjectView::next_sequence_block()
{
    AnimationSequenceBlock *block = sequence_block;
    if (block->next_1c != 0) {
        ++sequence_index;
        sequence_time = 0;
        sequence_block = block->next_1c;
    }
    block = sequence_block;
    sequence_frame_count = static_cast<short>(block->records_00.size());
    set_sequence_frame(0);
    if (sequence_block->previous_18 == 0) {
        sequence_index = 0;
        sequence_time = 0;
        return 1;
    }
    return 0;
}

int AnimationSequenceObjectView::previous_sequence_block()
{
    AnimationSequenceBlock *block = sequence_block;
    if (block->previous_18 != 0) {
        --sequence_index;
        sequence_time = 0;
        sequence_block = block->previous_18;
    }
    block = sequence_block;
    sequence_frame_count = static_cast<short>(block->records_00.size());
    return set_sequence_frame(0);
}

int AnimationSequenceObjectView::select_sequence(int sequence)
{
    sequence_time = 0;
    int const key = current_action;
    sequence_block = sequence_tree_160->find(key)->second;
    sequence_index = static_cast<short>(sequence);
    sequence_time = 0;
    while (static_cast<short>(sequence) != 0) {
        --sequence;
        sequence_block = sequence_block->next_1c;
    }
    AnimationSequenceBlock *const block = sequence_block;
    sequence_frame_count = static_cast<short>(block->records_00.size());
    return set_sequence_frame(0);
}

int AnimationSequenceObjectView::reset_sequence()
{
    sequence_time = 0;
    sequence_index = 0;
    int const key = current_action;
    sequence_block = sequence_tree_160->find(key)->second;
    AnimationSequenceBlock *const block = sequence_block;
    sequence_frame_count = static_cast<short>(block->records_00.size());
    return set_sequence_frame(0);
}

} // namespace th105
