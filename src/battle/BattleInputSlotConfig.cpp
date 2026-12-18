#include <deque>
#include <vector>

namespace th105 {

typedef std::deque<short> SidePayload;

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
};

typedef char FixedSlotTailOffset[offsetof(FixedSlotEnvelope, tail_34) == 0x34 ? 1 : -1];
typedef char FixedSlotPrivatePayloadOffset[offsetof(FixedSlotEnvelope, private_payload) == 0x3c ? 1 : -1];

struct BattleInputSlotConfigView {
    unsigned char unknown_000[0xec];
    signed char game_mode_0ec;
    unsigned char unknown_0ed[7];
    std::vector<FixedSlotEnvelope> slots;
    unsigned char unknown_104[0x3c];
    unsigned char published;

    void configure_session_input_slots(
        signed char slot_count,
        signed char game_mode);
};

typedef char FixedSlotEnvelope_size_must_be_0x50[
    sizeof(FixedSlotEnvelope) == 0x50 ? 1 : -1];
typedef char BattleInputSlotConfigView_slots_offset_must_be_0x0f4[
    offsetof(BattleInputSlotConfigView, slots) == 0x0f4 ? 1 : -1];
typedef char BattleInputSlotConfigView_published_offset_must_be_0x140[
    offsetof(BattleInputSlotConfigView, published) == 0x140 ? 1 : -1];

void BattleInputSlotConfigView::configure_session_input_slots(
    signed char slot_count,
    signed char game_mode)
{
    if (slot_count > 0) {
        game_mode_0ec = game_mode;
        published = 0;
        slots.erase(slots.begin(), slots.end());

        FixedSlotEnvelope default_slot = FixedSlotEnvelope();
        slots.assign(slot_count, default_slot);
    }
}

} // namespace th105
