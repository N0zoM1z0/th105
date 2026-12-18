#pragma once

#include "characters/RosterObjectBase.hpp"

class Komachi;

// Komachi's objects (RTTI .?AVKomachiObject@@).
class KomachiObject : public CharacterObjectEx<Komachi, KomachiObject> {
public:
    __forceinline KomachiObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
    unsigned char emit_owner_gated_object_826_pair();
    // Komachi's objects test this landing check as a byte. Its body is
    // AnimationObject's (0x005F9310, next to the helper above); the two
    // declarations reach the same identical-code-folded function.
    unsigned char has_crossed_stage_surface_while_descending();
};

typedef char KomachiObject_size_must_match[sizeof(KomachiObject) == 0x388 ? 1 : -1];
