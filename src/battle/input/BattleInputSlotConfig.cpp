#include "input/ReplayStorage.hpp"

namespace th105 {

// A new recording: slot_count empty matches for the given game mode.
void ReplayStorage::reset_slots(signed char slot_count, signed char game_mode)
{
    if (slot_count > 0) {
        header.game_mode = game_mode;
        last_saved_slot = 0;
        slots.erase(slots.begin(), slots.end());
        slots.assign(slot_count, ReplayStorageSlot());
    }
}

} // namespace th105
