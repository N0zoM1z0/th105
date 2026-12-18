#pragma once

#include "characters/RosterObjectBase.hpp"

class Remilia;

// Remilia's objects (RTTI .?AVRemiliaObject@@).
class RemiliaObject : public CharacterObjectEx<Remilia, RemiliaObject> {
public:
    __forceinline RemiliaObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char RemiliaObject_size_must_match[sizeof(RemiliaObject) == 0x388 ? 1 : -1];
