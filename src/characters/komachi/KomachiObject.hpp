#pragma once

#include "characters/RosterObjectBase.hpp"

class Komachi;

// Komachi's objects (RTTI .?AVKomachiObject@@).
class KomachiObject : public CharacterObjectEx<Komachi, KomachiObject> {
public:
    __forceinline KomachiObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
    unsigned char spawn_burst_if_ordered();
};

typedef char KomachiObject_size_must_match[sizeof(KomachiObject) == 0x388 ? 1 : -1];
