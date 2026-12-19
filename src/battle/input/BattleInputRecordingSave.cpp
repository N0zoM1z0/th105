#include "assets/FileReader.hpp"
#include "input/ReplayStorage.hpp"

#include <deque>
#include <time.h>
#include <vector>

namespace th105 {

int __cdecl get_current_replay_header_code();

// Writes the recording with today's date, one record per match.
void ReplayStorage::save(const char *path)
{
    CFileWriter writer(path);
    int header_code = get_current_replay_header_code();
    writer.write(&header_code, sizeof(header_code));
    __time64_t current_time;
    struct tm local_time;
    _time64(&current_time);
    _localtime64_s(&local_time, &current_time);
    unsigned char month = static_cast<unsigned char>(local_time.tm_mon + 1);
    unsigned char slot_count = static_cast<unsigned char>(last_saved_slot + 1);
    header.day = static_cast<unsigned char>(local_time.tm_mday);
    header.month = month;
    header.slot_count = slot_count;
    header.link_mask = static_cast<unsigned char>(
        2 * (link_inputs[1] != 0) + (link_inputs[0] != 0));
    writer.write(&header, sizeof(header));
    for (int slot = 0; slot < header.slot_count; ++slot) {
        slots[slot].write(&writer);
    }
}

} // namespace th105
