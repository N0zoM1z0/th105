#include "battle/collision/CollisionResults.hpp"
#include "battle/animation/AttackObject.hpp"
#include "characters/RosterFighters.hpp"
#include "characters/RosterObjectPools.hpp"
#include "engine/AngleLookup.hpp"
#include "characters/tomori/Tomori.hpp"
#include "characters/tomori/TomoriObject.hpp"

void AnimationObjectBase::set_velocity_polar(float angle, float magnitude)
{
    velocity_x = th105::lookup_orientation_cosine_quantized_abs(angle) * magnitude;
    velocity_y = -th105::lookup_orientation_sine_quantized_abs(angle) * magnitude;
}

unsigned char AnimationObject::advance_animation()
{
    ++sequence_time;
    ++frame_timer;
    if (frame_timer >= frame_duration && next_sequence_frame())
        return next_sequence_block();
    return false;
}

template <typename FighterType, typename ObjectType>
bool CharacterObjectEx<FighterType, ObjectType>::count_projectile_graze(int limit)
{
    if (attack_state.collision_result != th105::CollisionGrazed) {
        goto return_zero;
    }
    ++graze_count;
    if (limit <= 0 || graze_count < limit) {
        ++attack_state.remaining_hits;
        attack_state.collision_result = 0;
        goto return_zero;
    }
    return true;

return_zero:
    return false;
}

template <typename FighterType, typename ObjectType>
bool CharacterObjectEx<FighterType, ObjectType>::count_recoverable_clash(int limit)
{
    if (attack_state.collision_result == th105::CollisionClashInterrupted ||
        attack_state.collision_result == th105::CollisionClashResisted) {
        ++clash_count;
        if (limit > 0 && clash_count >= limit) {
            return true;
        }
        ++attack_state.remaining_hits;
        attack_state.collision_result = 0;
    }
    return false;
}

#define TH105_OBJECT_COUNTERS(Fighter)                                                      \
    template bool CharacterObjectEx<Fighter, Fighter##Object>::count_projectile_graze(int); \
    template bool CharacterObjectEx<Fighter, Fighter##Object>::count_recoverable_clash(int);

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
TH105_OBJECT_COUNTERS(Tomori)

#undef TH105_OBJECT_COUNTERS
