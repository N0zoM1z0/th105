#include "BattleSetup.hpp"
#include "FighterPhaseContext.hpp"
#include "BattleSlotActivity.cpp"

namespace th105 {

FighterPhaseObjectView *FighterPhaseContext::get_slot_character(unsigned slot) const
{
    return owned_slots_028[slot];
}

} // namespace th105
