#pragma once

#include "characters/RosterObjectBase.hpp"

class Reimu;

// Reimu's objects (RTTI .?AVReimuObject@@).
class ReimuObject : public CharacterObjectEx<Reimu, ReimuObject> {
public:
    __forceinline ReimuObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char ReimuObject_size_must_match[sizeof(ReimuObject) == 0x388 ? 1 : -1];
