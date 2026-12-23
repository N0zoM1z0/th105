#pragma once

#include "characters/RosterObjectBase.hpp"

class Alice;

// Alice's objects (RTTI .?AVAliceObject@@).
class AliceObject : public CharacterObjectEx<Alice, AliceObject> {
public:
    __forceinline AliceObject() {}
    virtual void update_action();
    virtual void finalize_action();

    // Used only after the doll registers on its owner.
    short placed_doll_slot;
    unsigned char update_from_owner_and_target(short expected_state);
    unsigned char update_owner_tracking_and_proximity();
    __forceinline bool emit_or_retire(int scatter_on, int big_orb_count, int small_orb_count);
    __forceinline bool is_outside_stage() const;
    __forceinline bool is_moving_right_fast() const;
    __forceinline bool retire_if_overpowered();
};

typedef char AliceObjectPlacedDollSlot[offsetof(AliceObject, placed_doll_slot) == 0x388 ? 1 : -1];
typedef char AliceObject_size_must_match[sizeof(AliceObject) == 0x38c ? 1 : -1];
