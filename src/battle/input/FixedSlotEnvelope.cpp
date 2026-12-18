#include <deque>

namespace th105 {

struct FixedBattleSetupSlotView {
    unsigned char side_value_lo[2];
    unsigned char side_byte_05[2];
    unsigned char side_byte_06[2];
    unsigned char side_byte_04[2];
    std::deque<short> payload[2];
    unsigned char token_tag[2];
    unsigned char tail_32;
    unsigned char tail_33;
    unsigned char tail_34;
    unsigned char padding_35[3];
    unsigned tail_dword;
};

struct FixedSlotEnvelopeView {
    FixedBattleSetupSlotView setup_00;
    std::deque<short> private_payload;

    FixedSlotEnvelopeView &operator=(const FixedSlotEnvelopeView &source);
};

FixedSlotEnvelopeView &FixedSlotEnvelopeView::operator=(
    const FixedSlotEnvelopeView &source)
{
    setup_00.side_value_lo[0] = source.setup_00.side_value_lo[0];
    setup_00.side_value_lo[1] = source.setup_00.side_value_lo[1];
    setup_00.side_byte_05[0] = source.setup_00.side_byte_05[0];
    setup_00.side_byte_05[1] = source.setup_00.side_byte_05[1];
    setup_00.side_byte_06[0] = source.setup_00.side_byte_06[0];
    setup_00.side_byte_06[1] = source.setup_00.side_byte_06[1];
    setup_00.side_byte_04[0] = source.setup_00.side_byte_04[0];
    setup_00.side_byte_04[1] = source.setup_00.side_byte_04[1];
    for (int side = 0; side < 2; ++side) {
        setup_00.payload[side] = source.setup_00.payload[side];
    }
    setup_00.token_tag[0] = source.setup_00.token_tag[0];
    setup_00.token_tag[1] = source.setup_00.token_tag[1];
    setup_00.tail_32 = source.setup_00.tail_32;
    setup_00.tail_33 = source.setup_00.tail_33;
    setup_00.tail_34 = source.setup_00.tail_34;
    setup_00.tail_dword = source.setup_00.tail_dword;
    private_payload = source.private_payload;
    return *this;
}

} // namespace th105
