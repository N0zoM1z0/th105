#include "battle/fighter/FighterRoster.hpp"

namespace th105 {

unsigned char FighterRoster::is_slot_active(unsigned slot) const
{
    return active_slots[slot];
}

} // namespace th105
