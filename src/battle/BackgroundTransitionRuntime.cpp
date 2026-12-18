#include "battle/BackgroundBase.hpp"

namespace th105 {

void BackgroundBase::set_transition_4654f0(int state, float value)
{
    transition_state = state;
    switch (state) {
    case 0:
        transition_value = value;
        break;
    case 1:
        value_4c = 1.0f;
        break;
    case 2:
        transition_value = value;
        break;
    case 3:
        value_4c = 0.0f;
        break;
    }

    {
        unsigned i = 0;
        unsigned count = sprites_b.size();
        for (; i < count; ++i) {
            unsigned alpha = static_cast<int>(value_4c * 255.0);
            sprites_b[i].set_color((alpha << 24) | 0x00ffffffu);
        }
    }

    {
        unsigned i = 0;
        unsigned count = sprites_a.size();
        for (; i < count; ++i) {
            unsigned alpha = static_cast<int>(value_4c * 255.0);
            sprites_a[i].set_color((alpha << 24) | 0x00ffffffu);
        }
    }
}

void BackgroundBase::step_transition_4656a0()
{
    unsigned count;
    unsigned i;
    switch (transition_state) {
    case 0:
        i = 0;
        value_4c += transition_value;
        if (value_4c >= 1.0f) {
            value_4c = 1.0f;
            transition_state = 1;
        }
        {
            count = sprites_b.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(value_4c * 255.0);
                sprites_b[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        i = 0;
        {
            count = sprites_a.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(value_4c * 255.0);
                sprites_a[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        break;

    case 2:
        i = 0;
        value_4c += transition_value;
        if (value_4c <= 0.0f) {
            value_4c = 0.0f;
            transition_state = 3;
        }
        {
            count = sprites_b.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(value_4c * 255.0);
                sprites_b[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        i = 0;
        {
            count = sprites_a.size();
            for (; i < count; ++i) {
                unsigned alpha = static_cast<int>(value_4c * 255.0);
                sprites_a[i].set_color((alpha << 24) | 0x00ffffffu);
            }
        }
        break;
    }
}

} // namespace th105
