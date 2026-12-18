#ifndef TH105_KOMACHI_OBJECT_ACTION_ENTRY_HPP
#define TH105_KOMACHI_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

struct KomachiEntryMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
};

// Pointer-only primary-vtable view. Never construct or embed this receiver.



int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
extern int g_battle_difficulty;

} // namespace th105

#endif
