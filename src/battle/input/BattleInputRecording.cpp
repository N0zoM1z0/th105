#ifndef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/FileReader.cpp"
#endif
#include "assets/FileReader.hpp"
#include "input/ReplayStorage.hpp"
#include <string>

#include <cstring>
#include <deque>
#include <vector>

namespace th105 {

// The current target retains string assign 4021C0 out of line. The call
// gate preserves that ordinary method boundary; std::string owns its real
// storage.
struct StringAssignCallGate {
    void assign(const char *source, unsigned source_size);
};
static StringAssignCallGate *string_gate(std::string *value)
{
    return reinterpret_cast<StringAssignCallGate *>(value);
}

// The recording-format marker comes from a constant-return helper at
// 0x0043AA40, not an inlined literal.
int __cdecl get_current_replay_header_code();

// Read-only handle view for the concrete reader's open test. Construction,
// reads and all normal/exception cleanup belong to the real CFileReader.
struct CFileReaderAccess {
    void *vtable;
    FileHandle file;
    FileSize bytes_read;
};

typedef char CFileReader_size_must_be_0x0c[
    sizeof(CFileReader) == 0x0c ? 1 : -1];

// Loads a replay file for playback; every match starts with both injected
// inputs enabled and idle.
bool ReplayStorage::load(const char *path)
{
    std::string open_path("");
    open_path.append(path, std::strlen(path));
    CFileReader reader(open_path.c_str());
    if (reinterpret_cast<CFileReaderAccess *>(&reader)->file == 0) {
        string_gate(&filename)->assign("", 0u);
        return false;
    }
    string_gate(&filename)->assign(path, std::strlen(path));
    unsigned marker;
    reader.read(&marker, 4);
    if (marker != get_current_replay_header_code()) {
        string_gate(&filename)->assign("", 0u);
        return false;
    }
    reader.read(&header, 10);
    last_saved_slot = static_cast<signed char>(header.slot_count - 1);
    slots.clear();
    slots.assign(header.slot_count, ReplayStorageSlot());
    for (int slot = 0; slot < header.slot_count; ++slot) {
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
