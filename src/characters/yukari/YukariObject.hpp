#pragma once

#include "characters/RosterObjectBase.hpp"

class Yukari;

// Yukari's objects (RTTI .?AVYukariObject@@).
class YukariObject : public CharacterObjectEx<Yukari, YukariObject> {
public:
    __forceinline YukariObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char YukariObject_size_must_match[sizeof(YukariObject) == 0x388 ? 1 : -1];
