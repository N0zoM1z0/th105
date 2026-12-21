#include "PlayerSlotRecord.hpp"

namespace th105 {

void PlayerSlotRecord::select_input_source(signed char source)
{
    requested_input_source = source;
    if (source == InputSourceKeyboard) {
        input.assign_bindings(&primary);
        return;
    }

    secondary.source_id = source;
    input.assign_bindings(&secondary);
}

} // namespace th105
