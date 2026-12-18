#include <deque>

namespace th105 {

typedef std::deque<short> SidePayload;

struct FixedBattleSetupSlot {
    unsigned char side_value_lo[2];
    unsigned char side_byte_05[2];
    unsigned char side_byte_06[2];
    unsigned char side_byte_04[2];
    SidePayload payload[2];
    unsigned char token_tag[2];
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned char padding_35[3];
    unsigned tail_dword;
};

// The binary writer is consumed only through vtable slot +0x04 here.  The
// concrete file owner and its handle lifetime stay in the replay save path.
struct FileWriter {
    virtual ~FileWriter();
    virtual bool write(const void *source, unsigned long size) = 0;
};

struct FixedSlotEnvelope {
    FixedBattleSetupSlot setup_00;
    SidePayload private_payload;

    void serialize_fixed_slot_envelope(FileWriter *writer);
};

void FixedSlotEnvelope::serialize_fixed_slot_envelope(FileWriter *writer)
{
    unsigned payload_count;

    for (int side = 0; side < 2; ++side) {
        writer->write(&setup_00.side_value_lo[side], 1);
        writer->write(&setup_00.side_byte_05[side], 1);

        payload_count = setup_00.payload[side].size();
        writer->write(&payload_count, 4);
        SidePayload::iterator value = setup_00.payload[side].begin();
        SidePayload::iterator end = setup_00.payload[side].end();
        for (; value != end; ++value) {
            writer->write(&*value, 2);
        }

        writer->write(&setup_00.side_byte_04[side], 1);
        writer->write(&setup_00.side_byte_06[side], 1);
        writer->write(&setup_00.token_tag[side], 1);
    }

    writer->write(&setup_00.tail_32, 1);
    writer->write(&setup_00.tail_33, 1);
    writer->write(&setup_00.tail_34, 1);
    writer->write(&setup_00.tail_dword, 4);

    payload_count = private_payload.size();
    writer->write(&payload_count, 4);
    SidePayload::iterator value = private_payload.begin();
    SidePayload::iterator end = private_payload.end();
    for (; value != end; ++value) {
        writer->write(&*value, 2);
    }
}

} // namespace th105
