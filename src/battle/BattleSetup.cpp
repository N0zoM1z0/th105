#include "BattleSetup.hpp"
#include "FighterPhaseContext.hpp"
#include "BattleSlotActivity.cpp"

namespace th105 {

FighterPhaseObjectView *FighterPhaseContext::get_slot_character(unsigned slot) const
{
    return owned_slots_028[slot];
}

int get_battle_setup_task()
{
    return *reinterpret_cast<volatile int *>(0x006e62e8);
}

} // namespace th105
