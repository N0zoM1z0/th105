#ifndef TH105_PATCHOULI_OBJECT_ACTION_ENTRY_HPP
#define TH105_PATCHOULI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

// Pointer-only partial primary call view. Never construct or embed this receiver.

int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);
extern int g_battle_difficulty;

} // namespace th105

#endif
