#pragma once

namespace th105 {
bool __cdecl is_menu_initial_press(unsigned char key, bool require_shift, bool require_alt,
                                   bool require_control);
void __cdecl set_menu_input_state(unsigned char index, bool state);
} // namespace th105
