#pragma once
#include <math.h>
#include <stddef.h>
namespace th105 {
class PatchouliActionStateView;
extern int g_battle_difficulty;
unsigned __cdecl patchouli_random(int);
unsigned __cdecl patchouli_random_u32();
float __cdecl patchouli_atan(float,float);
float __cdecl patchouli_sine(float);
float __cdecl patchouli_cosine(float);
float __cdecl patchouli_square(float);
struct PatchouliActionScratch { void reset(); };
// Pointer-only extension; never instantiate as a recovered complete Character.


}
