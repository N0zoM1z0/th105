#ifndef TH105_REMILIA_OBJECT_ACTION_ENTRY_HPP
#define TH105_REMILIA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

class RemiliaEntryMotionView {
public:
    void set_components(float angle, float magnitude);

    unsigned char opaque_000[0xe8];
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.



int __cdecl selector_random_roll(int limit);

} // namespace th105

#endif
