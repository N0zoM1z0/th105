#pragma once

namespace th105 {
extern float g_orientation_cosine_table[3600];
float __cdecl lookup_orientation_cosine(int degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
} // namespace th105
