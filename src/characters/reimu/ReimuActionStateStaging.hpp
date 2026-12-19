#pragma once

#include <stddef.h>
#include "characters/CharacterObjectRuntime.hpp"

namespace th105 {

// Typed receiver/peer views and prelude helper shared by the exact Reimu
// Character +0x28 action-state root (0x00478FA0) in ReimuActionStateRoot.cpp.
// Numeric field labels preserve unresolved meanings; never instantiate as a
struct ReimuPreludePeerView {
    unsigned char reserved_000[0xec];
    float position_x;
    float position_y;
    unsigned char reserved_0f4[0x80];
    short health;
    unsigned char reserved_176[0x316];
    short time_stop;
};

// The range wrapper ignores ECX, but Reimu callers supply the subobject at +4.
class ReimuRandomReceiverView {
public:
    int selector_random_range(int lower, int upper);
};



typedef char ReimuPrelude_peer_offsets[(offsetof(ReimuPreludePeerView, health) == 0x174 && offsetof(ReimuPreludePeerView, time_stop) == 0x48c) ? 1 : -1];





// The complete VC8 object comparisons establish the float-return ABI for
// both quantized orientation table lookups.
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
unsigned int __cdecl mt19937_next_u32();
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);
int __cdecl selector_random_roll(int limit);
extern int g_battle_difficulty;

// The original reset receiver is the sprite subobject at fighter+4.
struct ReimuRecoverySpriteView {
    void reset_transform();
};


} // namespace th105
