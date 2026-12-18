#include "FighterInputRuntime.hpp"
#include <stddef.h>
#include <stdlib.h>
namespace th105 {
typedef char fis_bind[offsetof(FighterInputRuntimeView,input_binding)==0x6b0?1:-1];
typedef char fis_fields[offsetof(FighterInputRuntimeView,input_a)==0x6bc?1:-1];
typedef char fis_edges[offsetof(FighterInputRuntimeView,released_a)==0x6f4?1:-1];
typedef char source_count[offsetof(FighterInputStateView,counter_38)==0x38?1:-1];
void FighterInputRuntimeView::update_input_4631c0()
{
    FighterInputBindingView *binding = input_binding;
    if (!binding)
        return;

    FighterInputStateView *source = binding->source_00;
    source->update_04();

    unsigned old_6bc = input_a;
    unsigned old_6c0 = input_b;
    unsigned old_6c4 = input_c;
    unsigned old_6c8 = input_d;
    unsigned old_6cc = input_ab;
    unsigned old_6d0 = input_bc;

    input_horizontal = source->counter_38;
    input_vertical = source->counter_3c;
    input_a = source->counter_40;
    input_b = source->counter_44;
    input_c = source->counter_48;
    input_d = source->counter_4c;

    if (!input_binding->direct_04) {
        unsigned first = input_a;
        unsigned second = input_b;
        if (abs(static_cast<int>(first - second)) < 2) {
            if (first >= second)
                first = second;
            input_ab = first;
        }

        unsigned third = input_c;
        if (abs(static_cast<int>(second - third)) < 2) {
            if (second >= third)
                second = third;
            input_bc = second;
        }

        unsigned next = input_ab;
        if (next <= source->counter_50)
            next = source->counter_50;
        input_ab = next;

        next = input_bc;
        if (next <= source->counter_54)
            next = source->counter_54;
        input_bc = next;
    } else {
        input_ab = source->counter_50;
        input_bc = source->counter_54;
    }

    if (input_a != 0 || old_6bc == 0)
        released_a = 0;
    else
        released_a = old_6bc;
    if (input_b != 0 || old_6c0 == 0)
        released_b = 0;
    else
        released_b = old_6c0;
    if (input_c != 0 || old_6c4 == 0)
        released_c = 0;
    else
        released_c = old_6c4;
    if (input_d != 0 || old_6c8 == 0)
        released_d = 0;
    else
        released_d = old_6c8;
    if (input_ab != 0 || old_6cc == 0)
        released_ab = 0;
    else
        released_ab = old_6cc;
    if (input_bc != 0 || old_6d0 == 0)
        released_bc = 0;
    else
        released_bc = old_6d0;
}
}
