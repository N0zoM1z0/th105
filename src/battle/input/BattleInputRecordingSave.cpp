#include "assets/FileReader.hpp"
#include "input/ReplayStorage.hpp"

#include <deque>
#include <time.h>
#include <vector>

namespace th105 {

int __cdecl get_current_replay_header_code();

// Write the captured matches, not every slot reserved for the session.
void ReplayStorage::save(const char *path)
{
    CFileWriter writer(path);
    int header_code = get_current_replay_header_code();
    writer.write(&header_code, sizeof(header_code));
    __time64_t current_time;
    struct tm local_time;
    _time64(&current_time);
    _localtime64_s(&local_time, &current_time);
    unsigned char month = local_time.tm_mon + 1;
    unsigned char recorded_slot_count = last_recorded_slot_index + 1;
    header.day = local_time.tm_mday;
    header.month = month;
    header.recorded_slot_count = recorded_slot_count;
    header.link_mask = 2 * (link_inputs[1] != 0) + (link_inputs[0] != 0);
    writer.write(&header, sizeof(header));
    for (int slot = 0; slot < header.recorded_slot_count; ++slot) {
        slots[slot].write(&writer);
    }
}

} // namespace th105
