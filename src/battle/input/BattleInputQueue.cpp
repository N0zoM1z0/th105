#include "input/ReplayStorage.hpp"
#include "input/BattleControlWord.hpp"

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
        control_queue_lock.enter();
        selected_slot->pop_control_word(&control_word);
        control_queue_lock.leave();
        injected[0].injected_mask =
            static_cast<unsigned short>(control_word & BATTLE_PLAYER_INPUT_MASK);
        set_menu_input_state(REPLAY_SCAN_F1, (control_word & REPLAY_CONTROL_F1) > 0);
        set_menu_input_state(REPLAY_SCAN_F2, (control_word & REPLAY_CONTROL_F2) > 0);
        set_menu_input_state(REPLAY_SCAN_F3, (control_word & REPLAY_CONTROL_F3) > 0);
        set_menu_input_state(REPLAY_SCAN_F5, (control_word & REPLAY_CONTROL_F5) > 0);
        set_menu_input_state(REPLAY_SCAN_F6, (control_word & REPLAY_CONTROL_F6) > 0);
        set_menu_input_state(REPLAY_SCAN_F7, (control_word & REPLAY_CONTROL_F7) > 0);
    }
    if ((header.link_mask & 2) != 0) {
        control_queue_lock.enter();
        selected_slot->pop_control_word(&control_word);
        control_queue_lock.leave();
        injected[1].injected_mask =
            static_cast<unsigned short>(control_word & BATTLE_PLAYER_INPUT_MASK);
    }
}

} // namespace th105
