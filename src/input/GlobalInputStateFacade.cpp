#include "input/MenuInputRuntime.hpp"

namespace th105 {

bool __cdecl is_menu_initial_press(
    unsigned char key,
    bool require_modifier_0,
    bool require_modifier_1,
    bool require_modifier_2)
{
    return g_frame_input_state.is_initial_press(
        key, require_modifier_0, require_modifier_1, require_modifier_2);
}

void __cdecl set_menu_input_state(unsigned char index, bool state)
{
    g_frame_input_state.set_input_state_table_entry(index, state);
}

} // namespace th105
