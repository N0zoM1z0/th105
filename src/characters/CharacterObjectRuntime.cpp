#include "CharacterObjectRuntime.hpp"
#include "battle/animation/AttackObject.hpp"

namespace th105 {

float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

unsigned char CharacterObjectRuntime::advance_state_six_counter_conditional(
    int limit)
{
    if (collision_result != 6) {
        goto return_zero;
    }
    ++graze_count;
    if (limit <= 0 || graze_count < limit) {
        ++remaining_hits;
        collision_result = 0;
        goto return_zero;
    }
    return 1;

return_zero:
    return 0;
}

unsigned char CharacterObjectRuntime::advance_phase_counter_conditional(int limit)
{
    if (collision_result == 4 || collision_result == 8) {
        ++work_short_5;
        if (limit > 0 && work_short_5 >= limit) {
            return 1;
        }
        ++remaining_hits;
        collision_result = 0;
    }
    return 0;
}

} // namespace th105

void AnimationObjectBase::set_velocity_polar(float angle, float magnitude)
{
    velocity_x = th105::lookup_orientation_cosine_quantized_abs(angle) * magnitude;
    velocity_y = -th105::lookup_orientation_sine_quantized_abs(angle) * magnitude;
}

unsigned char AnimationObject::advance_frame_and_dispatch()
{
    ++sequence_time;
    ++frame_timer;
    if (frame_timer >= frame_duration && next_sequence_frame())
        return next_sequence_block();
    return 0;
}
