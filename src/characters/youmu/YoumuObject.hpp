#pragma once

#include "characters/RosterObjectBase.hpp"

class Youmu;

// Youmu's objects (RTTI .?AVYoumuObject@@).
class YoumuObject : public CharacterObjectEx<Youmu, YoumuObject> {
public:
    __forceinline YoumuObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
    unsigned char apply_owner_record(unsigned int index);
};

typedef char YoumuObject_size_must_match[sizeof(YoumuObject) == 0x388 ? 1 : -1];
