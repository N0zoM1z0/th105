// VC8 vector<FixedSlotEnvelope> assignment and insertion origin witness.
// Preserve the byte-pair fields and the directly copied deque array. The
// separate authored caller units keep their own accepted construction views.
#include <deque>
#include <vector>
namespace th105 {
struct FileReader;
typedef std::deque<short> SidePayload;
struct FixedSlotEnvelope {
    unsigned char side_value_lo_00[2];
    unsigned char side_byte_05_02[2];
    unsigned char side_byte_06_04[2];
    unsigned char side_byte_04_06[2];
    SidePayload payload_08[2];
    unsigned char token_tag_30[2];
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned tail_dword_38;
    SidePayload private_payload_3c;

    bool deserialize_fixed_slot_envelope(FileReader *reader);
};

typedef char FixedSlotCopySize[sizeof(FixedSlotEnvelope) == 0x50 ? 1 : -1];
typedef char FixedSlotTailOffset[offsetof(FixedSlotEnvelope, tail_34) == 0x34 ? 1 : -1];
typedef char FixedSlotPayloadOffset[offsetof(FixedSlotEnvelope, private_payload_3c) == 0x3c ? 1 : -1];

void instantiate_replay_slot_assign(std::vector<FixedSlotEnvelope> &slots, unsigned count)
{
    FixedSlotEnvelope value = FixedSlotEnvelope();
    slots.assign(count, value);
}
}
