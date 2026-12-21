#pragma once

#include "characters/RosterObjectBase.hpp"

class Youmu;

// Youmu's objects (RTTI .?AVYoumuObject@@).
class YoumuObject : public CharacterObjectEx<Youmu, YoumuObject> {
public:
    __forceinline YoumuObject() {}
    virtual void update_slot_28();
    virtual void finalize_action();
    unsigned char apply_delayed_owner_pose(unsigned int frames_ago);

private:
    enum { STORY_SLASH_PATTERN = 930 };
    enum StorySlashSequence {
        SLASH_CHARGE = 0,
        SLASH_ACTIVE = 1,
        FRAGMENT_SHOT = 2,
        RING_SHOT = 3,
        SHOT_BURST = 4,
        SLASH_FLASH = 6,
        RING_FLASH = 7
    };
};

typedef char YoumuObject_size_must_match[sizeof(YoumuObject) == 0x388 ? 1 : -1];
