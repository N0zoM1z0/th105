#include "input/BattleControlWord.hpp"
#include "input/InputSelection.hpp"
#include "input/ReplayStorage.hpp"
#include "input/MenuInputRuntime.hpp"

namespace th105 {

// Records this frame's control words: the first linked side's buttons
// with the menu keys (unless playing online), then the second side's.
void ReplayStorage::collect_control_words()
{
    unsigned short packed_control_bits = 0;

    if (!get_network_session()) {
        if (is_menu_initial_press(REPLAY_SCAN_F1, 0, 0, 0))
            packed_control_bits = REPLAY_CONTROL_F1;
        if (is_menu_initial_press(REPLAY_SCAN_F2, 0, 0, 0))
            packed_control_bits |= REPLAY_CONTROL_F2;
        if (is_menu_initial_press(REPLAY_SCAN_F3, 0, 0, 0))
            packed_control_bits |= REPLAY_CONTROL_F3;
        if (is_menu_initial_press(REPLAY_SCAN_F5, 0, 0, 0))
            packed_control_bits |= REPLAY_CONTROL_F5;
        if (is_menu_initial_press(REPLAY_SCAN_F6, 0, 0, 0))
            packed_control_bits |= REPLAY_CONTROL_F6;
        if (is_menu_initial_press(REPLAY_SCAN_F7, 0, 0, 0))
            packed_control_bits |= REPLAY_CONTROL_F7;
    }

    if (link_inputs[0]) {
        queue_control_word(
            (link_inputs[0]->resolved_mask & BATTLE_PLAYER_INPUT_MASK) |
            packed_control_bits);
    }

    if (link_inputs[1]) {
        queue_control_word(
            link_inputs[1]->resolved_mask & BATTLE_PLAYER_INPUT_MASK);
    }
}

} // namespace th105
