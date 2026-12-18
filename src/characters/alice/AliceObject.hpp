#pragma once

#include "characters/RosterObjectBase.hpp"

class Alice;

// Alice's objects (RTTI .?AVAliceObject@@).
class AliceObject : public CharacterObjectEx<Alice, AliceObject> {
public:
    __forceinline AliceObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();

    unsigned int unknown_388;
};

typedef char AliceObject_size_must_match[sizeof(AliceObject) == 0x38c ? 1 : -1];
