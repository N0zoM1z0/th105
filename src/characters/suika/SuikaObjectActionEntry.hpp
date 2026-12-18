#ifndef TH105_SUIKA_OBJECT_ACTION_ENTRY_HPP
#define TH105_SUIKA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class SuikaEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

// Pointer-only call view; never construct or embed this receiver.
// Complete owner size/identity remain unknown; local slot0C signed-WORD
// carrier occupies four stack bytes without changing the shared selector.



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);

} // namespace th105

#endif
