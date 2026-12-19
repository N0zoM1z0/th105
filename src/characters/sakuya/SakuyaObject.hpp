#pragma once

#include "characters/RosterObjectBase.hpp"

class Sakuya;

// Sakuya's objects (RTTI .?AVSakuyaObject@@).
class SakuyaObject : public CharacterObjectEx<Sakuya, SakuyaObject> {
public:
    __forceinline SakuyaObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
    void advance_orbit();
};

typedef char SakuyaObject_size_must_match[sizeof(SakuyaObject) == 0x388 ? 1 : -1];
