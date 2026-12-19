#ifndef TH105_MARISA_OBJECT_ACTION_ENTRY_HPP
#define TH105_MARISA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

// Pointer-only primary call view. Never construct or embed this receiver.

int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
extern int g_battle_difficulty;

} // namespace th105

#endif
