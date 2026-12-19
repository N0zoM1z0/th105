#pragma once

#include <stddef.h>

namespace th105 {

class Character;

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.

// Primary pointer-only receiver. No allocation or complete class-size claim.

unsigned __cdecl mt19937_next_u32();
int __cdecl selector_random_roll(int);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);
float __cdecl atan2_degrees(float, float);
float __cdecl square_float_value(float);
extern int g_battle_difficulty;

}  // namespace th105
