#pragma once
#include <stddef.h>

namespace th105 {
extern int g_battle_difficulty;
unsigned __cdecl udonge_random(int);
unsigned __cdecl udonge_random_u32();
float __cdecl udonge_atan(float, float);
float __cdecl udonge_tangent(float);
float __cdecl udonge_sine(float);
float __cdecl udonge_cosine(float);
struct UdongeActionScratch { void reset(); };

// Partial receiver; never instantiate as a recovered complete Character.


}
