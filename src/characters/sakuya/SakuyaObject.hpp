#pragma once

#include "characters/RosterObjectBase.hpp"

class Sakuya;

// Sakuya's objects (RTTI .?AVSakuyaObject@@).
class SakuyaObject : public CharacterObjectEx<Sakuya, SakuyaObject> {
public:
    __forceinline SakuyaObject() {}
    virtual void update_action();
    virtual void finalize_action();
    void advance_orbit();
    // Far enough off the stage to retire, with wide horizontal margins.
    __forceinline bool is_outside_wide() const
    {
        return position_x > 1680.0 || position_x < -400.0 || position_y > 1000.0 ||
               position_y < -160.0f;
    }
};

typedef char SakuyaObject_size_must_match[sizeof(SakuyaObject) == 0x388 ? 1 : -1];
