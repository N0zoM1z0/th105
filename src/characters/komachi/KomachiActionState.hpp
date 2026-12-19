#pragma once
#include <stddef.h>
#include "engine/BattleMath.hpp"
#include <deque>
#include "battle/spell/SpellRuntime.hpp"
namespace th105 {
extern int g_battle_difficulty;

float __cdecl sqrt_float_value(float);
float __cdecl absolute_scalar_float(float);
struct KomachiActionScratch { void reset(); };
// Partial receiver; never instantiate as a recovered complete Character.


}
