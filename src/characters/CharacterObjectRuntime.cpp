#include "battle/collision/ObjectClashResults.hpp"
#include "CharacterObjectRuntime.hpp"
#include "battle/animation/AttackObject.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"

namespace th105 {

float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);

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

template <typename FighterType, typename ObjectType>
unsigned char CharacterObjectEx<FighterType, ObjectType>::advance_state_six_counter_conditional(
    int limit)
{
    if (attack_state.collision_result != 6) {
        goto return_zero;
    }
    ++graze_count;
    if (limit <= 0 || graze_count < limit) {
        ++attack_state.remaining_hits;
        attack_state.collision_result = 0;
        goto return_zero;
    }
    return 1;

return_zero:
    return 0;
}

template <typename FighterType, typename ObjectType>
unsigned char CharacterObjectEx<FighterType, ObjectType>::count_recoverable_clash(int limit)
{
    if (attack_state.collision_result == th105::CollisionClashInterrupted || attack_state.collision_result == th105::CollisionClashResisted) {
        ++clash_count;
        if (limit > 0 && clash_count >= limit) {
            return 1;
        }
        ++attack_state.remaining_hits;
        attack_state.collision_result = 0;
    }
    return 0;
}

#define TH105_OBJECT_COUNTERS(Fighter)                                                       \
    template unsigned char                                                                  \
        CharacterObjectEx<Fighter, Fighter##Object>::advance_state_six_counter_conditional(int); \
    template unsigned char                                                                  \
        CharacterObjectEx<Fighter, Fighter##Object>::count_recoverable_clash(int);

TH105_OBJECT_COUNTERS(Reimu)
TH105_OBJECT_COUNTERS(Marisa)
TH105_OBJECT_COUNTERS(Sakuya)
TH105_OBJECT_COUNTERS(Alice)
TH105_OBJECT_COUNTERS(Patchouli)
TH105_OBJECT_COUNTERS(Youmu)
TH105_OBJECT_COUNTERS(Remilia)
TH105_OBJECT_COUNTERS(Yuyuko)
TH105_OBJECT_COUNTERS(Yukari)
TH105_OBJECT_COUNTERS(Suika)
TH105_OBJECT_COUNTERS(Udonge)
TH105_OBJECT_COUNTERS(Komachi)
TH105_OBJECT_COUNTERS(Aya)
TH105_OBJECT_COUNTERS(Iku)
TH105_OBJECT_COUNTERS(Tenshi)

#undef TH105_OBJECT_COUNTERS
