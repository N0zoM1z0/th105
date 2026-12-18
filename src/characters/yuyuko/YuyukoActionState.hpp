#pragma once
#include <math.h>
#include <stddef.h>
namespace th105 {
extern int g_battle_difficulty;
unsigned __cdecl yuyuko_random(int);
unsigned __cdecl yuyuko_random_u32();
float __cdecl yuyuko_atan(float,float);
float __cdecl yuyuko_sine(float);
float __cdecl yuyuko_cosine(float);
float __cdecl yuyuko_square(float);
struct YuyukoActionScratch { void reset(); };
// Partial receiver; never instantiate as a recovered complete Character.

}
