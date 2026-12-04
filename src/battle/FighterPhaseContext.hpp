#pragma once

#include <stddef.h>
#include <vector>

namespace th105 {

struct FighterPhaseObjectView;

// Current 1.06a checked-vector owner.  VC8's debug/checked std::vector object
// begins at +0x38; its begin/end pointers therefore appear at +0x3c/+0x40 in
// target code.  Keep this layout shared by the phase caller and phase methods.
struct FighterPhaseContext {
    unsigned char reserved_000[0x28];
    FighterPhaseObjectView *owned_slots_028[3];
    unsigned char active_slots_034[3];
    unsigned char reserved_037;
    std::vector<FighterPhaseObjectView *> fighters_038;

    FighterPhaseObjectView *get_slot_character(unsigned slot) const;
    unsigned char is_slot_active(unsigned slot) const;
    unsigned char finish_fighter_slot_setup(int slot);
    void reset_slot_state_465040();
    void phase_463820();
    void phase_463970();
    void phase_463a00(int value);
    void phase_463a60();
    void phase_463ab0();
};

typedef char FighterPhaseContext_slot_layout[
    offsetof(FighterPhaseContext, owned_slots_028) == 0x28 &&
    offsetof(FighterPhaseContext, active_slots_034) == 0x34 &&
    offsetof(FighterPhaseContext, fighters_038) == 0x38 ? 1 : -1];

extern FighterPhaseContext *g_fighter_phase_context;

} // namespace th105
