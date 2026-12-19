#ifndef TH105_SUIKA_OBJECT_UPDATE_HPP
#define TH105_SUIKA_OBJECT_UPDATE_HPP

#include <stddef.h>

namespace th105 {

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.

// Pointer-only primary call view: never construct or embed this receiver.

int __cdecl selector_random_roll(int modulus);
float __cdecl lookup_orientation_sine_quantized_abs(float degrees);
float __cdecl lookup_orientation_cosine_quantized_abs(float degrees);
float __cdecl lookup_orientation_sine(int degrees);
float __cdecl lookup_orientation_cosine(int degrees);
float __cdecl lookup_orientation_ratio_quantized_abs(int degrees);
float __cdecl square_float_value(float value);
float __cdecl atan2_degrees(float y, float x);
float __cdecl absolute_scalar_float(float value);

extern int g_battle_difficulty;

}

#endif
