#include "BattleController.hpp"
#include "input/ReplayStorage.hpp"
#include "input/MenuInputRuntime.hpp"

namespace th105 {

struct CNetworkBase;

CNetworkBase *__cdecl get_network_session_for_control_collect();

// Records this frame's control words: the first linked side's buttons
// with the menu keys (unless playing online), then the second side's.
void ReplayStorage::collect_control_words()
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

    if (link_inputs[0]) {
        queue_control_word(
            (link_inputs[0]->resolved_mask & 0x03ff) |
            packed_control_bits);
    }

    if (link_inputs[1]) {
        queue_control_word(
            link_inputs[1]->resolved_mask & 0x03ff);
    }
}

} // namespace th105
