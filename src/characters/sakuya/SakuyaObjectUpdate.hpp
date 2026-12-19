#pragma once

#include <stddef.h>

namespace th105 {

int __cdecl selector_random_roll(int);
float __cdecl atan2_degrees(float,float);
float __cdecl square_float_value(float);
float __cdecl sqrt_float_value(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);

extern int g_battle_difficulty;
}
