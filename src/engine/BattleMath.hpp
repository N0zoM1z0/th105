#pragma once

namespace th105 {

// The engine's angle, square and random helpers (0x00406330..0x004067D0).
// Angles are degrees; the quantized lookups take the absolute phase.
float __cdecl absolute_scalar_float(float value);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_tangent(float phase);
float __cdecl lookup_orientation_sine(int angle);
float __cdecl lookup_orientation_cosine(int angle);
float __cdecl lookup_orientation_ratio_quantized_abs(int angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);
int __cdecl square_int_value(int value);
unsigned __cdecl mt19937_next_u32();
// A battle random number in [0, limit).
int __cdecl selector_random_roll(int limit);

} // namespace th105
