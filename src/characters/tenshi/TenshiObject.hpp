#pragma once

#include "characters/RosterObjectBase.hpp"

class Tenshi;

// Tenshi's objects (RTTI .?AVTenshiObject@@).
class TenshiObject : public CharacterObjectEx<Tenshi, TenshiObject> {
public:
    __forceinline TenshiObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char TenshiObject_size_must_match[sizeof(TenshiObject) == 0x388 ? 1 : -1];
