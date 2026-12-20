#pragma once

#include <stddef.h>
#include "characters/CharacterObjectRuntime.hpp"

namespace th105 {

// The complete VC8 object comparisons establish the float-return ABI for
// both quantized orientation table lookups.
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
unsigned int __cdecl mt19937_next_u32();
float __cdecl atan2_degrees(float y, float x);
float __cdecl sqrt_float_value(float value);
int __cdecl selector_random_roll(int limit);
extern int g_battle_difficulty;

} // namespace th105
