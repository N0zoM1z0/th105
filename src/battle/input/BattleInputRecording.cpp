#ifndef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/FileReader.cpp"
#endif
#include "assets/FileReader.hpp"
#include "input/ReplayStorage.hpp"
#include <string>

#include <cstring>
#include <deque>
#include <vector>

extern template __declspec(noinline) std::string &std::string::assign(const char *, std::size_t);

namespace th105 {

// The recording-format marker comes from a constant-return helper at
// 0x0043AA40, not an inlined literal.
int __cdecl get_current_replay_header_code();

typedef char CFileReader_size_must_be_0x0c[
    sizeof(CFileReader) == 0x0c ? 1 : -1];

// Loads a replay file for playback; every match starts with both injected
// inputs enabled and idle.
bool ReplayStorage::load(const char *path)
{
    std::string open_path("");
    open_path.append(path, std::strlen(path));
    CFileReader reader(open_path.c_str());
    if (!reader.is_open()) {
        filename.assign("", 0u);
        return false;
    }
    filename.assign(path, std::strlen(path));
    unsigned marker;
    reader.read(&marker, 4);
    if (marker != get_current_replay_header_code()) {
        filename.assign("", 0u);
        return false;
    }
    reader.read(&header, sizeof(header));
    last_recorded_slot_index = static_cast<signed char>(header.recorded_slot_count - 1);
    slots.clear();
    slots.assign(header.recorded_slot_count, ReplayStorageSlot());
    for (int slot = 0; slot < header.recorded_slot_count; ++slot) {
        if (!slots[slot].read(&reader))
            return false;
    }
    injected[0].use_injected_input = 1;
    injected[0].injected_mask = 0;
    injected[1].use_injected_input = 1;
    injected[1].injected_mask = 0;
    return true;
}

} // namespace th105
