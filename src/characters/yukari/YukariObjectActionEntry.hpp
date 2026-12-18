#ifndef TH105_YUKARI_OBJECT_ACTION_ENTRY_HPP
#define TH105_YUKARI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class YukariEntryMotionView {
public:
    void set_components(float angle, float magnitude);
    int random_range(int lower, int upper);

    unsigned char opaque_000[0xe8];
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.
// Local slot0C call view uses a signed-WORD carrier in a four-byte slot.
// The existing shared selector implementation/prototype is not changed.



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
float __cdecl lookup_orientation_cosine_quantized_abs(float phase);

} // namespace th105

#endif
