#include "input/ReplayStorage.hpp"
#include "engine/ScopedLock.hpp"

template __declspec(noinline) void std::deque<unsigned short>::push_back(const unsigned short &);

namespace th105 {

void ReplayStorage::queue_control_word(unsigned short word)
{
    ScopedLock scope(&control_queue_lock);
    ReplayStorageSlot *slot = selected_slot;
    unsigned short value = word;
    slot->controls.push_back(value);
}

} // namespace th105
