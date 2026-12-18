#pragma once

#include "characters/RosterObjectBase.hpp"

class Yuyuko;

// Yuyuko's objects (RTTI .?AVYuyukoObject@@).
class YuyukoObject : public CharacterObjectEx<Yuyuko, YuyukoObject> {
public:
    __forceinline YuyukoObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char YuyukoObject_size_must_match[sizeof(YuyukoObject) == 0x388 ? 1 : -1];
