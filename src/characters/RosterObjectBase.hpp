#pragma once

#include "CharacterObject.hpp"
#include "RosterOwnedObjects.hpp"

#include <deque>
#include <stddef.h>

// The intermediate base owns parent/child links and destroys them before
// CharacterObject releases the copy buffer and secondary animation.
template <typename FighterType, typename ObjectType>
class CharacterObjectEx : public CharacterObject {
public:
    __forceinline CharacterObjectEx()
    {
        parent_object = 0;
    }
    virtual ~CharacterObjectEx();

    void *owner_character;
    ObjectType *parent_object;
    std::deque<ObjectType *> child_objects;
    // Work slots: each action of the object gives them its own meaning.
    short work_short_0;
    short work_short_1;
    short work_short_2;
    short work_short_3;
    short work_short_4;
    unsigned char unknown_36e[2];
    float work_float_0;
    float work_float_1;
    float work_float_2;
    float work_float_3;
    float work_float_4;
    short graze_count;
    short work_short_5;
};
