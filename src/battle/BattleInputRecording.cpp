#ifndef TH105_ARCHIVE_READER_ELSEWHERE
#include "assets/FileReader.cpp"
#endif
#include "assets/FileReader.hpp"
#include <string>

#include <cstring>
#include <deque>
#include <vector>

namespace th105 {

struct FileReader {
    virtual ~FileReader();
    virtual bool read(void *destination, unsigned long size) = 0;
};

typedef std::deque<short> SidePayload;

// The current target retains string assign4021C0 out of line. The call view
// preserves that ordinary method boundary; std::string owns its real storage.
struct StringAssignCallGate {
    void assign(const char *source, unsigned source_size);
};

static StringAssignCallGate *string_gate(std::string *value)
{
    return reinterpret_cast<StringAssignCallGate *>(value);
}

// Paired scalar words agree with BattleInputSlotConfig and slot-copy stores.
// This construction view retains paired words; byte-oriented I/O views stay separate.
// Native42BCD0 copies direct members; tail34 is one byte, followed by natural alignment.
struct FixedSlotEnvelope {
    unsigned short side_value_lo;
    unsigned short side_byte_05;
    unsigned short side_byte_06;
    unsigned short side_byte_04;
    SidePayload payload[2];
    unsigned short token_tag;
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned tail_dword;
    SidePayload private_payload;
    bool deserialize_fixed_slot_envelope(FileReader *reader);
};

typedef char FixedSlotTailOffset[offsetof(FixedSlotEnvelope, tail_34) == 0x34 ? 1 : -1];
typedef char FixedSlotPrivatePayloadOffset[offsetof(FixedSlotEnvelope, private_payload) == 0x3c ? 1 : -1];

// This value is deliberately a call rather than an inlined literal.  The
// target obtains the recording-format marker through a constant-return helper
// at 0x0043AA40.
unsigned __cdecl battle_input_recording_format_marker();

// The surrounding BattleInputGate ownership is still being recovered.  This
// view records only fields read or written by 0x0042C5C0; it agrees with the
// independently observed slot-vector and source-path offsets.
struct BattleInputRecordingView {
    unsigned char unknown_000[0x68];
    unsigned short sequence;
    unsigned char unknown_06a[2];
    unsigned char sequence_ready;
    unsigned char unknown_06d[0x63];
    unsigned short frame;
    unsigned char unknown_0d2[2];
    unsigned char frame_ready;
    unsigned char unknown_0d5[0x13];
    unsigned char recording_header[10];
    unsigned char unknown_0f2[2];
    std::vector<FixedSlotEnvelope> slots;
    void *selected_slot;
    std::string source_path;
    unsigned char unknown_124[0x1c];
    unsigned char displayed_slot;

    bool load_battle_input_recording(const char *path);
};

typedef char BattleInputRecordingView_slots_offset_must_be_0x0f4[
    offsetof(BattleInputRecordingView, slots) == 0x0f4 ? 1 : -1];
typedef char BattleInputRecordingView_source_path_offset_must_be_0x108[
    offsetof(BattleInputRecordingView, source_path) == 0x108 ? 1 : -1];
typedef char BattleInputRecordingView_displayed_slot_offset_must_be_0x140[
    offsetof(BattleInputRecordingView, displayed_slot) == 0x140 ? 1 : -1];

// Read-only handle view for the concrete reader's open test. Construction,
// reads and all normal/exception cleanup belong to the real CFileReader.
struct CFileReaderAccess {
    void *vtable;
    FileHandle file;
    FileSize bytes_read;
};

typedef char FixedSlotEnvelope_size_must_be_0x50[sizeof(FixedSlotEnvelope)==0x50?1:-1];
typedef char CFileReader_size_must_be_0x0c[
    sizeof(CFileReader) == 0x0c ? 1 : -1];

bool BattleInputRecordingView::load_battle_input_recording(const char *path)
{
    std::string open_path("");
    open_path.append(path, std::strlen(path));
    CFileReader reader(open_path.c_str());
    if (reinterpret_cast<CFileReaderAccess *>(&reader)->file == 0) {
        string_gate(&source_path)->assign("", 0u);
        return false;
    }
    string_gate(&source_path)->assign(path, std::strlen(path));
    unsigned marker;
    reader.read(&marker, 4);
    if (marker != battle_input_recording_format_marker()) {
        string_gate(&source_path)->assign("", 0u);
        return false;
    }
    reader.read(recording_header, 10);
    displayed_slot = static_cast<unsigned char>(recording_header[7] - 1);
    slots.clear();
    {
        FixedSlotEnvelope default_slot;
        slots.assign(static_cast<signed char>(recording_header[7]), default_slot);
    }
    for (int slot = 0; slot < static_cast<signed char>(recording_header[7]); ++slot) {
        if (!slots[slot].deserialize_fixed_slot_envelope(reinterpret_cast<FileReader *>(&reader)))
            return false;
    }
    sequence_ready = 1;
    sequence = 0;
    frame_ready = 1;
    frame = 0;
    return true;
}
} // namespace th105
