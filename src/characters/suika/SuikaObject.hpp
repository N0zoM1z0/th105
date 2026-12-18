#pragma once

#include "characters/RosterObjectBase.hpp"

class Suika;

// Suika's objects (RTTI .?AVSuikaObject@@).
class SuikaObject : public CharacterObjectEx<Suika, SuikaObject> {
public:
    __forceinline SuikaObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char SuikaObject_size_must_match[sizeof(SuikaObject) == 0x388 ? 1 : -1];
