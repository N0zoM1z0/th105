#include "MenuInputRuntime.hpp"
#include "InputSelection.hpp"
#include "input/InputSelectionInitialization.hpp"

extern template __declspec(noinline) std::vector<CInputManagerEx>::reference
std::vector<CInputManagerEx>::operator[](size_type);

namespace th105 {

void __cdecl rebind_selected_input(
    int slot,
    signed char require_distinct)
{
    if (g_selected_inputs[slot] != 0)
        return;

    g_selected_input_sources[slot] =
        g_combined_menu_input.get_active_source();

    if (g_selected_input_sources[0] == g_selected_input_sources[1]) {
        if (require_distinct) {
            g_selected_input_sources[slot] = InputSourceNone;
            return;
        }

        switch (slot) {
        case 0:
            g_selected_inputs[1] = 0;
            g_selected_input_sources[1] = InputSourceNone;
            break;
        case 1:
            g_selected_inputs[0] = 0;
            g_selected_input_sources[0] = InputSourceNone;
            break;
        }
    }

    signed char source = g_selected_input_sources[slot];
    if (source >= 0) {
        g_selected_inputs[slot] = &g_frame_result_inputs[source];
    } else {
        g_selected_inputs[slot] = &g_frame_player_input;
    }
}

} // namespace th105
