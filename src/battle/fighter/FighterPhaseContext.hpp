#pragma once

#include "FighterPhaseRequest.hpp"
#include "platform/BattleThreadHandle.hpp"

#include <list>
#include <stddef.h>
#include <vector>
#include <windows.h>
#include "battle/fighter/FighterPhases.hpp"

namespace th105 {

class Character;

struct FighterPhaseContext {
    std::list<FighterPhaseInitRequest> load_requests;
    unsigned char running;
    BattleThreadHandle load_thread;
    BattleThreadHandle release_thread;
    HANDLE load_event;
    HANDLE release_event;
    Character *owned_slots[3];
    unsigned char active_slots[3];
    // Render and simulation borrow the active slot objects in slot order.
    std::vector<Character *> active_fighters;
    // Leaving a slot transfers ownership to the release worker's queue.
    std::list<Character *> retired_fighters;

    FighterPhaseContext();
    ~FighterPhaseContext();
    void pending_worker_loop();
    void released_worker_loop();
    void release_slots_and_signal();
    void swap_slots(unsigned first, unsigned second);

    void initialize_slot(unsigned slot, MatchSetup::Side *side, bool asynchronous);
    int create_fighter_for_slot(int slot, const MatchSetup::Side *setup);
    void retire_slot(unsigned slot);
    Character *get_slot_character(unsigned slot) const;
    unsigned char is_slot_active(unsigned slot) const;
    unsigned char finish_fighter_slot_setup(int slot);
    void rebuild_active_fighters();
    void render_fighters_with_priority();
    void render_stage_projections();
    void render_objects_for_layer(int layer);
    void render_fighter_afterimages();
    void render_spell_cut_ins();
};

typedef char FighterPhaseContext_size[sizeof(FighterPhaseContext) == 0x54 ? 1 : -1];
typedef char
    FighterPhaseContext_slot_layout[offsetof(FighterPhaseContext, load_requests) == 0x00 &&
                                            offsetof(FighterPhaseContext, load_thread) == 0x10 &&
                                            offsetof(FighterPhaseContext, release_thread) == 0x18 &&
                                            offsetof(FighterPhaseContext, load_event) == 0x20 &&
                                            offsetof(FighterPhaseContext, release_event) == 0x24 &&
                                            offsetof(FighterPhaseContext, owned_slots) == 0x28 &&
                                            offsetof(FighterPhaseContext, active_slots) == 0x34 &&
                                            offsetof(FighterPhaseContext, active_fighters) ==
                                                0x38 &&
                                            offsetof(FighterPhaseContext, retired_fighters) == 0x48
                                        ? 1
                                        : -1];

extern FighterPhaseContext *g_fighter_phase_context;

} // namespace th105
