#include "input/ReplayStorage.hpp"

extern template unsigned short &std::deque<unsigned short>::front();

namespace th105 {

unsigned short ReplayStorage::peek_control_word(unsigned short *output)
{
    lock_124.enter();
    ReplayStorageSlot *slot = selected_slot;
    if (slot->controls.size())
        *output = slot->controls.front();
    else
        *output = 0;
    const unsigned short value = *output;
    lock_124.leave();
    return value;
}

} // namespace th105
