#pragma once

#include <stddef.h>

namespace th105 {

// Primary AttackObject subobject at +0x000..+0x330.

// Pointer-only primary call view; do not instantiate as a recovered allocation.

int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl lookup_orientation_sine(int);
float __cdecl lookup_orientation_cosine(int);
float __cdecl lookup_orientation_ratio_quantized_abs(int);
float __cdecl atan2_degrees(float, float);
float __cdecl absolute_scalar_float(float);
float __cdecl square_float_value(float);
int __cdecl square_int_value(int);
float __cdecl sqrt_float_value(float);
extern int g_battle_difficulty;

} // namespace th105
