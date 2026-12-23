#include "input/MenuInputRuntime.hpp"
#include "input/GlobalInputStateFacade.hpp"

namespace th105 {

bool __cdecl is_menu_initial_press(
    unsigned char key,
    bool require_shift,
    bool require_alt,
    bool require_control)
{
    return g_frame_input_state.is_initial_press(
        key, require_shift, require_alt, require_control);
}

void __cdecl set_menu_input_state(unsigned char index, bool state)
{
    g_frame_input_state.set_input_state_table_entry(index, state);
}

} // namespace th105
