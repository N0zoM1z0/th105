#ifndef TH105_SAKUYA_OBJECT_ACTION_ENTRY_HPP
#define TH105_SAKUYA_OBJECT_ACTION_ENTRY_HPP
#include <stddef.h>

namespace th105 {
// Pointer-only primary-vtable view. Never construct or embed this receiver.
// Slot names and complete owner layout remain provisional.
// Local slot0C call view uses a signed-WORD carrier in a four-byte slot.
// The existing shared selector implementation/prototype is not changed.



int __cdecl selector_random_roll(int limit);
float __cdecl atan2_degrees(float y, float x);
}
#endif
