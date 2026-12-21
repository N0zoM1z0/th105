#include "input/ReplayStorage.hpp"

template __declspec(noinline) void std::deque<unsigned short>::push_back(const unsigned short &);

namespace th105 {

namespace {
class CriticalSectionScopeProbe {
public:
    explicit CriticalSectionScopeProbe(CriticalSectionWrapper *lock) : lock_(lock) { lock_->enter(); }
    ~CriticalSectionScopeProbe() { lock_->leave(); }
private:
    CriticalSectionWrapper *lock_;
};
}

void ReplayStorage::queue_control_word(unsigned short word)
{
    CriticalSectionScopeProbe scope(&control_queue_lock);
    ReplayStorageSlot *slot = selected_slot;
    unsigned short value = word;
    slot->controls.push_back(value);
}

} // namespace th105
