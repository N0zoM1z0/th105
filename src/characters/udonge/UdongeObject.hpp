#pragma once

#include "characters/RosterObjectBase.hpp"

class Udonge;

// Udonge's objects (RTTI .?AVUdongeObject@@).
class UdongeObject : public CharacterObjectEx<Udonge, UdongeObject> {
public:
    __forceinline UdongeObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char UdongeObject_size_must_match[sizeof(UdongeObject) == 0x388 ? 1 : -1];
