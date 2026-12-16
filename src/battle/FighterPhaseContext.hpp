#pragma once

#include "FighterPhaseContextRuntime.hpp"
#include "platform/BattleThreadHandle.hpp"

#include <list>
#include <stddef.h>
#include <vector>

namespace th105 {

struct FighterPhaseObjectView;

// The loader and release workers share this 0x54-byte context with the
// checked fighter vector consumed by the render and simulation phases.
struct FighterPhaseContext {
    std::list<FighterPhaseInitRequest> pending_00;
    unsigned char running_0c;
    BattleThreadHandle worker0_10;
    BattleThreadHandle worker1_18;
    void *wake_20;
    void *done_24;
    FighterPhaseObjectView *owned_slots_028[3];
    unsigned char active_slots_034[3];
    std::vector<FighterPhaseObjectView *> fighters_038;
    std::list<FighterPhaseObjectView *> released_48;

    FighterPhaseContext();
    ~FighterPhaseContext();
    void pending_worker_loop_464d40();
    void released_worker_loop_464dd0();
    void release_slots_and_signal_464f90();
    void swap_slots_4642b0(unsigned first, unsigned second);

    void initialize_slot(unsigned slot, MatchSetup::Side *side, bool asynchronous);
    void begin_slot(unsigned slot);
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

typedef char FighterPhaseContext_size[sizeof(FighterPhaseContext) == 0x54 ? 1 : -1];
typedef char FighterPhaseContext_slot_layout[
    offsetof(FighterPhaseContext, worker0_10) == 0x10 &&
    offsetof(FighterPhaseContext, wake_20) == 0x20 &&
    offsetof(FighterPhaseContext, owned_slots_028) == 0x28 &&
    offsetof(FighterPhaseContext, active_slots_034) == 0x34 &&
    offsetof(FighterPhaseContext, fighters_038) == 0x38 &&
    offsetof(FighterPhaseContext, released_48) == 0x48 ? 1 : -1];

extern FighterPhaseContext *g_fighter_phase_context;

} // namespace th105
