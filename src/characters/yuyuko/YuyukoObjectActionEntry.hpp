#ifndef TH105_YUYUKO_OBJECT_ACTION_ENTRY_HPP
#define TH105_YUYUKO_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class YuyukoEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

// Pointer-only partial primary call view. Never construct or embed this receiver.



int __cdecl selector_random_roll(int limit);
float __cdecl lookup_orientation_cosine_quantized_abs(float angle);
float __cdecl lookup_orientation_sine_quantized_abs(float angle);

} // namespace th105

#endif
