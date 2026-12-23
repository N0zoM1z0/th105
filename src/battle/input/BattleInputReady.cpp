#include "input/ReplayStorage.hpp"

#include <stddef.h>
#include "engine/ScopedLock.hpp"

namespace th105 {


// Draining an earlier match isn't the end of the recording. Check the
// queue even when the current match isn't the last recorded one.
unsigned char ReplayStorage::playback_finished()
{
    ScopedLock guard(&control_queue_lock);
    return (last_recorded_slot_index == playback_slot_index) &
        selected_slot->is_drained();
}


} // namespace th105
