#include "input/ReplayStorage.hpp"

#include <stddef.h>

namespace th105 {

namespace {
class BattleInputReadyLock {
public:
    explicit BattleInputReadyLock(CriticalSectionWrapper *lock) : lock_(lock)
    {
        lock_->enter();
    }
    ~BattleInputReadyLock()
    {
        lock_->leave();
    }
private:
    CriticalSectionWrapper *lock_;
};
}


// Draining an earlier match isn't the end of the recording. Check the
// queue even when the current match isn't the last recorded one.
unsigned char ReplayStorage::playback_finished()
{
    BattleInputReadyLock guard(&control_queue_lock);
    return static_cast<unsigned char>(
        static_cast<unsigned char>(last_recorded_slot_index == playback_slot_index) &
        selected_slot->is_drained());
}


} // namespace th105
