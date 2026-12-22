#ifndef TH105_YUKARI_OBJECT_ACTION_ENTRY_HPP
#define TH105_YUKARI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {


int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th105

#endif
