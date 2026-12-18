#ifndef TH105_MARISA_OBJECT_ACTION_ENTRY_HPP
#define TH105_MARISA_OBJECT_ACTION_ENTRY_HPP

#include <stddef.h>

namespace th105 {

struct MarisaEntryMotionView {
    unsigned char base_000;
    void set_components(float angle, float magnitude);
};

struct MarisaOwnerView {
    unsigned char pad_000[0xec];
    float position_x;
    float position_y;
    unsigned char pad_0f4[0x7c];
    MarisaOwnerView *opponent;
    unsigned char pad_174[0x638];
    float field_7ac;

    int spawn_owned(int action, float x, float y, unsigned char facing, int layer, const unsigned *words, int count);
};

// Pointer-only primary call view. Never construct or embed this receiver.


typedef char CheckMarisaOwner_target_170[offsetof(MarisaOwnerView, opponent) == 0x170 ? 1 : -1];
typedef char CheckMarisaOwner_field_7ac[offsetof(MarisaOwnerView, field_7ac) == 0x7ac ? 1 : -1];

int __cdecl selector_random_roll(int limit);
unsigned __cdecl mt19937_next_u32();
float __cdecl lookup_orientation_sine_quantized_abs(float phase);
extern int g_battle_difficulty;

} // namespace th105

#endif
