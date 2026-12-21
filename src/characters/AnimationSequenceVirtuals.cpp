#include "AnimationSequenceVirtuals.hpp"
#include "battle/animation/AttackObject.hpp"

#include <map>

using namespace th105;

void AnimationObject::set_action(short action)
{
    current_action = action;
    reset_sequence();
}

void AnimationObject::set_action_sequence(short action, int sequence)
{
    current_action = action;
    select_sequence(sequence);
}

void AttackObject::apply_sequence_frame()
{
    AnimationSequenceBlock *const block = attack_state.sequence_block;
    unsigned int const index = static_cast<unsigned int>(frame_index);
    render_frame = attack_state.collision_frame = &block->records[index];
    frame_timer = 0;
    frame_duration = static_cast<short>(render_frame->duration_bits);
    apply_current_frame();
}

void AttackObject::set_sequence_frame(short frame)
{
    frame_index = frame;
    apply_sequence_frame();
}

unsigned char AttackObject::next_sequence_frame()
{
    frame_index = static_cast<short>(
        (frame_index + 1) % sequence_frame_count);
    apply_sequence_frame();
    return frame_index == 0 && attack_state.sequence_block->suppress_wrap_signal == 0;
}

void AttackObject::previous_sequence_frame()
{
    frame_index = static_cast<short>(
        (frame_index + sequence_frame_count - 1) %
        sequence_frame_count);
    apply_sequence_frame();
}

unsigned char AttackObject::next_sequence_block()
{
    AnimationSequenceBlock *block = attack_state.sequence_block;
    if (block->next_block != 0) {
        ++sequence_index;
        sequence_time = 0;
        attack_state.sequence_block = block->next_block;
    }
    block = attack_state.sequence_block;
    sequence_frame_count = static_cast<short>(block->records.size());
    set_sequence_frame(0);
    if (attack_state.sequence_block->previous_block == 0) {
        sequence_index = 0;
        sequence_time = 0;
        return 1;
    }
    return 0;
}

void AttackObject::previous_sequence_block()
{
    AnimationSequenceBlock *block = attack_state.sequence_block;
    if (block->previous_block != 0) {
        --sequence_index;
        sequence_time = 0;
        attack_state.sequence_block = block->previous_block;
    }
    block = attack_state.sequence_block;
    sequence_frame_count = static_cast<short>(block->records.size());
    set_sequence_frame(0);
}

void AttackObject::select_sequence(short sequence)
{
    sequence_time = 0;
    int const key = current_action;
    attack_state.sequence_block = attack_state.action_tree->find(key)->second;
    sequence_index = sequence;
    sequence_time = 0;
    while (sequence != 0) {
        --sequence;
        attack_state.sequence_block = attack_state.sequence_block->next_block;
    }
    AnimationSequenceBlock *const block = attack_state.sequence_block;
    sequence_frame_count = static_cast<short>(block->records.size());
    set_sequence_frame(0);
}

void AttackObject::reset_sequence()
{
    sequence_time = 0;
    sequence_index = 0;
    int const key = current_action;
    attack_state.sequence_block = attack_state.action_tree->find(key)->second;
    AnimationSequenceBlock *const block = attack_state.sequence_block;
    sequence_frame_count = static_cast<short>(block->records.size());
    set_sequence_frame(0);
}
