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

#define TH105_DEFINE_ROSTER_OBJECT(FighterName, Extra, ObjectSize)             \
    class FighterName;                                                        \
    class FighterName##Object : public CharacterObjectEx<FighterName, FighterName##Object> { \
    public:                                                                   \
        __forceinline FighterName##Object() {}                                \
        virtual void update_slot_28();                                        \
        virtual void finalize_action();                                       \
        Extra                                                                 \
    };                                                                        \
    typedef char FighterName##Object_size_must_match[                         \
        sizeof(FighterName##Object) == ObjectSize ? 1 : -1]

TH105_DEFINE_ROSTER_OBJECT(Reimu, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Marisa, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Sakuya, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Alice, unsigned int unknown_388;, 0x38c);
TH105_DEFINE_ROSTER_OBJECT(Patchouli, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Youmu, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Remilia, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Yuyuko, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Yukari, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Suika, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Udonge, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Komachi, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Aya, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Iku, , 0x388);
TH105_DEFINE_ROSTER_OBJECT(Tenshi, , 0x388);

#undef TH105_DEFINE_ROSTER_OBJECT

typedef char RosterObjectParentOffset[offsetof(ReimuObject, parent_object) == 0x34c ? 1 : -1];
typedef char RosterObjectChildrenOffset[offsetof(ReimuObject, child_objects) == 0x350 ? 1 : -1];
