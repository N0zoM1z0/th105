#pragma once

#include <stddef.h>

namespace th105 {
class SakuyaMotionView {
public:
 unsigned char pad_000[0xe8];
 float x_e8;
 float y_ec;
 float vx_f0;
 float vy_f4;
 __forceinline bool is_outside_wide() const {
  return x_e8 > 1680.0 || x_e8 < -400.0 || y_ec > 1000.0 || y_ec < -160.0f;
 }
};



int __cdecl selector_random_roll(int);
float __cdecl atan2_degrees(float,float);
float __cdecl square_float_value(float);
float __cdecl sqrt_float_value(float);
float __cdecl lookup_orientation_sine_quantized_abs(float);
float __cdecl lookup_orientation_cosine_quantized_abs(float);

extern int g_battle_difficulty;
}
