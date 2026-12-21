#include "input/ReplayStorage.hpp"

namespace th105 {

// Prepare empty slots for the session; save() writes only through the last
// recorded slot, which starts at zero.
void ReplayStorage::reset_slots(signed char session_slot_count, signed char game_mode)
{
    if (session_slot_count > 0) {
        header.game_mode = game_mode;
        last_recorded_slot_index = 0;
        slots.erase(slots.begin(), slots.end());
        slots.assign(session_slot_count, ReplayStorageSlot());
    }
}

} // namespace th105
