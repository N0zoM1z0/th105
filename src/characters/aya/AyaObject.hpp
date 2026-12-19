#pragma once

#include "characters/RosterObjectBase.hpp"

class Aya;

// Aya's objects (RTTI .?AVAyaObject@@).
class AyaObject : public CharacterObjectEx<Aya, AyaObject> {
public:
    __forceinline AyaObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
    void update_action_state();
};

typedef char AyaObject_size_must_match[sizeof(AyaObject) == 0x388 ? 1 : -1];
