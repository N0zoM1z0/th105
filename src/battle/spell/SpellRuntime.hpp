#pragma once

#include "SpellData.hpp"
#include "engine/Sprite.hpp"

namespace th105 {

enum SkillCardActivation {
    SKILL_CARD_FIRST_ID = 100,
    SKILL_CARD_LAST_ID = 199,
    FIGHTER_USE_SKILL_CARD = 690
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
