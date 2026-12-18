#pragma once
#include <stddef.h>
#include <deque>
#include "battle/spell/SpellRuntime.hpp"
namespace th105 {
extern int g_battle_difficulty;

unsigned __cdecl komachi_random(int);
unsigned __cdecl komachi_random_u32();
float __cdecl komachi_atan(float,float);
float __cdecl sqrt_float_value(float);
float __cdecl absolute_scalar_float(float);
float __cdecl komachi_sine(float);
float __cdecl komachi_cosine(float);
struct KomachiActionScratch { void reset(); };
// Partial receiver; never instantiate as a recovered complete Character.


}
