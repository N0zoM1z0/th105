#include "InputCluster.hpp"

namespace th105 {

namespace {
enum DirectInputModifierScanCode {
    ScanLeftShift = 0x2a,
    ScanRightShift = 0x36,
    ScanLeftAlt = 0x38,
    ScanRightAlt = 0xb8,
    ScanLeftControl = 0x1d,
    ScanRightControl = 0x9d
};
const unsigned char KeyboardDownBit = 0x80;
} // namespace

void InputStateTableStorage::update_input_state_table()
{
    const unsigned char *raw_keyboard_state =
        g_direct_input_backend.raw_keyboard_state;

    for (unsigned i = 0; i < tracked_keys.size(); i++) {
        unsigned char key = tracked_keys.at(i);
        if (raw_keyboard_state[key] & KeyboardDownBit)
            key_counters[key]++;
        else
            key_counters[key] = 0;
    }

    int modifier_down;
    if (!(raw_keyboard_state[ScanLeftShift] & KeyboardDownBit) &&
        !(raw_keyboard_state[ScanRightShift] & KeyboardDownBit))
        modifier_down = 0;
    else
        modifier_down = 1;
    shift_down = static_cast<unsigned char>(modifier_down);

    if (!(raw_keyboard_state[ScanLeftAlt] & KeyboardDownBit) &&
        !(raw_keyboard_state[ScanRightAlt] & KeyboardDownBit))
        modifier_down = 0;
    else
        modifier_down = 1;
    alt_down = static_cast<unsigned char>(modifier_down);

    if (!(raw_keyboard_state[ScanLeftControl] & KeyboardDownBit) &&
        !(raw_keyboard_state[ScanRightControl] & KeyboardDownBit))
        modifier_down = 0;
    else
        modifier_down = 1;
    control_down = static_cast<unsigned char>(modifier_down);
}

void InputStateTableStorage::add_tracked_key(unsigned char key)
{
    for (__declspec(align(8)) unsigned i = 0; i < tracked_keys.size(); i++) {
        if (tracked_keys.at(i) == key)
            return;
    }
    tracked_keys.push_back(key);
}

} // namespace th105
