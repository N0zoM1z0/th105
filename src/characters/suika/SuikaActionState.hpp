#pragma once
#include <stddef.h>

namespace th105 {
extern int g_battle_difficulty;
unsigned __cdecl suika_random(int);
unsigned __cdecl suika_random_u32();
float __cdecl suika_atan(float, float);
float __cdecl suika_square(float);
float __cdecl suika_sine_int(int);
float __cdecl suika_absolute(float);
float __cdecl suika_sine(float);
float __cdecl suika_cosine(float);
struct SuikaActionScratch { void reset(); void oriented_components(float, float); };

// Partial receiver; never instantiate as a recovered complete Character.


}
