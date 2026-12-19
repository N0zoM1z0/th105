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


// Replay playback is over once the last saved match is loaded and its
// control words are used up.
unsigned char ReplayStorage::playback_finished()
{
    BattleInputReadyLock guard(&lock_124);
    return static_cast<unsigned char>(
        static_cast<unsigned char>(last_saved_slot == loaded_slot) &
        selected_slot->is_drained());
}


} // namespace th105
