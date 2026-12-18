#pragma once

#include <stddef.h>

namespace th105 {

// Nonconstructing update view of the RTTI-owned InfoEffectObject storage.
// Unused sprite and animation members remain opaque; accessed fields are typed.
struct InfoEffectState {
    unsigned char sprite_prefix_000[0xec];
    float position_x;
    float position_y;
    unsigned char unknown_0f4[0x1c];
    unsigned char color_bgr_110[3];
    unsigned char color_alpha;
    unsigned char unknown_114[8];
    float scale_x;
    float scale_y;
    unsigned char unknown_124[0x18];
    short current_action;
    unsigned char unknown_13e[4];
    short frame_timer;
    int sequence_time;
    unsigned char unknown_148[0x10];
    unsigned state_158;
    unsigned char unknown_15c[0x18];
    float fade_latch_174;
};

typedef char InfoEffectState_size[sizeof(InfoEffectState) == 0x178 ? 1 : -1];
typedef char InfoEffectState_x[offsetof(InfoEffectState, position_x) == 0xec ? 1 : -1];
typedef char InfoEffectState_alpha[offsetof(InfoEffectState, color_alpha) == 0x113 ? 1 : -1];
typedef char InfoEffectState_scale[offsetof(InfoEffectState, scale_x) == 0x11c ? 1 : -1];
typedef char InfoEffectState_action[offsetof(InfoEffectState, current_action) == 0x13c ? 1 : -1];
typedef char InfoEffectState_frame[offsetof(InfoEffectState, frame_timer) == 0x142 ? 1 : -1];
typedef char InfoEffectState_time[offsetof(InfoEffectState, sequence_time) == 0x144 ? 1 : -1];
typedef char InfoEffectState_live[offsetof(InfoEffectState, state_158) == 0x158 ? 1 : -1];
typedef char InfoEffectState_latch[offsetof(InfoEffectState, fade_latch_174) == 0x174 ? 1 : -1];

} // namespace th105
