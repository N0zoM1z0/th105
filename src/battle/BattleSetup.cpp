#include "BattleSetup.hpp"
#include "battle/fighter/FighterPhaseContext.hpp"
#include "BattleSlotActivity.cpp"

namespace th105 {

FighterPhaseObjectView *FighterPhaseContext::get_slot_character(unsigned slot) const
{
    return owned_slots[slot];
}

} // namespace th105
