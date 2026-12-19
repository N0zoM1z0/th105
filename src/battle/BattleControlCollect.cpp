#include "BattleController.hpp"
#include "input/MenuInputRuntime.hpp"

namespace th105 {

struct CNetworkBase;

CNetworkBase *__cdecl get_network_session_for_control_collect();

void BattleInputGate::collect_battle_control_bits_42a560()
{
    unsigned short packed_control_bits = 0;

    if (!get_network_session_for_control_collect()) {
        if (is_menu_initial_press(59, 0, 0, 0))
            packed_control_bits = 0x8000;
        if (is_menu_initial_press(60, 0, 0, 0))
            packed_control_bits |= 0x4000;
        if (is_menu_initial_press(61, 0, 0, 0))
            packed_control_bits |= 0x2000;
        if (is_menu_initial_press(63, 0, 0, 0))
            packed_control_bits |= 0x1000;
        if (is_menu_initial_press(64, 0, 0, 0))
            packed_control_bits |= 0x0800;
        if (is_menu_initial_press(65, 0, 0, 0))
            packed_control_bits |= 0x0400;
    }

    if (first_control_input) {
        queue_control_word(
            (first_control_input->control_low_bits & 0x03ff) |
            packed_control_bits);
    }

    if (second_control_input) {
        queue_control_word(
            second_control_input->control_low_bits & 0x03ff);
    }
}

} // namespace th105
