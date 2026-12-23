#include "input/ReplayStorage.hpp"
#include "engine/ScopedLock.hpp"

namespace th105 {

// Appends the control words recorded since the destination's last copy.
void ReplayStorage::copy_controls_to(std::deque<unsigned short> *destination)
{
    ScopedLock scope(&control_queue_lock);

    unsigned int index = destination->size();
    while (index < selected_slot->controls.size()) {
        destination->push_back(selected_slot->controls[index]);
        ++index;
    }
}

} // namespace th105
