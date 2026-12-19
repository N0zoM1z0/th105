#pragma once

#include "SpellData.hpp"
#include "engine/Sprite.hpp"

namespace th105 {

struct FighterSequenceSlot {
    short record_id_00;
    unsigned short field_02;
    CSprite sprite_04;
};

typedef char FighterSequenceSlot_size_must_be_0x98[
    sizeof(FighterSequenceSlot) == 0x98 ? 1 : -1];

} // namespace th105
