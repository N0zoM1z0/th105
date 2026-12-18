#pragma once

#include "characters/RosterObjectBase.hpp"

class Iku;

// Iku's objects (RTTI .?AVIkuObject@@).
class IkuObject : public CharacterObjectEx<Iku, IkuObject> {
public:
    __forceinline IkuObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char IkuObject_size_must_match[sizeof(IkuObject) == 0x388 ? 1 : -1];
