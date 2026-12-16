#pragma once

#include "input/InputCluster.hpp"

namespace th105 {

extern InputStateTableStorage g_frame_input_state;
extern CInputManagerEx g_frame_player_input;
extern std::vector<CInputManagerEx> g_frame_result_inputs;
extern CInputManagerCluster g_combined_menu_input;
extern CInputManager *g_selected_inputs[2];
extern signed char g_selected_input_sources[2];

} // namespace th105

extern "C" CInputManagerCluster *__cdecl get_combined_menu_input();
extern "C" int *__cdecl get_combined_menu_input_counters();
