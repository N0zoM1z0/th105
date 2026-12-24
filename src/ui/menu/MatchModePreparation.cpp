#include "characters/CharacterIds.hpp"
#include "battle/GameMode.hpp"
#include "input/InputSelection.hpp"
#include "input/MenuInput.hpp"
#include "input/ReplayStorage.hpp"
#include "network/NetworkOwners.hpp"
#include "ui/profile/PlayerSlotRecord.hpp"
#include "ui/scene/SceneTransitionState.hpp"
#include "ui/menu/MatchModePreparation.hpp"

#ifndef TH105_INPUT_SELECTION_RUNTIME_ELSEWHERE
#include "input/InputSelectionInitialization.cpp"
#include "ui/menu/ScenarioMatchPreparation.cpp"
#include "battle/StageIds.hpp"
#endif

namespace th105 {

void __cdecl prepare_title_match_mode(int mode, int option)
{
    g_match_setup.sides[1].character_key = CharacterMarisa;
    g_match_setup.stage_was_random = 1;
    g_match_setup.sides[0].character_key = CharacterReimu;
    g_match_setup.stage = StageCollapsedShrine;
    g_match_setup.character_was_random[0] = 0;
    g_match_setup.character_was_random[1] = 0;
    g_game_mode = static_cast<GameMode>(mode);
    g_session_replay_option = option;
    g_selected_inputs[0] = 0;
    g_selected_input_sources[0] = -2;
    g_selected_inputs[1] = 0;
    g_selected_input_sources[1] = -2;
    rebind_selected_input(0, false);
    switch (g_game_mode) {
    case GAME_MODE_NETWORK_SERVER:
    case GAME_MODE_NETWORK_CLIENT:
        g_network_session->bind_result_input(g_selected_inputs[0], g_player_slot_records);
        g_network_session->replay_storage = &g_replay_storage;
        g_selected_inputs[0] = g_network_session->links[0].manager;
        g_selected_inputs[1] = g_network_session->links[1].manager;
        break;
    case GAME_MODE_NETWORK_WATCH:
        g_network_session->bind_result_input(g_selected_inputs[0], g_player_slot_records);
        g_network_session->replay_storage = &g_replay_storage;
        break;
    }
    start_async_engine_scene_load(SceneLoadModeResources);
}

} // namespace th105
