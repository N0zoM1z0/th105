#ifndef TH105_ALICE_OBJECT_ACTION_ENTRY_HPP
#define TH105_ALICE_OBJECT_ACTION_ENTRY_HPP
#include <stddef.h>

namespace th105 {
// Pointer-only primary call view. Never construct or embed this receiver.



class AliceEntryMotionView { public: void set_components(float angle,float magnitude); };
int __cdecl selector_random_roll(int limit);
}
#endif
