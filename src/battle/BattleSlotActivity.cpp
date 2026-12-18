#include "battle/fighter/FighterPhaseContext.hpp"

namespace th105 {

unsigned char FighterPhaseContext::is_slot_active(unsigned slot) const
{
    return active_slots[slot];
}

} // namespace th105
