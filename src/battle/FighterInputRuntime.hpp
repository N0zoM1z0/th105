#pragma once

namespace th105 {

struct FighterInputStateView {
    virtual void slot_00();
    virtual void update_04();
    unsigned char unknown_04[0x34];
    unsigned counter_38;
    unsigned counter_3c;
    unsigned counter_40;
    unsigned counter_44;
    unsigned counter_48;
    unsigned counter_4c;
    unsigned counter_50;
    unsigned counter_54;
};
struct FighterInputBindingView {
    FighterInputStateView *source_00;
    unsigned char direct_04;
};
struct FighterInputRuntimeView {
    unsigned char unknown_000[0x6b0];
    FighterInputBindingView *input_binding;
    unsigned input_horizontal;
    unsigned input_vertical;
    unsigned input_a;
    unsigned input_b;
    unsigned input_c;
    unsigned input_d;
    unsigned input_ab;
    unsigned input_bc;
    unsigned char unknown_6d4[0x20];
    unsigned released_a;
    unsigned released_b;
    unsigned released_c;
    unsigned released_d;
    unsigned released_ab;
    unsigned released_bc;
    void update_input_4631c0();
};
} // namespace th105
