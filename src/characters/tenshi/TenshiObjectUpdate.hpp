#ifndef TH105_TENSHI_OBJECT_UPDATE_HPP
#define TH105_TENSHI_OBJECT_UPDATE_HPP

#include <stddef.h>
#include <deque>
#include "battle/spell/SpellRuntime.hpp"

namespace th105 {

// Matches CharacterObject's non-primary CObjectBase subobject at +0x330.

// Matches CharacterObject's primary AttackObject base at +0x000..+0x330.

// Pointer-only primary call view: never construct or embed this receiver.

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl atan2_degrees(float y, float x);
float __cdecl square_float_value(float value);

extern int g_announced_weather, g_battle_difficulty;
extern unsigned char g_battle_stage;

} // namespace th105

#endif
