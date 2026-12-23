#pragma once

#include "input/InputCluster.hpp"
#include "input/Input.hpp"
#include "input/GlobalInputStateFacade.hpp"

namespace th105 {

extern InputStateTableStorage g_frame_input_state;
extern CInputManagerEx g_frame_player_input;
extern std::vector<CInputManagerEx> g_frame_result_inputs;
extern CInputManager *g_selected_inputs[2];

} // namespace th105

class CInputManager;
class CInputManagerCluster;
namespace th105 {
void __stdcall clear_input_key_list_storage(std::vector<unsigned char> *storage);
extern "C" CInputManager *g_active_menu_input;
extern CInputManagerCluster g_combined_menu_input;
extern signed char g_selected_input_sources[2];
} // namespace th105
