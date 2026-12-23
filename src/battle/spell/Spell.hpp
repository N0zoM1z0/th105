#pragma once

#include "SpellData.hpp"
#include "engine/Sprite.hpp"

namespace th105 {

enum { StandardHandCapacity = 5, CardChargePerDraw = 500 };

enum CardActivationId {
    SYSTEM_CARD_WEATHER = 0,
    SYSTEM_CARD_SPIRITUAL_STRIKE = 1,
    SYSTEM_CARD_GUARD_REVERSAL = 2,
    SYSTEM_CARD_GAUGE = 3,
    SYSTEM_CARD_HEALING = 4,
    SYSTEM_CARD_SPIRIT_REPAIR = 5,
    SKILL_CARD_FIRST_ID = 100,
    SKILL_CARD_LAST_ID = 199,
    // Spell card 200 + n runs spell action 600 + n.
    FighterSpellCardFirst = 200,
    FighterSpellCardLast = 299
};

enum FighterCardAction {
    FIGHTER_USE_SKILL_CARD = 690,
    FIGHTER_USE_WEATHER_CARD = 691,
    FIGHTER_USE_GAUGE_CARD = 692,
    FIGHTER_USE_HEALING_CARD = 693,
    FIGHTER_USE_SPIRIT_REPAIR_CARD = 694,
    FIGHTER_USE_SPIRITUAL_STRIKE_CARD = 695,
    FIGHTER_USE_GUARD_REVERSAL_CARD = 696
};

struct FighterSequenceSlot {
    short record_id; // Also identifies story health records, not just playable cards.
    unsigned short card_cost;
    CSprite card_sprite; // Uses a texture kept by the card resources.
};

typedef char FighterSequenceSlotLayout[sizeof(FighterSequenceSlot) == 0x98 &&
                                               offsetof(FighterSequenceSlot, record_id) == 0 &&
                                               offsetof(FighterSequenceSlot, card_cost) == 2 &&
                                               offsetof(FighterSequenceSlot, card_sprite) == 4
                                           ? 1
                                           : -1];

} // namespace th105
