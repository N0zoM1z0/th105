#pragma once
#include <stddef.h>

namespace th105 {
extern int g_battle_difficulty;
unsigned __cdecl remilia_random(int);
unsigned __cdecl remilia_random_u32();
float __cdecl remilia_atan(float, float);
float __cdecl remilia_sine(float);
float __cdecl remilia_cosine(float);
struct RemiliaActionScratch { void reset(); void oriented_components(float, float); };


}
