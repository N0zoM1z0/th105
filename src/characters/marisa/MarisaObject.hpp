#pragma once

#include "characters/RosterObjectBase.hpp"

class Marisa;

// Marisa's objects (RTTI .?AVMarisaObject@@).
class MarisaObject : public CharacterObjectEx<Marisa, MarisaObject> {
public:
    __forceinline MarisaObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char MarisaObject_size_must_match[sizeof(MarisaObject) == 0x388 ? 1 : -1];
