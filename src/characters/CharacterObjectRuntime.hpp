#pragma once

#include <stddef.h>

namespace th105 {

// Shared observed prefix for animation/action objects used by roster-owned
// CharacterObject implementations. Concrete objects continue past +0x387.
struct CharacterObjectRuntime {
    void **vtable_000;
    unsigned char unknown_004[0xec];
    float component_f0;
    float component_f4;
    unsigned char unknown_0f8[0x4a];
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x04];
    short frame_duration;
    unsigned char unknown_14e[0x32];
    int collision_result;
    unsigned char remaining_hits;
    unsigned char unknown_185[0x1ff];
    short state_six_counter_384;
    short phase_counter_386;

    void set_oriented_components_f0_f4(float angle, float magnitude);
    unsigned char advance_frame_and_dispatch();
    unsigned char advance_state_six_counter_conditional(int limit);
    unsigned char advance_phase_counter_conditional(int limit);
};

typedef char CheckCharacterObjectComponentF0Offset[
    offsetof(CharacterObjectRuntime, component_f0) == 0xf0 ? 1 : -1];
typedef char CheckCharacterObjectComponentF4Offset[
    offsetof(CharacterObjectRuntime, component_f4) == 0xf4 ? 1 : -1];
typedef char CheckCharacterObjectFrameCounterOffset[
    offsetof(CharacterObjectRuntime, frame_timer) == 0x142 ? 1 : -1];
typedef char CheckCharacterObjectFrameLimitOffset[
    offsetof(CharacterObjectRuntime, frame_duration) == 0x14c ? 1 : -1];
typedef char CheckCharacterObjectPhaseStateOffset[
    offsetof(CharacterObjectRuntime, collision_result) == 0x180 ? 1 : -1];
typedef char CheckCharacterObjectPhaseIndexOffset[
    offsetof(CharacterObjectRuntime, remaining_hits) == 0x184 ? 1 : -1];
typedef char CheckCharacterObjectStateSixCounterOffset[
    offsetof(CharacterObjectRuntime, state_six_counter_384) == 0x384 ? 1 : -1];
typedef char CheckCharacterObjectPhaseCounterOffset[
    offsetof(CharacterObjectRuntime, phase_counter_386) == 0x386 ? 1 : -1];
typedef char CheckCharacterObjectRuntimeSize[
    sizeof(CharacterObjectRuntime) == 0x388 ? 1 : -1];

} // namespace th105
