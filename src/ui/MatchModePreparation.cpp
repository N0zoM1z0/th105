#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"
#include "input/MenuInputRuntime.hpp"
#include "input/ReplayStorage.hpp"
#include "network/NetworkSessionResultView.hpp"
#include "ui/PlayerSlotRecord.hpp"
#include "ui/SceneTransitionState.hpp"

#ifndef TH105_INPUT_SELECTION_RUNTIME_ELSEWHERE
#include "input/InputSelectionInitialization.cpp"
#include "ui/ScenarioMatchPreparation.cpp"
#endif

namespace th105 {

extern CNetworkBase *g_network_session;
extern unsigned g_session_setup_option;

void __cdecl prepare_title_match_mode(int mode, int option)
{
    g_match_setup.sides_08[1].character_key_00 = 1;
    g_match_setup.random_4c[2] = 1;
    g_match_setup.sides_08[0].character_key_00 = 0;
    g_match_setup.stage_04 = 0;
    g_match_setup.random_4c[0] = 0;
    g_match_setup.random_4c[1] = 0;
    g_game_mode = static_cast<GameMode>(mode);
    g_session_setup_option = option;
    g_selected_inputs[0] = 0;
    g_selected_input_sources[0] = -2;
    g_selected_inputs[1] = 0;
    g_selected_input_sources[1] = -2;
    rebind_selected_input_43b640(0, 0);
    switch (g_game_mode) {
    case 4: case 5:
        reinterpret_cast<NetworkSessionResultView *>(g_network_session)->bind_result_input(g_selected_inputs[0], g_player_slot_records);
        reinterpret_cast<NetworkSessionResultView *>(g_network_session)->local_replay() = &g_replay_storage_lifetime;
        g_selected_inputs[0] = reinterpret_cast<NetworkSessionResultView *>(g_network_session)->primary_input();
        g_selected_inputs[1] = reinterpret_cast<NetworkSessionResultView *>(g_network_session)->alternate_input();
        break;
    case 6:
        reinterpret_cast<NetworkSessionResultView *>(g_network_session)->bind_result_input(g_selected_inputs[0], g_player_slot_records);
        reinterpret_cast<NetworkSessionResultView *>(g_network_session)->local_replay() = &g_replay_storage_lifetime;
        break;
    }
    start_async_engine_scene_load(2);
}

} // namespace th105
