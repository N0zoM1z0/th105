#include "input/MenuInputRuntime.hpp"

namespace th105 {

InputStateTableStorage g_frame_input_state;
CInputManagerEx g_frame_player_input;
std::vector<CInputManagerEx> g_frame_result_inputs;
CInputManagerCluster g_combined_menu_input;
CInputManager *g_selected_inputs[2];
signed char g_selected_input_sources[2];

void __stdcall clear_input_key_list_storage(std::vector<unsigned char> *storage)
{
    storage->clear();
}

} // namespace th105

extern "C" CInputManagerCluster *__cdecl get_combined_menu_input()
{
    return &th105::g_combined_menu_input;
}

extern "C" int *__cdecl get_combined_menu_input_counters()
{
    return th105::g_combined_menu_input.counters;
}
