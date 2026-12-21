#include "input/ReplayStorage.hpp"

namespace th105 {

namespace {
class CriticalSectionScopeFlush {
public:
    explicit CriticalSectionScopeFlush(CriticalSectionWrapper *lock) : lock_(lock) { lock_->enter(); }
    ~CriticalSectionScopeFlush() { lock_->leave(); }
private:
    CriticalSectionWrapper *lock_;
};
}

// Appends the control words recorded since the destination's last copy.
void ReplayStorage::copy_controls_to(std::deque<unsigned short> *destination)
{
    CriticalSectionScopeFlush scope(&control_queue_lock);

    unsigned int index = destination->size();
    while (index < selected_slot->controls.size()) {
        destination->push_back(selected_slot->controls[index]);
        ++index;
    }
}

} // namespace th105
