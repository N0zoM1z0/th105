#include "input/ReplayStorage.hpp"

template __declspec(noinline) unsigned short &std::deque<unsigned short>::front();

namespace th105 {

void __cdecl set_menu_input_state(unsigned char index, bool state);

unsigned short ReplayStorageSlot::pop_control_word(unsigned short *output)
{
    if (controls.size() != 0) {
        *output = controls.front();
        controls.pop_front();
    } else {
        *output = 0;
    }
    return *output;
}

// Each played side's next control word: the low ten bits drive its injected
// input, the high bits of the first side's word the menu keys.
void ReplayStorage::publish_control_words()
{
    unsigned short control_word;
    if ((header.link_mask & 1) != 0) {
        lock_124.enter();
        selected_slot->pop_control_word(&control_word);
        lock_124.leave();
        injected[0].injected_mask =
            static_cast<unsigned short>(control_word & 0x3ff);
        set_menu_input_state(59, (control_word & 0x8000) > 0);
        set_menu_input_state(60, (control_word & 0x4000) > 0);
        set_menu_input_state(61, (control_word & 0x2000) > 0);
        set_menu_input_state(63, (control_word & 0x1000) > 0);
        set_menu_input_state(64, (control_word & 0x0800) > 0);
        set_menu_input_state(65, (control_word & 0x0400) > 0);
    }
    if ((header.link_mask & 2) != 0) {
        lock_124.enter();
        selected_slot->pop_control_word(&control_word);
        lock_124.leave();
        injected[1].injected_mask =
            static_cast<unsigned short>(control_word & 0x3ff);
    }
}

} // namespace th105
