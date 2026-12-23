#include "battle/fighter/FighterRoster.hpp"
#include "BattleSlotActivity.cpp"

namespace th105 {

Character *FighterRoster::get_slot_character(unsigned slot) const
{
    return owned_slots[slot];
}

} // namespace th105
