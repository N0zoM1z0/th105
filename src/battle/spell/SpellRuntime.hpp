#pragma once

#include "SpellData.hpp"
#include "engine/Sprite.hpp"

namespace th105 {

enum CardActivationId {
    SYSTEM_CARD_WEATHER = 0,
    SYSTEM_CARD_GAUGE = 3,
    SYSTEM_CARD_HEALING = 4,
    SYSTEM_CARD_SPIRIT_REPAIR = 5,
    SKILL_CARD_FIRST_ID = 100,
    SKILL_CARD_LAST_ID = 199
};

enum FighterCardAction {
    FIGHTER_USE_SKILL_CARD = 690,
    FIGHTER_USE_WEATHER_CARD = 691,
    FIGHTER_USE_GAUGE_CARD = 692,
    FIGHTER_USE_HEALING_CARD = 693,
    FIGHTER_USE_SPIRIT_REPAIR_CARD = 694
};

struct FighterSequenceSlot {
    short record_id_00;
    unsigned short card_cost;
    CSprite sprite_04;
};

typedef char FighterSequenceSlotLayout[
    sizeof(FighterSequenceSlot) == 0x98 &&
    offsetof(FighterSequenceSlot, record_id_00) == 0 &&
    offsetof(FighterSequenceSlot, card_cost) == 2 &&
    offsetof(FighterSequenceSlot, sprite_04) == 4 ? 1 : -1];

} // namespace th105
