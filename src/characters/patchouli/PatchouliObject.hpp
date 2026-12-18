#pragma once

#include "characters/RosterObjectBase.hpp"

class Patchouli;

// Patchouli's objects (RTTI .?AVPatchouliObject@@).
class PatchouliObject : public CharacterObjectEx<Patchouli, PatchouliObject> {
public:
    __forceinline PatchouliObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
};

typedef char PatchouliObject_size_must_match[sizeof(PatchouliObject) == 0x388 ? 1 : -1];
