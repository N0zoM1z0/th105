#pragma once
#include <stddef.h>
#include <deque>
#include "battle/spell/SpellRuntime.hpp"

namespace th105 {
extern int g_battle_difficulty;
unsigned __cdecl yukari_random(int);
unsigned __cdecl yukari_random_u32();
float __cdecl yukari_atan(float, float);
float __cdecl sqrt_float_value(float);
float __cdecl absolute_scalar_float(float);
float __cdecl yukari_sine(float);
float __cdecl yukari_cosine(float);
struct YukariActionScratch { void reset(); };


}
