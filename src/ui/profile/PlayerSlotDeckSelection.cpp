#include "PlayerSlotRecord.hpp"

namespace th105 {

void PlayerSlotRecord::select_deck(signed char source)
{
    flag_1a8 = source;
    if (source == -1) {
        input.assign_profile(&primary);
        return;
    }

    secondary.source_id = source;
    input.assign_profile(&secondary);
}

} // namespace th105
